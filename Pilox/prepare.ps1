<#
This is open-source software licensed under the terms of the MIT License.

Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Last modified for version 1.0.0.0

.SYNOPSIS
Prepares dependencies, exports, Start resources, application icons and compressed build resources.

.DESCRIPTION
Runs the preparation step requested by the calling MSBuild target. The default step extracts icons
and compresses resources for embedding in the executable.

.PARAMETER OutputDirectory
The intermediate build directory that receives prepared resources.

.PARAMETER RestoreStart
Restores missing development packages required by the Start-menu component.

.PARAMETER StartExports
Generates the Start proxy export table using Dumpbin, Source and Output.

.PARAMETER StartResources
Prepares the Start resource index using OutputDirectory and MakePriPath.
#>

[CmdletBinding(DefaultParameterSetName = 'Payloads')]
param(
    [Parameter(Mandatory = $true, ParameterSetName = 'Payloads')]
    [Parameter(Mandatory = $true, ParameterSetName = 'StartResources')]
    [string]$OutputDirectory,
    [Parameter(Mandatory = $true, ParameterSetName = 'Packages')]
    [switch]$RestoreStart,
    [Parameter(Mandatory = $true, ParameterSetName = 'Exports')]
    [switch]$StartExports,
    [Parameter(Mandatory = $true, ParameterSetName = 'Exports')]
    [string]$Dumpbin,
    [Parameter(Mandatory = $true, ParameterSetName = 'Exports')]
    [string]$Source,
    [Parameter(Mandatory = $true, ParameterSetName = 'Exports')]
    [string]$Output,
    [Parameter(Mandatory = $true, ParameterSetName = 'StartResources')]
    [switch]$StartResources,
    [Parameter(Mandatory = $true, ParameterSetName = 'StartResources')]
    [string]$MakePriPath
)

$ErrorActionPreference = 'Stop'

# Restores the development packages used by the Start-menu component.
function Restore-StartPackages {
    $ProgressPreference = 'SilentlyContinue'
    $component = $PSScriptRoot
    $packages = Join-Path $component 'Release\StartTileData\packages'
    $manifests = @((Join-Path $component 'StartTileData.packages.config'))
    foreach ($manifest in $manifests) {
        [xml]$definition = Get-Content -LiteralPath $manifest -Raw
        foreach ($package in $definition.packages.package) {
            $name = [string]$package.id
            $version = [string]$package.version
            $directory = Join-Path $packages ($name + '.' + $version)
            if (Test-Path -LiteralPath $directory) {
                continue
            }
            [void][IO.Directory]::CreateDirectory($packages)
            $identifier = $name.ToLowerInvariant()
            $url = 'https://api.nuget.org/v3-flatcontainer/' + $identifier + '/' + $version + '/'
            $url += $identifier + '.' + $version + '.nupkg'
            $archive = Join-Path $packages ($name + '.' + $version + '.zip')
            Invoke-WebRequest -Uri $url -OutFile $archive -UseBasicParsing
            Expand-Archive -LiteralPath $archive -DestinationPath $directory
            Remove-Item -LiteralPath $archive
        }
    }
}

# Generates the Start proxy's forwarded and intercepted runtime exports.
function New-StartExports {
    param([string]$Dumpbin, [string]$Source, [string]$Output)

    $table = & $Dumpbin /nologo /exports $Source
    if ($LASTEXITCODE -ne 0) {
        throw 'Reading the native Windows runtime export table failed.'
    }
    $lines = [Collections.Generic.List[string]]::new()
    $lines.Add('LIBRARY wincorlib')
    $lines.Add('EXPORTS')
    foreach ($line in $table) {
        $entry = [regex]::Match($line, '^\s+(\d+)\s+[0-9A-F]+\s+[0-9A-F]+\s+(\S+)')
        if (!$entry.Success) {
            continue
        }
        $ordinal = $entry.Groups[1].Value
        $name = $entry.Groups[2].Value
        $target = 'PiloxStartRuntime.' + $name
        if ($name -eq '?GetCmdArguments@Details@Platform@@YAPEAPEA_WPEAH@Z') {
            $target = 'PiloxStartArguments'
        } elseif ($name -eq '?GetActivationFactoryByPCWSTR@@YAJPEAXAEAVGuid@Platform@@PEAPEAX@Z') {
            $target = 'PiloxStartActivation'
        }
        $lines.Add('    ' + $name + '=' + $target + ' @' + $ordinal)
    }
    if ($lines.Count -le 2) {
        throw 'The native Windows runtime contains no usable named exports.'
    }
    $content = [string]::Join("`r`n", $lines) + "`r`n"
    if (!(Test-Path -LiteralPath $Output) -or [IO.File]::ReadAllText($Output) -ne $content) {
        [IO.File]::WriteAllText($Output, $content, [Text.UTF8Encoding]::new($false))
    }
}

# Builds the Start resource index with paths matching the extracted asset filenames.
function New-StartResources {
    param([string]$OutputDirectory, [string]$MakePriPath)

    $inputDirectory = Join-Path $OutputDirectory 'StartResources'
    $configPath = Join-Path $OutputDirectory 'StartResources.config.xml'
    $outputPath = Join-Path $OutputDirectory 'Resources.pri'
    New-Item -ItemType Directory -Path $inputDirectory -Force | Out-Null
    $indices =
        Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'Resources') -Filter 'Resources*.pri' -File |
            Sort-Object Name
    foreach ($previous in Get-ChildItem -LiteralPath $inputDirectory -Filter '*.pri.xml' -File) {
        Remove-Item -LiteralPath $previous.FullName
    }
    $changed = 0
    foreach ($index in $indices) {
        $name = $index.Name
        $inputPath = $index.FullName
        $dumpPath = Join-Path $inputDirectory "$name.xml"
        & $MakePriPath dump /if $inputPath /of $dumpPath /dt detailed /o | Out-Null
        if ($LASTEXITCODE -ne 0) {
            throw "Reading the original Start resource index failed: $name"
        }
        [xml]$resources = Get-Content -LiteralPath $dumpPath -Raw -Encoding utf8
        foreach ($value in $resources.SelectNodes('//Candidate[@type="Path"]/Value')) {
            if ($value.InnerText.StartsWith('StartUI\Assets\', [StringComparison]::Ordinal)) {
                $value.InnerText = [IO.Path]::GetFileName($value.InnerText)
                if ($value.InnerText -eq 'BitMDL2.ttf') {
                    $value.InnerText = 'mdl2bitlocker.ttf'
                } elseif ($value.InnerText -eq 'SkypeUISymbol-Regular.ttf') {
                    $value.InnerText = 'mdl2surfacehub.ttf'
                }
                ++$changed
            }
        }
        $resources.Save($dumpPath)
    }
    if ($changed -ne 6) {
        throw "The original Start resource index has an unexpected asset layout: $changed paths."
    }
    $config = @'
<?xml version="1.0" encoding="utf-8"?>
<resources targetOsVersion="10.0.0" majorVersion="1">
    <index root="\" startIndexAt="\">
        <default>
            <qualifier name="Language" value="en-US"/>
            <qualifier name="Scale" value="100"/>
            <qualifier name="Contrast" value="standard"/>
        </default>
        <indexer-config type="folder" foldernameAsQualifier="false" filenameAsQualifier="false"
            qualifierDelimiter="."/>
        <indexer-config type="priinfo" emitStrings="true" emitPaths="true" emitEmbeddedData="true"/>
    </index>
</resources>
'@
    Set-Content -LiteralPath $configPath -Value $config -Encoding utf8
    & $MakePriPath new /pr $inputDirectory /cf $configPath /in Windows.UI.ShellCommon `
        /of $outputPath /am /o | Out-Null
    if ($LASTEXITCODE -ne 0) {
        throw 'Building the Start resource index with flat asset paths failed.'
    }
}

if ($RestoreStart) {
    Restore-StartPackages
    return
}
if ($StartExports) {
    New-StartExports -Dumpbin $Dumpbin -Source $Source -Output $Output
    return
}
if ($StartResources) {
    New-StartResources -OutputDirectory $OutputDirectory -MakePriPath $MakePriPath
    return
}

[IO.Directory]::CreateDirectory($OutputDirectory) | Out-Null
$compilerLibraries = $env:LIB
try {
    $env:LIB = ''
    Add-Type -Path (Join-Path $PSScriptRoot 'ResourceIcons.cs')
    Add-Type -Path (Join-Path $PSScriptRoot 'ResourcePacker.cs') `
        -ReferencedAssemblies 'System.dll', 'System.IO.Compression.dll'
} finally {
    $env:LIB = $compilerLibraries
}
$library = Join-Path $PSScriptRoot 'Resources\Resources.dll'
$icon = Join-Path $OutputDirectory 'Pilox.ico'
[ResourceIcons]::Extract($library, 0, $icon)
[ResourceIcons]::Extract($library, 1, (Join-Path $OutputDirectory 'Find.ico'))
[ResourcePacker]::Pack($library, (Join-Path $OutputDirectory 'Resources.dll.bin'), $true)

$source = Join-Path $OutputDirectory 'VisualStylesHook32.dll'
$target = Join-Path $OutputDirectory 'VisualStylesHook32.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'VisualStylesHook64.dll'
$target = Join-Path $OutputDirectory 'VisualStylesHook64.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxShellHook64.dll'
$target = Join-Path $OutputDirectory 'PiloxShellHook64.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxShellHost64.exe'
$target = Join-Path $OutputDirectory 'PiloxShellHost64.exe.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxStartProxy64.dll'
$target = Join-Path $OutputDirectory 'PiloxStartProxy64.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxStartTileData64.dll'
$target = Join-Path $OutputDirectory 'PiloxStartTileData64.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\StartRuntime.dll'
$target = Join-Path $OutputDirectory 'StartRuntime.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\StartMenu.dll'
$target = Join-Path $OutputDirectory 'StartMenu.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\JumpView.dll'
$target = Join-Path $OutputDirectory 'JumpView.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'Resources.pri'
$target = Join-Path $OutputDirectory 'Resources.pri.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\officehub150x150.png'
$target = Join-Path $OutputDirectory 'officehub150x150.png.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\officehub71x71.png'
$target = Join-Path $OutputDirectory 'officehub71x71.png.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\onenote150x150.png'
$target = Join-Path $OutputDirectory 'onenote150x150.png.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\onenote71x71.png'
$target = Join-Path $OutputDirectory 'onenote71x71.png.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\mdl2bitlocker.ttf'
$target = Join-Path $OutputDirectory 'mdl2bitlocker.ttf.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $PSScriptRoot 'Resources\mdl2surfacehub.ttf'
$target = Join-Path $OutputDirectory 'mdl2surfacehub.ttf.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxWindowSwitcher64.exe'
$target = Join-Path $OutputDirectory 'PiloxWindowSwitcher64.exe.bin'
[ResourcePacker]::Pack($source, $target, $true)
$source = Join-Path $OutputDirectory 'PiloxWindowSwitcher64.dll'
$target = Join-Path $OutputDirectory 'PiloxWindowSwitcher64.dll.bin'
[ResourcePacker]::Pack($source, $target, $true)

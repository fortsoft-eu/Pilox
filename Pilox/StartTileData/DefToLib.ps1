<#
Modifications for Pilox.
Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
Original source: DefToLib (https://github.com/aubymori/DefToLib).

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License, version 3,
as published by the Free Software Foundation.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

The complete original license is included in DefToLib.license.txt.

A .lib generation script for undocumented DLL exports.

Arguments:
-def:     The DEF file.
-outdir:  The output directory.

The resulting .lib file will be at ($outdir)/($def).lib.
    e.g. "DefToLib.ps1 -def somedll.def -outdir C:\libs" -> "C:\libs\somedll.lib"

Last modified for version 1.4.3.0
#>

param(
    [Parameter(Mandatory = $true)] [string]$def,
    [Parameter(Mandatory = $true)] [string]$outdir
)

# Workaround for a PowerShell bug involving argument parsing
# https://github.com/PowerShell/PowerShell/issues/4358
if ($outdir.Remove(0, $outdir.Length - 1) -eq '"') {
    $outdir = $outdir.Remove($outdir.Length - 1) + ""
}

$defnoext = $def.Substring(0, $def.LastIndexOf(".")).Substring($def.LastIndexOf("\") + 1)

$cpptext = "int __stdcall DllMain(struct HINSTANCE__*,unsigned long,void*){return 0;}"
$deftext = Get-Content -Path $def
$defsplit = $deftext.Replace("`r`n", "`n") -split "`n"

$hitexports = $false
$libname = ""

for ($i = 0; $i -lt $defsplit.Count; $i++) {
    $line = $defsplit[$i]

    if ($line.Trim().StartsWith("LIBRARY")) {
        $libstart = $line.LastIndexOf(" ")
        if ($libstart -eq -1) {
            continue
        }
        $libname = $line.Substring($libstart + 1)

        if ($libname.Substring($libname.Length - 4) -eq ".DLL") {
            $libname = $libname.Substring(0, $libname.Length - 4)
        }

        Write-Output "Library: $libname"
    }

    if ($hitexports -eq $true) {
        $line = $line.Trim()
        $funcend = $line.IndexOf(" ")
        if ($funcend -eq -1) {
            $funcend = $line.IndexOf(";")
            if ($funcend -eq -1) {
                Write-Output "Ignoring line with no spaces or semicolons"
                continue
            }
        }

        $funcname = $line.Substring(0, $funcend)

        $commentstart = $line.IndexOf(";")
        if ($commentstart -eq -1) {
            Write-Output "Ignoring line with no comment"
            continue
        }

        $comment = $line.Substring($commentstart + 1).Trim()
        if (-not $comment.StartsWith("argsize=")) {
            Write-Output "Ignoring line with no argsize= comment"
            continue
        }

        try {
            $argsize = [int]($comment.Substring("argsize=".Length))
        } catch {
            Write-Output "Argsize in comment '$comment' is not an integer"
            continue
        }

        if ($argsize -lt 0) {
            Write-Output "Ignoring negative arg size $argsize"
            continue
        }

        # 0 fits this condition too.
        if (-not ($argsize % 4) -eq 0) {
            Write-Output "Ignoring arg size $argsize which is not divisible by 4"
            continue
        }

        $argc = $argsize / 4
        $cpptext += "`r`n"
        $cpptext += 'extern "C"'
        $cpptext += " void __stdcall $funcname("
        for ($j = 0; $j -lt $argc; $j++) {
            $cpptext += "int"
            if (-not ($j -eq $argc - 1)) {
                $cpptext += ","
            }
        }
        $cpptext += "){}"
    } elseif ($line.Trim() -ceq "EXPORTS") {
        $hitexports = $true
    }
}

$outcpp = Join-Path $outdir "$defnoext.cpp"
Write-Output $cpptext | Out-File $outcpp

$outdll = Join-Path $outdir "$libname.dll"
$outlib = Join-Path $outdir "$defnoext.lib"
cl.exe "$outcpp" "/nologo" "/Fo:$outdir\" "/link" "/DLL" "/DEF:$def" "/MACHINE:X86" "/ENTRY:DllMain" `
    "/OUT:$outdll" "/IMPLIB:$outlib"

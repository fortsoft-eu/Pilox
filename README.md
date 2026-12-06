# Pilox

[Čeština](docs/README.cs-CZ.md) · **English (US)** · [English (UK)](docs/README.en-GB.md) · [English
(Australia)](docs/README.en-AU.md) · [Deutsch](docs/README.de-DE.md) · [Français](docs/README.fr-FR.md) ·
[Español](docs/README.es-ES.md) · [Italiano](docs/README.it-IT.md) · [Português](docs/README.pt-PT.md) ·
[Polski](docs/README.pl-PL.md) · [Slovenčina](docs/README.sk-SK.md) · [Dansk](docs/README.da-DK.md) ·
[Suomi](docs/README.fi-FI.md) · [Íslenska](docs/README.is-IS.md) · [Norsk (bokmål)](docs/README.nb-NO.md) ·
[Svenska](docs/README.sv-SE.md) · [Türkçe](docs/README.tr-TR.md) · [Eesti](docs/README.et-EE.md) ·
[Gaeilge](docs/README.ga-IE.md) · [Lietuvių](docs/README.lt-LT.md) · [Latviešu](docs/README.lv-LV.md) ·
[Magyar](docs/README.hu-HU.md) · [Malti](docs/README.mt-MT.md) · [Nederlands](docs/README.nl-NL.md) ·
[Română](docs/README.ro-RO.md) · [Ελληνικά](docs/README.el-GR.md) · [Bosanski](docs/README.bs-Latn-BA.md) ·
[Hrvatski](docs/README.hr-HR.md) · [Slovenščina](docs/README.sl-SI.md) ·
[Crnogorski](docs/README.cnr-Latn-ME.md) · [Беларуская](docs/README.be-BY.md) ·
[Български](docs/README.bg-BG.md) · [Македонски](docs/README.mk-MK.md) · [Српски](docs/README.sr-Cyrl-RS.md) ·
[Українська](docs/README.uk-UA.md) · [Русский](docs/README.ru-RU.md)

Native Windows customization.

## Use

Run Pilox.exe. Pilox runs in the notification area. Right-click its icon to open the menu.

Settings · Help · About · Exit

Main features enabled by default on Windows 11 x64: Alt+Tab in the style of Windows 10; Sharp window corners;
Compact taskbar; Compact Start menu; Windows 10 immersive context menus; Hide files and folders starting with
a dot.
Window appearance: System default.

## Settings

- **Windows:** Alt+Tab in the style of Windows 10; Sharp window corners; Window appearance.
- **Taskbar:** Compact taskbar; Use the old-school volume control; Animate the hidden icons arrow.
- **Start menu:** Compact Start menu; Disable smooth scrolling; Always show scrollbars; Always offer Open file
  location; Settings icon.
- **Explorer:** Windows 10 immersive context menus; Hide files and folders starting with a dot; Hide Explorer
  title and icon.
- **General:** Application language; Save settings to XML; Start with Windows; Warn about unsaved changes;
  Import XML…; Export XML…

**Save:** Saves and applies the settings and closes the window.

**Cancel:** Closes Settings. If prompted, choose whether to save pending changes.

**Apply:** Saves and applies the settings and keeps the window open.

Activation failures do not discard saved choices.

Pilox saves the selected tab and window state in the chosen storage. When the tab headers do not fit, use the
mouse wheel over them to scroll. The current tab stays selected.

## Windows

### Alt+Tab in the style of Windows 10

Independent Alt+Tab in the style of Windows 10. Disabling restores the previous switcher.

### Sharp window corners

Changes rounded window corners to sharp corners.

### Window appearance

1. System default
2. Unthemed title bars
3. Windows Basic title bars
4. Windows Standard title bars
5. Windows Classic title bars

System default restores the system frame. Windows Basic title bars, Windows Standard title bars, and Windows
Classic title bars change only title bars and frames, leaving client controls unchanged.

### Windows Basic title bars

Windows Basic skips console windows (PowerShell and Command Prompt), Windows Terminal, UWP/WinUI windows, and
windows without a standard caption. Explorer folder windows remain excluded.

### Unthemed title bars

Changes only title bars and window frames. Client controls remain unchanged.

## Taskbar

Makes the Windows 11 taskbar more compact. Disabling or exiting restores the original layout. Requires Windows
11 x64.

Required files may need to be downloaded from the internet on first use. A manual launch shows download
progress and the estimated time remaining. The window stays hidden when Pilox starts automatically with
Windows.

### Use the old-school volume control

Checked: the original Windows 7 volume control. Unchecked: the Windows 10 control. Requires the compact
taskbar.

### Animate the hidden icons arrow

Disabling this leaves the hidden icons arrow stationary.

## Start menu

Displays the original Windows 10 Start menu independently of the taskbar. Disabling it or exiting restores the
previous mode. Requires Windows 11 x64.

In Compact Start, “Disable smooth scrolling” disables smooth scrolling with the mouse wheel; leave it
unchecked to keep the original scrolling behavior.

### Always show scrollbars

Enabled by default. Scrollbars for scrollable content stay visible in Compact Start without hovering. Turn
this off to follow the Windows setting. Applying this change reloads Start.

### Always offer Open file location

Adds a command to an application’s menu to open its file location.

### Settings icon

Enabled by default. Shows the native Settings button in the left rail of Compact Start. It opens the same
Windows Settings as Win+I.

## Explorer

### Windows 10 immersive context menus

Uses Windows 10-style context menus for files and folders.

### Hide files and folders starting with a dot

Names starting with a dot (such as .git) are reported as hidden in directory listings. Attributes on disk are
unchanged. The choice is saved and initially enabled. Refresh the folder after toggling; showing hidden files
still reveals these items.

### Hide Explorer title and icon

Hides the title and icon in the title bars of Explorer folder windows.

## General

### Application language

Pilox provides 36 language variants. Choose a language in Settings. It takes effect when you apply your
settings and is saved for future launches. The initial language follows the Windows interface, falling back to
US English. Help is embedded in the application and works offline.

### Save settings to XML

When enabled, settings and window positions are saved to %AppData%\FortSoft\Pilox\settings.xml. Otherwise,
they are saved in the Windows registry.

### Import XML… / Export XML…

Export first saves and applies the current choices, then saves a copy to the selected XML file. Import
replaces the saved choices with settings from an XML file and applies them immediately.

### Start with Windows

Starts Pilox automatically when you sign in to Windows. After moving the program to another folder, enable
automatic startup again.

### Warn about unsaved changes

Closing Settings with unsaved changes asks whether to save them. This warning is enabled by default and can be
turned off on the General tab.

## Help

F1 — Help.

In Help and About, Ctrl+F opens Find, F3 and Shift+F3 find the next and previous match, and Ctrl+P opens
printing. Closing these forms leaves Pilox running.

Find searches the text in the current Help or About window. You can match case or whole words, limit matches
to the beginning or end of a line, use a regular expression, and search backward.

Find remembers up to 30 expressions and their search options for the current session.

## Compatibility

Pilox is intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. Options
that do not apply to the current system are grayed out and unavailable.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — unavailable options: Sharp window corners; Taskbar;
Start menu; Alt+Tab in the style of Windows 10; Windows 10 immersive context menus. Available options: Hide
files and folders starting with a dot; System default; Unthemed title bars; Windows Basic title bars; Windows
Standard title bars; Windows Classic title bars; Hide Explorer title and icon.

## Build

Open Pilox.slnx in Visual Studio with the MSVC v145 x86/x64 tools and Windows SDK 10.0.26100.0 with MakePri,
or use the commands below. The statically linked runtime requires no separate installation.
The default output is `Release\Pilox.exe` for Release builds and `Debug\Pilox.exe` for Debug builds.

The solution builds the window switcher and StartTileData. It compiles MinHook into the hook libraries.
The first build may download the NuGet packages used by StartTileData. `Pilox/Resources/Resources.dll`
supplies application and shell icons. Pilox stores runtime files and downloaded support files in
`%LOCALAPPDATA%\FortSoft\Pilox`.

Signing is enabled by default. In the Pilox project's Properties > Signing page, choose the signer name
or certificate thumbprint and the required RFC 3161 timestamp server. The settings apply to all Pilox
projects and configurations. Personal overrides stay in the ignored Pilox/Pilox.vcxproj.user file;
otherwise the workflow uses BUILD_SIGNER_NAME, BUILD_CERTIFICATE_THUMBPRINT, BUILD_SIGNTOOL_PATH and
BUILD_TIMESTAMP_SERVER from the current user's environment settings.

The build signs and verifies every generated EXE and DLL before packing them into Pilox.exe,
then signs and verifies Pilox.exe. Signatures use SHA-256 and a mandatory SHA-256 timestamp. Missing
certificate or timestamp configuration, a signing failure or an invalid signature fails the build.
Microsoft binary inputs are preserved unchanged. All generated Pilox executables and libraries carry
product, version, original-filename and copyright information. Third-party component credits remain
present in the corresponding module details.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## License

[license.txt](license.txt)

The separately executed window-switcher companion is based on the
[SimpleWindowSwitcher](https://github.com/valinet/sws) component at revision
`083fa3b1449729e4ebae8d913558082400b359a8`. Its GPL-2.0 license and complete corresponding source are retained
in `Pilox/SimpleWindowSwitcher`; the bridge and host are alongside the other Pilox sources. The application
sources retain MIT licensing. The component notice and license are also included in About.

The function hooks are based on [MinHook 1.3.4](https://github.com/TsudaKageyu/minhook/tree/v1.3.4).
Its source and license are in Pilox/MinHook; its notices are also embedded in About's license text.
Dot-file hiding is based on
[Dot Hide](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/dot-hide.wh.cpp).

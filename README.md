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

Main features enabled by default on Windows 11 x64: Alt+Tab in the style of Windows 10 · Blue title bar for
the active window · Sharp window corners · Compact taskbar · Compact Start menu · Windows 10-style context
menus · Hide files and folders starting with a dot · Compact Windows 10-style File Explorer.
Window appearance: System default.

## Settings

**Save:** Saves and applies the settings and closes the window.

**Cancel:** Closes Settings. If prompted, choose whether to save pending changes.

**Apply:** Saves and applies the settings and keeps the window open.

If the tabs do not fit, scroll the tab strip with the mouse wheel. Press Ctrl+Tab to switch to the next tab or
Ctrl+Shift+Tab to switch to the previous tab.

## Windows

### Alt+Tab in the style of Windows 10

Press Alt+Tab to switch between windows with previews. Disabling restores the previous switcher. Requires
Windows 11 x64.

### Blue title bar for the active window

Highlights the active window in blue when it uses the system title bar.

### Sharp window corners

Gives windows square corners. Requires Windows 11.

### Window appearance

System default restores the system frame. The other options change the title bars and frames of supported
windows. File Explorer folders and console windows keep their usual appearance.

## Taskbar

Makes the Windows 11 taskbar more compact. Turning off this option or exiting Pilox restores the original
layout. Requires Windows 11 x64.

The compact taskbar uses small buttons and hides Search and Widgets. If Windows allows Pilox to change the
Widgets policy, the Widgets switch in Windows Settings is unavailable while the compact taskbar is active.
Otherwise, Pilox hides Widgets directly on the taskbar. Turning off the compact taskbar restores the previous
Widgets setting.

If File Explorer repeatedly closes unexpectedly, Pilox pauses its taskbar and context menu changes. Click the
notification to try again. Other features keep working.

Pilox may need an Internet connection the first time you use the compact taskbar or the compact Start menu.

### Animate the hidden icons arrow

Turn off this option to stop the arrow from moving.

### Windows 10-style microphone icon

Shows a Windows 10-style icon when the microphone is in use. This option is on by default.

### Use the Windows 7 volume control

Turn on this option to use the Windows 7 volume control. Turn it off to use the Windows 10 volume control.
Requires the compact taskbar.

## Start menu

Shows a Windows 10-style Start menu with tiles. It works with either taskbar layout. Turning off this option
or exiting Pilox restores the previous Start menu. Requires Windows 11 x64.

### Disable smooth scrolling

The mouse wheel scrolls in steps without animation.

### Always show scrollbars

Keeps scrollbars visible in the compact Start menu even when the pointer is elsewhere. Turn this option off to
follow the Windows setting.

### Always offer Open file location

Adds the command to an app’s right-click menu when Pilox can find its file or folder.

### Settings icon

Shows the Settings button on the left side of the compact Start menu. It opens Windows Settings, just like
Win+I.

## Explorer

### Windows 10-style context menus

Uses Windows 10-style context menus for files and folders. Requires Windows 11 x64.

### Hide files and folders starting with a dot

Hides items whose names start with a dot, such as .git, in File Explorer. Refresh the folder after changing
this setting. Turn on Show hidden items to see them.

### Compact Windows 10-style File Explorer

New windows use a collapsed ribbon and closer item spacing. Reopen existing windows to see the change.

### Hide Explorer title and icon

Hides the title and icon in the title bars of Explorer folder windows.

## Microsoft Edge

These options are on by default. Pilox keeps the selected browser settings applied while it runs.

### Remove rounded corners and margins from web content

Removes rounded webpage corners and the inner frame, and adjusts tabs and the address bar. Graphics-intensive
web apps may run more slowly with this option.

### Hide distractions and use a blank home page

Unpins the Favorites toolbar button and keeps it hidden while this option is enabled. The star in the address
bar remains available.

Uses blank startup pages and new tabs. Hides Copilot, Rewards, shopping suggestions and tab previews, and
suppresses promotional prompts and automatic imports from other browsers. It also disables background running.

### Keep the window open when the last tab closes

When you close the last web page tab, Edge opens a new tab in the same window. If new tabs are set to open
blank, closing that tab also leaves the window open. Requires Edge 159 or later. This option does not apply to
InPrivate or guest windows.

After changing these options, close all Edge windows and reopen the browser. Disabling an option or exiting
Pilox restores the saved browser policies and shortcuts.

## General

### Application language

Choose a language in Settings. It takes effect when you apply your settings and is saved for future launches.
The initial language follows the Windows interface, falling back to US English.

### Save settings to XML

When enabled, settings and window positions are saved to `%AppData%\FortSoft\Pilox\settings.xml`.

### Import XML… / Export XML…

Export first saves and applies the current choices, then saves a copy to the selected XML file. Import
replaces the saved choices with settings from an XML file and applies them immediately.

### Start with Windows

Starts Pilox automatically when you sign in to Windows. After moving the program to another folder, enable
automatic startup again.

### Warn about unsaved changes

If you close Settings with unsaved changes, Pilox asks whether to save them.

## Help

Press F1 in Settings to open Help.

In Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for the next match or Shift+F3 for
the previous one. Pilox keeps running when you close these windows.

Find searches the text in the current Help or About window. You can match case or whole words, limit matches
to the beginning or end of a line, use a regular expression, and search backward.

## Compatibility

Pilox is intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. Options
that do not apply to the current system are grayed out and unavailable.

## Build

Open `Pilox.slnx` in Visual Studio or use the commands below. Building Pilox requires the MSVC v145 x86/x64
tools and Windows SDK 10.0.26100.0 with `MakePri.exe`. The first build may download NuGet packages. The
default executable is `Release\Pilox.exe` or `Debug\Pilox.exe`.

Signing is enabled by default. In the Pilox project's Signing properties, choose the signer name or
certificate thumbprint and an RFC 3161 timestamp server. You can also configure `BUILD_SIGNER_NAME`,
`BUILD_CERTIFICATE_THUMBPRINT`, `BUILD_SIGNTOOL_PATH`, and `BUILD_TIMESTAMP_SERVER` in your user environment.

For a local build without a signing certificate, add `/p:BuildSigningEnabled=false` to the MSBuild command.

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

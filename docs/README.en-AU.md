# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · **English
(Australia)** · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) · [Español](README.es-ES.md) ·
[Italiano](README.it-IT.md) · [Português](README.pt-PT.md) · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Native Windows customisation.

## Use

Run Pilox.exe. Pilox runs in the notification area. Right-click its icon to open the menu.

Settings · Help · About · Exit

Main features enabled by default on Windows 11 x64: Alt+Tab in the style of Windows 10; Sharp window corners;
Compact taskbar; Compact Start menu; Windows 10 immersive context menus; Hide files and folders starting with
a dot.
Window appearance: System default.

## Settings

**Save:** Saves and applies the settings and closes the window.

**Cancel:** Closes Settings. If prompted, choose whether to save pending changes.

**Apply:** Saves and applies the settings and keeps the window open.

If the tabs do not fit, scroll the tab strip with the mouse wheel. Ctrl+Tab switches to the next tab;
Ctrl+Shift+Tab switches to the previous tab.

## Windows

### Alt+Tab in the style of Windows 10

Press Alt+Tab to switch between windows with previews. Disabling restores the previous switcher. Requires
Windows 11 x64.

### Sharp window corners

Changes rounded window corners to sharp corners.

### Window appearance

System default restores the system frame. The other options change the title bars and frames of supported
windows. File Explorer folders and console windows keep their usual appearance.

## Taskbar

Makes the Windows 11 taskbar more compact. Disabling or exiting restores the original layout. Requires Windows
11 x64.

Pilox may need an internet connection the first time you use the compact taskbar.

### Animate the hidden icons arrow

Disabling this leaves the hidden icons arrow stationary.

### Windows 10-style microphone icon

Shows a Windows 10-style icon when the microphone is in use. This option is on by default.

### Use the old-school volume control

Checked: the original Windows 7 volume control. Unchecked: the Windows 10 control. Requires the compact
taskbar.

## Start menu

Shows a Windows 10-style Start menu with tiles. It works with either taskbar layout. Disabling it or exiting
restores the previous mode. Requires Windows 11 x64.

### Disable smooth scrolling

The mouse wheel scrolls in steps without animation.

### Always show scrollbars

Scrollbars for scrollable content stay visible in Compact Start without hovering. Turn this off to follow the
Windows setting.

### Always offer Open file location

Adds the command to an app’s right-click menu when Pilox can find its file or folder.

### Settings icon

Shows the native Settings button in the left rail of Compact Start. It opens the same Windows Settings as
Win+I.

## Explorer

### Windows 10 immersive context menus

Uses Windows 10-style context menus for files and folders. Requires Windows 11 x64.

### Hide files and folders starting with a dot

Hides items whose names start with a dot, such as .git, in File Explorer. Refresh the folder after changing
this setting. Turn on Show hidden items to see them.

### Hide Explorer title and icon

Hides the title and icon in the title bars of Explorer folder windows.

## Microsoft Edge

These options are on by default. Pilox keeps the selected browser settings applied while it runs.

### Remove rounded corners and margins from web content

Removes rounded webpage corners and the inner frame, and adjusts tabs and the address bar. Graphics-intensive
web apps may run more slowly with this option.

### Hide distractions and use a blank home page

Uses blank startup pages and new tabs. Hides Copilot, Rewards, shopping suggestions and tab previews, and
suppresses promotional prompts and automatic imports from other browsers. It also disables background running.
Pilox enables extension developer mode for blank new tabs. This mode remains enabled after Pilox exits.

### Keep the window open when the last tab closes

Closing the last webpage tab leaves a regular window open with a new tab. Requires Edge 159 or later. This
excludes InPrivate and guest windows. With blank new tabs enabled, closing the replacement tab also keeps the
window open. Personal Microsoft accounts may prevent Edge from enforcing this setting.

After changing these options, close all Edge windows and reopen the browser. Disabling an option or exiting
Pilox restores the saved browser settings.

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

Closing Settings with unsaved changes asks whether to save them.

## Help

Press F1 in Settings to open Help.

In Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for the next match or Shift+F3 for
the previous one.

Find searches the text in the current Help or About window. You can match case or whole words, limit matches
to the beginning or end of a line, use a regular expression, and search backward.

## Compatibility

Pilox is intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. Options
that do not apply to the current system are greyed out and unavailable.

## Build

Open Pilox.slnx in Visual Studio with the MSVC v145 x86/x64 tools and Windows SDK 10.0.26100.0, or use the
commands below. The statically linked runtime requires no separate installation. Output is `Release\Pilox.exe`
/ `Debug\Pilox.exe`.

[Build requirements and signing](../README.md#build)

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## License

[license.txt](../license.txt)

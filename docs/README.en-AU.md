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

Options enabled by default on Windows 11: Alt+Tab in the style of Windows 10; Sharp window corners; Compact
taskbar; Compact Start menu; Windows 10 immersive context menus; Hide files and folders starting with a dot.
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

**Save:** Saves the choices and closes the window before activation.

**Cancel:** Discards changes that have not been applied.

**Apply:** Saves the choices and keeps the window open.

Activation failures do not discard saved choices.

The selected tab and window state are saved in the chosen storage. The wheel over overflowing tab headers
scrolls the headers without changing the selected tab.

## Windows

### Alt+Tab in the style of Windows 10

Independent Alt+Tab in the style of Windows 10. First activation imports the ExplorerPatcher switcher
settings. Disabling
restores the previous switcher.

### Sharp window corners

Pilox uses the public DWM API and a window event hook. An application resetting its preference is corrected on
the next one-second refresh. Changes exist only in memory; Windows files are not modified. Disabling restores
each changed window's previous preference. After a forced termination, reopen the affected applications.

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
windows without a standard caption. Explorer folder windows remain excluded. Square corners still apply to
these windows.

It disables DWM frame rendering and forces the system basic frame. Control styles and application-drawn
content are unchanged. Disabling this option or exiting Pilox restores the previous frame rendering state.

### Unthemed title bars

Changes only title bars and window frames. Client controls remain unchanged.

## Taskbar

Windows 11 taskbar with 30-DIP buttons and 16-DIP icons. First activation downloads matching symbols from
Microsoft. Disabling or exiting restores the original layout. Requires Windows 11 x64.

In Settings, **Use the old-school volume control** is indented under **Compact taskbar**. Leave it checked for
the original Windows 7 control; clear it for the Windows 10 control. The choice is saved.

A progress window appears only when required files are downloaded after a manual launch. It stays hidden when
Task Scheduler starts Pilox with /startup or -startup. Reusing saved files does not show the window.

The window shows overall download progress and an estimate of the time remaining. The full progress bar is
displayed briefly when preparation is complete.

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

Windows 10 immersive context menus and hiding folder-window titles and icons are separate options in Settings.
Both are saved; hiding titles and icons is off by default. Changing these options does not switch the taskbar
mode.

### Hide files and folders starting with a dot

Names starting with a dot (such as .git) are reported as hidden in directory listings. Attributes on disk are
unchanged. The choice is saved and initially enabled. Refresh the folder after toggling; showing hidden files
still reveals these items.

Applies to GUI applications that accept the hook, including Explorer. Console and protected processes may be
excluded.

## General

### Application language

Pilox provides 36 language variants. Choose a language in Settings; your selection is saved for the next
launch. The initial language follows the Windows interface, falling back to US English. Help is embedded
in the application and works offline.

### Save settings to XML

When enabled, settings and window positions are saved to %AppData%\FortSoft\Pilox\settings.xml. Otherwise,
they are saved in the Windows registry.

After writing XML, HKCU\SOFTWARE\FortSoft\Pilox is removed; registry storage removes the automatic XML.

Saving and export use UTF-8 with a BOM. Import accepts XML with or without a BOM.

Export saves a copy of the settings to an XML file of your choice. Import loads and saves settings from an XML
file.

### Start with Windows

Starts Pilox automatically when you sign in to Windows.

### Warn about unsaved changes

Closing Settings with unsaved changes asks whether to save them. This warning is enabled by default and can be
turned off on the General tab.

## Help

F1 — Help.

In Help and About, Ctrl+F opens Find, F3 and Shift+F3 find the next and previous match, and Ctrl+P opens
printing. Windows 11 uses the new system print dialog. Closing these forms leaves Pilox running.

Find remembers up to 30 expressions and their search options for the current session.

## Compatibility

Pilox is intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. Options
that do not apply to the current system are greyed out and unavailable.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — unavailable options: Sharp window corners; Taskbar;
Start menu; Alt+Tab in the style of Windows 10; Windows 10 immersive context menus. Available options: Hide
files and folders starting with a dot; System default; Unthemed title bars; Windows Basic title bars; Windows
Standard title bars; Windows Classic title bars; Hide Explorer title and icon.

## Command line

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Build

Open Pilox.slnx in Visual Studio with the MSVC v145 x86/x64 tools and Windows SDK 10.0.26100.0, or use the
commands below. The statically linked runtime requires no separate installation. Output is Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## License

[license.txt](../license.txt)

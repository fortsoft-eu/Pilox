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

Options enabled by default on Windows 11: Alt+Tab in the style of Windows 10; Sharp window corners; Compact
taskbar; Compact Start menu; Windows 10 immersive context menus; Hide files and folders starting with a dot.
Window appearance: System default.

Pilox is intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. Options
that do not apply to the current system are greyed out and unavailable.

Run Pilox.exe. The application runs in the notification area and makes existing and new window corners square.
The icon menu contains Settings, Help, About, a separator, and Exit. Configure all features in Settings.
The native icon tooltip contains only "Pilox".

Help and About use the shared native information forms. Press Ctrl+F to open Find, F3 for the next
match, Shift+F3 for the previous match, or Ctrl+P to print the text. Find keeps up to 30 expressions
and their search options for the current session, including whole words, line boundaries and regular
expressions. The text edit retains its native Windows context menu.

Sharp window corners: Pilox uses the public DWM API and a window event hook. An application resetting its
preference is corrected on the next one-second refresh. Changes exist only in memory; Windows files are not
modified. Disabling restores each changed window's previous preference. After a forced termination, reopen the
affected applications. Enable Start with Windows on the General tab to start Pilox when you sign in. Pilox
registers a per-user logon task with the administrator privileges required by its window and shell features.
Normal startup requests elevation for these features. On Windows 11, About and Help run in a separate instance
of the same executable with standard user privileges so they can use the modern system print dialog.

## Windows Standard and Windows Classic title bars

System default restores the system frame. Windows Basic title bars, Windows Standard title bars, and Windows
Classic title bars change only title bars and frames, leaving client controls unchanged.

## Windows Basic title bars

Windows Basic skips console windows (PowerShell and Command Prompt), Windows Terminal, UWP/WinUI windows, and
windows without a standard caption. Explorer folder windows remain excluded. Square corners still apply to
these windows.

The Windows Basic window frames option disables DWM non-client rendering for eligible windows and selects the
system basic frame. DWM composition stays enabled. Control styles and application-drawn content are unchanged.
Disabling this option or exiting Pilox restores the previous frame rendering state.

## Unthemed title bars

Changes only title bars and window frames. Client controls remain unchanged.

## Window appearance

1. System default
2. Unthemed title bars
3. Windows Basic title bars
4. Windows Standard title bars
5. Windows Classic title bars

System default restores the system frame. Windows Basic title bars, Windows Standard title bars, and Windows
Classic title bars change only title bars and frames, leaving client controls unchanged.

With Compact taskbar enabled, Animate the hidden icons arrow is checked by default.
Clearing it keeps the notification-area chevron stationary; checking it restores the native
animation. Apply takes effect immediately, and the preference is saved independently.

With Compact Start enabled, Always offer Open file location is checked by default. It adds the
command wherever an application does not already provide it. Classic applications open their file
location; packaged applications open their registered installation folder. Clearing the option
restores the original menus. The preference is saved independently of Compact Start.

## Command line

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compatibility

The feature requires Windows 11 and affects outer window corners managed by DWM. Rounding drawn inside
applications remains under their control. Binaries target Windows Vista and later; this feature has no effect
on Vista, where execution has not been verified. Disable other utilities that also control window corners.

## Language

Pilox provides 36 language variants. Choose a language in Settings; your selection is saved for the next
launch. The initial language follows the Windows interface, falling back to US English. Help is embedded
in the application and works offline.

## Build

Open Pilox.slnx in Visual Studio with the MSVC v145 x86/x64 tools and Windows SDK 10.0.26100.0 with MakePri,
or use the commands below. The statically linked runtime requires no separate installation. Output is
Release\Pilox.exe.

The imported MinHook, SimpleWindowSwitcher, and StartTileData sources each occupy one flat directory.
Pilox.slnx builds their native projects with Pilox. Resources/Resources.dll supplies the application icon
at build time and the shell icons at runtime. The embedded DLLs are compressed, and identical
cached content is reused. Runtime files and matching Windows symbols reside directly in
`%LOCALAPPDATA%\FortSoft\Pilox`. Start image and font resource paths resolve into the same directory.

Appearance and dot-file hooks use the fixed names PiloxVisualStyles32.dll and PiloxVisualStyles64.dll.
Contents are checked before loading and replaced under the same name when different. If Windows
prevents replacement because a file is in use, Pilox replaces it when started after Windows restarts.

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

[MIT](license.txt)

## Hide files and folders starting with a dot

Names starting with a dot (such as .git) are reported as hidden in directory listings. Attributes on disk are
unchanged. The choice is saved and initially enabled. Refresh the folder after toggling; showing hidden files
still reveals these items.

The hook covers GUI processes that accept Windows hooks, including Explorer and native file dialogs. Console
processes, protected processes, and sandboxed applications that reject injection are not covered. Disabling
takes effect on the next directory query; cached views need a refresh. It stops altering results immediately
when disabled or when Pilox's owner window is gone. The reference Windhawk DLL is not used or required. No
Windhawk service or engine is installed.

The function hooks use unmodified [MinHook 1.3.4](https://github.com/TsudaKageyu/minhook/tree/v1.3.4).
Its source and license are in Pilox/MinHook; its notices are also embedded in About's license text.
The feature reproduces the directory-attribute behavior of
[Dot Hide](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/dot-hide.wh.cpp).

## Compact taskbar

Windows 11 taskbar with 30-DIP buttons and 16-DIP icons. First activation downloads matching symbols from
Microsoft. Disabling or exiting restores the original layout. Requires Windows 11 x64.

In Settings, **Use the old-school volume control** is indented under **Compact taskbar**. Leave it checked for
the original Windows 7 control; clear it for the Windows 10 control. The choice is saved.

A progress window appears only when required files are downloaded after a manual launch. It stays hidden when
Task Scheduler starts Pilox with /startup or -startup. Reusing saved files does not show the window.

## Settings

- **Windows:** Alt+Tab in the style of Windows 10; Sharp window corners; Window appearance.
- **Taskbar:** Compact taskbar; Use the old-school volume control; Animate the hidden icons arrow.
- **Start menu:** Compact Start menu; Disable smooth scrolling; Always show scrollbars; Always offer Open file
  location; Settings icon.
- **Explorer:** Windows 10 immersive context menus; Hide files and folders starting with a dot; Hide Explorer
  title and icon.
- **General:** Application language; Save settings to XML; Start with Windows; Warn about unsaved changes;
  Import XML…; Export XML….

Save saves the choices and closes the window before activation. Apply saves the choices and keeps the window
open. Activation failures do not discard saved choices.

In Help and About, Ctrl+F opens Find, F3 and Shift+F3 find the next and previous match, and Ctrl+P opens
printing. Windows 11 uses the new system print dialog. Closing these forms leaves Pilox running.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — unavailable options: Sharp window corners; Taskbar;
Start menu; Alt+Tab in the style of Windows 10; Windows 10 immersive context menus. Available options: Hide
files and folders starting with a dot; System default; Unthemed title bars; Windows Basic title bars; Windows
Standard title bars; Windows Classic title bars; Hide Explorer title and icon.

The selected tab and window state are saved in the chosen storage. The wheel over overflowing tab headers
scrolls the headers without changing the selected tab.

## Save settings to XML

Automatic XML is %AppData%\FortSoft\Pilox\settings.xml. After writing XML, HKCU\SOFTWARE\FortSoft\Pilox is
removed; registry storage removes the automatic XML.

Saving and export use UTF-8 with a BOM. Import accepts XML with or without a BOM.

## Warn about unsaved changes

Closing Settings with unsaved changes asks whether to save them. This warning is enabled by default and can be
turned off on the General tab.

## Compact Start menu

Displays the original Windows 10 Start menu independently of the taskbar. Disabling it or exiting restores the
previous mode. Requires Windows 11 x64.

In Compact Start, “Disable smooth scrolling” disables smooth scrolling with the mouse wheel; leave it
unchecked to keep the original scrolling behavior.

The Start menu uses bundled native Microsoft components and a Pilox loader. The loader is built
as `wincorlib.dll` and signed with Pilox's signing certificate. It forwards ordinary runtime calls
to the bundled Microsoft runtime, extracted as `PiloxStartRuntime.dll`. The Microsoft runtime
retains its Microsoft signature. These bundled files are separate from the matching Windows
taskbar symbols downloaded when compact taskbar is first enabled.

## Alt+Tab in the style of Windows 10

Independent Alt+Tab in the style of Windows 10. First activation imports the ExplorerPatcher switcher
settings. Disabling
restores the previous switcher.

## Windows 10 immersive context menus

Windows 10 immersive context menus and hiding folder-window titles and icons are separate options in Settings.
Both are saved; hiding titles and icons is off by default. Changing these options does not switch the taskbar
mode.

The separately executed window-switcher companion uses the original
[SimpleWindowSwitcher](https://github.com/valinet/sws) component at revision
`083fa3b1449729e4ebae8d913558082400b359a8`. Its GPL-2.0 license and complete corresponding source are retained
in `Pilox/SimpleWindowSwitcher`; the bridge and host are alongside the other Pilox sources. The application
sources retain MIT licensing. The component notice and license are also included in About.

## Always show scrollbars

Enabled by default. Scrollbars for scrollable content stay visible in Compact Start without hovering. Turn
this off to follow the Windows setting. Applying this change reloads Start.

## Settings icon

Enabled by default. Shows the native Settings button in the left rail of Compact Start. It opens the same
Windows Settings as Win+I.

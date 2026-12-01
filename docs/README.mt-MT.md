# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) · **Malti** ·
[Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Personalizzazzjoni nattiva tal-Windows.

## Użu

Għażliet attivati b’mod awtomatiku fuq Windows 11: Alt+Tab fl-istil ta’ Windows 10; Kantunieri kwadri
tat-twieqi; Taskbar kompatta; Menu Start kompatt; Menus tal-kuntest immersivi ta’ Windows 10; Aħbi fajls u
folders li jibdew b’punt. Dehra tat-twieqi: Tas-sistema.

Pilox huwa maħsub għal Windows 8, Windows Server 2012 u verżjonijiet aktar ġodda. Xi funzjonijiet jeħtieġu
Windows 11 x64. Għażliet li ma japplikawx għas-sistema jidhru bil-griż u ma jkunux disponibbli.

Ħaddem Pilox.exe. L-applikazzjoni taħdem fiż-żona tan-notifiki u tagħmel il-kantunieri tat-twieqi eżistenti u
ġodda kwadri.
Issettjar · Għajnuna · Dwar · Oħroġ

Kantunieri kwadri tat-twieqi: Pilox juża l-API pubblika DWM u hook tal-avvenimenti tat-twieqi. Preferenza li
applikazzjoni tirrisettja tiġi kkoreġuta fil-kontroll li jmiss, kull sekonda. Il-bidliet jeżistu biss
fil-memorja; il-fajls tal-Windows ma jinbidlux. Meta titfi l-funzjoni jiġu rrestawrati l-preferenzi ta’ qabel.
Wara għeluq sfurzat, erġa’ iftaħ l-applikazzjonijiet affettwati.

## Titli Windows Basic

Windows Basic jaqbeż twieqi tal-konsol (PowerShell u Command Prompt), Windows Terminal, twieqi UWP/WinUI u
twieqi mingħajr titlu standard. It-twieqi tal-folders ta’ File Explorer jibqgħu esklużi. Kantunieri dritti
xorta japplikaw għal dawn it-twieqi.

Din l-għażla titfi t-tpinġija tal-frejms permezz ta’ DWM u timponi l-frejm bażiku tas-sistema. L-istili
tal-kontrolli u l-kontenut imfassal mill- applikazzjonijiet ma jinbidlux. Meta titfi l-għażla jew tagħlaq
Pilox, jerġa’ jiġi stabbilit l-istat preċedenti tat-tpinġija tal-frejms.

## Vireg tat-titlu mingħajr tema

Jibdel biss l-istrixxi tat-titlu u l-gwarniċi tat-twieqi. Il-kontrolli interni jibqgħu l-istess.

## Dehra tat-twieqi

1. Tas-sistema
2. Vireg tat-titlu mingħajr tema
3. Titli Windows Basic
4. Titli Windows Standard
5. Titli Windows Classic

Tas-sistema jirrestawra l-qafas tas-sistema. Titli Windows Basic, Titli Windows Standard u Titli Windows
Classic jibdlu biss l-istrixxi tat-titlu u l-oqfsa, mhux il-kontrolli ġewwa t-twieqi.

## Linja tal-kmand

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompatibbiltà

Il-funzjoni teħtieġ Windows 11 u taffettwa l-kantunieri ta’ barra kkontrollati minn DWM. It-tond ġewwa
l-applikazzjonijiet jibqa’ taħt il-kontroll tagħhom. Il-programmi huma mmirati lejn Windows Vista u aktar
ġodda; il-funzjoni m’għandhiex effett fuq Vista, fejn it-tħaddim ma ġiex ivverifikat. Itfi għodod oħra li
wkoll ibiddlu l-kantunieri tat-twieqi.

## Lingwa

Pilox joffri 36 varjant lingwistiku. Agħżel il-lingwa mis-settings; l-għażla tiġi ssejvjata għall-bidu li
jmiss. Għall-ewwel tintuża l-lingwa tal-interface tal-Windows, jew l-Ingliż Amerikan. L-għajnuna
integrata taħdem mingħajr internet.

## Kompilazzjoni

Iftaħ Pilox.slnx f’Visual Studio bl-għodod MSVC v145 x86/x64 u Windows SDK 10.0.26100.0, jew uża l-kmandi ta’
hawn
taħt. Ir-runtime marbut statikament ma jeħtieġx installazzjoni separata. Riżultat: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Liċenzja

[MIT](../license.txt)

## Aħbi fajls u folders li jibdew b’punt

Ismijiet li jibdew b’punt (bħal .git) jiġu rrappurtati bħala moħbija fil-listi. L-attributi fuq id-diska ma
jinbidlux. L-għażla tiġi ssejvjata u fil-bidu tkun mixgħula. Aġġorna l-folder wara l-bidla; il-wiri ta’ fajls
moħbija xorta juri dawn l-oġġetti.

Japplika għal apps grafiċi li jaċċettaw il-hook, inkluż File Explorer. Konsols u proċessi protetti jistgħu ma
jkunux koperti.

## Taskbar kompatta

Taskbar ta’ Windows 11 b’buttuni ta’ 30 DIP u ikoni ta’ 16 DIP. L-ewwel attivazzjoni tniżżel is-simboli
korrispondenti minn Microsoft. Id-diżattivazzjoni jew il-ħruġ jirrestawra t-tqassim oriġinali. Teħtieġ
Windows 11 x64.

**Uża l-kontroll tal-volum retro** (Taskbar kompatta): `[x] Windows 7`; `[ ] Windows 10`.

It-tieqa tal-progress tidher biss waqt it-tniżżil tal-fajls meħtieġa wara tnedija manwali. Tibqa’ moħbija meta
l-Iskedatur tal-Kompiti jniedi Pilox b’/startup jew -startup. L-użu mill-ġdid tal-fajls salvati ma jurix
it-tieqa.

## Issettjar

- **Twieqi:** Alt+Tab fl-istil ta’ Windows 10; Kantunieri kwadri tat-twieqi; Dehra tat-twieqi.
- **Strixxa tal-kompiti:** Taskbar kompatta; Uża l-kontroll tal-volum retro; Anima l-vleġġa tal-ikoni moħbija.
- **Menu Start:** Menu Start kompatt; Iddiżattiva l-iskrolljar bla xkiel; Dejjem uri l-vireg tal-iskrolljar;
  Dejjem offri li tiftaħ il-post tal-fajl; Ikona tal-Issettjar.
- **Esploratur:** Menus tal-kuntest immersivi ta’ Windows 10; Aħbi fajls u folders li jibdew b’punt; Aħbi
  t-titlu u l-ikona ta’ Explorer.
- **Ġenerali:** Lingwa tal-applikazzjoni; Issejvja s-settings f’XML; Ibda mal-Windows; Avża dwar bidliet mhux
  issejvjati; Importa XML…; Esporta XML….

Issejvja isalva l-għażliet u jagħlaq it-tieqa qabel l-attivazzjoni. Applika isalva l-għażliet u jżomm it-tieqa
miftuħa. Żbalji fl-attivazzjoni ma jħassrux l-għażliet salvati.

Fl-Għajnuna u Dwar, Ctrl+F jiftaħ it-tiftix, F3 u Shift+F3 isibu l-qbil li jmiss u ta’ qabel, u Ctrl+P jiftaħ
l-istampar. Windows 11 juża d-djalogu l-ġdid tal-istampar tas-sistema. Meta tagħlaq dawn il-formoli, Pilox
jibqa’ jaħdem.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — għażliet mhux disponibbli: Kantunieri kwadri tat-twieqi;
Strixxa tal-kompiti; Menu Start; Alt+Tab fl-istil ta’ Windows 10; Menus tal-kuntest immersivi ta’ Windows 10.
Għażliet disponibbli: Aħbi fajls u folders li jibdew b’punt; Tas-sistema; Vireg tat-titlu mingħajr tema; Titli
Windows Basic; Titli Windows Standard; Titli Windows Classic; Aħbi t-titlu u l-ikona ta’ Explorer.

It-tab magħżula u l-istat tat-twieqi jiġu ssejvjati fil-ħażna magħżula. Ir-rota tal-maws fuq l-intestaturi
tat-tabs li ma jidħlux tiskrolljahom mingħajr ma tbiddel it-tab magħżula.

## Issejvja s-settings f’XML

L-XML awtomatiku huwa %AppData%\FortSoft\Pilox\settings.xml. Il-kitba tal-XML tneħħi ċ-ċavetta
HKCU\SOFTWARE\FortSoft\Pilox; il-ħażna fir-reġistru tneħħi l-XML awtomatiku.

L-issejvjar u l-esportazzjoni jużaw UTF-8 b’BOM. L-importazzjoni taċċetta XML b’BOM jew mingħajru.

## Avża dwar bidliet mhux issejvjati

Meta tagħlaq l-Issettjar b’bidliet mhux issejvjati, tintalab tissejvjahom. Din it-twissija hija attivata b’mod
awtomatiku u tista’ titfiha mit-tab Ġenerali.

## Menu Start kompatt

Juri l-menu Start oriġinali ta’ Windows 10 indipendentement mit-taskbar. Meta jiġi diżattivat jew jingħalaq
il-programm, jerġa’ lura l-mod preċedenti. Jeħtieġ Windows 11 x64.

Fil-menu Start kompatt, “Iddiżattiva l-iskrolljar bla xkiel” jitfi l-iskrolljar bla xkiel bir-rota tal-maws;
ħalli l-kaxxa mhux immarkata biex iżżomm l-iskrolljar oriġinali.

## Alt+Tab fl-istil ta’ Windows 10

Swiċċer tat-twieqi Alt+Tab indipendenti bi previżjonijiet. L-ewwel attivazzjoni timporta s-settings tas-
swiċċer ta’ ExplorerPatcher. Id-diżattivazzjoni tirrestawra s-swiċċer preċedenti.

## Menus tal-kuntest immersivi ta’ Windows 10

Menus tal-kuntest immersivi ta’ Windows 10 u l-ħabi tat-titli u l-ikoni tat-twieqi tal-folders huma għażliet
separati fis-Settings. It-tnejn jiġu ssejvjati; il-ħabi huwa diżattivat b’mod awtomatiku. Il-bidla tagħhom ma
taqlibx il-modalità tat-taskbar.

## Dejjem uri l-vireg tal-iskrolljar

Attivat b’mod awtomatiku. Il-vireg meħtieġa jibqgħu jidhru fi Start kompatt mingħajr ma tpoġġi l-pointer
fuqhom. Itfih biex issegwi l-issettjar tal-Windows. L-applikazzjoni tal-bidla terġa’ ttella’ Start.

## Ikona tal-Issettjar

Attivata b’mod awtomatiku. Turi l-buttuna oriġinali tal-issettjar fil-kolonna tax-xellug ta’ Start kompatt.
Tiftaħ l-istess issettjar tal-Windows bħal Win+I.

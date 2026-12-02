# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · **Íslenska** · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Aðlögun Windows með Win32.

## Notkun

Ræstu Pilox.exe. Pilox keyrir á tilkynningasvæðinu. Hægrismelltu á táknið til að opna valmyndina.

Stillingar · Hjálp · Um · Loka

Valkostir sem eru sjálfgefið virkir í Windows 11: Alt+Tab í stíl Windows 10; Rétt horn á gluggum; Þétt
verkstika; Þétt upphafsvalmynd; Yfirgripsmiklar samhengisvalmyndir Windows 10; Fela skrár og möppur sem byrja
á punkti. Útlit glugga: Kerfissjálfgefið.

## Stillingar

- **Gluggar:** Alt+Tab í stíl Windows 10; Rétt horn á gluggum; Útlit glugga.
- **Verkstika:** Þétt verkstika; Nota hljóðstyrkstýringu í retróstíl; Hreyfa ör falinna tákna.
- **Upphafsvalmynd:** Þétt upphafsvalmynd; Slökkva á mjúkri skrunun; Sýna alltaf skrunstikur; Bjóða alltaf að
  opna staðsetningu skráar; Stillingatákn.
- **Skráasafn:** Yfirgripsmiklar samhengisvalmyndir Windows 10; Fela skrár og möppur sem byrja á punkti; Fela
  titil og tákn í File Explorer.
- **Almennt:** Tungumál forrits; Vista stillingar á XML-sniði; Ræsa með Windows; Vara við óvistuðum
  breytingum; Flytja inn XML…; Flytja út XML…

**Vista:** Vistar val og lokar glugganum áður en það er virkjað.

**Hætta við:** Hendir breytingum sem hafa ekki verið virkjaðar.

**Nota:** Vistar val og heldur glugganum opnum.

Villa við virkjun eyðir ekki vistuðu vali.

Valinn flipi og staða glugga eru vistuð í valinni geymslu. Músarhjólið yfir flipahausum sem komast ekki fyrir
flettir hausunum án þess að skipta um valinn flipa.

## Gluggar

### Alt+Tab í stíl Windows 10

Sjálfstæður Alt+Tab-gluggaskiptir með forskoðun glugga. Við fyrstu virkjun eru stillingar gluggaskiptis
ExplorerPatcher fluttar inn. Afvirkjun endurheimtir fyrri gluggaskipti.

### Rétt horn á gluggum

Pilox notar opinbert DWM-forritaskil og krók fyrir gluggaviðburði. Stilling sem forrit endurstillir er
leiðrétt við næstu athugun á einnar sekúndu fresti. Breytingar eru aðeins í minni; Windows-skrám er ekki
breytt. Þegar slökkt er á eiginleikanum eru fyrri stillingar endurheimtar. Eftir þvingaða lokun skal opna
viðkomandi forrit aftur.

### Útlit glugga

1. Kerfissjálfgefið
2. Titilstikur án þema
3. Windows Basic titilstikur
4. Windows Standard titilstikur
5. Windows Classic titilstikur

Kerfissjálfgefið endurheimtir kerfisrammann. Windows Basic titilstikur, Windows Standard titilstikur og
Windows Classic titilstikur breyta aðeins titilstikum og römmum, ekki stýringum inni í gluggum.

### Windows Basic titilstikur

Windows Basic sleppir stjórnborðsgluggum (PowerShell og Command Prompt), Windows Terminal, UWP/WinUI-gluggum
og gluggum án venjulegrar titilstiku. Möppugluggar File Explorer eru áfram undanskildir. Hvöss horn eiga enn
við þessa glugga.

Valkosturinn slekkur á teikningu ramma í DWM og þvingar grunnramma kerfisins. Stílar stýringa og efni sem
forrit teikna breytast ekki. Þegar slökkt er á valkostinum eða Pilox lokað er fyrra teikniástand ramma
endurheimt.

### Titilstikur án þema

Breytir aðeins titilstikum og gluggarömmum. Stýringar innan glugganna haldast óbreyttar.

## Verkstika

Verkstika Windows 11 með 30 DIP hnöppum og 16 DIP táknum. Við fyrstu virkjun eru samsvarandi
villuleitartákn sótt frá Microsoft. Slökkt er á breytingunum við afvirkjun eða lokun. Krefst Windows 11
x64.

**Nota hljóðstyrkstýringu í retróstíl** (Þétt verkstika): `[x] Windows 7`; `[ ] Windows 10`.

Framvindugluggi birtist aðeins þegar nauðsynlegar skrár eru sóttar eftir handvirka ræsingu. Hann er falinn
þegar Verkefnaáætlun ræsir Pilox með /startup eða -startup. Endurnýting vistaðra skráa birtir ekki gluggann.

Glugginn sýnir heildarframvindu niðurhals og áætlaðan tíma sem eftir er. Full framvindustika birtist stutta
stund þegar undirbúningi er lokið.

### Hreyfa ör falinna tákna

Þegar slökkt er á valkostinum helst örin fyrir falin tákn kyrr.

## Upphafsvalmynd

Sýnir upprunalega upphafsvalmynd Windows 10 óháð verkstikunni. Þegar slökkt er á henni eða forritinu lokað er
fyrri stilling endurheimt. Krefst Windows 11 x64.

Í þéttu upphafsvalmyndinni slekkur „Slökkva á mjúkri skrunun“ á mjúkri skrunun með músarhjólinu; hafðu reitinn
ómerktan til að halda upprunalegri skrunun.

### Sýna alltaf skrunstikur

Sjálfgefið virkt. Nauðsynlegar skrunstikur í þéttri Start-valmynd sjást án þess að færa músina yfir þær.
Slökktu til að fylgja stillingu Windows. Breytingin endurhleður Start þegar hún er virkjuð.

### Bjóða alltaf að opna staðsetningu skráar

Bætir skipun í valmynd forrits til að opna staðsetningu skrár þess.

### Stillingatákn

Sjálfgefið virkt. Sýnir upprunalega stillingahnappinn í vinstri dálki þéttu Start-valmyndarinnar. Hann opnar
sömu Windows-stillingar og Win+I.

## Skráasafn

Yfirgripsmiklar samhengisvalmyndir Windows 10 og faldir titlar og tákn möppuglugga eru aðskildir valkostir í
stillingum. Báðir vistast; felun er sjálfgefið óvirk. Breyting þeirra skiptir ekki um ham verkstikunnar.

### Fela skrár og möppur sem byrja á punkti

Nöfn sem byrja á punkti (eins og .git) eru merkt falin í skráalista. Eiginleikum á diski er ekki breytt. Valið
er vistað og er virkt í upphafi. Endurnýjaðu möppuna eftir breytingu; birting falinna skráa sýnir þessi atriði
áfram.

Á við um myndræn forrit sem leyfa hook, þar á meðal File Explorer. Stjórnborðsforrit og varin ferli geta verið
undanskilin.

## Almennt

### Tungumál forrits

Pilox býður 36 tungumálaútgáfur. Veldu tungumál í stillingum; valið vistast fyrir næstu ræsingu. Fyrst er
notað tungumál Windows-viðmótsins eða bandarísk enska. Innbyggð hjálp virkar án nettengingar.

### Vista stillingar á XML-sniði

Þegar þessi valkostur er virkur eru stillingar og staðsetningar glugga vistaðar í
%AppData%\FortSoft\Pilox\settings.xml. Annars eru þær vistaðar í Windows-skrásetningunni.

Þegar XML hefur verið vistað er HKCU\SOFTWARE\FortSoft\Pilox fjarlægður; vistun í skrásetningu fjarlægir
sjálfvirku XML-skrána.

Vistun og útflutningur nota UTF-8 með BOM. Innflutningur samþykkir XML með eða án BOM.

Útflutningur vistar afrit af stillingum í valda XML-skrá. Innflutningur les og vistar stillingar úr XML-skrá.

### Ræsa með Windows

Ræsir Pilox sjálfkrafa þegar þú skráir þig inn í Windows.

### Vara við óvistuðum breytingum

Þegar stillingum er lokað með óvistuðum breytingum er spurt hvort eigi að vista þær. Viðvörunin er sjálfgefið
virk og hægt er að slökkva á henni á flipanum Almennt.

## Hjálp

F1 — Hjálp.

Í Hjálp og Um opnar Ctrl+F leit, F3 og Shift+F3 finna næstu og fyrri samsvörun og Ctrl+P opnar prentun.
Windows 11 notar nýjan prentglugga kerfisins. Pilox heldur áfram að keyra þegar þessum gluggum er lokað.

Leit geymir allt að 30 leitarskilyrði og tilheyrandi leitarvalkosti á meðan núverandi lota stendur yfir.

## Samhæfni

Pilox er ætlað fyrir Windows 8, Windows Server 2012 og nýrri útgáfur. Sumar aðgerðir krefjast Windows 11 x64.
Valkostir sem eiga ekki við um kerfið eru gráir og óvirkir.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — ótiltækir valkostir: Rétt horn á gluggum; Verkstika;
Upphafsvalmynd; Alt+Tab í stíl Windows 10; Yfirgripsmiklar samhengisvalmyndir Windows 10. Tiltækir valkostir:
Fela skrár og möppur sem byrja á punkti; Kerfissjálfgefið; Titilstikur án þema; Windows Basic titilstikur;
Windows Standard titilstikur; Windows Classic titilstikur; Fela titil og tákn í File Explorer.

## Skipanalína

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Smíði

Opnaðu Pilox.slnx í Visual Studio með MSVC v145 x86/x64-verkfærunum og Windows SDK 10.0.26100.0 eða notaðu
skipanirnar hér að neðan. Stöðugt tengt keyrsluumhverfi þarf ekki sérstaka uppsetningu. Úttak:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Leyfi

[license.txt](../license.txt)

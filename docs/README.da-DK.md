# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · **Dansk** · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Tilpasning af Windows med Win32.

## Brug

Indstillinger aktiveret som standard i Windows 11: Alt+Tab i Windows 10-stil; Firkantede vindueshjørner;
Kompakt proceslinje; Kompakt startmenu; Fordybende genvejsmenuer fra Windows 10; Skjul filer og mapper, der
begynder med et punktum. Vinduers udseende: Systemstandard.

Pilox er beregnet til Windows 8, Windows Server 2012 og nyere. Nogle funktioner kræver Windows 11 x64.
Indstillinger, der ikke kan bruges på systemet, er nedtonede og utilgængelige.

Start Pilox.exe. Programmet kører i meddelelsesområdet og gør hjørnerne på eksisterende og nye vinduer
firkantede.
Indstillinger · Hjælp · Om · Afslut

Firkantede vindueshjørner: Pilox bruger den offentlige DWM-API og en hook til vindueshændelser. Hvis et
program nulstiller sin indstilling, rettes den ved næste kontrol hvert sekund. Ændringer findes kun i
hukommelsen; Windows-filer ændres ikke. Deaktivering gendanner de tidligere indstillinger for hvert ændret
vindue. Efter tvungen afslutning skal de berørte programmer åbnes igen.

## Windows Basic-titellinjer

Windows Basic springer konsolvinduer (PowerShell og Kommandoprompt), Windows Terminal, UWP/WinUI-vinduer og
vinduer uden standardtitellinje over. Stifinders mappevinduer er fortsat undtaget. Firkantede hjørner gælder
stadig for disse vinduer.

Indstillingen slår DWM-tegning af rammer fra og tvinger systemets grundlæggende ramme. Kontroltypografier og
indhold tegnet af programmer ændres ikke. Når indstillingen slås fra, eller Pilox afsluttes, gendannes den
tidligere rammetegning.

## Titellinjer uden tema

Ændrer kun titellinjer og vinduesrammer. Kontrolelementerne i vinduerne forbliver uændrede.

## Vinduers udseende

1. Systemstandard
2. Titellinjer uden tema
3. Windows Basic-titellinjer
4. Windows Standard-titellinjer
5. Windows Classic-titellinjer

Systemstandard gendanner systemets ramme. Windows Basic-titellinjer, Windows Standard-titellinjer og Windows
Classic-titellinjer ændrer kun titellinjer og rammer, ikke kontrolelementerne inde i vinduerne.

## Kommandolinje

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompatibilitet

Funktionen kræver Windows 11 og påvirker de ydre vindueshjørner, som DWM styrer. Afrunding tegnet inde i
programmer styres fortsat af programmerne selv. Programmerne er bygget til Windows Vista og nyere; funktionen
har ingen virkning på Vista, hvor kørsel ikke er verificeret. Deaktiver andre værktøjer, der ændrer
vindueshjørner.

## Sprog

Pilox tilbyder 36 sprogvarianter. Vælg sproget i indstillingerne; valget gemmes til næste start. Første
gang bruges Windows-grænsefladens sprog eller amerikansk engelsk. Den indbyggede hjælp fungerer uden
internet.

## Bygning

Åbn Pilox.slnx i Visual Studio med MSVC v145-værktøjer til x86/x64 og Windows SDK 10.0.26100.0, eller brug
kommandoerne nedenfor. Det statisk linkede kørselsmiljø kræver ingen separat installation. Resultat:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licens

[MIT](../license.txt)

## Skjul filer og mapper, der begynder med et punktum

Navne, der begynder med et punktum (f.eks. .git), angives som skjulte i mappelister. Attributter på disken
ændres ikke. Valget gemmes og er aktiveret fra start. Opdater mappen efter ændringen; visning af skjulte filer
viser stadig disse elementer.

Gælder grafiske programmer, der accepterer hooken, herunder Stifinder. Konsoller og beskyttede processer kan
være undtaget.

## Kompakt proceslinje

Windows 11-proceslinje med knapper på 30 DIP og ikoner på 16 DIP. Første aktivering henter tilsvarende
symboler fra Microsoft. Deaktivering eller afslutning gendanner det oprindelige layout. Kræver Windows 11
x64.

**Brug lydstyrkekontrollen i retrostil** (Kompakt proceslinje): `[x] Windows 7`; `[ ] Windows 10`.

Et statusvindue vises kun ved hentning af nødvendige filer efter manuel start. Det forbliver skjult, når
Opgavestyring starter Pilox med /startup eller -startup. Genbrug af gemte filer viser ikke vinduet.

## Indstillinger

- **Vinduer:** Alt+Tab i Windows 10-stil; Firkantede vindueshjørner; Vinduers udseende.
- **Proceslinje:** Kompakt proceslinje; Brug lydstyrkekontrollen i retrostil; Animér pilen for skjulte ikoner.
- **Menuen Start:** Kompakt startmenu; Deaktiver jævn rulning; Vis altid rullepaneler; Tilbyd altid at åbne
  filplaceringen; Ikonet Indstillinger.
- **Stifinder:** Fordybende genvejsmenuer fra Windows 10; Skjul filer og mapper, der begynder med et punktum;
  Skjul Stifinders titel og ikon.
- **Generelt:** Programsprog; Gem indstillinger i XML; Start med Windows; Advar om ændringer, der ikke er
  gemt; Importer XML…; Eksporter XML….

Gem gemmer valgene og lukker vinduet før aktivering. Anvend gemmer valgene og holder vinduet åbent.
Aktiveringsfejl sletter ikke gemte valg.

I Hjælp og Om åbner Ctrl+F søgning, F3 og Skift+F3 finder næste og forrige forekomst, og Ctrl+P åbner
udskrivning. Windows 11 bruger systemets nye udskriftsdialog. Lukning af disse formularer afslutter ikke
Pilox.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — utilgængelige indstillinger: Firkantede vindueshjørner;
Proceslinje; Menuen Start; Alt+Tab i Windows 10-stil; Fordybende genvejsmenuer fra Windows 10. Tilgængelige
indstillinger: Skjul filer og mapper, der begynder med et punktum; Systemstandard; Titellinjer uden tema;
Windows Basic-titellinjer; Windows Standard-titellinjer; Windows Classic-titellinjer; Skjul Stifinders titel
og ikon.

Den valgte fane og vinduernes tilstand gemmes i det valgte lager. Musehjulet over faneoverskrifter, der ikke
kan være der, ruller overskrifterne uden at ændre den valgte fane.

## Gem indstillinger i XML

Den automatiske XML-fil er %AppData%\FortSoft\Pilox\settings.xml. Når XML er gemt, fjernes
HKCU\SOFTWARE\FortSoft\Pilox; lagring i registreringsdatabasen fjerner den automatiske XML-fil.

Lagring og eksport bruger UTF-8 med BOM. Import accepterer XML med eller uden BOM.

## Advar om ændringer, der ikke er gemt

Når indstillinger lukkes med ugemte ændringer, spørges der, om de skal gemmes. Advarslen er som standard slået
til og kan slås fra på fanen Generelt.

## Kompakt startmenu

Viser den oprindelige startmenu fra Windows 10 uafhængigt af proceslinjen. Deaktivering eller afslutning
gendanner den tidligere tilstand. Kræver Windows 11 x64.

I den kompakte startmenu slår “Deaktiver jævn rulning” jævn rulning med musehjulet fra; lad feltet være
umarkeret for at bevare den oprindelige rulning.

## Alt+Tab i Windows 10-stil

Uafhængig Alt+Tab-vinduesskifter med miniaturevisninger. Første aktivering importerer indstillingerne fra
ExplorerPatcher. Deaktivering gendanner den tidligere vinduesskifter.

## Fordybende genvejsmenuer fra Windows 10

Fordybende genvejsmenuer fra Windows 10 og skjulte titler og ikoner i mappevinduer er separate valg i
Indstillinger. Begge gemmes; skjulning er som standard slået fra. Ændringer skifter ikke proceslinjens
tilstand.

## Vis altid rullepaneler

Som standard slået til. I den kompakte Start-menu er nødvendige rullepaneler synlige uden at holde markøren
over dem. Slå fra for at følge Windows-indstillingen. Anvendelse af ændringen genindlæser Start.

## Ikonet Indstillinger

Som standard slået til. Viser den oprindelige knap Indstillinger i venstre kolonne i den kompakte Start-menu.
Den åbner de samme Windows-indstillinger som Win+I.

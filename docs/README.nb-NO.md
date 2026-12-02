# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · **Norsk (bokmål)** · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Innebygd tilpasning av Windows.

## Bruk

Start Pilox.exe. Pilox kjører i systemstatusfeltet. Høyreklikk på ikonet for å åpne menyen.

Innstillinger · Hjelp · Om · Avslutt

Alternativer aktivert som standard i Windows 11: Alt+Tab i Windows 10-stil; Firkantede vindushjørner; Kompakt
oppgavelinje; Kompakt Start-meny; Engasjerende hurtigmenyer fra Windows 10; Skjul filer og mapper som begynner
med punktum. Vindusutseende: Systemstandard.

## Innstillinger

- **Vinduer:** Alt+Tab i Windows 10-stil; Firkantede vindushjørner; Vindusutseende.
- **Oppgavelinje:** Kompakt oppgavelinje; Bruk volumkontrollen i retrostil; Animer pilen for skjulte ikoner.
- **Start-meny:** Kompakt Start-meny; Deaktiver jevn rulling; Vis alltid rullefelt; Tilby alltid å åpne
  filplasseringen; Innstillinger-ikon.
- **Filutforsker:** Engasjerende hurtigmenyer fra Windows 10; Skjul filer og mapper som begynner med punktum;
  Skjul tittel og ikon i Filutforsker.
- **Generelt:** Programspråk; Lagre innstillinger i XML; Start med Windows; Advar om ulagrede endringer;
  Importer XML…; Eksporter XML…

**Lagre:** Lagrer valgene og lukker vinduet før aktivering.

**Avbryt:** Forkaster endringer som ikke er tatt i bruk.

**Bruk:** Lagrer valgene og holder vinduet åpent.

Aktiveringsfeil sletter ikke lagrede valg.

Den valgte fanen og vinduenes tilstand lagres i det valgte lageret. Musehjulet over faneoverskrifter som ikke
får plass, ruller overskriftene uten å endre den valgte fanen.

## Vinduer

### Alt+Tab i Windows 10-stil

Uavhengig Alt+Tab-vindusbytter med forhåndsvisninger. Første aktivering importerer innstillingene fra
ExplorerPatcher. Deaktivering gjenoppretter den tidligere vindusbytteren.

### Firkantede vindushjørner

Pilox bruker det offentlige DWM-API-et og en krok for vindushendelser. Hvis et program tilbakestiller
innstillingen, korrigeres den ved neste kontroll hvert sekund. Endringene finnes bare i minnet; Windows-filer
endres ikke. Deaktivering gjenoppretter tidligere innstillinger for hvert endret vindu. Åpne berørte
programmer på nytt etter tvungen avslutning.

### Vindusutseende

1. Systemstandard
2. Tittellinjer uten tema
3. Windows Basic-tittellinjer
4. Windows Standard-tittellinjer
5. Windows Classic-tittellinjer

Systemstandard gjenoppretter systemrammen. Windows Basic-tittellinjer, Windows Standard-tittellinjer og
Windows Classic-tittellinjer endrer bare tittellinjer og rammer, ikke kontrollene inne i vinduene.

### Windows Basic-tittellinjer

Windows Basic hopper over konsollvinduer (PowerShell og Ledetekst), Windows Terminal, UWP/WinUI-vinduer og
vinduer uten vanlig tittellinje. Mappevinduene i Filutforsker er fortsatt unntatt. Rette hjørner gjelder
fortsatt også disse vinduene.

Valget deaktiverer DWM-tegning av rammer og tvinger systemets enkle ramme. Kontrollstiler og innhold tegnet av
programmer endres ikke. Når valget deaktiveres eller Pilox avsluttes, gjenopprettes forrige tilstand for
rammetegning.

### Tittellinjer uten tema

Endrer bare tittellinjer og vindusrammer. Kontrollelementene i vinduene forblir uendret.

## Oppgavelinje

Windows 11-oppgavelinje med knapper på 30 DIP og ikoner på 16 DIP. Første aktivering laster ned
tilsvarende symboler fra Microsoft. Deaktivering eller avslutning gjenoppretter det opprinnelige
oppsettet. Krever Windows 11 x64.

**Bruk volumkontrollen i retrostil** (Kompakt oppgavelinje): `[x] Windows 7`; `[ ] Windows 10`.

Et fremdriftsvindu vises bare når nødvendige filer lastes ned etter manuell oppstart. Det forblir skjult når
Oppgaveplanlegging starter Pilox med /startup eller -startup. Gjenbruk av lagrede filer viser ikke vinduet.

Vinduet viser samlet nedlastingsfremdrift og et anslag for gjenstående tid. Den fulle fremdriftslinjen vises
kort når klargjøringen er ferdig.

### Animer pilen for skjulte ikoner

Deaktivering holder pilen for skjulte ikoner i ro.

## Start-meny

Viser den opprinnelige Start-menyen fra Windows 10 uavhengig av oppgavelinjen. Deaktivering eller avslutning
gjenoppretter forrige modus. Krever Windows 11 x64.

I den kompakte Start-menyen slår «Deaktiver jevn rulling» av jevn rulling med musehjulet; la boksen være
umerket for å beholde den opprinnelige rullingen.

### Vis alltid rullefelt

Slått på som standard. Nødvendige rullefelt i kompakt Start forblir synlige uten at pekeren holdes over dem.
Slå av for å følge Windows-innstillingen. Når endringen tas i bruk, lastes Start inn på nytt.

### Tilby alltid å åpne filplasseringen

Legger til en kommando i appens meny som åpner plasseringen til filen.

### Innstillinger-ikon

Slått på som standard. Viser den opprinnelige Innstillinger-knappen i venstre kolonne i kompakt Start. Den
åpner de samme Windows-innstillingene som Win+I.

## Filutforsker

Engasjerende hurtigmenyer fra Windows 10 og skjuling av titler og ikoner i mappevinduer er separate valg i
Innstillinger. Begge lagres; skjuling er som standard av. Endringer bytter ikke oppgavelinjens modus.

### Skjul filer og mapper som begynner med punktum

Navn som begynner med punktum (som .git), rapporteres som skjulte i mappelister. Attributtene på disken endres
ikke. Valget lagres og er aktivert i utgangspunktet. Oppdater mappen etter endringen; visning av skjulte filer
viser fortsatt disse elementene.

Gjelder grafiske programmer som godtar hooken, inkludert Filutforsker. Konsoller og beskyttede prosesser kan
være unntatt.

## Generelt

### Programspråk

Pilox tilbyr 36 språkvarianter. Velg språk i innstillingene; valget lagres til neste oppstart. Første
gang brukes språket i Windows-grensesnittet eller amerikansk engelsk. Den innebygde hjelpen fungerer uten
nettforbindelse.

### Lagre innstillinger i XML

Når dette valget er aktivert, lagres innstillinger og vindusplasseringer i
%AppData%\FortSoft\Pilox\settings.xml. Ellers lagres de i Windows-registeret.

Etter at XML er lagret, fjernes HKCU\SOFTWARE\FortSoft\Pilox; lagring i registeret fjerner den automatiske
XML-filen.

Lagring og eksport bruker UTF-8 med BOM. Import godtar XML med eller uten BOM.

Eksport lagrer en kopi av innstillingene i en valgt XML-fil. Import laster inn og lagrer innstillinger fra en
XML-fil.

### Start med Windows

Starter Pilox automatisk når du logger på Windows.

### Advar om ulagrede endringer

Når innstillinger lukkes med ulagrede endringer, blir du spurt om å lagre dem. Advarselen er aktivert som
standard og kan slås av på fanen Generelt.

## Hjelp

F1 — Hjelp.

I Hjelp og Om åpner Ctrl+F søk, F3 og Skift+F3 finner neste og forrige treff, og Ctrl+P åpner utskrift.
Windows 11 bruker systemets nye utskriftsdialog. Pilox fortsetter å kjøre når disse skjemaene lukkes.

Søk husker opptil 30 uttrykk og tilhørende søkevalg i den gjeldende økten.

## Kompatibilitet

Pilox er beregnet på Windows 8, Windows Server 2012 og nyere. Noen funksjoner krever Windows 11 x64.
Alternativer som ikke gjelder for systemet, er nedtonet og utilgjengelige.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — utilgjengelige alternativer: Firkantede vindushjørner;
Oppgavelinje; Start-meny; Alt+Tab i Windows 10-stil; Engasjerende hurtigmenyer fra Windows 10. Tilgjengelige
alternativer: Skjul filer og mapper som begynner med punktum; Systemstandard; Tittellinjer uten tema; Windows
Basic-tittellinjer; Windows Standard-tittellinjer; Windows Classic-tittellinjer; Skjul tittel og ikon i
Filutforsker.

## Kommandolinje

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Bygging

Åpne Pilox.slnx i Visual Studio med MSVC v145-verktøyene for x86/x64 og Windows SDK 10.0.26100.0, eller bruk
kommandoene nedenfor. Det statisk lenkede kjøremiljøet krever ingen egen installasjon. Resultat:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Lisens

[license.txt](../license.txt)

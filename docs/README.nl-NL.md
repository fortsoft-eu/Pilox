# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · **Nederlands** · [Română](README.ro-RO.md) · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Windows aanpassen met een native toepassing.

## Gebruik

Start Pilox.exe. Pilox draait in het systeemvak. Klik met de rechtermuisknop op het pictogram om het menu te
openen.

Instellingen · Help · Info · Afsluiten

Standaard ingeschakelde opties in Windows 11: Alt+Tab in Windows 10-stijl; Rechte vensterhoeken; Compacte
taakbalk; Compact startmenu; Immersieve contextmenu’s van Windows 10; Bestanden en mappen die met een punt
beginnen verbergen. Vensterweergave: Systeemstandaard.

## Instellingen

- **Vensters:** Alt+Tab in Windows 10-stijl; Rechte vensterhoeken; Vensterweergave.
- **Taakbalk:** Compacte taakbalk; De volumeregeling in retrostijl gebruiken; Pijl voor verborgen pictogrammen
  animeren.
- **Startmenu:** Compact startmenu; Vloeiend scrollen uitschakelen; Schuifbalken altijd weergeven; Altijd
  aanbieden om de bestandslocatie te openen; Pictogram Instellingen.
- **Verkenner:** Immersieve contextmenu’s van Windows 10; Bestanden en mappen die met een punt beginnen
  verbergen; Titel en pictogram van Verkenner verbergen.
- **Algemeen:** Taal van toepassing; Instellingen opslaan in XML; Starten met Windows; Waarschuwen voor
  niet-opgeslagen wijzigingen; XML importeren…; XML exporteren…

**Opslaan:** Slaat de keuzes op en sluit het venster voordat ze worden toegepast.

**Annuleren:** Verwerpt wijzigingen die nog niet zijn toegepast.

**Toepassen:** Slaat de keuzes op en houdt het venster open.

Fouten bij het toepassen verwijderen geen opgeslagen keuzes.

Het geselecteerde tabblad en de vensterstatus worden in de gekozen opslag bewaard. Het muiswiel boven
tabbladkoppen die niet passen, verschuift de koppen zonder het geselecteerde tabblad te wijzigen.

## Vensters

### Alt+Tab in Windows 10-stijl

Onafhankelijke Alt+Tab-vensterwisselaar met voorbeelden. De eerste inschakeling importeert de instellingen van
ExplorerPatcher. Uitschakelen herstelt de vorige vensterwisselaar.

### Rechte vensterhoeken

Pilox gebruikt de openbare DWM-API en een hook voor venstergebeurtenissen. Als een toepassing haar voorkeur
opnieuw instelt, wordt dat bij de volgende controle om de seconde gecorrigeerd. Wijzigingen bestaan alleen in
het geheugen; Windows-bestanden worden niet aangepast. Uitschakelen herstelt de eerdere voorkeuren van elk
gewijzigd venster. Open de betrokken toepassingen opnieuw na geforceerd afsluiten.

### Vensterweergave

1. Systeemstandaard
2. Titelbalken zonder thema
3. Windows Basic-titelbalken
4. Windows Standard-titelbalken
5. Windows Classic-titelbalken

Systeemstandaard herstelt het systeemkader. Windows Basic-titelbalken, Windows Standard-titelbalken en Windows
Classic-titelbalken wijzigen alleen titelbalken en kaders, niet de besturingselementen in de vensters.

### Windows Basic-titelbalken

Windows Basic slaat consolevensters (PowerShell en Opdrachtprompt), Windows Terminal, UWP/WinUI-vensters en
vensters zonder standaardtitelbalk over. Mapvensters van Verkenner blijven uitgesloten. Rechte hoeken blijven
ook op deze vensters van toepassing.

Deze optie schakelt DWM-weergave van randen uit en dwingt de basisrand van het systeem af. Stijlen van
besturingselementen en inhoud die toepassingen zelf tekenen blijven ongewijzigd. Uitschakelen of Pilox
afsluiten herstelt de eerdere randweergave.

### Titelbalken zonder thema

Wijzigt alleen titelbalken en vensterranden. De besturingselementen in de vensters blijven ongewijzigd.

## Taakbalk

Windows 11-taakbalk met knoppen van 30 DIP en pictogrammen van 16 DIP. De eerste activering downloadt
bijpassende symbolen van Microsoft. Uitschakelen of afsluiten herstelt de oorspronkelijke indeling.
Vereist Windows 11 x64.

**De volumeregeling in retrostijl gebruiken** (Compacte taakbalk): `[x] Windows 7`; `[ ] Windows 10`.

Een voortgangsvenster verschijnt alleen wanneer vereiste bestanden na een handmatige start worden gedownload.
Het blijft verborgen wanneer Taakplanner Pilox start met /startup of -startup. Bij hergebruik van opgeslagen
bestanden verschijnt het venster niet.

Het venster toont de totale downloadvoortgang en een schatting van de resterende tijd. De volle voortgangsbalk
blijft kort zichtbaar wanneer de voorbereiding is voltooid.

### Pijl voor verborgen pictogrammen animeren

Bij uitschakeling blijft het pijltje voor verborgen pictogrammen stilstaan.

## Startmenu

Toont het oorspronkelijke startmenu van Windows 10 onafhankelijk van de taakbalk. Uitschakelen of afsluiten
herstelt de vorige modus. Vereist Windows 11 x64.

In het compacte startmenu schakelt “Vloeiend scrollen uitschakelen” vloeiend scrollen met het muiswiel uit;
laat het vakje uitgevinkt voor het oorspronkelijke scrollgedrag.

### Schuifbalken altijd weergeven

Standaard ingeschakeld. Benodigde schuifbalken blijven in Compact Start zichtbaar zonder de aanwijzer erboven
te houden. Schakel uit om de Windows-instelling te volgen. Deze wijziging toepassen laadt Start opnieuw.

### Altijd aanbieden om de bestandslocatie te openen

Voegt een opdracht aan het menu van een app toe om de bestandslocatie te openen.

### Pictogram Instellingen

Standaard ingeschakeld. Toont de oorspronkelijke knop Instellingen in de linkerkolom van Compact Start. De
knop opent dezelfde Windows-instellingen als Win+I.

## Verkenner

Immersieve contextmenu’s van Windows 10 en het verbergen van titels en pictogrammen van mapvensters zijn
aparte opties in Instellingen. Beide worden opgeslagen; verbergen staat standaard uit. Wijzigingen schakelen
de taakbalkmodus niet om.

### Bestanden en mappen die met een punt beginnen verbergen

Namen die met een punt beginnen (zoals .git) worden in mappenlijsten als verborgen gemeld. Kenmerken op schijf
blijven ongewijzigd. De keuze wordt opgeslagen en is aanvankelijk ingeschakeld. Vernieuw de map na het
wijzigen; verborgen bestanden weergeven maakt deze items nog steeds zichtbaar.

Geldt voor grafische apps die de hook toelaten, waaronder Verkenner. Consoles en beschermde processen kunnen
zijn uitgesloten.

## Algemeen

### Taal van toepassing

Pilox biedt 36 taalvarianten. Kies de taal in de instellingen; de keuze wordt voor de volgende start
opgeslagen. Aanvankelijk wordt de taal van de Windows-interface gebruikt, met Amerikaans Engels als
alternatief. De ingebouwde help werkt offline.

### Instellingen opslaan in XML

Als deze optie is ingeschakeld, worden instellingen en vensterposities opgeslagen in
%AppData%\FortSoft\Pilox\settings.xml. Anders worden ze opgeslagen in het Windows-register.

Na XML-opslag wordt HKCU\SOFTWARE\FortSoft\Pilox verwijderd; opslag in het register verwijdert de automatische
XML.

Opslaan en exporteren gebruiken UTF-8 met BOM. Importeren accepteert XML met of zonder BOM.

Exporteren bewaart een kopie van de instellingen in een gekozen XML-bestand. Importeren laadt en bewaart
instellingen uit een XML-bestand.

### Starten met Windows

Start Pilox automatisch wanneer u zich aanmeldt bij Windows.

### Waarschuwen voor niet-opgeslagen wijzigingen

Bij het sluiten van Instellingen met niet-opgeslagen wijzigingen wordt gevraagd of u deze wilt opslaan. Deze
waarschuwing is standaard ingeschakeld en kan worden uitgezet op het tabblad Algemeen.

## Help

F1 — Help.

In Help en Over opent Ctrl+F de zoekfunctie, zoeken F3 en Shift+F3 de volgende en vorige overeenkomst en opent
Ctrl+P het afdrukken. Windows 11 gebruikt het nieuwe systeemdialoogvenster voor afdrukken. Na het sluiten van
deze formulieren blijft Pilox actief.

Zoeken onthoudt maximaal 30 expressies en hun zoekopties voor de huidige sessie.

## Compatibiliteit

Pilox is bedoeld voor Windows 8, Windows Server 2012 en nieuwer. Sommige functies vereisen Windows 11 x64.
Opties die niet van toepassing zijn op het systeem, zijn grijs en niet beschikbaar.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — niet-beschikbare opties: Rechte vensterhoeken; Taakbalk;
Startmenu; Alt+Tab in Windows 10-stijl; Immersieve contextmenu’s van Windows 10. Beschikbare opties: Bestanden
en mappen die met een punt beginnen verbergen; Systeemstandaard; Titelbalken zonder thema; Windows
Basic-titelbalken; Windows Standard-titelbalken; Windows Classic-titelbalken; Titel en pictogram van Verkenner
verbergen.

## Opdrachtregel

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Bouwen

Open Pilox.slnx in Visual Studio met MSVC v145-hulpmiddelen voor x86/x64 en Windows SDK 10.0.26100.0, of
gebruik
onderstaande opdrachten. De statisch gekoppelde runtime vereist geen aparte installatie. Uitvoer:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licentie

[license.txt](../license.txt)

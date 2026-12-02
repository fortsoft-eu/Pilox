# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · **Svenska** ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Inbyggd anpassning av Windows.

## Användning

Starta Pilox.exe. Pilox körs i meddelandefältet. Högerklicka på ikonen för att öppna menyn.

Inställningar · Hjälp · Om · Avsluta

Alternativ som är aktiverade som standard i Windows 11: Alt+Tab i Windows 10-stil; Fyrkantiga fönsterhörn;
Kompakt aktivitetsfält; Kompakt Start-meny; Windows 10:s immersiva snabbmenyer; Dölj filer och mappar som
börjar med en punkt. Fönsterutseende: Systemstandard.

## Inställningar

- **Fönster:** Alt+Tab i Windows 10-stil; Fyrkantiga fönsterhörn; Fönsterutseende.
- **Aktivitetsfält:** Kompakt aktivitetsfält; Använd volymkontrollen i retrostil; Animera pilen för dolda
  ikoner.
- **Start-menyn:** Kompakt Start-meny; Inaktivera mjuk rullning; Visa alltid rullningslister; Erbjud alltid
  att öppna filsökvägen; Ikonen Inställningar.
- **Utforskaren:** Windows 10:s immersiva snabbmenyer; Dölj filer och mappar som börjar med en punkt; Dölj
  Utforskarens titel och ikon.
- **Allmänt:** Programspråk; Spara inställningar i XML; Starta med Windows; Varna för osparade ändringar;
  Importera XML…; Exportera XML…

**Spara:** Sparar valen och stänger fönstret före aktivering.

**Avbryt:** Ignorerar ändringar som ännu inte har verkställts.

**Verkställ:** Sparar valen och håller fönstret öppet.

Aktiveringsfel tar inte bort sparade val.

Den valda fliken och fönstrens tillstånd sparas i den valda lagringen. Mushjulet över flikrubriker som inte
får plats rullar rubrikerna utan att ändra den valda fliken.

## Fönster

### Alt+Tab i Windows 10-stil

Oberoende Alt+Tab-fönsterväxlare med förhandsvisningar. Första aktiveringen importerar inställningarna från
ExplorerPatcher. Inaktivering återställer den tidigare fönsterväxlaren.

### Fyrkantiga fönsterhörn

Pilox använder det offentliga DWM-API:et och en krok för fönsterhändelser. Om ett program återställer sin
inställning rättas den vid nästa kontroll varje sekund. Ändringarna finns bara i minnet; Windows-filer ändras
inte. Inaktivering återställer tidigare inställningar för varje ändrat fönster. Öppna berörda program igen
efter en framtvingad avslutning.

### Fönsterutseende

1. Systemstandard
2. Namnlister utan tema
3. Windows Basic-namnlister
4. Windows Standard-namnlister
5. Windows Classic-namnlister

Systemstandard återställer systemramen. Windows Basic-namnlister, Windows Standard-namnlister och Windows
Classic-namnlister ändrar bara namnlister och ramar, inte kontrollerna inne i fönstren.

### Windows Basic-namnlister

Windows Basic undantar konsolfönster (PowerShell och Kommandotolken), Windows Terminal, UWP/WinUI-fönster och
fönster utan vanlig namnlist. Utforskarens mappfönster är fortsatt undantagna. Raka hörn gäller fortfarande
även dessa fönster.

Alternativet stänger av DWM:s ramritning och tvingar systemets enkla ram. Kontrollernas format och innehåll
som programmen ritar ändras inte. Om alternativet stängs av eller Pilox avslutas återställs föregående
ramritning.

### Namnlister utan tema

Ändrar bara namnlister och fönsterramar. Kontrollerna i fönstren förblir oförändrade.

## Aktivitetsfält

Windows 11-aktivitetsfält med 30 DIP-knappar och 16 DIP-ikoner. Första aktiveringen hämtar motsvarande
symboler från Microsoft. Inaktivering eller avslut återställer den ursprungliga layouten. Kräver Windows
11 x64.

**Använd volymkontrollen i retrostil** (Kompakt aktivitetsfält): `[x] Windows 7`; `[ ] Windows 10`.

Ett förloppsfönster visas bara när nödvändiga filer hämtas efter manuell start. Det förblir dolt när
Schemaläggaren startar Pilox med /startup eller -startup. Återanvändning av sparade filer visar inte fönstret.

Fönstret visar det sammanlagda nedladdningsförloppet och en uppskattning av återstående tid. Den fulla
förloppsindikatorn visas kort när förberedelsen är klar.

### Animera pilen för dolda ikoner

Om alternativet stängs av förblir pilen för dolda ikoner stilla.

## Start-menyn

Visar den ursprungliga Start-menyn från Windows 10 oberoende av aktivitetsfältet. Avaktivering eller
avslutning återställer föregående läge. Kräver Windows 11 x64.

I den kompakta Start-menyn stänger ”Inaktivera mjuk rullning” av mjuk rullning med mushjulet; lämna rutan
omarkerad för att behålla den ursprungliga rullningen.

### Visa alltid rullningslister

Aktiverat som standard. I kompakt Start förblir nödvändiga rullningslister synliga utan att muspekaren hålls
över dem. Stäng av för att följa Windows-inställningen. När ändringen tillämpas läses Start in på nytt.

### Erbjud alltid att öppna filsökvägen

Lägger till ett kommando i appens meny som öppnar filens plats.

### Ikonen Inställningar

Aktiverat som standard. Visar den ursprungliga knappen Inställningar i vänsterspalten i kompakt Start. Den
öppnar samma Windows-inställningar som Win+I.

## Utforskaren

Windows 10:s immersiva snabbmenyer och dolda titlar och ikoner i mappfönster är separata val i Inställningar.
Båda sparas; döljning är avstängd som standard. Ändringar växlar inte aktivitetsfältets läge.

### Dölj filer och mappar som börjar med en punkt

Namn som börjar med en punkt (som .git) rapporteras som dolda i mapplistor. Attributen på disken ändras inte.
Valet sparas och är aktiverat från början. Uppdatera mappen efter ändringen; visning av dolda filer visar
fortfarande dessa objekt.

Gäller grafiska program som accepterar hooken, inklusive Utforskaren. Konsoler och skyddade processer kan
undantas.

## Allmänt

### Programspråk

Pilox erbjuder 36 språkvarianter. Välj språk i inställningarna; valet sparas till nästa start. Första
gången används Windows-gränssnittets språk eller amerikansk engelska. Den inbyggda hjälpen fungerar utan
internetanslutning.

### Spara inställningar i XML

När alternativet är aktiverat sparas inställningar och fönsterpositioner i
%AppData%\FortSoft\Pilox\settings.xml. Annars sparas de i Windows-registret.

När XML har sparats tas HKCU\SOFTWARE\FortSoft\Pilox bort; lagring i registret tar bort den automatiska
XML-filen.

Lagring och export använder UTF-8 med BOM. Import accepterar XML med eller utan BOM.

Export sparar en kopia av inställningarna i en vald XML-fil. Import läser in och sparar inställningar från en
XML-fil.

### Starta med Windows

Startar Pilox automatiskt när du loggar in i Windows.

### Varna för osparade ändringar

När inställningarna stängs med osparade ändringar visas en fråga om de ska sparas. Varningen är aktiverad som
standard och kan stängas av på fliken Allmänt.

## Hjälp

F1 — Hjälp.

I Hjälp och Om öppnar Ctrl+F sökning, F3 och Skift+F3 hittar nästa och föregående träff och Ctrl+P öppnar
utskrift. Windows 11 använder systemets nya utskriftsdialog. Pilox fortsätter att köras när dessa formulär
stängs.

Sökningen kommer ihåg upp till 30 uttryck och deras sökalternativ under den aktuella sessionen.

## Kompatibilitet

Pilox är avsett för Windows 8, Windows Server 2012 och senare. Vissa funktioner kräver Windows 11 x64.
Alternativ som inte gäller för systemet är nedtonade och otillgängliga.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — otillgängliga alternativ: Fyrkantiga fönsterhörn;
Aktivitetsfält; Start-menyn; Alt+Tab i Windows 10-stil; Windows 10:s immersiva snabbmenyer. Tillgängliga
alternativ: Dölj filer och mappar som börjar med en punkt; Systemstandard; Namnlister utan tema; Windows
Basic-namnlister; Windows Standard-namnlister; Windows Classic-namnlister; Dölj Utforskarens titel och ikon.

## Kommandorad

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Bygga

Öppna Pilox.slnx i Visual Studio med MSVC v145-verktyg för x86/x64 och Windows SDK 10.0.26100.0, eller använd
kommandona nedan. Den statiskt länkade körmiljön kräver ingen separat installation. Resultat:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licens

[license.txt](../license.txt)

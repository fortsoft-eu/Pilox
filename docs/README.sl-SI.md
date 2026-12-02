# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · **Slovenščina**
· [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Izvorno prilagajanje sistema Windows.

## Uporaba

Zaženite Pilox.exe. Pilox deluje v območju za obvestila. Z desnim klikom njegove ikone odprete meni.

Nastavitve · Pomoč · O programu · Izhod

Privzeto vklopljene možnosti v sistemu Windows 11: Alt+Tab v slogu sistema Windows 10; Ostri vogali oken;
Kompaktna opravilna vrstica; Strnjen meni Start; Potopni priročni meniji sistema Windows 10; Skrij datoteke in
mape, katerih ime se začne s piko. Videz oken: Sistemski.

## Nastavitve

- **Okna:** Alt+Tab v slogu sistema Windows 10; Ostri vogali oken; Videz oken.
- **Opravilna vrstica:** Kompaktna opravilna vrstica; Uporabi retro nadzor glasnosti; Animiraj puščico skritih
  ikon.
- **Meni Start:** Strnjen meni Start; Onemogoči gladko pomikanje; Vedno pokaži drsne trakove; Vedno ponudi
  odpiranje mesta datoteke; Ikona Nastavitev.
- **Raziskovalec:** Potopni priročni meniji sistema Windows 10; Skrij datoteke in mape, katerih ime se začne s
  piko; Skrij naslov in ikono Raziskovalca.
- **Splošno:** Jezik programa; Shranjuj nastavitve v obliki XML; Zaženi s sistemom Windows; Opozori na
  neshranjene spremembe; Uvozi XML…; Izvozi XML…

**Shrani:** Možnost »Shrani« shrani izbire in zapre okno pred uveljavitvijo.

**Prekliči:** Zavrže spremembe, ki še niso bile uporabljene.

**Uporabi:** Možnost »Uporabi« shrani izbire in pusti okno odprto.

Napake pri uveljavljanju ne izbrišejo shranjenih izbir.

Izbrani zavihek in stanje oken se shranita v izbrano shrambo. Miškino kolesce nad glavami zavihkov, ki ne
gredo v prostor, premika glave brez spremembe izbranega zavihka.

## Okna

### Alt+Tab v slogu sistema Windows 10

Samostojen preklopnik Alt+Tab s predogledi oken. Ob prvem vklopu uvozi nastavitve preklopnika ExplorerPatcher.
Izklop obnovi prejšnji preklopnik.

### Ostri vogali oken

Pilox uporablja javni API DWM in kavelj za dogodke oken. Nastavitev, ki jo program ponastavi, se popravi pri
naslednjem preverjanju vsako sekundo. Spremembe obstajajo samo v pomnilniku; datoteke sistema Windows se ne
spreminjajo. Izklop obnovi prejšnje nastavitve posameznih oken. Po prisilnem končanju znova odprite prizadete
programe.

### Videz oken

1. Sistemski
2. Naslovne vrstice brez teme
3. Glave Windows Basic
4. Glave Windows Standard
5. Glave Windows Classic

Možnost »Sistemski« obnovi sistemski okvir. Možnosti »Glave Windows Basic«, »Glave Windows Standard« in »Glave
Windows Classic« spremenijo samo naslovne vrstice in okvirje, ne pa notranjih kontrolnikov oken.

### Glave Windows Basic

Windows Basic izpusti konzolna okna (PowerShell in Ukazni poziv), Windows Terminal, okna UWP/WinUI in okna
brez standardne naslovne vrstice. Okna map Raziskovalca ostanejo izključena. Ostri vogali še vedno veljajo
tudi za ta okna.

Ta možnost izklopi izrisovanje okvirjev z DWM in vsili osnovni sistemski okvir. Slogi kontrolnikov in vsebina,
ki jo izrisujejo programi, ostanejo nespremenjeni. Izklop možnosti ali izhod iz Piloxa obnovi prejšnje stanje
izrisovanja okvirjev.

### Naslovne vrstice brez teme

Spreminja samo naslovne vrstice in okvire oken. Notranji kontrolniki ostanejo nespremenjeni.

## Opravilna vrstica

Vrstica Windows 11 z gumbi 30 DIP in ikonami 16 DIP. Prvi vklop prenese ustrezne simbole iz Microsofta.
Izklop ali izhod obnovi prvotno postavitev. Zahteva Windows 11 x64.

**Uporabi retro nadzor glasnosti** (Kompaktna opravilna vrstica): `[x] Windows 7`; `[ ] Windows 10`.

Okno napredka se prikaže samo med prenosom potrebnih datotek po ročnem zagonu. Ostane skrito, ko
Razporejevalnik opravil zažene Pilox z /startup ali -startup. Pri ponovni uporabi shranjenih datotek se okno
ne prikaže.

Okno prikazuje skupni napredek prenosa in oceno preostalega časa. Po končani pripravi ostane polna vrstica
napredka še kratek čas vidna.

### Animiraj puščico skritih ikon

Če možnost izklopite, ostane puščica skritih ikon nepremična.

## Meni Start

Prikaže izvirni meni Start sistema Windows 10 neodvisno od opravilne vrstice. Izklop ali izhod obnovi prejšnji
način. Zahteva Windows 11 x64.

V strnjenem meniju Start možnost »Onemogoči gladko pomikanje« izklopi gladko pomikanje s kolescem miške;
pustite jo neoznačeno za izvirno pomikanje.

### Vedno pokaži drsne trakove

Privzeto vklopljeno. Potrebni drsni trakovi v strnjenem meniju Start ostanejo vidni brez kazalca miške nad
njimi. Izklopite za uporabo nastavitve sistema Windows. Uveljavitev spremembe znova naloži Start.

### Vedno ponudi odpiranje mesta datoteke

V meni aplikacije doda ukaz za odpiranje mesta njene datoteke.

### Ikona Nastavitev

Privzeto vklopljeno. Prikaže izvirni gumb Nastavitev v levem stolpcu strnjenega menija Start. Odpre iste
nastavitve sistema Windows kot Win+I.

## Raziskovalec

Potopni priročni meniji sistema Windows 10 in skrivanje naslovov in ikon oken map so ločene možnosti v
Nastavitvah. Obe se shranita; skrivanje je privzeto izklopljeno. Njuno spreminjanje ne preklopi načina
opravilne vrstice.

### Skrij datoteke in mape, katerih ime se začne s piko

Imena, ki se začnejo s piko (npr. .git), so na seznamih map označena kot skrita. Atributi na disku ostanejo
nespremenjeni. Izbira se shrani in je sprva vklopljena. Po spremembi osvežite mapo; prikaz skritih datotek še
vedno razkrije te elemente.

Velja za grafične aplikacije, ki sprejmejo hook, vključno z Raziskovalcem. Konzole in zaščiteni procesi so
lahko izključeni.

## Splošno

### Jezik programa

Pilox ponuja 36 jezikovnih različic. Jezik izberite v nastavitvah; izbira se shrani za naslednji zagon.
Sprva se uporabi jezik vmesnika Windows ali ameriška angleščina. Vgrajena pomoč deluje brez interneta.

### Shranjuj nastavitve v obliki XML

Ko je ta možnost vključena, se nastavitve in položaji oken shranijo v %AppData%\FortSoft\Pilox\settings.xml.
Sicer se shranijo v register sistema Windows.

Zapis XML odstrani ključ HKCU\SOFTWARE\FortSoft\Pilox; shranjevanje v register odstrani samodejni XML.

Shranjevanje in izvoz uporabljata UTF-8 z BOM. Uvoz sprejme XML z BOM ali brez njega.

Izvoz shrani kopijo nastavitev v izbrano datoteko XML. Uvoz naloži in shrani nastavitve iz datoteke XML.

### Zaženi s sistemom Windows

Samodejno zažene Pilox ob prijavi v Windows.

### Opozori na neshranjene spremembe

Ob zapiranju nastavitev z neshranjenimi spremembami se pojavi vprašanje o shranjevanju. Opozorilo je privzeto
vklopljeno in ga je mogoče izklopiti na zavihku Splošno.

## Pomoč

F1 — Pomoč.

V Pomoči in O programu Ctrl+F odpre iskanje, F3 in Shift+F3 poiščeta naslednje in prejšnje ujemanje, Ctrl+P pa
odpre tiskanje. Windows 11 uporablja novo sistemsko pogovorno okno za tiskanje. Zapiranje teh obrazcev ne
zapre Piloxa.

Iskanje si v trenutni seji zapomni do 30 izrazov in njihove možnosti iskanja.

## Združljivost

Pilox je namenjen sistemom Windows 8, Windows Server 2012 in novejšim. Nekatere funkcije zahtevajo Windows 11
x64. Možnosti, ki ne veljajo za sistem, so sive in niso na voljo.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — možnosti, ki niso na voljo: Ostri vogali oken; Opravilna
vrstica; Meni Start; Alt+Tab v slogu sistema Windows 10; Potopni priročni meniji sistema Windows 10. Možnosti,
ki so na voljo: Skrij datoteke in mape, katerih ime se začne s piko; Sistemski; Naslovne vrstice brez teme;
Glave Windows Basic; Glave Windows Standard; Glave Windows Classic; Skrij naslov in ikono Raziskovalca.

## Ukazna vrstica

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Gradnja

Odprite Pilox.slnx v Visual Studiu z orodji MSVC v145 za x86/x64 in Windows SDK 10.0.26100.0 ali uporabite
spodnje
ukaze. Statično povezano izvajalno okolje ne potrebuje ločene namestitve. Izhod: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licenca

[license.txt](../license.txt)

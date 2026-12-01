# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · **Hrvatski** · [Slovenščina](README.sl-SI.md)
· [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Izvorna prilagodba sustava Windows.

## Upotreba

Mogućnosti uključene prema zadanim postavkama u sustavu Windows 11: Alt+Tab u stilu Windowsa 10; Oštri kutovi
prozora; Kompaktna programska traka; Kompaktni izbornik Start; Uranjajući kontekstni izbornici sustava Windows
10; Sakrij datoteke i mape čiji naziv počinje točkom. Izgled prozora: Sistemski.

Pilox je namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64.
Mogućnosti koje nisu primjenjive na sustav sive su i nedostupne.

Pokrenite Pilox.exe. Aplikacija radi u području obavijesti i postavlja oštre kutove postojećim i novim
prozorima.
Postavke · Pomoć · O programu · Izlaz

Oštri kutovi prozora: Pilox koristi javni DWM API i kuku za događaje prozora. Postavka koju aplikacija
promijeni ponovno se primjenjuje pri sljedećoj provjeri, svake sekunde. Promjene postoje samo u memoriji;
Windows datoteke se ne mijenjaju. Isključivanje vraća prethodne postavke pojedinih prozora. Nakon prisilnog
završetka ponovno otvorite zahvaćene aplikacije.

## Zaglavlja Windows Basic

Windows Basic izuzima konzolne prozore (PowerShell i Naredbeni redak), Windows Terminal, UWP/WinUI prozore i
prozore bez standardnog naslova. Prozori mapa Explorera ostaju izuzeti. Oštri kutovi i dalje se primjenjuju na
te prozore.

Ova mogućnost isključuje DWM iscrtavanje okvira i nameće osnovni okvir sustava. Stilovi kontrola i sadržaj
koji iscrtavaju aplikacije ostaju nepromijenjeni. Isključivanje mogućnosti ili izlazak iz Piloxa vraća
prethodno stanje iscrtavanja okvira.

## Naslovne trake bez teme

Mijenja samo naslovne trake i okvire prozora. Unutarnje kontrole ostaju nepromijenjene.

## Izgled prozora

1. Sistemski
2. Naslovne trake bez teme
3. Zaglavlja Windows Basic
4. Zaglavlja Windows Standard
5. Zaglavlja Windows Classic

„Sistemski” vraća okvir sustava. „Zaglavlja Windows Basic”, „Zaglavlja Windows Standard” i „Zaglavlja Windows
Classic” mijenjaju samo naslovne trake i okvire, a ne unutarnje kontrole prozora.

## Naredbeni redak

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompatibilnost

Funkcija zahtijeva Windows 11 i mijenja vanjske kutove prozora kojima upravlja DWM. Zaobljenja unutar
aplikacija ostaju pod njihovim nadzorom. Izvršne datoteke namijenjene su sustavu Windows Vista i novijem; na
Visti ova funkcija nema učinka, a izvršavanje nije provjereno. Isključite druge alate koji također mijenjaju
kutove prozora.

## Jezik

Pilox nudi 36 jezičnih varijanti. Odaberite jezik u postavkama; odabir se sprema za sljedeće pokretanje.
Prvi se put koristi jezik sučelja Windowsa ili američki engleski. Ugrađena pomoć radi bez interneta.

## Izgradnja

Otvorite Pilox.slnx u Visual Studiju s alatima MSVC v145 za x86/x64 i Windows SDK 10.0.26100.0 ili koristite
naredbe u nastavku. Statički povezano izvršno okruženje ne zahtijeva zasebnu instalaciju. Izlaz:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licencija

[MIT](../license.txt)

## Sakrij datoteke i mape čiji naziv počinje točkom

Nazivi koji počinju točkom (npr. .git) prijavljuju se kao skriveni u popisima direktorija. Atributi na disku
ostaju nepromijenjeni. Odabir se sprema i početno je uključen. Nakon promjene osvježite mapu; prikaz skrivenih
datoteka i dalje otkriva te stavke.

Vrijedi za grafičke aplikacije koje prihvaćaju hook, uključujući Explorer. Konzole i zaštićeni procesi mogu
biti izuzeti.

## Kompaktna programska traka

Traka sustava Windows 11 s gumbima od 30 DIP i ikonama od 16 DIP. Prvo uključivanje preuzima odgovarajuće
simbole od Microsofta. Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.

**Koristi retro kontrolu glasnoće** (Kompaktna programska traka): `[x] Windows 7`; `[ ] Windows 10`.

Prozor napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon ručnog pokretanja. Ostaje skriven
kada Planer zadataka pokrene Pilox s /startup ili -startup. Ponovna uporaba spremljenih datoteka ne prikazuje
prozor.

## Postavke

- **Prozori:** Alt+Tab u stilu Windowsa 10; Oštri kutovi prozora; Izgled prozora.
- **Programska traka:** Kompaktna programska traka; Koristi retro kontrolu glasnoće; Animiraj strelicu
  skrivenih ikona.
- **Izbornik Start:** Kompaktni izbornik Start; Isključi glatko pomicanje; Uvijek prikazuj klizače; Uvijek
  ponudi otvaranje mjesta datoteke; Ikona Postavki.
- **Explorer:** Uranjajući kontekstni izbornici sustava Windows 10; Sakrij datoteke i mape čiji naziv počinje
  točkom; Sakrij naslov i ikonu Explorera.
- **Općenito:** Jezik programa; Spremaj postavke u XML formatu; Pokreni sa sustavom Windows; Upozori na
  nespremljene promjene; Uvezi XML…; Izvezi XML….

„Spremi” sprema odabir i zatvara prozor prije aktiviranja. „Primijeni” sprema odabir i ostavlja prozor
otvorenim. Pogreške pri aktiviranju ne brišu spremljeni odabir.

U Pomoći i O programu Ctrl+F otvara pretraživanje, F3 i Shift+F3 pronalaze sljedeće i prethodno podudaranje, a
Ctrl+P otvara ispis. Windows 11 koristi novi dijaloški okvir sustava za ispis. Zatvaranje ovih obrazaca ne
zatvara Pilox.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nedostupne mogućnosti: Oštri kutovi prozora; Programska
traka; Izbornik Start; Alt+Tab u stilu Windowsa 10; Uranjajući kontekstni izbornici sustava Windows 10.
Dostupne mogućnosti: Sakrij datoteke i mape čiji naziv počinje točkom; Sistemski; Naslovne trake bez teme;
Zaglavlja Windows Basic; Zaglavlja Windows Standard; Zaglavlja Windows Classic; Sakrij naslov i ikonu
Explorera.

Odabrana kartica i stanje prozora spremaju se u odabrano spremište. Kotačić miša iznad zaglavlja kartica koja
ne stanu pomiče zaglavlja bez promjene odabrane kartice.

## Spremaj postavke u XML formatu

Automatska XML datoteka je %AppData%\FortSoft\Pilox\settings.xml. Nakon zapisivanja XML-a uklanja se ključ
HKCU\SOFTWARE\FortSoft\Pilox; spremanje u registar uklanja automatsku XML datoteku.

Spremanje i izvoz koriste UTF-8 s BOM-om. Uvoz prihvaća XML s BOM-om ili bez njega.

## Upozori na nespremljene promjene

Pri zatvaranju postavki s nespremljenim promjenama postavlja se pitanje o spremanju. Ovo je upozorenje
uključeno prema zadanim postavkama i može se isključiti na kartici Općenito.

## Kompaktni izbornik Start

Prikazuje izvorni izbornik Start sustava Windows 10 neovisno o programskoj traci. Isključivanje ili izlazak
vraća prethodni način rada. Zahtijeva Windows 11 x64.

U kompaktnom izborniku Start opcija „Isključi glatko pomicanje” isključuje glatko pomicanje kotačićem miša;
ostavite je neoznačenu za izvorno pomicanje.

## Alt+Tab u stilu Windowsa 10

Neovisni Alt+Tab prebacivač s pretpregledima prozora. Prvo uključivanje uvozi postavke prebacivača iz
ExplorerPatchera. Isključivanje vraća prethodni prebacivač.

## Uranjajući kontekstni izbornici sustava Windows 10

Uranjajući kontekstni izbornici sustava Windows 10 i skrivanje naslova i ikona prozora mapa zasebne su
mogućnosti u Postavkama. Obje se spremaju; skrivanje je zadano isključeno. Njihova promjena ne mijenja način
rada programske trake.

## Uvijek prikazuj klizače

Zadano uključeno. Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za
primjenu postavke sustava Windows. Primjena promjene ponovno učitava Start.

## Ikona Postavki

Zadano uključeno. Prikazuje izvorni gumb Postavki u lijevom stupcu kompaktnog Starta. Otvara iste postavke
sustava Windows kao Win+I.

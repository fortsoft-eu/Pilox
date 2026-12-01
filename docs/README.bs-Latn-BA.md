# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · **Bosanski** · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Izvorno prilagođavanje Windowsa.

## Upotreba

Opcije podrazumijevano uključene u Windowsu 11: Alt+Tab u stilu Windowsa 10; Oštri uglovi prozora; Kompaktna
traka zadataka; Kompaktni meni Start; Imerzivni kontekstni meniji Windowsa 10; Sakrij datoteke i mape čiji
naziv počinje tačkom. Izgled prozora: Sistemski.

Pilox je namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64.
Opcije koje nisu primjenjive na sistem su sive i nedostupne.

Pokrenite Pilox.exe. Aplikacija radi u području obavijesti i postavlja oštre uglove postojećim i novim
prozorima.
Postavke · Pomoć · O programu · Izlaz

Oštri uglovi prozora: Pilox koristi javni DWM API i kuku za događaje prozora. Postavka koju aplikacija
promijeni ponovo se primjenjuje pri sljedećoj provjeri, svake sekunde. Promjene postoje samo u memoriji;
Windows datoteke se ne mijenjaju. Isključivanje vraća prethodne postavke pojedinih prozora. Nakon prisilnog
završetka ponovo otvorite pogođene aplikacije.

## Zaglavlja Windows Basic

Windows Basic izuzima konzolne prozore (PowerShell i Command Prompt), Windows Terminal, UWP/WinUI prozore i
prozore bez standardnog naslova. Prozori mapa Explorera ostaju izuzeti. Oštri uglovi i dalje se primjenjuju na
ove prozore.

Ova opcija isključuje DWM iscrtavanje okvira i nameće osnovni sistemski okvir. Stilovi kontrola i sadržaj koji
iscrtavaju aplikacije ostaju nepromijenjeni. Isključivanje opcije ili izlazak iz Piloxa vraća prethodno stanje
iscrtavanja okvira.

## Naslovne trake bez teme

Mijenja samo naslovne trake i okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.

## Izgled prozora

1. Sistemski
2. Naslovne trake bez teme
3. Zaglavlja Windows Basic
4. Zaglavlja Windows Standard
5. Zaglavlja Windows Classic

„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, „Zaglavlja Windows Standard“ i „Zaglavlja
Windows Classic“ mijenjaju samo naslovne trake i okvire, a ne unutrašnje kontrole prozora.

## Komandna linija

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompatibilnost

Funkcija zahtijeva Windows 11 i mijenja vanjske uglove prozora kojima upravlja DWM. Zaobljenja unutar
aplikacija ostaju pod njihovom kontrolom. Izvršne datoteke namijenjene su Windowsu Vista i novijem; na Visti
ova funkcija nema učinka, a izvršavanje nije provjereno. Isključite druge alate koji također mijenjaju uglove
prozora.

## Jezik

Pilox nudi 36 jezičkih varijanti. Odaberite jezik u postavkama; izbor se čuva za sljedeće pokretanje.
Prvi put koristi se jezik Windows interfejsa ili američki engleski. Ugrađena pomoć radi bez interneta.

## Izgradnja

Otvorite Pilox.slnx u Visual Studiju s alatima MSVC v145 za x86/x64 i Windows SDK 10.0.26100.0 ili koristite
naredbe ispod. Statički povezano izvršno okruženje ne zahtijeva posebnu instalaciju. Izlaz: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licenca

[MIT](../license.txt)

## Sakrij datoteke i mape čiji naziv počinje tačkom

Nazivi koji počinju tačkom (npr. .git) prijavljuju se kao skriveni u listama direktorija. Atributi na disku
ostaju nepromijenjeni. Izbor se čuva i početno je uključen. Nakon promjene osvježite mapu; prikaz skrivenih
datoteka i dalje otkriva ove stavke.

Važi za grafičke aplikacije koje prihvataju hook, uključujući Explorer. Konzole i zaštićeni procesi mogu biti
izuzeti.

## Kompaktna traka zadataka

Traka Windows 11 s dugmadima od 30 DIP i ikonama od 16 DIP. Prvo uključivanje preuzima odgovarajuće
simbole od Microsofta. Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.

**Koristi retro kontrolu jačine zvuka** (Kompaktna traka zadataka): `[x] Windows 7`; `[ ] Windows 10`.

Prozor napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon ručnog pokretanja. Ostaje skriven
kada Planer zadataka pokrene Pilox s /startup ili -startup. Ponovna upotreba sačuvanih datoteka ne prikazuje
prozor.

## Postavke

- **Prozori:** Alt+Tab u stilu Windowsa 10; Oštri uglovi prozora; Izgled prozora.
- **Traka zadataka:** Kompaktna traka zadataka; Koristi retro kontrolu jačine zvuka; Animiraj strelicu
  skrivenih ikona.
- **Meni Start:** Kompaktni meni Start; Isključi glatko pomicanje; Uvijek prikazuj klizače; Uvijek ponudi
  otvaranje lokacije datoteke; Ikona postavki.
- **Istraživač:** Imerzivni kontekstni meniji Windowsa 10; Sakrij datoteke i mape čiji naziv počinje tačkom;
  Sakrij naslov i ikonu Explorera.
- **Općenito:** Jezik programa; Čuvaj postavke u XML formatu; Pokreni uz Windows; Upozori na nesačuvane
  promjene; Uvezi XML…; Izvezi XML….

„Sačuvaj“ sprema odabir i zatvara prozor prije aktiviranja. „Primijeni“ sprema odabir i ostavlja prozor
otvorenim. Greške pri aktiviranju ne brišu spremljeni odabir.

U Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno podudaranje, a
Ctrl+P otvara štampanje. Windows 11 koristi novi sistemski dijalog za štampanje. Zatvaranje ovih obrazaca ne
zatvara Pilox.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nedostupne opcije: Oštri uglovi prozora; Traka zadataka;
Meni Start; Alt+Tab u stilu Windowsa 10; Imerzivni kontekstni meniji Windowsa 10. Dostupne opcije: Sakrij
datoteke i mape čiji naziv počinje tačkom; Sistemski; Naslovne trake bez teme; Zaglavlja Windows Basic;
Zaglavlja Windows Standard; Zaglavlja Windows Classic; Sakrij naslov i ikonu Explorera.

Odabrana kartica i stanje prozora čuvaju se u odabranom spremištu. Točkić miša iznad zaglavlja kartica koja ne
stanu pomjera zaglavlja bez promjene odabrane kartice.

## Čuvaj postavke u XML formatu

Automatska XML datoteka je %AppData%\FortSoft\Pilox\settings.xml. Nakon zapisivanja XML-a uklanja se ključ
HKCU\SOFTWARE\FortSoft\Pilox; čuvanje u registar uklanja automatsku XML datoteku.

Čuvanje i izvoz koriste UTF-8 s BOM-om. Uvoz prihvata XML s BOM-om ili bez njega.

## Upozori na nesačuvane promjene

Pri zatvaranju postavki s nesačuvanim promjenama postavlja se pitanje o čuvanju. Ovo upozorenje je
podrazumijevano uključeno i može se isključiti na kartici Općenito.

## Kompaktni meni Start

Prikazuje izvorni meni Start sistema Windows 10 nezavisno od trake zadataka. Isključivanje ili izlazak vraća
prethodni režim. Zahtijeva Windows 11 x64.

U kompaktnom meniju Start opcija „Isključi glatko pomicanje“ isključuje glatko pomicanje kotačićem miša;
ostavite je neoznačenu za izvorno pomicanje.

## Alt+Tab u stilu Windowsa 10

Nezavisni Alt+Tab prebacivač s pregledima prozora. Prvo uključivanje uvozi postavke prebacivača iz
ExplorerPatchera. Isključivanje vraća prethodni prebacivač.

## Imerzivni kontekstni meniji Windowsa 10

Imerzivni kontekstni meniji Windowsa 10 i skrivanje naslova i ikona prozora mapa odvojene su opcije u
Postavkama. Obje se čuvaju; skrivanje je početno isključeno. Njihova promjena ne mijenja režim trake zadataka.

## Uvijek prikazuj klizače

Početno uključeno. Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite
za korištenje postavke Windowsa. Primjena promjene ponovo učitava Start.

## Ikona postavki

Početno uključeno. Prikazuje izvorno dugme postavki u lijevoj koloni kompaktnog Starta. Otvara iste postavke
Windowsa kao Win+I.

# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · **Crnogorski** · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md)
· [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Izvorno prilagođavanje Windowsa.

## Upotreba

Pokrenite Pilox.exe. Pilox radi u oblasti obavještenja. Desnim klikom na njegovu ikonu otvara se meni.

Podešavanja · Pomoć · O programu · Izlaz

Opcije podrazumijevano uključene u Windowsu 11: Alt+Tab u stilu Windowsa 10; Oštri uglovi prozora; Kompaktna
traka zadataka; Kompaktni meni Start; Imerzivni kontekstni meniji Windowsa 10; Sakrij datoteke i fascikle čiji
naziv počinje tačkom. Izgled prozora: Sistemski.

## Podešavanja

- **Prozori:** Alt+Tab u stilu Windowsa 10; Oštri uglovi prozora; Izgled prozora.
- **Traka zadataka:** Kompaktna traka zadataka; Koristi retro kontrolu jačine zvuka; Animiraj strelicu
  skrivenih ikona.
- **Meni Start:** Kompaktni meni Start; Isključi glatko pomjeranje; Uvijek prikazuj klizače; Uvijek ponudi
  otvaranje lokacije datoteke; Ikona podešavanja.
- **Istraživač:** Imerzivni kontekstni meniji Windowsa 10; Sakrij datoteke i fascikle čiji naziv počinje
  tačkom; Sakrij naslov i ikonu Explorera.
- **Opšte:** Jezik programa; Čuvaj podešavanja u XML formatu; Pokreni uz Windows; Upozori na nesačuvane
  izmjene; Uvezi XML…; Izvezi XML…

**Sačuvaj:** Čuva izbor i zatvara prozor prije aktiviranja.

**Otkaži:** Odbacuje izmjene koje još nijesu primijenjene.

**Primijeni:** Čuva izbor i ostavlja prozor otvorenim.

Greške pri aktiviranju ne brišu sačuvani izbor.

Izabrana kartica i stanje prozora čuvaju se u izabranom skladištu. Točkić miša iznad zaglavlja kartica koja ne
stanu pomjera zaglavlja bez promjene izabrane kartice.

## Prozori

### Alt+Tab u stilu Windowsa 10

Nezavisni Alt+Tab prebacivač s pregledima prozora. Prvo uključivanje uvozi postavke prebacivača iz
ExplorerPatchera. Isključivanje vraća prethodni prebacivač.

### Oštri uglovi prozora

Pilox koristi javni DWM API i kuku za događaje prozora. Podešavanje koje aplikacija promijeni ponovo se
primjenjuje pri sljedećoj provjeri, svake sekunde. Promjene postoje samo u memoriji; Windows datoteke se ne
mijenjaju. Isključivanje vraća prethodna podešavanja pojedinih prozora. Nakon prinudnog završetka ponovo
otvorite pogođene aplikacije.

### Izgled prozora

1. Sistemski
2. Naslovne trake bez teme
3. Zaglavlja Windows Basic
4. Zaglavlja Windows Standard
5. Zaglavlja Windows Classic

„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, „Zaglavlja Windows Standard“ i „Zaglavlja
Windows Classic“ mijenjaju samo naslovne trake i okvire, a ne unutrašnje kontrole prozora.

### Zaglavlja Windows Basic

Windows Basic izuzima konzolne prozore (PowerShell i Command Prompt), Windows Terminal, UWP/WinUI prozore i
prozore bez standardnog naslova. Prozori fascikli Explorera ostaju izuzeti. Oštri uglovi i dalje se
primjenjuju na ove prozore.

Ova opcija isključuje DWM iscrtavanje okvira i nameće osnovni sistemski okvir. Stilovi kontrola i sadržaj koji
iscrtavaju aplikacije ostaju nepromijenjeni. Isključivanje opcije ili izlazak iz Piloxa vraća prethodno stanje
iscrtavanja okvira.

### Naslovne trake bez teme

Mijenja samo naslovne trake i okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.

## Traka zadataka

Traka Windows 11 s dugmadima od 30 DIP i ikonama od 16 DIP. Prvo uključivanje preuzima odgovarajuće
simbole od Microsofta. Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.

**Koristi retro kontrolu jačine zvuka** (Kompaktna traka zadataka): `[x] Windows 7`; `[ ] Windows 10`.

Prozor napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon ručnog pokretanja. Ostaje skriven
kada Planer zadataka pokrene Pilox s /startup ili -startup. Ponovna upotreba sačuvanih datoteka ne prikazuje
prozor.

Prozor prikazuje ukupni napredak preuzimanja i procijenjeno preostalo vrijeme. Puna traka napretka ostaje
nakratko vidljiva nakon završetka pripreme.

### Animiraj strelicu skrivenih ikona

Isključivanje ostavlja strelicu skrivenih ikona nepomičnom.

## Meni Start

Prikazuje izvorni meni Start sistema Windows 10 nezavisno od trake zadataka. Isključivanje ili izlazak vraća
prethodni režim. Zahtijeva Windows 11 x64.

U kompaktnom meniju Start opcija „Isključi glatko pomjeranje“ isključuje glatko pomjeranje točkićem miša;
ostavite je neoznačenu za izvorno pomjeranje.

### Uvijek prikazuj klizače

Podrazumijevano uključeno. Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem.
Isključite za korišćenje podešavanja Windowsa. Primjena promjene ponovo učitava Start.

### Uvijek ponudi otvaranje lokacije datoteke

Dodaje u meni aplikacije naredbu za otvaranje lokacije njene datoteke.

### Ikona podešavanja

Podrazumijevano uključeno. Prikazuje izvorno dugme podešavanja u lijevoj koloni kompaktnog Starta. Otvara ista
podešavanja Windowsa kao Win+I.

## Istraživač

Imerzivni kontekstni meniji Windowsa 10 i skrivanje naslova i ikona prozora fascikli odvojene su opcije u
Podešavanjima. Obje se čuvaju; skrivanje je podrazumijevano isključeno. Njihova promjena ne mijenja režim
trake zadataka.

### Sakrij datoteke i fascikle čiji naziv počinje tačkom

Nazivi koji počinju tačkom (npr. .git) prijavljuju se kao skriveni u listama direktorijuma. Atributi na disku
ostaju nepromijenjeni. Izbor se čuva i početno je uključen. Nakon promjene osvježite fasciklu; prikaz
skrivenih datoteka i dalje otkriva ove stavke.

Važi za grafičke aplikacije koje prihvataju hook, uključujući Explorer. Konzole i zaštićeni procesi mogu biti
izuzeti.

## Opšte

### Jezik programa

Pilox nudi 36 jezičkih varijanti. Izaberite jezik u podešavanjima; izbor se čuva za sljedeće pokretanje.
Prvi put koristi se jezik Windows interfejsa ili američki engleski. Ugrađena pomoć radi bez interneta.

### Čuvaj podešavanja u XML formatu

Kada je ova opcija uključena, podešavanja i položaji prozora čuvaju se u
%AppData%\FortSoft\Pilox\settings.xml. U suprotnom se čuvaju u registru Windowsa.

Po zapisivanju XML-a uklanja se ključ HKCU\SOFTWARE\FortSoft\Pilox; čuvanje u registru uklanja automatski XML.

Čuvanje i izvoz koriste UTF-8 s BOM-om. Uvoz prihvata XML s BOM-om ili bez njega.

Izvoz čuva kopiju podešavanja u izabranu XML datoteku. Uvoz učitava i čuva podešavanja iz XML datoteke.

### Pokreni uz Windows

Automatski pokreće Pilox nakon prijave u Windows.

### Upozori na nesačuvane izmjene

Pri zatvaranju podešavanja s nesačuvanim promjenama postavlja se pitanje o čuvanju. Ovo upozorenje je
podrazumijevano uključeno i može se isključiti na kartici Opšte.

## Pomoć

F1 — Pomoć.

U Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno poklapanje, a
Ctrl+P otvara štampanje. Windows 11 koristi novi sistemski dijalog za štampanje. Zatvaranje ovih obrazaca ne
zatvara Pilox.

Pretraga pamti do 30 izraza i njihove opcije tokom trenutne sesije.

## Kompatibilnost

Pilox je namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64.
Opcije koje nijesu primjenjive na sistem su sive i nedostupne.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nedostupne opcije: Oštri uglovi prozora; Traka zadataka;
Meni Start; Alt+Tab u stilu Windowsa 10; Imerzivni kontekstni meniji Windowsa 10. Dostupne opcije: Sakrij
datoteke i fascikle čiji naziv počinje tačkom; Sistemski; Naslovne trake bez teme; Zaglavlja Windows Basic;
Zaglavlja Windows Standard; Zaglavlja Windows Classic; Sakrij naslov i ikonu Explorera.

## Komandna linija

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Izgradnja

Otvorite Pilox.slnx u Visual Studiju s alatima MSVC v145 za x86/x64 i Windows SDK 10.0.26100.0 ili koristite
naredbe ispod. Statički povezano izvršno okruženje ne zahtijeva posebnu instalaciju. Izlaz: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licenca

[license.txt](../license.txt)

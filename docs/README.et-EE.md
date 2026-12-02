# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · **Eesti** · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Windowsi kohandamine Win32-rakendusega.

## Kasutamine

Käivitage Pilox.exe. Pilox töötab teavitusalal. Menüü avamiseks paremklõpsake selle ikoonil.

Sätted · Spikker · Teave · Välju

Windows 11-s vaikimisi lubatud valikud: Alt+Tab Windows 10 stiilis; Kandilised aknanurgad; Kompaktne
tegumiriba; Kompaktne Start-menüü; Windows 10 kaasahaaravad kontekstimenüüd; Peida punktiga algavad failid ja
kaustad. Akende kujundus: Süsteemne.

## Sätted

- **Aknad:** Alt+Tab Windows 10 stiilis; Kandilised aknanurgad; Akende kujundus.
- **Tegumiriba:** Kompaktne tegumiriba; Kasuta retrostiilis helitugevuse regulaatorit; Animeeri peidetud
  ikoonide noolt.
- **Menüü Start:** Kompaktne Start-menüü; Keela sujuv kerimine; Kuva kerimisribad alati; Paku alati faili
  asukoha avamist; Sätete ikoon.
- **Failihaldur:** Windows 10 kaasahaaravad kontekstimenüüd; Peida punktiga algavad failid ja kaustad; Peida
  Exploreri pealkiri ja ikoon.
- **Üldine:** Rakenduse keel; Salvesta sätted XML-vormingus; Käivita koos Windowsiga; Hoiata salvestamata
  muudatuste eest; Impordi XML…; Ekspordi XML…

**Salvesta:** Salvestab valikud ja sulgeb akna enne rakendamist.

**Loobu:** Loobub muudatustest, mida pole veel rakendatud.

**Rakenda:** Salvestab valikud ja jätab akna avatuks.

Rakendamisvead ei kustuta salvestatud valikuid.

Valitud vahekaart ja akende olek salvestatakse valitud salvestuskohta. Hiireratas üleulatuvate
vahekaardipäiste kohal kerib päiseid valitud vahekaarti muutmata.

## Aknad

### Alt+Tab Windows 10 stiilis

Sõltumatu Alt+Tab-aknavahetaja akende eelvaadetega. Esimesel sisselülitamisel imporditakse ExplorerPatcheri
aknavahetaja sätted. Väljalülitamine taastab eelmise aknavahetaja.

### Kandilised aknanurgad

Pilox kasutab avalikku DWM-i API-t ja aknasündmuste haaki. Rakenduse lähtestatud eelistus parandatakse
järgmisel, kord sekundis tehtaval kontrollil. Muudatused on ainult mälus; Windowsi faile ei muudeta.
Väljalülitamisel taastatakse iga muudetud akna varasem eelistus. Pärast sundsulgemist avage mõjutatud
rakendused uuesti.

### Akende kujundus

1. Süsteemne
2. Kujunduseta tiitliribad
3. Windows Basicu tiitliribad
4. Windows Standard tiitliribad
5. Windows Classic tiitliribad

Süsteemne taastab süsteemi aknaraami. Windows Basicu tiitliribad, Windows Standard tiitliribad ja Windows
Classic tiitliribad muudavad ainult tiitliribasid ja raame, mitte akende sisemisi juhtelemente.

### Windows Basicu tiitliribad

Windows Basic jätab välja konsooliaknad (PowerShell ja käsuviip), Windows Terminali, UWP/WinUI-aknad ja
standardse tiitliribata aknad. File Exploreri kaustaaknad jäävad välja. Teravad nurgad kehtivad endiselt ka
nende akende puhul.

Valik keelab DWM-i raamijoonistuse ja sunnib kasutama süsteemi põhiraami. Juhtelementide laadid ja rakenduste
joonistatud sisu ei muutu. Valiku keelamine või Piloxi sulgemine taastab raamide varasema joonistusoleku.

### Kujunduseta tiitliribad

Muudab ainult tiitliribasid ja aknaraame. Akende sisemised juhtelemendid jäävad muutmata.

## Tegumiriba

Windows 11 tegumiriba 30 DIP nuppude ja 16 DIP ikoonidega. Esmakordsel lubamisel laaditakse Microsoftilt
vastavad sümbolid. Keelamine või väljumine taastab algse paigutuse. Nõuab Windows 11 x64.

**Kasuta retrostiilis helitugevuse regulaatorit** (Kompaktne tegumiriba): `[x] Windows 7`; `[ ] Windows 10`.

Edenemisaken kuvatakse ainult vajalike failide allalaadimisel pärast käsitsi käivitamist. See jääb peidetuks,
kui Toiminguajasti käivitab Piloxi võtmega /startup või -startup. Salvestatud failide taaskasutamisel akent ei
kuvata.

Aken näitab allalaadimise üldist edenemist ja hinnangulist järelejäänud aega. Ettevalmistuse lõpus jääb täis
edenemisriba korraks nähtavale.

### Animeeri peidetud ikoonide noolt

Keelamisel jääb peidetud ikoonide nool liikumatuks.

## Menüü Start

Kuvab Windows 10 algse Start-menüü tegumiribast sõltumatult. Väljalülitamine või väljumine taastab eelmise
režiimi. Vajalik on Windows 11 x64.

Kompaktses Start-menüüs lülitab „Keela sujuv kerimine“ sujuva hiirerattaga kerimise välja; algse kerimise
säilitamiseks jätke ruut märkimata.

### Kuva kerimisribad alati

Vaikimisi sisse lülitatud. Kompaktses Start-menüüs jäävad vajalikud kerimisribad nähtavaks ka ilma hiirega
osutamata. Lülita välja, et järgida Windowsi sätet. Muudatuse rakendamine laadib Start-menüü uuesti.

### Paku alati faili asukoha avamist

Lisab rakenduse menüüsse käsu selle faili asukoha avamiseks.

### Sätete ikoon

Vaikimisi sisse lülitatud. Kuvab kompaktse Start-menüü vasakus veerus algse sätete nupu. See avab samad
Windowsi sätted nagu Win+I.

## Failihaldur

Windows 10 kaasahaaravad kontekstimenüüd ning kaustaakende pealkirjade ja ikoonide peitmine on seadetes eraldi
valikud. Mõlemad salvestatakse; peitmine on vaikimisi välja lülitatud. Nende muutmine ei vaheta tegumiriba
režiimi.

### Peida punktiga algavad failid ja kaustad

Punktiga algavad nimed (nt .git) kuvatakse kaustaloendis peidetuna. Kettal olevaid atribuute ei muudeta. Valik
salvestatakse ja on alguses sisse lülitatud. Pärast muutmist värskendage kausta; peidetud failide kuvamine
näitab ka neid üksusi.

Kehtib hooki lubavates graafilistes rakendustes, sealhulgas File Exploreris. Konsoolid ja kaitstud protsessid
võivad jääda välja.

## Üldine

### Rakenduse keel

Pilox pakub 36 keelevarianti. Valige keel sätetest; valik salvestatakse järgmiseks käivituseks. Algul
kasutatakse Windowsi kasutajaliidese keelt või USA inglise keelt. Sisseehitatud abi töötab
võrguühenduseta.

### Salvesta sätted XML-vormingus

Kui see valik on sisse lülitatud, salvestatakse sätted ja akende asukohad faili
%AppData%\FortSoft\Pilox\settings.xml. Muidu salvestatakse need Windowsi registrisse.

XML-i kirjutamine eemaldab võtme HKCU\SOFTWARE\FortSoft\Pilox; registrisse salvestamine eemaldab automaatse
XML-i.

Salvestamine ja eksport kasutavad BOM-iga UTF-8 kodeeringut. Import toetab XML-i nii BOM-iga kui ka ilma.

Eksport salvestab sätete koopia valitud XML-faili. Import laadib ja salvestab sätted XML-failist.

### Käivita koos Windowsiga

Käivitab Piloxi automaatselt Windowsi sisselogimisel.

### Hoiata salvestamata muudatuste eest

Salvestamata muudatustega sätete sulgemisel küsitakse, kas muudatused salvestada. Hoiatus on vaikimisi sisse
lülitatud ja selle saab vahekaardil Üldine välja lülitada.

## Spikker

F1 — Spikker.

Spikris ja teabeaknas avab Ctrl+F otsingu, F3 ja Shift+F3 leiavad järgmise ja eelmise vaste ning Ctrl+P avab
printimise. Windows 11 kasutab süsteemi uut printimisdialoogi. Nende akende sulgemine ei sulge Piloxit.

Otsing jätab praeguse seansi jooksul meelde kuni 30 avaldist ja nende otsinguvalikud.

## Ühilduvus

Pilox on mõeldud Windows 8, Windows Server 2012 ja uuemate jaoks. Mõni funktsioon nõuab Windows 11 x64.
Süsteemile sobimatud valikud on hallid ja keelatud.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — kättesaamatud valikud: Kandilised aknanurgad;
Tegumiriba; Menüü Start; Alt+Tab Windows 10 stiilis; Windows 10 kaasahaaravad kontekstimenüüd. Kättesaadavad
valikud: Peida punktiga algavad failid ja kaustad; Süsteemne; Kujunduseta tiitliribad; Windows Basicu
tiitliribad; Windows Standard tiitliribad; Windows Classic tiitliribad; Peida Exploreri pealkiri ja ikoon.

## Käsurida

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Koostamine

Avage Pilox.slnx Visual Studios koos MSVC v145 x86/x64 tööriistade ja Windows SDK 10.0.26100.0-ga või kasutage
allolevaid käske. Staatiliselt lingitud käituskeskkond ei vaja eraldi paigaldamist. Väljund:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Litsents

[license.txt](../license.txt)

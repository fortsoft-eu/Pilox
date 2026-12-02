# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · **Suomi** ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Windowsin natiivi mukautus.

## Käyttö

Käynnistä Pilox.exe. Pilox toimii ilmoitusalueella. Avaa valikko napsauttamalla kuvaketta hiiren oikealla
painikkeella.

Asetukset · Ohje · Tietoja · Lopeta

Windows 11: Alt+Tab Windows 10 -tyyliin; Suorakulmaiset ikkunankulmat; Tiivis tehtäväpalkki; Kompakti
Käynnistä-valikko; Windows 10:n immersiiviset pikavalikot; Piilota pisteellä alkavat tiedostot ja kansiot.
Ikkunoiden ulkoasu: Järjestelmä.

## Asetukset

- **Ikkunat:** Alt+Tab Windows 10 -tyyliin; Suorakulmaiset ikkunankulmat; Ikkunoiden ulkoasu.
- **Tehtäväpalkki:** Tiivis tehtäväpalkki; Käytä retrotyylistä äänenvoimakkuuden säädintä; Animoi
  piilotettujen kuvakkeiden nuoli.
- **Käynnistä-valikko:** Kompakti Käynnistä-valikko; Poista pehmeä vieritys käytöstä; Näytä vierityspalkit
  aina; Tarjoa aina tiedoston sijainnin avaaminen; Asetukset-kuvake.
- **Resurssienhallinta:** Windows 10:n immersiiviset pikavalikot; Piilota pisteellä alkavat tiedostot ja
  kansiot; Piilota Resurssienhallinnan nimi ja kuvake.
- **Yleiset:** Sovelluksen kieli; Tallenna asetukset XML-muodossa; Käynnistä Windowsin mukana; Varoita
  tallentamattomista muutoksista; Tuo XML…; Vie XML…

**Tallenna:** Tallentaa valinnat ja sulkee ikkunan ennen käyttöönottoa.

**Peruuta:** Hylkää muutokset, joita ei ole vielä otettu käyttöön.

**Käytä:** Tallentaa valinnat ja jättää ikkunan auki.

Käyttöönoton virheet eivät poista tallennettuja valintoja.

Valittu välilehti ja ikkunoiden tila tallennetaan valittuun tallennuspaikkaan. Hiiren rulla vierittää tilan
ylittäviä välilehtien otsakkeita muuttamatta valittua välilehteä.

## Ikkunat

### Alt+Tab Windows 10 -tyyliin

Erillinen Alt+Tab-ikkunanvaihtaja esikatselukuvilla. Ensimmäinen käyttöönotto tuo ExplorerPatcherin
ikkunanvaihtajan asetukset. Poistaminen käytöstä palauttaa edellisen ikkunanvaihtajan.

### Suorakulmaiset ikkunankulmat

Pilox käyttää julkista DWM-rajapintaa ja ikkunatapahtumien koukkua. Sovelluksen palauttama asetus korjataan
seuraavassa, sekunnin välein tehtävässä tarkistuksessa. Muutokset ovat vain muistissa; Windows-tiedostoja ei
muuteta. Käytöstä poistaminen palauttaa kunkin muutetun ikkunan aiemman asetuksen. Avaa sovellukset uudelleen
pakotetun lopetuksen jälkeen.

### Ikkunoiden ulkoasu

1. Järjestelmä
2. Otsikkopalkit ilman teemaa
3. Windows Basic -otsikot
4. Windows Standard -otsikot
5. Windows Classic -otsikot

Järjestelmä palauttaa järjestelmän kehyksen. Windows Basic -otsikot, Windows Standard -otsikot ja Windows
Classic -otsikot muuttavat vain otsikkopalkkeja ja kehyksiä, eivät ikkunoiden sisäisiä ohjausobjekteja.

### Windows Basic -otsikot

Windows Basic ohittaa konsoli-ikkunat (PowerShell ja komentokehote), Windows Terminalin, UWP/WinUI-ikkunat ja
ikkunat ilman tavallista otsikkopalkkia. Resurssienhallinnan kansioikkunat ohitetaan edelleen. Terävät kulmat
koskevat yhä myös näitä ikkunoita.

Asetus poistaa DWM:n kehysten piirtämisen käytöstä ja pakottaa järjestelmän peruskehyksen. Ohjausobjektien
tyylit ja sovellusten piirtämä sisältö eivät muutu. Asetuksen poistaminen käytöstä tai Piloxin sulkeminen
palauttaa aiemman kehysten piirtotilan.

### Otsikkopalkit ilman teemaa

Muuttaa vain otsikkopalkkeja ja ikkunoiden kehyksiä. Ikkunoiden sisäiset ohjaimet pysyvät ennallaan.

## Tehtäväpalkki

Windows 11:n tehtäväpalkki: 30 DIP:n painikkeet ja 16 DIP:n kuvakkeet. Ensimmäinen käyttöönotto lataa
vastaavat symbolit Microsoftilta. Poistaminen käytöstä tai sulkeminen palauttaa alkuperäisen asettelun.
Vaatii Windows 11 x64:n.

**Käytä retrotyylistä äänenvoimakkuuden säädintä** (Tiivis tehtäväpalkki): `[x] Windows 7`; `[ ] Windows 10`.

Edistymisikkuna näkyy vain tarvittavien tiedostojen lataamisen aikana manuaalisen käynnistyksen jälkeen. Se
pysyy piilossa, kun Tehtävien ajoitus käynnistää Piloxin valitsimella /startup tai -startup. Tallennettujen
tiedostojen käyttö ei avaa ikkunaa.

Ikkuna näyttää latauksen kokonaisedistymisen ja arvion jäljellä olevasta ajasta. Täysi edistymispalkki näkyy
hetken valmistelun päätyttyä.

### Animoi piilotettujen kuvakkeiden nuoli

Kun asetus on pois käytöstä, piilotettujen kuvakkeiden nuoli pysyy paikallaan.

## Käynnistä-valikko

Näyttää alkuperäisen Windows 10:n Käynnistä-valikon tehtäväpalkista riippumatta. Poistaminen käytöstä tai
lopettaminen palauttaa aiemman tilan. Vaatii Windows 11 x64:n.

Kompaktissa Käynnistä-valikossa ”Poista pehmeä vieritys käytöstä” poistaa hiiren rullan pehmeän vierityksen;
jätä valinta pois käytöstä säilyttääksesi alkuperäisen vierityksen.

### Näytä vierityspalkit aina

Oletuksena käytössä. Tiiviissä Käynnistä-valikossa tarvittavat vierityspalkit näkyvät ilman hiiren osoitusta.
Poista käytöstä, jos haluat noudattaa Windowsin asetusta. Muutoksen käyttäminen lataa Käynnistä-valikon
uudelleen.

### Tarjoa aina tiedoston sijainnin avaaminen

Lisää sovelluksen valikkoon komennon, joka avaa sen tiedoston sijainnin.

### Asetukset-kuvake

Oletuksena käytössä. Näyttää alkuperäisen Asetukset-painikkeen tiiviin Käynnistä-valikon vasemmassa
sarakkeessa. Se avaa samat Windowsin asetukset kuin Win+I.

## Resurssienhallinta

Windows 10:n immersiiviset pikavalikot ja kansioikkunoiden otsikoiden ja kuvakkeiden piilotus ovat erillisiä
asetuksia. Molemmat tallennetaan; piilotus on oletuksena pois käytöstä. Niiden muuttaminen ei vaihda
tehtäväpalkin tilaa.

### Piilota pisteellä alkavat tiedostot ja kansiot

Pisteellä alkavat nimet (kuten .git) ilmoitetaan hakemistoluetteloissa piilotetuiksi. Levyn määritteet eivät
muutu. Valinta tallennetaan ja on aluksi käytössä. Päivitä kansio vaihdon jälkeen; piilotettujen tiedostojen
näyttäminen näyttää nämäkin kohteet.

Koskee hookin hyväksyviä graafisia sovelluksia, myös Resurssienhallintaa. Konsolit ja suojatut prosessit
voivat jäädä ulkopuolelle.

## Yleiset

### Sovelluksen kieli

Piloxissa on 36 kielivaihtoehtoa. Valitse kieli asetuksista; valinta tallennetaan seuraavaa käynnistystä
varten. Aluksi käytetään Windowsin käyttöliittymän kieltä tai amerikanenglantia. Sisäinen ohje toimii
ilman verkkoyhteyttä.

### Tallenna asetukset XML-muodossa

Kun asetus on käytössä, asetukset ja ikkunoiden sijainnit tallennetaan tiedostoon
%AppData%\FortSoft\Pilox\settings.xml. Muussa tapauksessa ne tallennetaan Windowsin rekisteriin.

XML-tallennuksen jälkeen HKCU\SOFTWARE\FortSoft\Pilox poistetaan; rekisteriin tallentaminen poistaa
automaattisen XML-tiedoston.

Tallennus ja vienti käyttävät UTF-8-koodausta ja BOM-merkkiä. Tuonti hyväksyy XML:n BOM-merkillä tai ilman
sitä.

Vienti tallentaa asetusten kopion valitsemaasi XML-tiedostoon. Tuonti lataa ja tallentaa asetukset
XML-tiedostosta.

### Käynnistä Windowsin mukana

Käynnistää Piloxin automaattisesti, kun kirjaudut Windowsiin.

### Varoita tallentamattomista muutoksista

Asetusten sulkeminen tallentamattomien muutosten jälkeen kysyy, tallennetaanko muutokset. Varoitus on
oletuksena käytössä, ja sen voi poistaa käytöstä Yleiset-välilehdellä.

## Ohje

F1 — Ohje.

Ohje- ja Tietoja-ikkunoissa Ctrl+F avaa haun, F3 ja Vaihto+F3 etsivät seuraavan ja edellisen osuman ja Ctrl+P
avaa tulostuksen. Windows 11 käyttää järjestelmän uutta tulostusikkunaa. Näiden ikkunoiden sulkeminen ei sulje
Piloxia.

Haku muistaa enintään 30 lauseketta ja niiden hakuasetukset nykyisen istunnon ajan.

## Yhteensopivuus

Pilox on tarkoitettu Windows 8:lle, Windows Server 2012:lle ja uudemmille. Jotkin toiminnot vaativat Windows
11 x64:n. Järjestelmään soveltumattomat asetukset näkyvät harmaina eivätkä ole käytettävissä.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — asetukset, jotka eivät ole käytettävissä: Suorakulmaiset
ikkunankulmat; Tehtäväpalkki; Käynnistä-valikko; Alt+Tab Windows 10 -tyyliin; Windows 10:n immersiiviset
pikavalikot. Käytettävissä olevat asetukset: Piilota pisteellä alkavat tiedostot ja kansiot; Järjestelmä;
Otsikkopalkit ilman teemaa; Windows Basic -otsikot; Windows Standard -otsikot; Windows Classic -otsikot;
Piilota Resurssienhallinnan nimi ja kuvake.

## Komentorivi

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kääntäminen

Avaa Pilox.slnx Visual Studiossa, jossa on MSVC v145:n x86/x64-työkalut ja Windows SDK 10.0.26100.0, tai käytä
alla olevia komentoja. Staattisesti linkitetty ajonaikainen kirjasto ei vaadi erillistä asennusta. Tuloste:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Lisenssi

[license.txt](../license.txt)

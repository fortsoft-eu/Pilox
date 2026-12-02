# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · **Magyar** · [Malti](README.mt-MT.md) ·
[Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

A Windows natív testreszabása.

## Használat

Indítsa el a Pilox.exe fájlt. A Pilox az értesítési területen fut. A menü megnyitásához kattintson jobb
gombbal az ikonjára.

Beállítások · Súgó · Névjegy · Kilépés

A Windows 11 alatt alapértelmezés szerint engedélyezett beállítások: Alt+Tab a Windows 10 stílusában;
Szögletes ablaksarkok; Kompakt tálca; Kompakt Start menü; A Windows 10 immerzív helyi menüi; Ponttal kezdődő
fájlok és mappák elrejtése. Ablakok megjelenése: Rendszer szerinti.

## Beállítások

- **Ablakok:** Alt+Tab a Windows 10 stílusában; Szögletes ablaksarkok; Ablakok megjelenése.
- **Tálca:** Kompakt tálca; A retró hangerőszabályzó használata; Rejtett ikonok nyilának animálása.
- **Start menü:** Kompakt Start menü; Finom görgetés kikapcsolása; Görgetősávok állandó megjelenítése; Mindig
  legyen elérhető a fájl helyének megnyitása; Gépház ikon.
- **Fájlkezelő:** A Windows 10 immerzív helyi menüi; Ponttal kezdődő fájlok és mappák elrejtése; Intéző
  címének és ikonjának elrejtése.
- **Általános:** Alkalmazás nyelve; Beállítások mentése XML-formátumban; Indítás a Windowszal; Figyelmeztetés
  a nem mentett módosításokra; XML importálása…; XML exportálása…

**Mentés:** A(z) Mentés menti a beállításokat, és az alkalmazásuk előtt bezárja az ablakot.

**Mégse:** Elveti a még nem alkalmazott módosításokat.

**Alkalmaz:** A(z) Alkalmaz menti a beállításokat, és nyitva hagyja az ablakot.

Az alkalmazási hibák nem törlik a mentett beállításokat.

A kiválasztott lap és az ablakok állapota a kiválasztott tárolóba kerül. Az egérgörgő a nem látható lapfüleket
görgeti a kiválasztott lap megváltoztatása nélkül.

## Ablakok

### Alt+Tab a Windows 10 stílusában

Önálló Alt+Tab ablakváltó ablakelőnézetekkel. Első bekapcsolásakor importálja az ExplorerPatcher
ablakváltójának beállításait. Kikapcsoláskor visszaállítja az előző ablakváltót.

### Szögletes ablaksarkok

A Pilox a nyilvános DWM API-t és ablak-eseményfigyelő horgot használja. Az alkalmazás által visszaállított
beállítást a következő, másodpercenkénti ellenőrzés korrigálja. A módosítások csak a memóriában vannak; a
Windows fájljai nem változnak. Kikapcsoláskor visszaállnak az egyes ablakok korábbi beállításai. Kényszerített
leállítás után nyissa meg újra az érintett alkalmazásokat.

### Ablakok megjelenése

1. Rendszer szerinti
2. Téma nélküli címsorok
3. Windows Basic-címsorok
4. Windows Standard-címsorok
5. Windows Classic-címsorok

A(z) Rendszer szerinti visszaállítja a rendszer ablakkeretét. A(z) Windows Basic-címsorok, Windows
Standard-címsorok és Windows Classic-címsorok csak a címsorokat és kereteket módosítja, az ablakok belső
vezérlőelemeit nem.

### Windows Basic-címsorok

A Windows Basic kihagyja a konzolablakokat (PowerShell és Parancssor), a Windows Terminalt, az UWP/WinUI
ablakokat és a szabványos címsor nélküli ablakokat. A Fájlkezelő mappaablakai továbbra is kimaradnak. A
szögletes sarkok ezekre az ablakokra is érvényesek.

Ez a beállítás letiltja a DWM keretrajzolását, és a rendszer alapkeretét kényszeríti ki. A vezérlők stílusa és
az alkalmazások által rajzolt tartalom nem változik. A beállítás kikapcsolása vagy a Pilox bezárása
visszaállítja a keretrajzolás korábbi állapotát.

### Téma nélküli címsorok

Csak a címsorokat és az ablakkereteket módosítja. Az ablakok belső vezérlőelemei változatlanok maradnak.

## Tálca

Windows 11-tálca 30 DIP méretű gombokkal és 16 DIP méretű ikonokkal. Az első bekapcsolás letölti a
megfelelő szimbólumokat a Microsofttól. Kikapcsoláskor vagy kilépéskor visszaáll az eredeti elrendezés.
Windows 11 x64 szükséges.

**A retró hangerőszabályzó használata** (Kompakt tálca): `[x] Windows 7`; `[ ] Windows 10`.

A folyamatjelző ablak csak kézi indítás után, a szükséges fájlok letöltése közben jelenik meg. Rejtve marad,
ha a Feladatütemező /startup vagy -startup kapcsolóval indítja a Piloxot. A mentett fájlok újbóli
használatakor nem jelenik meg.

Az ablak a letöltés teljes előrehaladását és a becsült hátralévő időt mutatja. Az előkészítés befejezésekor a
teljes folyamatjelző rövid ideig még látható.

### Rejtett ikonok nyilának animálása

Kikapcsolva a rejtett ikonok nyila mozdulatlan marad.

## Start menü

A Windows 10 eredeti Start menüjét jeleníti meg a tálcától függetlenül. Kikapcsoláskor vagy kilépéskor
visszaáll az előző mód. Windows 11 x64 szükséges.

A kompakt Start menüben a „Finom görgetés kikapcsolása” letiltja az egérgörgő finom görgetését; az eredeti
görgetéshez hagyja üresen a jelölőnégyzetet.

### Görgetősávok állandó megjelenítése

Alapértelmezés szerint bekapcsolva. A kompakt Start szükséges görgetősávjai rámutatás nélkül is láthatók.
Kikapcsolva a Windows beállítása érvényes. A módosítás alkalmazása újratölti a Start menüt.

### Mindig legyen elérhető a fájl helyének megnyitása

A fájl helyének megnyitására szolgáló parancsot ad az alkalmazás menüjéhez.

### Gépház ikon

Alapértelmezés szerint bekapcsolva. Megjeleníti az eredeti Gépház gombot a kompakt Start menü bal oldali
oszlopában. Ugyanazt a Windows Gépházat nyitja meg, mint a Win+I.

## Fájlkezelő

A Windows 10 immerzív helyi menüi és a mappaablakok címének és ikonjának elrejtése külön beállítások.
Mindkettő mentődik; az elrejtés alapértelmezés szerint ki van kapcsolva. Módosításuk nem váltja át a tálca
módját.

### Ponttal kezdődő fájlok és mappák elrejtése

A ponttal kezdődő nevek (például .git) rejtettként jelennek meg a könyvtárlistákban. A lemezen tárolt
attribútumok nem változnak. A választás mentésre kerül, és kezdetben be van kapcsolva. Váltás után frissítse a
mappát; a rejtett fájlok megjelenítése ezeket az elemeket is láthatóvá teszi.

A hookot elfogadó grafikus alkalmazásokban működik, a Fájlkezelőben is. A konzolok és a védett folyamatok
kimaradhatnak.

## Általános

### Alkalmazás nyelve

A Pilox 36 nyelvi változatot kínál. Válasszon nyelvet a beállításokban; a választás a következő indításra
is megmarad. Kezdetben a Windows felületének nyelve vagy az amerikai angol használatos. A beépített súgó
internet nélkül is működik.

### Beállítások mentése XML-formátumban

Ha ez a beállítás engedélyezett, a beállítások és az ablakpozíciók a következő fájlba kerülnek:
%AppData%\FortSoft\Pilox\settings.xml. Ellenkező esetben a Windows beállításjegyzékébe kerülnek.

Az XML írása törli a HKCU\SOFTWARE\FortSoft\Pilox kulcsot; a beállításjegyzékbe mentés törli az automatikus
XML-t.

A mentés és az exportálás BOM-mal ellátott UTF-8-at használ. Az importálás BOM-mal és BOM nélkül is elfogad
XML-t.

Az exportálás a beállítások másolatát egy kiválasztott XML-fájlba menti. Az importálás XML-fájlból tölti be és
menti a beállításokat.

### Indítás a Windowszal

A Windowsba való bejelentkezéskor automatikusan elindítja a Piloxot.

### Figyelmeztetés a nem mentett módosításokra

A beállítások mentetlen módosításokkal történő bezárásakor a program rákérdez a mentésre. A figyelmeztetés
alapértelmezés szerint be van kapcsolva, és az Általános lapon kikapcsolható.

## Súgó

F1 — Súgó.

A Súgó és a Névjegy ablakban a Ctrl+F megnyitja a keresést, az F3 és a Shift+F3 a következő és előző találatra
lép, a Ctrl+P pedig megnyitja a nyomtatást. Windows 11-en az új rendszerbeli nyomtatási párbeszédablak jelenik
meg. Ezeknek az ablakoknak a bezárása nem állítja le a Piloxot.

A keresés az aktuális munkamenetben legfeljebb 30 kifejezést és azok keresési beállításait jegyzi meg.

## Kompatibilitás

A Pilox Windows 8, Windows Server 2012 és újabb rendszerekhez készült. Egyes funkciókhoz Windows 11 x64
szükséges. Az adott rendszeren nem használható beállítások szürkék és nem érhetők el.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nem elérhető beállítások: Szögletes ablaksarkok; Tálca;
Start menü; Alt+Tab a Windows 10 stílusában; A Windows 10 immerzív helyi menüi. Elérhető beállítások: Ponttal
kezdődő fájlok és mappák elrejtése; Rendszer szerinti; Téma nélküli címsorok; Windows Basic-címsorok; Windows
Standard-címsorok; Windows Classic-címsorok; Intéző címének és ikonjának elrejtése.

## Parancssor

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Fordítás

Nyissa meg a Pilox.slnx fájlt a Visual Studióban az MSVC v145 x86/x64 eszközökkel és a Windows SDK
10.0.26100.0
csomaggal, vagy használja az alábbi parancsokat. A statikusan csatolt futtatókörnyezet nem igényel külön
telepítést. Kimenet: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licenc

[license.txt](../license.txt)

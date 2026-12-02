# Pilox

**Čeština** · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Nativní úpravy prostředí Windows.

## Použití

Spusťte Pilox.exe. Pilox běží v oznamovací oblasti. Pravým tlačítkem na jeho ikonu otevřete nabídku.

Nastavení · Nápověda · O programu · Konec

Výchozí zapnuté volby ve Windows 11: Alt+Tab ve stylu Windows 10; Ostré rohy oken; Kompaktní hlavní panel;
Kompaktní nabídka Start; Pohlcující kontextové menu Windows 10; Skrýt soubory a složky začínající tečkou.
Vzhled oken: Systémový.

## Nastavení

- **Okna:** Alt+Tab ve stylu Windows 10; Ostré rohy oken; Vzhled oken.
- **Hlavní panel:** Kompaktní hlavní panel; Použít retro ovladač hlasitosti; Animovat šipku skrytých ikon.
- **Nabídka Start:** Kompaktní nabídka Start; Vypnout plynulé posouvání; Vždy zobrazovat posuvníky; Vždy
  nabízet otevření umístění souboru; Ikona Nastavení.
- **Průzkumník:** Pohlcující kontextové menu Windows 10; Skrýt soubory a složky začínající tečkou; Skrýt
  titulek a ikonu Průzkumníka.
- **Obecné:** Jazyk aplikace; Nastavení ukládat do XML; Spouštět s Windows; Upozornit na neuložené změny;
  Importovat XML…; Exportovat XML…

**Uložit:** Uloží volby a zavře okno před jejich aktivací.

**Zrušit:** Zahodí změny, které ještě nebyly použity.

**Použít:** Uloží volby a ponechá okno otevřené.

Selhání aktivace nemaže uložené volby.

Zvolená karta a stav oken se ukládají do vybraného úložiště. Kolečko nad přetečenými záhlavími karet posouvá
záhlaví bez změny vybrané karty.

## Okna

### Alt+Tab ve stylu Windows 10

Samostatný přepínač Alt+Tab ve stylu Windows 10. Při prvním zapnutí převezme nastavení přepínače z
ExplorerPatcheru. Vypnutí obnoví předchozí přepínač.

### Ostré rohy oken

Pilox používá veřejné API DWM a hook událostí oken. Nastavení změněné aplikací znovu uplatní nejpozději při
další sekundové kontrole. Změny jsou pouze v paměti, systémové soubory se neupravují. Při vypnutí se vrátí
předchozí preference jednotlivých oken. Po vynuceném ukončení znovu otevřete dotčené aplikace.

### Vzhled oken

1. Systémový
2. Záhlaví bez motivu
3. Záhlaví Windows Basic
4. Záhlaví Windows Standard
5. Záhlaví Windows Classic

„Systémový“ obnoví systémový rám. „Záhlaví Windows Basic“, „Záhlaví Windows Standard“ a „Záhlaví Windows
Classic“ mění pouze záhlaví a rám, nikoli vnitřní ovládací prvky.

### Záhlaví Windows Basic

Windows Basic vynechává konzolová okna (PowerShell a Příkazový řádek), Windows Terminal, okna UWP/WinUI a okna
bez standardního záhlaví. Okna složek Průzkumníka zůstávají vynechaná. Ostré rohy se na tato okna nadále
vztahují.

Vypíná vykreslování rámů přes DWM a vynucuje základní rám systému. Styly ovládacích prvků ani obsah kreslený
aplikací nemění. Vypnutí volby nebo ukončení Piloxu obnoví předchozí stav vykreslování rámů.

### Záhlaví bez motivu

Mění pouze záhlaví a rám okna. Vnitřní ovládací prvky zůstávají beze změny.

## Hlavní panel

Panel Windows 11 s tlačítky 30 DIP a ikonami 16 DIP. Při prvním zapnutí stáhne odpovídající symboly z
Microsoftu. Vypnutí nebo ukončení obnoví původní rozložení. Vyžaduje Windows 11 x64.

V Nastavení je pod volbou **Kompaktní hlavní panel** odsazená volba **Použít retro ovladač hlasitosti**.
Zaškrtnutá vybere původní ovladač Windows 7, nezaškrtnutá ovladač Windows 10. Volba se ukládá.

Okno průběhu se zobrazí jen při stahování potřebných souborů po ručním spuštění. Při spuštění z Plánovače úloh
s /startup nebo -startup je skryté. Použití uložených souborů okno nezobrazuje.

Okno zobrazuje celkový průběh stahování a odhad zbývajícího času. Po dokončení se krátce zobrazí plný
ukazatel.

### Animovat šipku skrytých ikon

Vypnutí ponechá šipku skrytých ikon bez animace.

## Nabídka Start

Zobrazí původní nabídku Windows 10 nezávisle na hlavním panelu. Vypnutí nebo Konec obnoví předchozí režim.
Vyžaduje Windows 11 x64.

V kompaktní nabídce Start volba „Vypnout plynulé posouvání“ vypíná plynulé rolování kolečkem; nezaškrtnutá
zachová původní rolování.

### Vždy zobrazovat posuvníky

Výchozí stav je zapnuto. V kompaktní nabídce Start zůstávají potřebné posuvníky viditelné bez najíždění myší.
Po vypnutí se řídí nastavením Windows. Použití této změny znovu načte nabídku Start.

### Vždy nabízet otevření umístění souboru

Přidá do nabídky aplikace příkaz pro otevření umístění jejího souboru.

### Ikona Nastavení

Ve výchozím stavu zapnuto. Zobrazuje původní tlačítko Nastavení v levém sloupci kompaktní nabídky Start.
Otevře stejné systémové Nastavení jako Win+I.

## Průzkumník

Pohlcující kontextové menu Windows 10 a skrývání titulku a ikony oken složek jsou samostatné volby v
Nastavení. Obě se ukládají; skrývání titulku a ikony je ve výchozím stavu vypnuté. Změna těchto voleb
nepřepíná hlavní panel.

### Skrýt soubory a složky začínající tečkou

Názvy začínající tečkou (např. .git) se ve výpisech hlásí jako skryté. Atributy na disku se nemění. Volba se
ukládá a je zpočátku zapnutá. Po přepnutí obnovte pohled složky; zobrazení skrytých souborů je dál zpřístupní.

Platí pro grafické aplikace, které přijímají hook, včetně Průzkumníku. Konzolové a chráněné procesy nemusí být
pokryté.

## Obecné

### Jazyk aplikace

Pilox nabízí 36 jazykových variant. Jazyk vyberete v Nastavení; volba se ukládá pro příští spuštění.
Poprvé se použije jazyk rozhraní Windows, případně americká angličtina. Nápověda je součástí programu a
funguje bez připojení k internetu.

### Nastavení ukládat do XML

Při zapnuté volbě se nastavení a polohy oken ukládají do %AppData%\FortSoft\Pilox\settings.xml. Při vypnuté
volbě se ukládají do registru Windows.

Po úspěšném zápisu XML se odstraní větev HKCU\SOFTWARE\FortSoft\Pilox; při ukládání do registru se automatické
XML odstraní.

Ukládání a export používají UTF-8 s BOM. Import přijímá XML s BOM i bez BOM.

Export uloží kopii nastavení do zvoleného souboru XML. Import načte a uloží nastavení ze souboru XML.

### Spouštět s Windows

Spustí Pilox automaticky po přihlášení do Windows.

### Upozornit na neuložené změny

Při zavírání nastavení s neuloženými změnami se zobrazí dotaz, zda změny uložit. Upozornění je ve výchozím
stavu zapnuté a lze ho vypnout na kartě Obecné.

## Nápověda

F1 — Nápověda.

V nápovědě a O programu otevře Ctrl+F hledání, F3 a Shift+F3 hledají další a předchozí shodu a Ctrl+P otevře
tisk. Windows 11 používá nový systémový tiskový dialog. Zavření těchto formulářů neukončí Pilox.

Hledání si během aktuálního spuštění pamatuje až 30 výrazů včetně voleb hledání.

## Kompatibilita

Pilox je určen pro Windows 8, Windows Server 2012 a novější. Některé funkce vyžadují Windows 11 x64. Volby
nepoužitelné v daném systému jsou zašedlé a neaktivní.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nedostupné volby: Ostré rohy oken; Hlavní panel; Nabídka
Start; Alt+Tab ve stylu Windows 10; Pohlcující kontextové menu Windows 10. Dostupné volby: Skrýt soubory a
složky začínající tečkou; Systémový; Záhlaví bez motivu; Záhlaví Windows Basic; Záhlaví Windows Standard;
Záhlaví Windows Classic; Skrýt titulek a ikonu Průzkumníka.

## Příkazový řádek

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Sestavení

Otevřete Pilox.slnx ve Visual Studiu s nástroji MSVC v145 pro x86/x64 a Windows SDK 10.0.26100.0 nebo použijte
níže uvedené příkazy. Staticky připojený runtime nevyžaduje další instalaci. Výstupem je Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licence

[license.txt](../license.txt)

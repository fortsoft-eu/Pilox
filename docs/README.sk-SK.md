# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · **Slovenčina** · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Natívne úpravy prostredia Windows.

## Použitie

Predvolene zapnuté voľby vo Windows 11: Alt+Tab v štýle Windows 10; Ostré rohy okien; Kompaktný panel úloh;
Kompaktná ponuka Štart; Pohlcujúce kontextové ponuky Windows 10; Skryť súbory a priečinky začínajúce bodkou.
Vzhľad okien: Systémový.

Pilox je určený pre Windows 8, Windows Server 2012 a novšie. Niektoré funkcie vyžadujú Windows 11 x64. Voľby
nepoužiteľné v danom systéme sú sivé a neaktívne.

Spustite Pilox.exe. Aplikácia beží v oblasti oznámení a nastaví ostré rohy existujúcim aj novým oknám.
Nastavenia · Pomoc · O programe · Koniec

Ostré rohy okien: Pilox používa verejné API DWM a hook udalostí okien. Nastavenie zmenené aplikáciou znova
uplatní pri najbližšej sekundovej kontrole. Zmeny sú iba v pamäti; systémové súbory sa neupravujú. Vypnutie
obnoví predchádzajúce preferencie jednotlivých okien. Po vynútenom ukončení znova otvorte dotknuté aplikácie.

## Záhlavia Windows Basic

Windows Basic vynecháva konzolové okná (PowerShell a Príkazový riadok), Windows Terminal, okná UWP/WinUI a
okná bez štandardného záhlavia. Okná priečinkov Prieskumníka zostávajú vynechané. Ostré rohy sa na tieto okná
naďalej vzťahujú.

Vypína vykresľovanie rámov cez DWM a vynucuje základný rám systému. Štýly ovládacích prvkov ani obsah kreslený
aplikáciou nemení. Vypnutie voľby alebo ukončenie Piloxu obnoví predchádzajúci stav vykresľovania rámov.

## Záhlavia bez motívu

Mení iba záhlavia a rámy okien. Vnútorné ovládacie prvky zostávajú bez zmeny.

## Vzhľad okien

1. Systémový
2. Záhlavia bez motívu
3. Záhlavia Windows Basic
4. Záhlavia Windows Standard
5. Záhlavia Windows Classic

„Systémový“ obnoví systémový rám. „Záhlavia Windows Basic“, „Záhlavia Windows Standard“ a „Záhlavia Windows
Classic“ menia iba záhlavia a rámy, nie vnútorné ovládacie prvky.

## Príkazový riadok

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompatibilita

Funkcia vyžaduje Windows 11 a mení vonkajšie rohy okien spravované DWM. Zaoblenie kreslené vnútri aplikácií
zostáva ich záležitosťou. Zostavenia cielia na Windows Vista a novší; na Viste funkcia nemá účinok a spustenie
tam nebolo overené. Vypnite iné nástroje, ktoré súčasne menia rohy okien.

## Jazyk

Pilox ponúka 36 jazykových variantov. Jazyk vyberiete v Nastaveniach; voľba sa uloží na ďalšie spustenie.
Prvýkrát sa použije jazyk rozhrania Windows alebo americká angličtina. Zabudovaný pomocník funguje bez
internetu.

## Zostavenie

Otvorte Pilox.slnx vo Visual Studiu s nástrojmi MSVC v145 pre x86/x64 a Windows SDK 10.0.26100.0 alebo použite
príkazy nižšie. Staticky pripojený runtime nevyžaduje ďalšiu inštaláciu. Výstup: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licencia

[MIT](../license.txt)

## Skryť súbory a priečinky začínajúce bodkou

Názvy začínajúce bodkou (napr. .git) sa vo výpisoch hlásia ako skryté. Atribúty na disku sa nemenia. Voľba sa
ukladá a je spočiatku zapnutá. Po prepnutí obnovte priečinok; zobrazenie skrytých súborov ich naďalej
sprístupní.

Platí pre grafické aplikácie prijímajúce hook vrátane Prieskumníka. Konzolové a chránené procesy nemusia byť
pokryté.

## Kompaktný panel úloh

Panel Windows 11 s tlačidlami 30 DIP a ikonami 16 DIP. Pri prvom zapnutí stiahne zodpovedajúce symboly od
Microsoftu. Vypnutie alebo ukončenie obnoví pôvodné rozloženie. Vyžaduje Windows 11 x64.

V Nastavení je pod voľbou **Kompaktný panel úloh** odsadená voľba **Použiť retro ovládač hlasitosti**.
Zaškrtnutá vyberie pôvodný ovládač Windows 7, nezaškrtnutá ovládač Windows 10. Voľba sa ukladá.

Okno priebehu sa zobrazí len pri sťahovaní potrebných súborov po ručnom spustení. Pri spustení z Plánovača
úloh s /startup alebo -startup zostáva skryté. Použitie uložených súborov okno nezobrazuje.

## Nastavenia

- **Okná:** Alt+Tab v štýle Windows 10; Ostré rohy okien; Vzhľad okien.
- **Panel úloh:** Kompaktný panel úloh; Použiť retro ovládač hlasitosti; Animovať šípku skrytých ikon.
- **Ponuka Štart:** Kompaktná ponuka Štart; Vypnúť plynulé posúvanie; Vždy zobrazovať posúvače; Vždy ponúkať
  otvorenie umiestnenia súboru; Ikona Nastavenia.
- **Prieskumník:** Pohlcujúce kontextové ponuky Windows 10; Skryť súbory a priečinky začínajúce bodkou; Skryť
  titulok a ikonu Prieskumníka.
- **Všeobecné:** Jazyk aplikácie; Nastavenia ukladať do XML; Spúšťať s Windows; Upozorniť na neuložené zmeny;
  Importovať XML…; Exportovať XML….

„Uložiť“ uloží voľby a zatvorí okno pred ich aktiváciou. „Použiť“ uloží voľby a ponechá okno otvorené.
Zlyhanie aktivácie nemaže uložené voľby.

V Pomoci a O programe otvorí Ctrl+F hľadanie, F3 a Shift+F3 hľadajú ďalšiu a predchádzajúcu zhodu a Ctrl+P
otvorí tlač. Windows 11 používa nový systémový tlačový dialóg. Zatvorenie týchto formulárov neukončí Pilox.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nedostupné voľby: Ostré rohy okien; Panel úloh; Ponuka
Štart; Alt+Tab v štýle Windows 10; Pohlcujúce kontextové ponuky Windows 10. Dostupné voľby: Skryť súbory a
priečinky začínajúce bodkou; Systémový; Záhlavia bez motívu; Záhlavia Windows Basic; Záhlavia Windows
Standard; Záhlavia Windows Classic; Skryť titulok a ikonu Prieskumníka.

Zvolená karta a stav okien sa ukladajú do vybraného úložiska. Koliesko nad pretekajúcimi záhlaviami kariet
posúva záhlavia bez zmeny vybranej karty.

## Nastavenia ukladať do XML

Automatické XML je %AppData%\FortSoft\Pilox\settings.xml; zápis XML odstráni HKCU\SOFTWARE\FortSoft\Pilox a
ukladanie do registra odstráni automatické XML.

Ukladanie a export používajú UTF-8 s BOM. Import prijíma XML s BOM aj bez BOM.

## Upozorniť na neuložené zmeny

Pri zatváraní nastavení s neuloženými zmenami sa zobrazí otázka, či sa majú uložiť. Upozornenie je predvolene
zapnuté a možno ho vypnúť na karte Všeobecné.

## Kompaktná ponuka Štart

Zobrazí pôvodnú ponuku Štart Windows 10 nezávisle od hlavného panela. Vypnutie alebo ukončenie obnoví
predchádzajúci režim. Vyžaduje Windows 11 x64.

V kompaktnej ponuke Štart voľba „Vypnúť plynulé posúvanie“ vypína plynulé posúvanie kolieskom; nezaškrtnutá
zachová pôvodné posúvanie.

## Alt+Tab v štýle Windows 10

Samostatný prepínač Alt+Tab v štýle Windows 10. Pri prvom zapnutí prevezme nastavenia prepínača z
ExplorerPatcheru. Vypnutie obnoví predchádzajúci prepínač.

## Pohlcujúce kontextové ponuky Windows 10

Pohlcujúce kontextové ponuky Windows 10 a skrývanie titulku a ikony okien priečinkov sú samostatné voľby v
Nastaveniach. Obe sa ukladajú; skrývanie je predvolene vypnuté. Zmena týchto volieb neprepína režim panela
úloh.

## Vždy zobrazovať posúvače

Predvolene zapnuté. V kompaktnej ponuke Štart zostávajú potrebné posúvače viditeľné bez prejdenia myšou. Po
vypnutí sa použije nastavenie Windows. Použitie tejto zmeny znovu načíta ponuku Štart.

## Ikona Nastavenia

Predvolene zapnuté. Zobrazuje pôvodné tlačidlo Nastavenia v ľavom stĺpci kompaktnej ponuky Štart. Otvorí
rovnaké systémové Nastavenia ako Win+I.

# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· **Lietuvių** · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) · [Malti](README.mt-MT.md) ·
[Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Savasis Windows pritaikymas.

## Naudojimas

Windows 11 pagal numatytąsias nuostatas įjungtos parinktys: Windows 10 stiliaus Alt+Tab; Statūs langų kampai;
Kompaktiška užduočių juosta; Kompaktiškas meniu Pradėti; Įtraukieji Windows 10 kontekstiniai meniu; Slėpti
tašku prasidedančius failus ir aplankus. Langų išvaizda: Sistemos.

„Pilox“ skirtas „Windows 8“, „Windows Server 2012“ ir naujesnėms versijoms. Kai kurioms funkcijoms reikia
„Windows 11 x64“. Sistemai netinkamos parinktys yra papilkintos ir nepasiekiamos.

Paleiskite Pilox.exe. Programa veikia pranešimų srityje ir esamų bei naujų langų kampus padaro stačius.
Parametrai · Žinynas · Apie · Išeiti

Statūs langų kampai: Pilox naudoja viešą DWM API ir langų įvykių gaudyklę. Programos iš naujo nustatyta
nuostata pataisoma per kitą patikrą, atliekamą kas sekundę. Pakeitimai yra tik atmintyje; Windows failai
nekeičiami. Išjungus atkuriamos ankstesnės pakeistų langų nuostatos. Po priverstinio uždarymo iš naujo
atverkite paveiktas programas.

## Windows Basic antraštės

Windows Basic praleidžia konsolės langus (PowerShell ir Komandų eilutę), Windows Terminal, UWP/WinUI langus ir
langus be įprastos antraštės. Failų naršyklės aplankų langai lieka neįtraukti. Aštrūs kampai ir toliau taikomi
šiems langams.

Ši parinktis išjungia DWM rėmelių piešimą ir priverstinai naudoja paprastą sistemos rėmelį. Valdiklių stiliai
ir programų piešiamas turinys nesikeičia. Išjungus parinktį arba uždarius Pilox atkuriama ankstesnė rėmelių
piešimo būsena.

## Antraštės be temos

Keičia tik antraščių juostas ir langų rėmelius. Vidiniai valdikliai lieka nepakeisti.

## Langų išvaizda

1. Sistemos
2. Antraštės be temos
3. Windows Basic antraštės
4. Windows Standard antraštės
5. Windows Classic antraštės

„Sistemos“ atkuria sistemos rėmelį. „Windows Basic antraštės“, „Windows Standard antraštės“ ir „Windows
Classic antraštės“ keičia tik pavadinimų juostas ir rėmelius, bet ne langų vidinius valdiklius.

## Komandų eilutė

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Suderinamumas

Funkcijai reikia Windows 11; ji keičia išorinius DWM valdomų langų kampus. Programų viduje piešiamus
apvalinimus ir toliau valdo pačios programos. Vykdomieji failai skirti Windows Vista ir naujesnėms sistemoms;
Vista ši funkcija neveikia, o paleidimas joje nepatikrintas. Išjunkite kitus įrankius, kurie taip pat keičia
langų kampus.

## Kalba

Pilox siūlo 36 kalbos variantus. Kalbą pasirinkite nuostatose; pasirinkimas išsaugomas kitam paleidimui.
Iš pradžių naudojama Windows sąsajos kalba arba JAV anglų kalba. Įtaisytasis žinynas veikia be interneto.

## Kompiliavimas

Atverkite Pilox.slnx programoje Visual Studio su MSVC v145 x86/x64 įrankiais ir Windows SDK 10.0.26100.0 arba
naudokite toliau pateiktas komandas. Statiškai susietai vykdymo aplinkai nereikia atskiro diegimo. Rezultatas:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licencija

[MIT](../license.txt)

## Slėpti tašku prasidedančius failus ir aplankus

Tašku prasidedantys vardai (pvz., .git) katalogų sąrašuose pateikiami kaip paslėpti. Atributai diske
nekeičiami. Pasirinkimas išsaugomas ir iš pradžių yra įjungtas. Pakeitę atnaujinkite aplanką; įjungus paslėptų
failų rodymą šie elementai vėl matomi.

Taikoma grafinėms programoms, kurios priima hook, įskaitant Failų naršyklę. Konsolės ir apsaugoti procesai
gali būti neįtraukti.

## Kompaktiška užduočių juosta

Windows 11 juosta su 30 DIP mygtukais ir 16 DIP piktogramomis. Pirmą kartą įjungus iš Microsoft
atsisiunčiami atitinkami simboliai. Išjungus ar užvėrus atkuriamas pradinis išdėstymas. Reikia Windows 11
x64.

**Naudoti retro stiliaus garsumo valdiklį** (Kompaktiška užduočių juosta): `[x] Windows 7`; `[ ] Windows 10`.

Eigos langas rodomas tik atsisiunčiant reikalingus failus po paleidimo rankiniu būdu. Jis lieka paslėptas, kai
Užduočių planuoklė paleidžia Pilox su /startup arba -startup. Naudojant išsaugotus failus langas nerodomas.

## Parametrai

- **Langai:** Windows 10 stiliaus Alt+Tab; Statūs langų kampai; Langų išvaizda.
- **Užduočių juosta:** Kompaktiška užduočių juosta; Naudoti retro stiliaus garsumo valdiklį; Animuoti paslėptų
  piktogramų rodyklę.
- **Pradžios meniu:** Kompaktiškas meniu Pradėti; Išjungti sklandų slinkimą; Visada rodyti slinkties juostas;
  Visada siūlyti atverti failo vietą; Parametrų piktograma.
- **Failų naršyklė:** Įtraukieji Windows 10 kontekstiniai meniu; Slėpti tašku prasidedančius failus ir
  aplankus; Slėpti naršyklės pavadinimą ir piktogramą.
- **Bendrosios:** Programos kalba; Įrašyti parametrus XML formatu; Paleisti kartu su Windows; Įspėti apie
  neįrašytus pakeitimus; Importuoti XML…; Eksportuoti XML….

„Įrašyti“ išsaugo pasirinkimus ir uždaro langą prieš juos pritaikant. „Taikyti“ išsaugo pasirinkimus ir
palieka langą atvertą. Pritaikymo klaidos neištrina išsaugotų pasirinkimų.

Žinyno ir informacijos apie programą languose Ctrl+F atveria paiešką, F3 ir Shift+F3 randa kitą ir ankstesnę
atitiktį, o Ctrl+P atveria spausdinimą. Windows 11 naudoja naują sistemos spausdinimo dialogą. Uždarius šiuos
langus, Pilox veikia toliau.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — neprieinamos parinktys: Statūs langų kampai; Užduočių
juosta; Pradžios meniu; Windows 10 stiliaus Alt+Tab; Įtraukieji Windows 10 kontekstiniai meniu. Prieinamos
parinktys: Slėpti tašku prasidedančius failus ir aplankus; Sistemos; Antraštės be temos; Windows Basic
antraštės; Windows Standard antraštės; Windows Classic antraštės; Slėpti naršyklės pavadinimą ir piktogramą.

Pasirinktas skirtukas ir langų būsena įrašomi pasirinktoje saugykloje. Pelės ratukas virš netelpančių skirtukų
antraščių jas slenka nekeisdamas pasirinkto skirtuko.

## Įrašyti parametrus XML formatu

Automatinis XML yra %AppData%\FortSoft\Pilox\settings.xml. Įrašius XML pašalinamas
HKCU\SOFTWARE\FortSoft\Pilox raktas; įrašymas į registrą pašalina automatinį XML.

Įrašymas ir eksportas naudoja UTF-8 su BOM. Importas priima XML su BOM arba be jo.

## Įspėti apie neįrašytus pakeitimus

Uždarant nuostatas su neįrašytais pakeitimais klausiama, ar juos įrašyti. Šis įspėjimas įjungtas pagal
numatytuosius nustatymus ir gali būti išjungtas skirtuke Bendrosios.

## Kompaktiškas meniu Pradėti

Rodo originalų Windows 10 meniu Pradėti nepriklausomai nuo užduočių juostos. Išjungus arba uždarius atkuriamas
ankstesnis režimas. Reikia Windows 11 x64.

Kompaktiškame meniu Pradėti parinktis „Išjungti sklandų slinkimą“ išjungia sklandų slinkimą pelės ratuku;
palikite ją nepažymėtą, kad išsaugotumėte pradinį slinkimą.

## Windows 10 stiliaus Alt+Tab

Nepriklausomas Alt+Tab langų perjungiklis su peržiūromis. Pirmą kartą įjungus importuojamos ExplorerPatcher
perjungiklio nuostatos. Išjungus atkuriamas ankstesnis perjungiklis.

## Įtraukieji Windows 10 kontekstiniai meniu

Įtraukieji Windows 10 kontekstiniai meniu ir aplankų langų pavadinimų bei piktogramų slėpimas yra atskiros
nuostatos. Abi išsaugomos; slėpimas pagal numatytąją nuostatą išjungtas. Jų keitimas neperjungia užduočių
juostos režimo.

## Visada rodyti slinkties juostas

Įjungta pagal numatytąją nuostatą. Kompaktiškame pradžios meniu reikalingos slinkties juostos matomos
neužvedus žymiklio. Išjunkite, kad būtų taikoma Windows nuostata. Pritaikius pakeitimą pradžios meniu
įkeliamas iš naujo.

## Parametrų piktograma

Įjungta pagal numatytąją nuostatą. Rodo originalų parametrų mygtuką kompaktiško pradžios meniu kairiajame
stulpelyje. Jis atveria tuos pačius Windows parametrus kaip Win+I.

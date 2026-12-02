# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · **Latviešu** · [Magyar](README.hu-HU.md) · [Malti](README.mt-MT.md) ·
[Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Windows pielāgošana ar Win32.

## Lietošana

Palaidiet Pilox.exe. Pilox darbojas paziņojumu apgabalā. Lai atvērtu izvēlni, ar peles labo pogu noklikšķiniet
uz tā ikonas.

Iestatījumi · Palīdzība · Par programmu · Iziet

Sistēmā Windows 11 pēc noklusējuma iespējotās opcijas: Alt+Tab Windows 10 stilā; Taisni logu stūri; Kompakta
uzdevumjosla; Kompakta sākuma izvēlne; Ieskaujošās Windows 10 kontekstizvēlnes; Slēpt failus un mapes, kuru
nosaukums sākas ar punktu. Logu izskats: Sistēmas.

## Iestatījumi

- **Logi:** Alt+Tab Windows 10 stilā; Taisni logu stūri; Logu izskats.
- **Uzdevumjosla:** Kompakta uzdevumjosla; Lietot retro stila skaļuma vadību; Animēt slēpto ikonu bultiņu.
- **Sākuma izvēlne:** Kompakta sākuma izvēlne; Atspējot vienmērīgu ritināšanu; Vienmēr rādīt ritjoslas;
  Vienmēr piedāvāt atvērt faila atrašanās vietu; Iestatījumu ikona.
- **Failu pārlūks:** Ieskaujošās Windows 10 kontekstizvēlnes; Slēpt failus un mapes, kuru nosaukums sākas ar
  punktu; Paslēpt Explorer virsrakstu un ikonu.
- **Vispārīgi:** Programmas valoda; Saglabāt iestatījumus XML formātā; Palaist kopā ar Windows; Brīdināt par
  nesaglabātām izmaiņām; Importēt XML…; Eksportēt XML…

**Saglabāt:** Saglabā izvēles un aizver logu pirms to lietošanas.

**Atcelt:** Atmet vēl nelietotās izmaiņas.

**Lietot:** Saglabā izvēles un atstāj logu atvērtu.

Lietošanas kļūdas neizdzēš saglabātās izvēles.

Atlasītā cilne un logu stāvoklis tiek saglabāti izvēlētajā krātuvē. Peles ritenītis virs cilņu virsrakstiem,
kas neietilpst, tos ritina, nemainot atlasīto cilni.

## Logi

### Alt+Tab Windows 10 stilā

Neatkarīgs Alt+Tab logu pārslēdzējs ar priekšskatījumiem. Pirmā ieslēgšana importē ExplorerPatcher pārslēdzēja
iestatījumus. Izslēgšana atjauno iepriekšējo pārslēdzēju.

### Taisni logu stūri

Pilox izmanto publisko DWM API un logu notikumu pārtveršanu. Programmas atiestatīta preference tiek izlabota
nākamajā pārbaudē, kas notiek katru sekundi. Izmaiņas ir tikai atmiņā; Windows faili netiek mainīti.
Izslēgšana atjauno katra mainītā loga iepriekšējo preferenci. Pēc piespiedu aizvēršanas atveriet skartās
programmas no jauna.

### Logu izskats

1. Sistēmas
2. Virsrakstjoslas bez dizaina
3. Windows Basic virsraksti
4. Windows Standard virsraksti
5. Windows Classic virsraksti

„Sistēmas“ atjauno sistēmas rāmi. „Windows Basic virsraksti“, „Windows Standard virsraksti“ un „Windows
Classic virsraksti“ maina tikai virsrakstjoslas un rāmjus, nevis logu iekšējās vadīklas.

### Windows Basic virsraksti

Windows Basic izlaiž konsoles logus (PowerShell un Komandu uzvedni), Windows Terminal, UWP/WinUI logus un
logus bez standarta virsrakstjoslas. Failu pārlūka mapju logi paliek izslēgti. Asie stūri joprojām attiecas
arī uz šiem logiem.

Šī opcija izslēdz DWM rāmju zīmēšanu un piespiež izmantot sistēmas pamata rāmi. Vadīklu stili un lietotņu
zīmētais saturs nemainās. Izslēdzot opciju vai aizverot Pilox, tiek atjaunots iepriekšējais rāmju zīmēšanas
stāvoklis.

### Virsrakstjoslas bez dizaina

Maina tikai virsrakstjoslas un logu rāmjus. Iekšējās vadīklas paliek nemainītas.

## Uzdevumjosla

Windows 11 josla ar 30 DIP pogām un 16 DIP ikonām. Pirmajā ieslēgšanas reizē tiek lejupielādēti
atbilstošie Microsoft simboli. Izslēgšana vai aizvēršana atjauno sākotnējo izkārtojumu. Nepieciešama
Windows 11 x64.

**Lietot retro stila skaļuma vadību** (Kompakta uzdevumjosla): `[x] Windows 7`; `[ ] Windows 10`.

Norises logs tiek rādīts tikai nepieciešamo failu lejupielādes laikā pēc manuālas palaišanas. Tas paliek
paslēpts, ja Uzdevumu plānotājs palaiž Pilox ar /startup vai -startup. Izmantojot saglabātos failus, logs
netiek rādīts.

Logā tiek parādīta kopējā lejupielādes norise un aptuvenais atlikušais laiks. Kad sagatavošana ir pabeigta,
pilnā norises josla vēl īsu brīdi ir redzama.

### Animēt slēpto ikonu bultiņu

Izslēdzot šo opciju, paslēpto ikonu bultiņa paliek nekustīga.

## Sākuma izvēlne

Parāda sākotnējo Windows 10 sākuma izvēlni neatkarīgi no uzdevumjoslas. Izslēdzot vai aizverot tiek atjaunots
iepriekšējais režīms. Nepieciešama Windows 11 x64.

Kompaktajā sākuma izvēlnē “Atspējot vienmērīgu ritināšanu” izslēdz vienmērīgu ritināšanu ar peles ritenīti;
atstājiet izvēles rūtiņu neatzīmētu, lai saglabātu sākotnējo ritināšanu.

### Vienmēr rādīt ritjoslas

Pēc noklusējuma ieslēgts. Kompaktajā Sākuma izvēlnē nepieciešamās ritjoslas paliek redzamas bez peles kursora
novietošanas virs tām. Izslēdziet, lai izmantotu Windows iestatījumu. Izmaiņu lietošana atkārtoti ielādē
Sākuma izvēlni.

### Vienmēr piedāvāt atvērt faila atrašanās vietu

Pievieno lietotnes izvēlnei komandu tās faila atrašanās vietas atvēršanai.

### Iestatījumu ikona

Pēc noklusējuma ieslēgta. Rāda sākotnējo iestatījumu pogu kompaktās Sākuma izvēlnes kreisajā kolonnā. Tā atver
tos pašus Windows iestatījumus kā Win+I.

## Failu pārlūks

Ieskaujošās Windows 10 kontekstizvēlnes un mapju logu virsrakstu un ikonu paslēpšana ir atsevišķas opcijas
iestatījumos. Abas tiek saglabātas; paslēpšana pēc noklusējuma ir izslēgta. To maiņa nepārslēdz uzdevumjoslas
režīmu.

### Slēpt failus un mapes, kuru nosaukums sākas ar punktu

Nosaukumi, kas sākas ar punktu (piemēram, .git), sarakstos tiek norādīti kā slēpti. Atribūti diskā nemainās.
Izvēle tiek saglabāta un sākotnēji ir ieslēgta. Pēc maiņas atsvaidziniet mapi; slēpto failu rādīšana joprojām
atklāj šos vienumus.

Darbojas grafiskās lietotnēs, kas pieņem hook, arī Failu pārlūkā. Konsoles un aizsargāti procesi var netikt
iekļauti.

## Vispārīgi

### Programmas valoda

Pilox piedāvā 36 valodu variantus. Izvēlieties valodu iestatījumos; tā tiks saglabāta nākamajai
palaišanai. Sākumā tiek izmantota Windows saskarnes valoda vai ASV angļu valoda. Iebūvētā palīdzība
darbojas bez interneta.

### Saglabāt iestatījumus XML formātā

Ja šī opcija ir ieslēgta, iestatījumi un logu novietojumi tiek saglabāti failā
%AppData%\FortSoft\Pilox\settings.xml. Pretējā gadījumā tie tiek saglabāti Windows reģistrā.

XML ierakstīšana noņem HKCU\SOFTWARE\FortSoft\Pilox atslēgu; saglabāšana reģistrā noņem automātisko XML.

Saglabāšana un eksportēšana izmanto UTF-8 ar BOM. Importēšana pieņem XML ar BOM vai bez tā.

Eksportēšana saglabā iestatījumu kopiju izvēlētā XML failā. Importēšana ielādē un saglabā iestatījumus no XML
faila.

### Palaist kopā ar Windows

Automātiski palaiž Pilox, piesakoties Windows.

### Brīdināt par nesaglabātām izmaiņām

Aizverot iestatījumus ar nesaglabātām izmaiņām, tiek jautāts, vai tās saglabāt. Šis brīdinājums pēc
noklusējuma ir ieslēgts, un to var izslēgt cilnē Vispārīgi.

## Palīdzība

F1 — Palīdzība.

Palīdzības un programmas informācijas logos Ctrl+F atver meklēšanu, F3 un Shift+F3 atrod nākamo un iepriekšējo
atbilstību, bet Ctrl+P atver drukāšanu. Windows 11 izmanto jauno sistēmas drukāšanas dialogu. Šo logu
aizvēršana neaizver Pilox.

Meklēšana pašreizējās sesijas laikā atceras līdz 30 izteiksmēm un to meklēšanas opcijām.

## Saderība

Pilox ir paredzēts Windows 8, Windows Server 2012 un jaunākām versijām. Dažām funkcijām nepieciešama Windows
11 x64. Sistēmai nepiemērotās opcijas ir pelēkotas un nav pieejamas.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nepieejamās opcijas: Taisni logu stūri; Uzdevumjosla;
Sākuma izvēlne; Alt+Tab Windows 10 stilā; Ieskaujošās Windows 10 kontekstizvēlnes. Pieejamās opcijas: Slēpt
failus un mapes, kuru nosaukums sākas ar punktu; Sistēmas; Virsrakstjoslas bez dizaina; Windows Basic
virsraksti; Windows Standard virsraksti; Windows Classic virsraksti; Paslēpt Explorer virsrakstu un ikonu.

## Komandrinda

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Kompilēšana

Atveriet Pilox.slnx programmā Visual Studio ar MSVC v145 x86/x64 rīkiem un Windows SDK 10.0.26100.0 vai
izmantojiet tālāk norādītās komandas. Statiski saistītajai izpildlaika videi nav nepieciešama atsevišķa
instalēšana. Rezultāts: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licence

[license.txt](../license.txt)

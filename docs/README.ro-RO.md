# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · **Română** · [Ελληνικά](README.el-GR.md) ·
[Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) · [Slovenščina](README.sl-SI.md) ·
[Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) · [Български](README.bg-BG.md) ·
[Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) · [Українська](README.uk-UA.md) ·
[Русский](README.ru-RU.md)

Personalizare nativă Windows.

## Utilizare

Porniți Pilox.exe. Pilox rulează în zona de notificare. Faceți clic dreapta pe pictograma sa pentru a deschide
meniul.

Setări · Ajutor · Despre · Ieșire

Opțiuni activate implicit în Windows 11: Alt+Tab în stilul Windows 10; Colțuri drepte ale ferestrelor; Bară de
activități compactă; Meniu Start compact; Meniuri contextuale imersive din Windows 10; Ascunde fișierele și
folderele care încep cu punct. Aspectul ferestrelor: Sistem.

## Setări

- **Ferestre:** Alt+Tab în stilul Windows 10; Colțuri drepte ale ferestrelor; Aspectul ferestrelor.
- **Bară de activități:** Bară de activități compactă; Folosește controlul retro al volumului; Animează
  săgeata pictogramelor ascunse.
- **Meniu Start:** Meniu Start compact; Dezactivează derularea lină; Afișează întotdeauna barele de defilare;
  Oferă întotdeauna deschiderea locației fișierului; Pictograma Setări.
- **Explorator:** Meniuri contextuale imersive din Windows 10; Ascunde fișierele și folderele care încep cu
  punct; Ascunde titlul și pictograma Explorer.
- **General:** Limba aplicației; Salvează setările în XML; Pornire odată cu Windows; Avertizează despre
  modificările nesalvate; Import XML…; Export XML…

**Salvare:** Salvează opțiunile și închide fereastra înainte de activare.

**Anulare:** Renunță la modificările care nu au fost încă aplicate.

**Se aplică:** Salvează opțiunile și păstrează fereastra deschisă.

Erorile de activare nu șterg opțiunile salvate.

Fila selectată și starea ferestrelor sunt salvate în spațiul de stocare ales. Rotița deasupra antetelor de
file care nu încap le derulează fără a schimba fila selectată.

## Ferestre

### Alt+Tab în stilul Windows 10

Comutator Alt+Tab independent cu previzualizări ale ferestrelor. Prima activare importă setările comutatorului
ExplorerPatcher. Dezactivarea restabilește comutatorul anterior.

### Colțuri drepte ale ferestrelor

Pilox utilizează API-ul public DWM și un hook pentru evenimentele ferestrelor. O preferință resetată de o
aplicație este corectată la următoarea verificare, efectuată la fiecare secundă. Modificările există doar în
memorie; fișierele Windows nu sunt modificate. Dezactivarea restabilește preferințele anterioare ale fiecărei
ferestre modificate. După oprirea forțată, redeschideți aplicațiile afectate.

### Aspectul ferestrelor

1. Sistem
2. Bare de titlu fără temă
3. Titluri Windows Basic
4. Titluri Windows Standard
5. Titluri Windows Classic

Sistem restabilește cadrul sistemului. Titluri Windows Basic, Titluri Windows Standard și Titluri Windows
Classic modifică numai barele de titlu și cadrele, fără a modifica elementele de control din interiorul
ferestrelor.

### Titluri Windows Basic

Windows Basic omite ferestrele de consolă (PowerShell și Linie de comandă), Windows Terminal, ferestrele
UWP/WinUI și ferestrele fără titlu standard. Ferestrele de foldere Explorer rămân excluse. Colțurile drepte se
aplică în continuare acestor ferestre.

Opțiunea dezactivează desenarea ramelor prin DWM și impune rama de bază a sistemului. Stilurile controalelor
și conținutul desenat de aplicații rămân neschimbate. Dezactivarea opțiunii sau închiderea Pilox restabilește
starea anterioară de desenare a ramelor.

### Bare de titlu fără temă

Modifică doar barele de titlu și cadrele ferestrelor. Controalele interioare rămân neschimbate.

## Bară de activități

Bară Windows 11 cu butoane de 30 DIP și pictograme de 16 DIP. Prima activare descarcă simbolurile
corespunzătoare de la Microsoft. Dezactivarea sau închiderea restabilește aspectul inițial. Necesită
Windows 11 x64.

**Folosește controlul retro al volumului** (Bară de activități compactă): `[x] Windows 7`; `[ ] Windows 10`.

Fereastra de progres apare doar la descărcarea fișierelor necesare după o pornire manuală. Rămâne ascunsă când
Planificatorul de activități pornește Pilox cu /startup sau -startup. Reutilizarea fișierelor salvate nu
afișează fereastra.

Fereastra arată progresul total al descărcării și timpul rămas estimat. Bara completă rămâne vizibilă pentru
scurt timp după terminarea pregătirii.

### Animează săgeata pictogramelor ascunse

Dezactivarea lasă nemișcată săgeata pictogramelor ascunse.

## Meniu Start

Afișează meniul Start original din Windows 10 independent de bara de activități. Dezactivarea sau închiderea
restabilește modul anterior. Necesită Windows 11 x64.

În meniul Start compact, „Dezactivează derularea lină” oprește derularea lină cu rotița mouse-ului; lăsați
caseta debifată pentru a păstra derularea inițială.

### Afișează întotdeauna barele de defilare

Activat implicit. În Start compact, barele necesare rămân vizibile fără a trece indicatorul peste ele.
Dezactivați pentru a urma setarea Windows. Aplicarea modificării reîncarcă Start.

### Oferă întotdeauna deschiderea locației fișierului

Adaugă în meniul unei aplicații o comandă pentru a deschide locația fișierului său.

### Pictograma Setări

Activată implicit. Afișează butonul Setări original în coloana din stânga a meniului Start compact. Deschide
aceleași Setări Windows ca Win+I.

## Explorator

Meniuri contextuale imersive din Windows 10 și ascunderea titlului și pictogramei ferestrelor de foldere sunt
opțiuni separate în Setări. Ambele se salvează; ascunderea este dezactivată implicit. Modificarea lor nu
schimbă modul barei de activități.

### Ascunde fișierele și folderele care încep cu punct

Numele care încep cu punct (precum .git) sunt raportate ca ascunse în listele de directoare. Atributele de pe
disc nu se schimbă. Alegerea se salvează și este inițial activată. Reîmprospătați folderul după schimbare;
afișarea fișierelor ascunse dezvăluie în continuare aceste elemente.

Se aplică aplicațiilor grafice care acceptă hook, inclusiv Explorer. Consolele și procesele protejate pot fi
excluse.

## General

### Limba aplicației

Pilox oferă 36 de variante lingvistice. Alegeți limba din setări; selecția este salvată pentru următoarea
pornire. Inițial se folosește limba interfeței Windows sau engleza americană. Ajutorul integrat
funcționează fără internet.

### Salvează setările în XML

Când această opțiune este activată, setările și pozițiile ferestrelor sunt salvate în
%AppData%\FortSoft\Pilox\settings.xml. În caz contrar, sunt salvate în registrul Windows.

Scrierea XML elimină cheia HKCU\SOFTWARE\FortSoft\Pilox; stocarea în registry elimină XML-ul automat.

Salvarea și exportul folosesc UTF-8 cu BOM. Importul acceptă XML cu sau fără BOM.

Exportul salvează o copie a setărilor într-un fișier XML ales. Importul încarcă și salvează setările dintr-un
fișier XML.

### Pornire odată cu Windows

Pornește Pilox automat la conectarea în Windows.

### Avertizează despre modificările nesalvate

La închiderea setărilor cu modificări nesalvate se solicită salvarea acestora. Avertismentul este activat
implicit și poate fi dezactivat în fila General.

## Ajutor

F1 — Ajutor.

În Ajutor și Despre, Ctrl+F deschide căutarea, F3 și Shift+F3 găsesc potrivirea următoare și anterioară, iar
Ctrl+P deschide imprimarea. Windows 11 utilizează noul dialog de imprimare al sistemului. Închiderea acestor
formulare nu închide Pilox.

Căutarea reține până la 30 de expresii și opțiunile lor de căutare pentru sesiunea curentă.

## Compatibilitate

Pilox este destinat sistemelor Windows 8, Windows Server 2012 și versiunilor ulterioare. Unele funcții
necesită Windows 11 x64. Opțiunile neaplicabile sistemului sunt estompate și indisponibile.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — opțiuni indisponibile: Colțuri drepte ale ferestrelor;
Bară de activități; Meniu Start; Alt+Tab în stilul Windows 10; Meniuri contextuale imersive din Windows 10.
Opțiuni disponibile: Ascunde fișierele și folderele care încep cu punct; Sistem; Bare de titlu fără temă;
Titluri Windows Basic; Titluri Windows Standard; Titluri Windows Classic; Ascunde titlul și pictograma
Explorer.

## Linie de comandă

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compilare

Deschideți Pilox.slnx în Visual Studio cu instrumentele MSVC v145 x86/x64 și Windows SDK 10.0.26100.0 sau
utilizați comenzile de mai jos. Mediul de execuție legat static nu necesită instalare separată. Rezultat:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licență

[license.txt](../license.txt)

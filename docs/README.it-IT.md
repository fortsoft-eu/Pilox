# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · **Italiano** · [Português](README.pt-PT.md) · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Personalizzazione nativa di Windows.

## Uso

Avviare Pilox.exe. Pilox viene eseguito nell’area di notifica. Fare clic con il pulsante destro sulla sua
icona per aprire il menu.

Impostazioni · Guida · Informazioni · Esci

Opzioni abilitate per impostazione predefinita in Windows 11: Alt+Tab nello stile di Windows 10; Angoli delle
finestre squadrati; Barra delle applicazioni compatta; Menu Start compatto; Menu contestuali immersivi di
Windows 10; Nascondi file e cartelle che iniziano con un punto. Aspetto delle finestre: Sistema.

## Impostazioni

- **Finestre:** Alt+Tab nello stile di Windows 10; Angoli delle finestre squadrati; Aspetto delle finestre.
- **Barra delle applicazioni:** Barra delle applicazioni compatta; Usa il controllo del volume retrò; Anima la
  freccia delle icone nascoste.
- **Menu Start:** Menu Start compatto; Disattiva lo scorrimento fluido; Mostra sempre le barre di scorrimento;
  Offri sempre l’apertura del percorso del file; Icona Impostazioni.
- **Esplora file:** Menu contestuali immersivi di Windows 10; Nascondi file e cartelle che iniziano con un
  punto; Nascondi titolo e icona di Esplora file.
- **Generale:** Lingua applicazione; Salva le impostazioni in XML; Avvia con Windows; Avvisa in caso di
  modifiche non salvate; Importa XML…; Esporta XML…

**Salva:** Salva le scelte e chiude la finestra prima dell’attivazione.

**Annulla:** Annulla le modifiche non ancora applicate.

**Applica:** Salva le scelte e lascia aperta la finestra.

Gli errori di attivazione non eliminano le scelte salvate.

La scheda selezionata e lo stato delle finestre vengono salvati nell’archivio scelto. La rotellina sulle
intestazioni delle schede che non rientrano le scorre senza cambiare la scheda selezionata.

## Finestre

### Alt+Tab nello stile di Windows 10

Selettore Alt+Tab indipendente con anteprime delle finestre. La prima attivazione importa le impostazioni del
selettore di ExplorerPatcher. Disattivandolo si ripristina il selettore precedente.

### Angoli delle finestre squadrati

Pilox utilizza l’API pubblica DWM e un hook degli eventi delle finestre. Se un’applicazione reimposta la
propria preferenza, questa viene corretta al successivo controllo, eseguito ogni secondo. Le modifiche
esistono solo in memoria; i file di Windows non vengono modificati. La disattivazione ripristina le preferenze
precedenti. Dopo un arresto forzato, riaprire le applicazioni interessate.

### Aspetto delle finestre

1. Sistema
2. Barre del titolo senza tema
3. Titoli Windows Basic
4. Titoli Windows Standard
5. Titoli Windows Classic

«Sistema» ripristina la cornice di sistema. «Titoli Windows Basic», «Titoli Windows Standard» e «Titoli
Windows Classic» cambiano solo barre del titolo e cornici, senza modificare i controlli interni.

### Titoli Windows Basic

Windows Basic esclude console (PowerShell e Prompt dei comandi), Windows Terminal, finestre UWP/WinUI e
finestre senza titolo standard. Le finestre delle cartelle di Esplora file restano escluse. Gli angoli retti
continuano ad applicarsi anche a queste finestre.

Questa opzione disattiva il rendering delle cornici tramite DWM e impone la cornice di base del sistema. Gli
stili dei controlli e il contenuto disegnato dalle applicazioni non cambiano. Disattivare l’opzione o uscire
da Pilox ripristina lo stato di rendering precedente.

### Barre del titolo senza tema

Modifica solo le barre del titolo e le cornici delle finestre. I controlli interni restano invariati.

## Barra delle applicazioni

Barra di Windows 11 con pulsanti da 30 DIP e icone da 16 DIP. Alla prima attivazione scarica i simboli
corrispondenti da Microsoft. La disattivazione o la chiusura ripristina la disposizione originale.
Richiede Windows 11 x64.

**Usa il controllo del volume retrò** (Barra delle applicazioni compatta): `[x] Windows 7`; `[ ] Windows
10`.

La finestra di avanzamento appare solo durante il download dei file necessari dopo un avvio manuale. Rimane
nascosta quando Utilità di pianificazione avvia Pilox con /startup o -startup. Il riutilizzo dei file salvati
non mostra la finestra.

La finestra mostra l’avanzamento complessivo del download e una stima del tempo rimanente. Al termine della
preparazione, la barra completa rimane visibile per un breve intervallo.

### Anima la freccia delle icone nascoste

Disattivando l’opzione, la freccia delle icone nascoste rimane ferma.

## Menu Start

Mostra il menu Start originale di Windows 10 indipendentemente dalla barra delle applicazioni. Disattivandolo
o uscendo si ripristina la modalità precedente. Richiede Windows 11 x64.

Nel menu Start compatto, «Disattiva lo scorrimento fluido» disattiva lo scorrimento fluido con la rotellina;
lascia la casella deselezionata per mantenere lo scorrimento originale.

### Mostra sempre le barre di scorrimento

Attivo per impostazione predefinita. In Start compatto, le barre necessarie restano visibili senza passare il
puntatore. Disattivare per seguire l’impostazione di Windows. Applicando questa modifica, Start viene
ricaricato.

### Offri sempre l’apertura del percorso del file

Aggiunge al menu di un’applicazione un comando per aprire il percorso del relativo file.

### Icona Impostazioni

Attiva per impostazione predefinita. Mostra il pulsante Impostazioni originale nella colonna sinistra di Start
compatto. Apre le stesse Impostazioni di Windows di Win+I.

## Esplora file

Menu contestuali immersivi di Windows 10 e la possibilità di nascondere titolo e icona delle finestre delle
cartelle sono opzioni separate nelle impostazioni. Entrambe vengono salvate; titolo e icona restano visibili
per impostazione predefinita. Modificarle non cambia la modalità della barra delle applicazioni.

### Nascondi file e cartelle che iniziano con un punto

I nomi che iniziano con un punto (come .git) risultano nascosti negli elenchi. Gli attributi sul disco non
cambiano. La scelta viene salvata ed è inizialmente attivata. Aggiornare la cartella dopo la modifica; la
visualizzazione dei file nascosti rivela questi elementi.

Si applica alle applicazioni grafiche che accettano il hook, incluso Esplora file. Console e processi protetti
possono essere esclusi.

## Generale

### Lingua applicazione

Pilox offre 36 varianti linguistiche. Scegliere la lingua nelle impostazioni; la scelta viene salvata per
il prossimo avvio. La lingua iniziale segue l’interfaccia di Windows, altrimenti viene usato l’inglese
americano. La guida integrata funziona senza connessione.

### Salva le impostazioni in XML

Se l’opzione è attiva, le impostazioni e le posizioni delle finestre vengono salvate in
%AppData%\FortSoft\Pilox\settings.xml. Altrimenti vengono salvate nel Registro di sistema di Windows.

scriverlo rimuove HKCU\SOFTWARE\FortSoft\Pilox, mentre il registro rimuove l’XML automatico.

Il salvataggio e l’esportazione usano UTF-8 con BOM. L’importazione accetta XML con o senza BOM.

L’esportazione salva una copia delle impostazioni in un file XML scelto. L’importazione carica e salva le
impostazioni da un file XML.

### Avvia con Windows

Avvia Pilox automaticamente all’accesso a Windows.

### Avvisa in caso di modifiche non salvate

Chiudendo le impostazioni con modifiche non salvate viene chiesto se salvarle. L’avviso è attivo per
impostazione predefinita e può essere disattivato nella scheda Generale.

## Guida

F1 — Guida.

In Guida e Informazioni, Ctrl+F apre la ricerca, F3 e Maiusc+F3 cercano la corrispondenza successiva e
precedente, e Ctrl+P apre la stampa. Windows 11 usa la nuova finestra di stampa di sistema. Chiudere questi
moduli lascia Pilox in esecuzione.

La ricerca memorizza fino a 30 espressioni e le relative opzioni per la sessione corrente.

## Compatibilità

Pilox è destinato a Windows 8, Windows Server 2012 e versioni successive. Alcune funzioni richiedono Windows
11 x64. Le opzioni non applicabili al sistema sono disattivate e visualizzate in grigio.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — opzioni non disponibili: Angoli delle finestre
squadrati; Barra delle applicazioni; Menu Start; Alt+Tab nello stile di Windows 10; Menu contestuali immersivi
di Windows 10. Opzioni disponibili: Nascondi file e cartelle che iniziano con un punto; Sistema; Barre del
titolo senza tema; Titoli Windows Basic; Titoli Windows Standard; Titoli Windows Classic; Nascondi titolo e
icona di Esplora file.

## Riga di comando

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Compilazione

Aprire Pilox.slnx in Visual Studio con gli strumenti MSVC v145 x86/x64 e Windows SDK 10.0.26100.0 oppure usare
i
comandi seguenti. Il runtime collegato staticamente non richiede installazioni aggiuntive. Output:
Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licenza

[license.txt](../license.txt)

# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · **Deutsch** · [Français](README.fr-FR.md) · [Español](README.es-ES.md) ·
[Italiano](README.it-IT.md) · [Português](README.pt-PT.md) · [Polski](README.pl-PL.md) ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Native Anpassung von Windows.

## Verwendung

Starten Sie Pilox.exe. Pilox läuft im Infobereich. Ein Rechtsklick auf das Symbol öffnet das Menü.

Einstellungen · Hilfe · Info · Beenden

Unter Windows 11 standardmäßig aktivierte Optionen: Alt+Tab im Stil von Windows 10; Eckige Fenster; Kompakte
Taskleiste; Kompaktes Startmenü; Immersive Windows-10-Kontextmenüs; Dateien und Ordner mit führendem Punkt
ausblenden. Fensterdarstellung: Systemstandard.

## Einstellungen

- **Fenster:** Alt+Tab im Stil von Windows 10; Eckige Fenster; Fensterdarstellung.
- **Taskleiste:** Kompakte Taskleiste; Retro-Lautstärkeregelung verwenden; Pfeil für ausgeblendete Symbole
  animieren.
- **Startmenü:** Kompaktes Startmenü; Flüssiges Scrollen deaktivieren; Bildlaufleisten immer anzeigen;
  Dateispeicherort öffnen immer anbieten; Einstellungssymbol.
- **Explorer:** Immersive Windows-10-Kontextmenüs; Dateien und Ordner mit führendem Punkt ausblenden;
  Explorer-Titel und -Symbol ausblenden.
- **Allgemein:** Anwendungssprache; Einstellungen in XML speichern; Mit Windows starten; Vor ungespeicherten
  Änderungen warnen; XML importieren…; XML exportieren…

**Speichern:** Speichert die Auswahl und schließt das Fenster vor der Aktivierung.

**Abbrechen:** Verwirft noch nicht angewendete Änderungen.

**Übernehmen:** Speichert die Auswahl und lässt das Fenster geöffnet.

Aktivierungsfehler löschen keine gespeicherte Auswahl.

Die gewählte Registerkarte und der Fensterzustand werden im gewählten Speicher gespeichert. Das Mausrad über
überlaufenden Registerköpfen verschiebt die Köpfe, ohne die gewählte Registerkarte zu ändern.

## Fenster

### Alt+Tab im Stil von Windows 10

Unabhängiger Alt+Tab-Fensterwechsler mit Vorschauen. Beim ersten Einschalten werden die Einstellungen von
ExplorerPatcher übernommen. Ausschalten stellt den vorherigen Fensterwechsler wieder her.

### Eckige Fenster

Pilox verwendet die öffentliche DWM-API und einen Fensterereignis-Hook. Setzt eine Anwendung ihre Einstellung
zurück, wird sie bei der nächsten sekündlichen Prüfung erneut angewendet. Änderungen bestehen nur im
Arbeitsspeicher; Windows-Dateien werden nicht verändert. Beim Ausschalten werden die vorherigen Einstellungen
wiederhergestellt. Öffnen Sie nach einem erzwungenen Abbruch die betroffenen Anwendungen erneut.

### Fensterdarstellung

1. Systemstandard
2. Titelleisten ohne Design
3. Windows-Basic-Titelleisten
4. Windows Standard-Titelleisten
5. Windows Classic-Titelleisten

„Systemstandard“ stellt den Systemrahmen wieder her. „Windows-Basic-Titelleisten“, „Windows
Standard-Titelleisten“ und „Windows Classic-Titelleisten“ ändern nur Titelleisten und Rahmen, nicht die
Steuerelemente im Fenster.

### Windows-Basic-Titelleisten

Windows Basic lässt Konsolenfenster (PowerShell und Eingabeaufforderung), Windows Terminal, UWP/WinUI-Fenster
und Fenster ohne Standardtitelleiste unverändert. Explorer-Ordnerfenster bleiben ausgenommen. Eckige
Fensterecken gelten weiterhin auch für diese Fenster.

Die Option deaktiviert die Rahmendarstellung durch DWM und erzwingt den einfachen Systemrahmen. Steuerelemente
und von Anwendungen gezeichnete Inhalte bleiben unverändert. Beim Deaktivieren oder Beenden von Pilox wird der
vorherige Darstellungszustand wiederhergestellt.

### Titelleisten ohne Design

Ändert nur Titelleisten und Fensterrahmen. Die Steuerelemente im Fenster bleiben unverändert.

## Taskleiste

Windows-11-Taskleiste mit 30-DIP-Schaltflächen und 16-DIP-Symbolen. Beim ersten Aktivieren werden
passende Symbole von Microsoft geladen. Ausschalten oder Beenden stellt das ursprüngliche Layout wieder
her. Erfordert Windows 11 x64.

**Retro-Lautstärkeregelung verwenden** (Kompakte Taskleiste): `[x] Windows 7`; `[ ] Windows 10`.

Ein Fortschrittsfenster erscheint nur beim Herunterladen benötigter Dateien nach einem manuellen Start. Beim
Start durch die Aufgabenplanung mit /startup oder -startup bleibt es verborgen. Beim Verwenden gespeicherter
Dateien erscheint es nicht.

Das Fenster zeigt den gesamten Downloadfortschritt und die geschätzte verbleibende Zeit. Nach Abschluss der
Vorbereitung bleibt der volle Fortschrittsbalken kurz sichtbar.

### Pfeil für ausgeblendete Symbole animieren

Ohne diese Option bleibt der Pfeil für ausgeblendete Symbole unbewegt.

## Startmenü

Zeigt das ursprüngliche Startmenü von Windows 10 unabhängig von der Taskleiste an. Beim Ausschalten oder
Beenden wird der vorherige Modus wiederhergestellt. Erfordert Windows 11 x64.

Im kompakten Startmenü schaltet „Flüssiges Scrollen deaktivieren“ das flüssige Scrollen mit dem Mausrad aus;
ohne Häkchen bleibt das ursprüngliche Scrollverhalten erhalten.

### Bildlaufleisten immer anzeigen

Standardmäßig eingeschaltet. In der kompakten Startansicht bleiben benötigte Bildlaufleisten ohne Mausbewegung
sichtbar. Ausgeschaltet gilt die Windows-Einstellung. Beim Anwenden dieser Änderung wird Start neu geladen.

### Dateispeicherort öffnen immer anbieten

Fügt dem Anwendungsmenü einen Befehl zum Öffnen des Dateispeicherorts hinzu.

### Einstellungssymbol

Standardmäßig eingeschaltet. Zeigt die ursprüngliche Schaltfläche Einstellungen in der linken Leiste des
kompakten Startmenüs. Sie öffnet dieselben Windows-Einstellungen wie Win+I.

## Explorer

Immersive Windows-10-Kontextmenüs und das Ausblenden von Titel und Symbol der Ordnerfenster sind separate
Optionen in den Einstellungen. Beide werden gespeichert; Titel und Symbol bleiben standardmäßig sichtbar.
Änderungen dieser Optionen wechseln den Taskleistenmodus nicht.

### Dateien und Ordner mit führendem Punkt ausblenden

Namen mit führendem Punkt (z. B. .git) werden in Verzeichnislisten als versteckt gemeldet. Attribute auf dem
Datenträger bleiben unverändert. Die Auswahl wird gespeichert und ist anfangs aktiviert. Aktualisieren Sie
danach den Ordner; die Anzeige versteckter Dateien macht die Einträge wieder sichtbar.

Gilt für grafische Anwendungen, die den Hook zulassen, einschließlich Explorer. Konsolenprogramme und
geschützte Prozesse können ausgenommen sein.

## Allgemein

### Anwendungssprache

Pilox bietet 36 Sprachvarianten. Wählen Sie die Sprache in den Einstellungen; die Auswahl wird für den
nächsten Start gespeichert. Anfangs gilt die Sprache der Windows-Oberfläche, ersatzweise US-Englisch. Die
eingebettete Hilfe funktioniert ohne Internetverbindung.

### Einstellungen in XML speichern

Bei aktivierter Option werden Einstellungen und Fensterpositionen in %AppData%\FortSoft\Pilox\settings.xml
gespeichert. Andernfalls werden sie in der Windows-Registrierung gespeichert.

XML-Speicherung entfernt HKCU\SOFTWARE\FortSoft\Pilox, Registrierungsspeicherung entfernt das automatische
XML.

Speichern und Export verwenden UTF-8 mit BOM. Der Import akzeptiert XML mit oder ohne BOM.

Der Export sichert die Einstellungen in einer gewählten XML-Datei. Der Import lädt und speichert Einstellungen
aus einer XML-Datei.

### Mit Windows starten

Startet Pilox automatisch bei der Anmeldung bei Windows.

### Vor ungespeicherten Änderungen warnen

Beim Schließen der Einstellungen mit ungespeicherten Änderungen wird gefragt, ob sie gespeichert werden
sollen. Die Warnung ist standardmäßig aktiviert und kann auf der Registerkarte Allgemein deaktiviert werden.

## Hilfe

F1 — Hilfe.

In Hilfe und Info öffnet Strg+F die Suche, F3 und Umschalt+F3 suchen den nächsten und vorherigen Treffer,
Strg+P öffnet den Druckdialog. Windows 11 verwendet den neuen Systemdruckdialog. Beim Schließen dieser Fenster
läuft Pilox weiter.

Die Suche merkt sich für die aktuelle Sitzung bis zu 30 Suchausdrücke und deren Suchoptionen.

## Kompatibilität

Pilox ist für Windows 8, Windows Server 2012 und neuer vorgesehen. Einige Funktionen erfordern Windows 11 x64.
Auf dem jeweiligen System nicht anwendbare Optionen sind ausgegraut und nicht verfügbar.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — nicht verfügbare Optionen: Eckige Fenster; Taskleiste;
Startmenü; Alt+Tab im Stil von Windows 10; Immersive Windows-10-Kontextmenüs. Verfügbare Optionen: Dateien und
Ordner mit führendem Punkt ausblenden; Systemstandard; Titelleisten ohne Design; Windows-Basic-Titelleisten;
Windows Standard-Titelleisten; Windows Classic-Titelleisten; Explorer-Titel und -Symbol ausblenden.

## Befehlszeile

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Erstellen

Öffnen Sie Pilox.slnx in Visual Studio mit den MSVC-v145-Werkzeugen für x86 und Windows SDK 10.0.26100.0 oder
verwenden Sie die folgenden Befehle. Die statisch eingebundene Laufzeit benötigt keine separate Installation.
Ausgabe: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Lizenz

[license.txt](../license.txt)

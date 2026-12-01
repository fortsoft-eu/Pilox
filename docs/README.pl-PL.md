# Pilox

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) · **Polski** ·
[Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) · [Suomi](README.fi-FI.md) ·
[Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) · [Svenska](README.sv-SE.md) ·
[Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md) ·
[Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-Latn-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

Natywne dostosowywanie systemu Windows.

## Użycie

Opcje domyślnie włączone w Windows 11: Alt+Tab w stylu Windows 10; Ostre narożniki okien; Kompaktowy pasek
zadań; Kompaktowe menu Start; Immersyjne menu kontekstowe Windows 10; Ukrywaj pliki i foldery z nazwą
zaczynającą się od kropki. Wygląd okien: Systemowy.

Pilox jest przeznaczony dla systemów Windows 8, Windows Server 2012 i nowszych. Niektóre funkcje wymagają
Windows 11 x64. Opcje nieodpowiednie dla danego systemu są wyszarzone i niedostępne.

Uruchom Pilox.exe. Aplikacja działa w obszarze powiadomień i ustawia ostre narożniki istniejących i nowych
okien.
Ustawienia · Pomoc · O programie · Zakończ

Ostre narożniki okien: Pilox korzysta z publicznego interfejsu DWM i haka zdarzeń okien. Preferencja
zresetowana przez aplikację jest poprawiana podczas następnego sprawdzenia, wykonywanego co sekundę. Zmiany
istnieją tylko w pamięci; pliki Windows nie są modyfikowane. Wyłączenie przywraca poprzednie preferencje
każdego zmienionego okna. Po wymuszonym zakończeniu ponownie otwórz objęte zmianą aplikacje.

## Paski tytułu Windows Basic

Windows Basic pomija konsole (PowerShell i Wiersz polecenia), Windows Terminal, okna UWP/WinUI i okna bez
standardowego tytułu. Okna folderów Eksploratora pozostają wykluczone. Ostre narożniki nadal dotyczą także
tych okien.

Opcja wyłącza rysowanie ramek przez DWM i wymusza podstawową ramkę systemową. Nie zmienia stylów kontrolek ani
treści rysowanej przez aplikacje. Wyłączenie opcji lub zamknięcie Pilox przywraca poprzedni stan rysowania
ramek.

## Paski tytułu bez motywu

Zmienia tylko paski tytułu i ramki okien. Wewnętrzne elementy sterujące pozostają bez zmian.

## Wygląd okien

1. Systemowy
2. Paski tytułu bez motywu
3. Paski tytułu Windows Basic
4. Paski tytułu Windows Standard
5. Paski tytułu Windows Classic

„Systemowy” przywraca ramkę systemową. „Paski tytułu Windows Basic”, „Paski tytułu Windows Standard” i „Paski
tytułu Windows Classic” zmieniają tylko paski tytułu i ramki, bez zmiany elementów wewnątrz okien.

## Wiersz poleceń

```text
Pilox.exe /startup
Pilox.exe -startup
```

## Zgodność

Funkcja wymaga Windows 11 i dotyczy zewnętrznych narożników zarządzanych przez DWM. Zaokrąglenia rysowane
wewnątrz aplikacji pozostają pod ich kontrolą. Pliki wykonywalne są przeznaczone dla Windows Vista i nowszych;
na Viście funkcja nie działa, a uruchamianie nie zostało sprawdzone. Wyłącz inne narzędzia zmieniające
narożniki okien.

## Język

Pilox oferuje 36 wariantów językowych. Wybierz język w ustawieniach; wybór zostanie zapisany na następne
uruchomienie. Początkowo używany jest język interfejsu Windows lub amerykański angielski. Wbudowana pomoc
działa bez Internetu.

## Budowanie

Otwórz Pilox.slnx w Visual Studio z narzędziami MSVC v145 x86/x64 i Windows SDK 10.0.26100.0 albo użyj
poniższych
poleceń. Statycznie połączone środowisko wykonawcze nie wymaga osobnej instalacji. Wynik: Release\Pilox.exe.

```powershell
msbuild Pilox.slnx /p:Configuration=Release /p:Platform=x86
msbuild Pilox.slnx /p:Configuration=Debug /p:Platform=x86
```

## Licencja

[MIT](../license.txt)

## Ukrywaj pliki i foldery z nazwą zaczynającą się od kropki

Nazwy zaczynające się od kropki (np. .git) są zgłaszane na listach jako ukryte. Atrybuty na dysku nie
zmieniają się. Wybór jest zapisywany i początkowo włączony. Po przełączeniu odśwież folder; włączenie
pokazywania ukrytych plików nadal je ujawnia.

Działa w aplikacjach graficznych akceptujących hook, w tym w Eksploratorze. Konsole i chronione procesy mogą
być pomijane.

## Kompaktowy pasek zadań

Pasek Windows 11 z przyciskami 30 DIP i ikonami 16 DIP. Pierwsze włączenie pobiera odpowiednie symbole z
firmy Microsoft. Wyłączenie lub zamknięcie przywraca pierwotny układ. Wymaga Windows 11 x64.

**Używaj regulatora głośności w stylu retro** (Kompaktowy pasek zadań): `[x] Windows 7`; `[ ] Windows 10`.

Okno postępu pojawia się tylko podczas pobierania wymaganych plików po ręcznym uruchomieniu. Pozostaje ukryte,
gdy Harmonogram zadań uruchamia Pilox z /startup lub -startup. Korzystanie z zapisanych plików nie wyświetla
okna.

## Ustawienia

- **Okna:** Alt+Tab w stylu Windows 10; Ostre narożniki okien; Wygląd okien.
- **Pasek zadań:** Kompaktowy pasek zadań; Używaj regulatora głośności w stylu retro; Animuj strzałkę ukrytych
  ikon.
- **Menu Start:** Kompaktowe menu Start; Wyłącz płynne przewijanie; Zawsze pokazuj paski przewijania; Zawsze
  oferuj otwarcie lokalizacji pliku; Ikona Ustawienia.
- **Eksplorator:** Immersyjne menu kontekstowe Windows 10; Ukrywaj pliki i foldery z nazwą zaczynającą się od
  kropki; Ukryj tytuł i ikonę Eksploratora.
- **Ogólne:** Język aplikacji; Zapisuj ustawienia w formacie XML; Uruchamiaj z systemem Windows; Ostrzegaj o
  niezapisanych zmianach; Importuj XML…; Eksportuj XML….

„Zapisz” zapisuje wybór i zamyka okno przed aktywacją. „Zastosuj” zapisuje wybór i pozostawia okno otwarte.
Błędy aktywacji nie usuwają zapisanych ustawień.

W Pomocy i oknie O programie Ctrl+F otwiera wyszukiwanie, F3 i Shift+F3 szukają następnego i poprzedniego
dopasowania, a Ctrl+P otwiera drukowanie. Windows 11 używa nowego systemowego okna drukowania. Zamknięcie tych
formularzy nie zamyka Piloxa.

Windows 8 / 8.1 / 10; Windows Server 2012 / 2012 R2 — niedostępne opcje: Ostre narożniki okien; Pasek zadań;
Menu Start; Alt+Tab w stylu Windows 10; Immersyjne menu kontekstowe Windows 10. Dostępne opcje: Ukrywaj pliki
i foldery z nazwą zaczynającą się od kropki; Systemowy; Paski tytułu bez motywu; Paski tytułu Windows Basic;
Paski tytułu Windows Standard; Paski tytułu Windows Classic; Ukryj tytuł i ikonę Eksploratora.

Wybrana karta i stan okien są zapisywane w wybranym miejscu przechowywania. Kółko myszy nad niemieszczącymi
się nagłówkami kart przewija je bez zmiany wybranej karty.

## Zapisuj ustawienia w formacie XML

Automatyczny XML to %AppData%\FortSoft\Pilox\settings.xml; zapis XML usuwa HKCU\SOFTWARE\FortSoft\Pilox, a
zapis w rejestrze usuwa automatyczny XML.

Zapis i eksport używają UTF-8 z BOM. Import przyjmuje XML z BOM lub bez BOM.

## Ostrzegaj o niezapisanych zmianach

Zamknięcie ustawień z niezapisanymi zmianami wyświetla pytanie o ich zapisanie. Ostrzeżenie jest domyślnie
włączone i można je wyłączyć na karcie Ogólne.

## Kompaktowe menu Start

Wyświetla oryginalne menu Start systemu Windows 10 niezależnie od paska zadań. Wyłączenie lub zakończenie
przywraca poprzedni tryb. Wymaga Windows 11 x64.

W kompaktowym menu Start opcja „Wyłącz płynne przewijanie” wyłącza płynne przewijanie kółkiem myszy; pozostaw
ją niezaznaczoną, aby zachować oryginalne przewijanie.

## Alt+Tab w stylu Windows 10

Niezależny przełącznik Alt+Tab z podglądem okien. Pierwsze włączenie importuje ustawienia przełącznika
ExplorerPatcher. Wyłączenie przywraca poprzedni przełącznik.

## Immersyjne menu kontekstowe Windows 10

Immersyjne menu kontekstowe Windows 10 oraz ukrywanie tytułów i ikon okien folderów to osobne opcje w
Ustawieniach. Obie są zapisywane; ukrywanie jest domyślnie wyłączone. Ich zmiana nie przełącza trybu paska
zadań.

## Zawsze pokazuj paski przewijania

Domyślnie włączone. W kompaktowym menu Start potrzebne paski przewijania są widoczne bez najeżdżania
wskaźnikiem. Wyłącz tę opcję, aby używać ustawienia Windows. Zastosowanie zmiany ponownie ładuje Start.

## Ikona Ustawienia

Domyślnie włączona. Pokazuje oryginalny przycisk Ustawienia w lewej kolumnie kompaktowego menu Start. Otwiera
te same ustawienia Windows co Win+I.

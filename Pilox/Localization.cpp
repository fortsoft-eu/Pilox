/**
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 **
 * Last modified for version 1.0.0.0
 */

#include "Localization.h"
#include <array>
#include <initializer_list>

/// Builds one language at compile time and rejects missing, duplicate, empty, or invalid text entries.
static consteval LocalizedLanguage DefineLanguage(AppLanguage language,
        std::initializer_list<LocalizedText> entries) {
    if (entries.size() != TXT_COUNT) {
        throw "Every language must define every TextId exactly once.";
    }
    LocalizedLanguage result = { language, {} };
    for (const LocalizedText& entry : entries) {
        int id = static_cast<int>(entry.id);
        if (id < 0 || id >= TXT_COUNT) {
            throw "Invalid translation TextId.";
        }
        if (entry.text == nullptr || entry.text[0] == L'\0') {
            throw "A translation cannot be null or empty.";
        }
        if (result.texts[id] != nullptr) {
            throw "Duplicate translation TextId.";
        }
        result.texts[id] = entry.text;
    }
    return result;
}

/// Indexes complete languages by AppLanguage at compile time, independently of their source order.
/// Rejects missing, duplicate, or invalid language identifiers before any executable can be produced.
static consteval std::array<LocalizedLanguage, LANG_COUNT> DefineLocalization(
        std::initializer_list<LocalizedLanguage> languages) {
    if (languages.size() != LANG_COUNT) {
        throw "Every AppLanguage must have a complete translation table.";
    }
    std::array<LocalizedLanguage, LANG_COUNT> result = {};
    std::array<bool, LANG_COUNT> included = {};
    for (const LocalizedLanguage& language : languages) {
        int id = static_cast<int>(language.id);
        if (id < 0 || id >= LANG_COUNT) {
            throw "Invalid localization AppLanguage.";
        }
        if (included[id]) {
            throw "Duplicate localization AppLanguage.";
        }
        for (const wchar_t* text : language.texts) {
            if (text == nullptr || text[0] == L'\0') {
                throw "Every language must contain a nonempty translation for every TextId.";
            }
        }
        result[id] = language;
        included[id] = true;
    }
    return result;
}

/// Stores language definitions as static compile-time data for the checked catalog.
constexpr std::initializer_list<LocalizedLanguage> languageDefinitions{
    DefineLanguage(LANG_CS, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox už běží v oznamovací oblasti." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Tento program nepodporuje verzi systému Windows, kterou používáte."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Probíhá stahování potřebných souborů…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Záhlaví Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Záhlaví bez motivu" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Záhlaví Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Záhlaví Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Okna" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Hlavní panel" },
        LocalizedText{ TXT_START_TAB, L"Nabídka Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Průzkumník" },
        LocalizedText{ TXT_GENERAL_TAB, L"Obecné" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importovat &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportovat X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textový dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Soubor neobsahuje platné nastavení aplikace Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nastavení se nepodařilo exportovat." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozornit na neuložené změny" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Chcete před zavřením uložit změny nastavení?\r\n\r\nPokud je neuložíte, všechny neuložené "
            L"změny budou ztraceny."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Nastavení ukládat do &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Spouštět s &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Dokument se nepodařilo vytisknout." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Hledat &pozpátku" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"K&onec řádku" },
        LocalizedText{ TXT_FIND_FAILED, L"Hledání se nepodařilo dokončit." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Rozlišovat &velikost písmen" },
        LocalizedText{ TXT_FIND_NEXT, L"Najít &další" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Nebyla nalezena žádná shoda." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regulární výraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulární výraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Začáte&k řádku" },
        LocalizedText{ TXT_FIND_TITLE, L"%s — Najít" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Pouze &celá slova" },
        LocalizedText{ TXT_FIND_WHAT, L"&Najít:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Nelze otevřít dialog Vzhled stránky." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neplatný regulární výraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neplatná řídicí sekvence." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Chybějící nebo nadbytečná hranatá závorka." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Chybějící nebo nadbytečná kulatá závorka." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neplatný zápis opakování." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neplatný rozsah znaků." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Výraz je pro vyhodnocení příliš složitý." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animovat šipku skrytých ikon" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab ve stylu Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Pohlcující kontextové menu Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Skrýt titulek a ikonu Průzkumníka" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktní nabídka Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Vypnout plynulé posouvání" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vždy zobrazovat posuvníky" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona Nastavení" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Vždy nabízet otevření umístění souboru" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centrum oznámení" },
        LocalizedText{ TXT_SETTINGS, L"Nastavení" },
        LocalizedText{ TXT_SAVE, L"Uložit" },
        LocalizedText{ TXT_CANCEL, L"Zrušit" },
        LocalizedText{ TXT_APPLY, L"Použít" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systémový" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Vzhled oken" },
        LocalizedText{ TXT_HELP, L"Nápověda" },
        LocalizedText{ TXT_ABOUT, L"O programu" },
        LocalizedText{ TXT_CLOSE, L"Zavřít" },
        LocalizedText{ TXT_LANGUAGE, L"&Jazyk aplikace:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verze:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Cílová platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Nápověda" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Navštívit web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Web nelze otevřít ve výchozím prohlížeči." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Adresu URL nelze zkopírovat do schránky." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Informace nelze zkopírovat do schránky." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Prostředek s licencí není k dispozici." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otevřít ve výchozím prohlížeči" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopírovat &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopírovat &informace" },
        LocalizedText{ TXT_DESCRIPTION, L"Nativní úpravy prostředí Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Ostré rohy oken" },
        LocalizedText{ TXT_BASIC_THEME, L"Záhlaví Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skrýt soubory a složky začínající tečkou" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktní hlavní panel" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Použít retro ovladač hlasitosti" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Původní rohy oken" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starší knihovny Piloxu jsou stále používány. Aktualizace se dokončí po restartování Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaci se nepodařilo dokončit." },
        LocalizedText{ TXT_EXIT, L"Konec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Čeština" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"cs-CZ" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITÍ\r\nPilox běží v oznamovací oblasti. Pravým tlačítkem na jeho ikonu otevřete "
            L"nabídku.\r\n\r\nNastavení · Nápověda · O programu · Konec\r\n\r\nNASTAVENÍ\r\n„Uložit“ uloží "
            L"volby a zavře okno před jejich aktivací. „Použít“ uloží volby a ponechá okno otevřené. Selhání "
            L"aktivace nemaže uložené volby.\r\n\r\nZrušit: Zahodí změny, které ještě nebyly "
            L"použity.\r\n\r\nZvolená karta a stav oken se ukládají do vybraného úložiště. Kolečko nad "
            L"přetečenými záhlavími karet posouvá záhlaví bez změny vybrané karty.\r\n\r\nPři zavírání "
            L"nastavení s neuloženými změnami se zobrazí dotaz, zda změny uložit. Upozornění je ve výchozím "
            L"stavu zapnuté a lze ho vypnout na kartě Obecné.\r\n\r\nOKNA\r\nAlt+Tab ve stylu Windows 10: "
            L"Samostatný přepínač Alt+Tab ve stylu Windows 10. Vypnutí obnoví předchozí "
            L"přepínač.\r\n\r\nOstré rohy oken: Změní zaoblené rohy oken na ostré.\r\n\r\nVZHLED OKEN\r\n1. "
            L"Systémový\r\n2. Záhlaví bez motivu\r\n3. Záhlaví Windows Basic\r\n4. Záhlaví Windows "
            L"Standard\r\n5. Záhlaví Windows Classic\r\n\r\n„Systémový“ obnoví systémový rám. „Záhlaví "
            L"Windows Basic“, „Záhlaví Windows Standard“ a „Záhlaví Windows Classic“ mění pouze záhlaví a "
            L"rám, nikoli vnitřní ovládací prvky.\r\n\r\nZáhlaví bez motivu: Mění pouze záhlaví a rám okna. "
            L"Vnitřní ovládací prvky zůstávají beze změny.\r\n\r\nOkna složek Průzkumníka zůstávají "
            L"vynechaná.\r\n\r\nHLAVNÍ PANEL\r\nKompaktní hlavní panel: Zmenší hlavní panel Windows 11. "
            L"Vypnutí nebo ukončení obnoví původní rozložení.\r\n\r\nPoužít retro ovladač hlasitosti: "
            L"Zaškrtnuto: původní ovladač hlasitosti Windows 7. Nezaškrtnuto: ovladač Windows 10. Vyžaduje "
            L"kompaktní hlavní panel.\r\n\r\nAnimovat šipku skrytých ikon: Vypnutí ponechá šipku skrytých "
            L"ikon bez animace.\r\n\r\nOkno průběhu se zobrazí jen při stahování potřebných souborů po "
            L"ručním spuštění. Použití uložených souborů okno nezobrazuje.\r\n\r\nNABÍDKA START\r\nZobrazí "
            L"původní nabídku Windows 10 nezávisle na hlavním panelu. Vypnutí nebo Konec obnoví předchozí "
            L"režim. Vyžaduje Windows 11 x64. V kompaktní nabídce Start volba „Vypnout plynulé posouvání“ "
            L"vypíná plynulé rolování kolečkem; nezaškrtnutá zachová původní rolování.\r\n\r\nVždy "
            L"zobrazovat posuvníky: Výchozí stav je zapnuto. V kompaktní nabídce Start zůstávají potřebné "
            L"posuvníky viditelné bez najíždění myší. Po vypnutí se řídí nastavením Windows. Použití této "
            L"změny znovu načte nabídku Start.\r\n\r\nVždy nabízet otevření umístění souboru: Přidá do "
            L"nabídky aplikace příkaz pro otevření umístění jejího souboru.\r\n\r\nIkona Nastavení: Ve "
            L"výchozím stavu zapnuto. Zobrazuje původní tlačítko Nastavení v levém sloupci kompaktní nabídky "
            L"Start. Otevře stejné systémové Nastavení jako Win+I.\r\n\r\nPRŮZKUMNÍK\r\nPohlcující "
            L"kontextové menu Windows 10 a skrývání titulku a ikony oken složek jsou samostatné volby v "
            L"Nastavení. Obě se ukládají; skrývání titulku a ikony je ve výchozím stavu "
            L"vypnuté.\r\n\r\nSkrýt soubory a složky začínající tečkou: Názvy začínající tečkou (např. .git) "
            L"se ve výpisech hlásí jako skryté. Atributy na disku se nemění. Volba se ukládá a je zpočátku "
            L"zapnutá. Po přepnutí obnovte pohled složky; zobrazení skrytých souborů je dál "
            L"zpřístupní.\r\n\r\nOBECNÉ\r\nJazyk vyberete v Nastavení; volba se ukládá pro příští spuštění. "
            L"Poprvé se použije jazyk rozhraní Windows, případně americká angličtina. Nápověda je součástí "
            L"programu a funguje bez připojení k internetu.\r\n\r\nSpouštět s Windows: Spustí Pilox "
            L"automaticky po přihlášení do Windows.\r\n\r\nNASTAVENÍ UKLÁDAT DO "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport uloží kopii nastavení do "
            L"zvoleného souboru XML. Import načte a uloží nastavení ze souboru XML.\r\n\r\nNÁPOVĚDA\r\nF1 — "
            L"Nápověda.\r\n\r\nV nápovědě a O programu otevře Ctrl+F hledání, F3 a Shift+F3 hledají další a "
            L"předchozí shodu a Ctrl+P otevře tisk. Windows 11 používá nový systémový tiskový dialog. "
            L"Zavření těchto formulářů neukončí Pilox.\r\n\r\nKOMPATIBILITA\r\nPilox je určen pro Windows 8, "
            L"Windows Server 2012 a novější. Některé funkce vyžadují Windows 11 x64. Volby nepoužitelné v "
            L"daném systému jsou zašedlé a neaktivní."
        },
    }),
    DefineLanguage(LANG_EN_US, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox is already running in the notification area." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"This program does not support the version of Windows your computer is running."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Downloading required files…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic title bars" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Unthemed title bars" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic title bars" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard title bars" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Windows" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Taskbar" },
        LocalizedText{ TXT_START_TAB, L"Start menu" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorer" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Import &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Do you want to save changes to the settings before closing?\r\n\r\nIf you do not save them, "
            L"all unsaved changes will be lost."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Save settings to &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Start with &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"The document could not be printed." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Search &backward" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&End of line" },
        LocalizedText{ TXT_FIND_FAILED, L"The search could not be completed." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Match c&ase" },
        LocalizedText{ TXT_FIND_NEXT, L"Find &Next" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"No match was found." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regular expression" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regular expression: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Be&ginning of line" },
        LocalizedText{ TXT_FIND_TITLE, L"%s — Find" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Match &whole word only" },
        LocalizedText{ TXT_FIND_WHAT, L"&Find what:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"The Page Setup dialog could not be opened." },
        LocalizedText{ TXT_REGEX_INVALID, L"Invalid regular expression." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Invalid escape sequence." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Missing or unexpected bracket." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Missing or unexpected parenthesis." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Invalid repetition expression." },
        LocalizedText{ TXT_REGEX_RANGE, L"Invalid character range." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"The expression is too complex to evaluate." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animate the hidden icons arrow" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab in the style of Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 immersive context menus" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Hide Explorer title and icon" },
        LocalizedText{ TXT_COMPACT_START, L"Compact Start menu" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Disable smooth scrolling" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Always show scrollbars" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Settings icon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Always offer Open file location" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Notification center" },
        LocalizedText{ TXT_SETTINGS, L"Settings" },
        LocalizedText{ TXT_SAVE, L"Save" },
        LocalizedText{ TXT_CANCEL, L"Cancel" },
        LocalizedText{ TXT_APPLY, L"Apply" },
        LocalizedText{ TXT_NATIVE_STYLES, L"System default" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Window appearance" },
        LocalizedText{ TXT_HELP, L"Help" },
        LocalizedText{ TXT_ABOUT, L"About" },
        LocalizedText{ TXT_CLOSE, L"Close" },
        LocalizedText{ TXT_LANGUAGE, L"Application &language:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Target platform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Website:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Help" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visit %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"The website could not be opened in the default browser." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"The URL could not be copied to the clipboard." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"The information could not be copied to the clipboard."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"License resource unavailable." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Open in default browser" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copy &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copy &information" },
        LocalizedText{ TXT_DESCRIPTION, L"Native Windows customization." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Sharp window corners" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic title bars" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Hide files and folders starting with a dot" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Compact taskbar" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the old-school volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Older Pilox libraries are still in use. The update will be completed after Windows restarts."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (US)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-US" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the "
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave saves the choices and "
            L"closes the window before activation. Apply saves the choices and keeps the window open. "
            L"Activation failures do not discard saved choices.\r\n\r\nCancel: Discards changes that have "
            L"not been applied.\r\n\r\nThe selected tab and window state are saved in the chosen storage. "
            L"The wheel over overflowing tab headers scrolls the headers without changing the selected "
            L"tab.\r\n\r\nClosing Settings with unsaved changes asks whether to save them. This warning is "
            L"enabled by default and can be turned off on the General tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the "
            L"style of Windows 10: Independent Alt+Tab in the style of Windows 10. Disabling restores the "
            L"previous switcher.\r\n\r\nSharp window corners: Changes rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars: Changes only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar: Makes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume control: "
            L"Checked: the original Windows 7 volume control. Unchecked: the Windows 10 control. Requires "
            L"the compact taskbar.\r\n\r\nAnimate the hidden icons arrow: Disabling this leaves the hidden "
            L"icons arrow stationary.\r\n\r\nA progress window appears only when required files are "
            L"downloaded after a manual launch. Reusing saved files does not show the window.\r\n\r\nSTART "
            L"MENU\r\nDisplays the original Windows 10 Start menu independently of the taskbar. Disabling it "
            L"or exiting restores the previous mode. Requires Windows 11 x64. In Compact Start, “Disable "
            L"smooth scrolling” disables smooth scrolling with the mouse wheel; leave it unchecked to keep "
            L"the original scrolling behavior.\r\n\r\nAlways show scrollbars: Enabled by default. Scrollbars "
            L"for scrollable content stay visible in Compact Start without hovering. Turn this off to follow "
            L"the Windows setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file "
            L"location: Adds a command to an application’s menu to open its file location.\r\n\r\nSettings "
            L"icon: Enabled by default. Shows the native Settings button in the left rail of Compact Start. "
            L"It opens the same Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context "
            L"menus and hiding folder-window titles and icons are separate options in Settings. Both are "
            L"saved; hiding titles and icons is off by default.\r\n\r\nHide files and folders starting with "
            L"a dot: Names starting with a dot (such as .git) are reported as hidden in directory listings. "
            L"Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh the "
            L"folder after toggling; showing hidden files still reveals these "
            L"items.\r\n\r\nGENERAL\r\nChoose a language in Settings; your selection is saved for the next "
            L"launch. The initial language follows the Windows interface, falling back to US English. Help "
            L"is embedded in the application and works offline.\r\n\r\nStart with Windows: Starts Pilox "
            L"automatically when you sign in to Windows.\r\n\r\nSAVE SETTINGS TO "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport saves a copy of the settings to "
            L"an XML file of your choice. Import loads and saves settings from an XML "
            L"file.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 and Shift+F3 "
            L"find the next and previous match, and Ctrl+P opens printing. Windows 11 uses the new system "
            L"print dialog. Closing these forms leaves Pilox running.\r\n\r\nCOMPATIBILITY\r\nPilox is "
            L"intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. "
            L"Options that do not apply to the current system are greyed out and unavailable."
        },
    }),
    DefineLanguage(LANG_EN_GB, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox is already running in the notification area." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"This program does not support the version of Windows your computer is running."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Downloading required files…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic title bars" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Unthemed title bars" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic title bars" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard title bars" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Windows" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Taskbar" },
        LocalizedText{ TXT_START_TAB, L"Start menu" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorer" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Import &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Do you want to save changes to the settings before closing?\r\n\r\nIf you do not save them, "
            L"all unsaved changes will be lost."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Save settings to &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Start with &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"The document could not be printed." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Search &backward" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&End of line" },
        LocalizedText{ TXT_FIND_FAILED, L"The search could not be completed." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Match c&ase" },
        LocalizedText{ TXT_FIND_NEXT, L"Find &Next" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"No match was found." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regular expression" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regular expression: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Be&ginning of line" },
        LocalizedText{ TXT_FIND_TITLE, L"%s — Find" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Match &whole word only" },
        LocalizedText{ TXT_FIND_WHAT, L"&Find what:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"The Page Setup dialog could not be opened." },
        LocalizedText{ TXT_REGEX_INVALID, L"Invalid regular expression." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Invalid escape sequence." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Missing or unexpected bracket." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Missing or unexpected parenthesis." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Invalid repetition expression." },
        LocalizedText{ TXT_REGEX_RANGE, L"Invalid character range." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"The expression is too complex to evaluate." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animate the hidden icons arrow" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab in the style of Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 immersive context menus" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Hide Explorer title and icon" },
        LocalizedText{ TXT_COMPACT_START, L"Compact Start menu" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Disable smooth scrolling" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Always show scrollbars" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Settings icon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Always offer Open file location" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Notification centre" },
        LocalizedText{ TXT_SETTINGS, L"Settings" },
        LocalizedText{ TXT_SAVE, L"Save" },
        LocalizedText{ TXT_CANCEL, L"Cancel" },
        LocalizedText{ TXT_APPLY, L"Apply" },
        LocalizedText{ TXT_NATIVE_STYLES, L"System default" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Window appearance" },
        LocalizedText{ TXT_HELP, L"Help" },
        LocalizedText{ TXT_ABOUT, L"About" },
        LocalizedText{ TXT_CLOSE, L"Close" },
        LocalizedText{ TXT_LANGUAGE, L"Application &language:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Target platform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Website:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Help" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visit %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"The website could not be opened in the default browser." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"The URL could not be copied to the clipboard." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"The information could not be copied to the clipboard."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"License resource unavailable." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Open in default browser" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copy &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copy &information" },
        LocalizedText{ TXT_DESCRIPTION, L"Native Windows customisation." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Sharp window corners" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic title bars" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Hide files and folders starting with a dot" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Compact taskbar" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the old-school volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Older Pilox libraries are still in use. The update will be completed after Windows restarts."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (UK)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-GB" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the "
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave saves the choices and "
            L"closes the window before activation. Apply saves the choices and keeps the window open. "
            L"Activation failures do not discard saved choices.\r\n\r\nCancel: Discards changes that have "
            L"not been applied.\r\n\r\nThe selected tab and window state are saved in the chosen storage. "
            L"The wheel over overflowing tab headers scrolls the headers without changing the selected "
            L"tab.\r\n\r\nClosing Settings with unsaved changes asks whether to save them. This warning is "
            L"enabled by default and can be turned off on the General tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the "
            L"style of Windows 10: Independent Alt+Tab in the style of Windows 10. Disabling restores the "
            L"previous switcher.\r\n\r\nSharp window corners: Changes rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars: Changes only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar: Makes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume control: "
            L"Checked: the original Windows 7 volume control. Unchecked: the Windows 10 control. Requires "
            L"the compact taskbar.\r\n\r\nAnimate the hidden icons arrow: Disabling this leaves the hidden "
            L"icons arrow stationary.\r\n\r\nA progress window appears only when required files are "
            L"downloaded after a manual launch. Reusing saved files does not show the window.\r\n\r\nSTART "
            L"MENU\r\nDisplays the original Windows 10 Start menu independently of the taskbar. Disabling it "
            L"or exiting restores the previous mode. Requires Windows 11 x64. In Compact Start, “Disable "
            L"smooth scrolling” disables smooth scrolling with the mouse wheel; leave it unchecked to keep "
            L"the original scrolling behavior.\r\n\r\nAlways show scrollbars: Enabled by default. Scrollbars "
            L"for scrollable content stay visible in Compact Start without hovering. Turn this off to follow "
            L"the Windows setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file "
            L"location: Adds a command to an application’s menu to open its file location.\r\n\r\nSettings "
            L"icon: Enabled by default. Shows the native Settings button in the left rail of Compact Start. "
            L"It opens the same Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context "
            L"menus and hiding folder-window titles and icons are separate options in Settings. Both are "
            L"saved; hiding titles and icons is off by default.\r\n\r\nHide files and folders starting with "
            L"a dot: Names starting with a dot (such as .git) are reported as hidden in directory listings. "
            L"Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh the "
            L"folder after toggling; showing hidden files still reveals these "
            L"items.\r\n\r\nGENERAL\r\nChoose a language in Settings; your selection is saved for the next "
            L"launch. The initial language follows the Windows interface, falling back to US English. Help "
            L"is embedded in the application and works offline.\r\n\r\nStart with Windows: Starts Pilox "
            L"automatically when you sign in to Windows.\r\n\r\nSAVE SETTINGS TO "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport saves a copy of the settings to "
            L"an XML file of your choice. Import loads and saves settings from an XML "
            L"file.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 and Shift+F3 "
            L"find the next and previous match, and Ctrl+P opens printing. Windows 11 uses the new system "
            L"print dialog. Closing these forms leaves Pilox running.\r\n\r\nCOMPATIBILITY\r\nPilox is "
            L"intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. "
            L"Options that do not apply to the current system are greyed out and unavailable."
        },
    }),
    DefineLanguage(LANG_EN_AU, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox is already running in the notification area." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"This program does not support the version of Windows your computer is running."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Downloading required files…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic title bars" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Unthemed title bars" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic title bars" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard title bars" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Windows" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Taskbar" },
        LocalizedText{ TXT_START_TAB, L"Start menu" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorer" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Import &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Do you want to save changes to the settings before closing?\r\n\r\nIf you do not save them, "
            L"all unsaved changes will be lost."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Save settings to &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Start with &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"The document could not be printed." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Search &backward" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&End of line" },
        LocalizedText{ TXT_FIND_FAILED, L"The search could not be completed." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Match c&ase" },
        LocalizedText{ TXT_FIND_NEXT, L"Find &Next" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"No match was found." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regular expression" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regular expression: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Be&ginning of line" },
        LocalizedText{ TXT_FIND_TITLE, L"%s — Find" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Match &whole word only" },
        LocalizedText{ TXT_FIND_WHAT, L"&Find what:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"The Page Setup dialog could not be opened." },
        LocalizedText{ TXT_REGEX_INVALID, L"Invalid regular expression." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Invalid escape sequence." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Missing or unexpected bracket." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Missing or unexpected parenthesis." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Invalid repetition expression." },
        LocalizedText{ TXT_REGEX_RANGE, L"Invalid character range." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"The expression is too complex to evaluate." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animate the hidden icons arrow" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab in the style of Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 immersive context menus" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Hide Explorer title and icon" },
        LocalizedText{ TXT_COMPACT_START, L"Compact Start menu" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Disable smooth scrolling" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Always show scrollbars" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Settings icon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Always offer Open file location" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Notification centre" },
        LocalizedText{ TXT_SETTINGS, L"Settings" },
        LocalizedText{ TXT_SAVE, L"Save" },
        LocalizedText{ TXT_CANCEL, L"Cancel" },
        LocalizedText{ TXT_APPLY, L"Apply" },
        LocalizedText{ TXT_NATIVE_STYLES, L"System default" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Window appearance" },
        LocalizedText{ TXT_HELP, L"Help" },
        LocalizedText{ TXT_ABOUT, L"About" },
        LocalizedText{ TXT_CLOSE, L"Close" },
        LocalizedText{ TXT_LANGUAGE, L"Application &language:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Target platform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Website:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Help" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visit %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"The website could not be opened in the default browser." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"The URL could not be copied to the clipboard." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"The information could not be copied to the clipboard."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"License resource unavailable." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Open in default browser" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copy &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copy &information" },
        LocalizedText{ TXT_DESCRIPTION, L"Native Windows customisation." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Sharp window corners" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic title bars" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Hide files and folders starting with a dot" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Compact taskbar" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the old-school volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Older Pilox libraries are still in use. The update will be completed after Windows restarts."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (Australia)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-AU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the "
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave saves the choices and "
            L"closes the window before activation. Apply saves the choices and keeps the window open. "
            L"Activation failures do not discard saved choices.\r\n\r\nCancel: Discards changes that have "
            L"not been applied.\r\n\r\nThe selected tab and window state are saved in the chosen storage. "
            L"The wheel over overflowing tab headers scrolls the headers without changing the selected "
            L"tab.\r\n\r\nClosing Settings with unsaved changes asks whether to save them. This warning is "
            L"enabled by default and can be turned off on the General tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the "
            L"style of Windows 10: Independent Alt+Tab in the style of Windows 10. Disabling restores the "
            L"previous switcher.\r\n\r\nSharp window corners: Changes rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars: Changes only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar: Makes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume control: "
            L"Checked: the original Windows 7 volume control. Unchecked: the Windows 10 control. Requires "
            L"the compact taskbar.\r\n\r\nAnimate the hidden icons arrow: Disabling this leaves the hidden "
            L"icons arrow stationary.\r\n\r\nA progress window appears only when required files are "
            L"downloaded after a manual launch. Reusing saved files does not show the window.\r\n\r\nSTART "
            L"MENU\r\nDisplays the original Windows 10 Start menu independently of the taskbar. Disabling it "
            L"or exiting restores the previous mode. Requires Windows 11 x64. In Compact Start, “Disable "
            L"smooth scrolling” disables smooth scrolling with the mouse wheel; leave it unchecked to keep "
            L"the original scrolling behavior.\r\n\r\nAlways show scrollbars: Enabled by default. Scrollbars "
            L"for scrollable content stay visible in Compact Start without hovering. Turn this off to follow "
            L"the Windows setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file "
            L"location: Adds a command to an application’s menu to open its file location.\r\n\r\nSettings "
            L"icon: Enabled by default. Shows the native Settings button in the left rail of Compact Start. "
            L"It opens the same Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context "
            L"menus and hiding folder-window titles and icons are separate options in Settings. Both are "
            L"saved; hiding titles and icons is off by default.\r\n\r\nHide files and folders starting with "
            L"a dot: Names starting with a dot (such as .git) are reported as hidden in directory listings. "
            L"Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh the "
            L"folder after toggling; showing hidden files still reveals these "
            L"items.\r\n\r\nGENERAL\r\nChoose a language in Settings; your selection is saved for the next "
            L"launch. The initial language follows the Windows interface, falling back to US English. Help "
            L"is embedded in the application and works offline.\r\n\r\nStart with Windows: Starts Pilox "
            L"automatically when you sign in to Windows.\r\n\r\nSAVE SETTINGS TO "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport saves a copy of the settings to "
            L"an XML file of your choice. Import loads and saves settings from an XML "
            L"file.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 and Shift+F3 "
            L"find the next and previous match, and Ctrl+P opens printing. Windows 11 uses the new system "
            L"print dialog. Closing these forms leaves Pilox running.\r\n\r\nCOMPATIBILITY\r\nPilox is "
            L"intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. "
            L"Options that do not apply to the current system are greyed out and unavailable."
        },
    }),
    DefineLanguage(LANG_DE, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox wird bereits im Infobereich ausgeführt." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dieses Programm unterstützt die auf Ihrem Computer ausgeführte Windows-Version nicht."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Erforderliche Dateien werden heruntergeladen…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-Titelleisten" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Titelleisten ohne Design" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows-Basic-Titelleisten" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-Titelleisten" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Fenster" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Taskleiste" },
        LocalizedText{ TXT_START_TAB, L"Startmenü" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorer" },
        LocalizedText{ TXT_GENERAL_TAB, L"Allgemein" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&XML importieren…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"XML &exportieren…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textdokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Die Datei enthält keine gültigen Pilox-Einstellungen." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Die Einstellungen konnten nicht exportiert werden." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Vor ungespeicherten Änderungen warnen" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Möchten Sie die Änderungen an den Einstellungen vor dem Schließen speichern?\r\n\r\nWenn Sie "
            L"sie nicht speichern, gehen alle ungespeicherten Änderungen verloren."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Einstellungen in &XML speichern" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Mit &Windows starten" },
        LocalizedText{ TXT_PRINT_FAILED, L"Drucken ist fehlgeschlagen." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Rückwärts suchen" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Zeilenende" },
        LocalizedText{ TXT_FIND_FAILED, L"Die Suche ist fehlgeschlagen." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Groß-/Kleinschreibung beachten" },
        LocalizedText{ TXT_FIND_NEXT, L"Weitersuchen" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Text nicht gefunden." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulärer Ausdruck" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ungültiger regulärer Ausdruck.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Zeilenanfang" },
        LocalizedText{ TXT_FIND_TITLE, L"Suchen — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Nur ganze Wörter" },
        LocalizedText{ TXT_FIND_WHAT, L"Suchen nach:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Die Seiteneinrichtung ist fehlgeschlagen." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ungültiger regulärer Ausdruck." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ungültige Escape-Sequenz." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Fehlende oder unerwartete eckige Klammer." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Fehlende oder unerwartete runde Klammer." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ungültiger Wiederholungsausdruck." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ungültiger Zeichenbereich." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Der Ausdruck ist zu komplex." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Pfeil für ausgeblendete Symbole animieren" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab im Stil von Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Immersive Windows-10-Kontextmenüs" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Explorer-Titel und -Symbol ausblenden" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktes Startmenü" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Flüssiges Scrollen deaktivieren" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Bildlaufleisten immer anzeigen" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Einstellungssymbol" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Dateispeicherort öffnen immer anbieten" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Benachrichtigungscenter" },
        LocalizedText{ TXT_SETTINGS, L"Einstellungen" },
        LocalizedText{ TXT_SAVE, L"Speichern" },
        LocalizedText{ TXT_CANCEL, L"Abbrechen" },
        LocalizedText{ TXT_APPLY, L"Übernehmen" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systemstandard" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Fensterdarstellung" },
        LocalizedText{ TXT_HELP, L"Hilfe" },
        LocalizedText{ TXT_ABOUT, L"Info" },
        LocalizedText{ TXT_CLOSE, L"Schließen" },
        LocalizedText{ TXT_LANGUAGE, L"&Anwendungssprache:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Zielplattform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Website:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Hilfe" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Website %ls besuchen" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Die Website kann nicht im Standardbrowser geöffnet werden."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED,
            L"Die URL konnte nicht in die Zwischenablage kopiert werden."
        },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Die Informationen konnten nicht in die Zwischenablage kopiert werden."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Die Lizenzressource ist nicht verfügbar." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"Im Standardbrowser &öffnen" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&URL kopieren" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Informationen kopieren" },
        LocalizedText{ TXT_DESCRIPTION, L"Native Anpassung von Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Eckige Fenster" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows-Basic-Titelleisten" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Dateien und Ordner mit führendem Punkt ausblenden" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakte Taskleiste" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Retro-Lautstärkeregelung verwenden" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Ursprüngliche Fensterecken" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Ältere Pilox-Bibliotheken werden noch verwendet. Die Aktualisierung wird nach einem Neustart "
            L"von Windows abgeschlossen."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Der Vorgang konnte nicht abgeschlossen werden." },
        LocalizedText{ TXT_EXIT, L"Beenden" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Deutsch" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"de-DE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"VERWENDUNG\r\nPilox läuft im Infobereich. Ein Rechtsklick auf das Symbol öffnet das "
            L"Menü.\r\n\r\nEinstellungen · Hilfe · Info · Beenden\r\n\r\nEINSTELLUNGEN\r\n„Speichern“ "
            L"speichert die Auswahl und schließt das Fenster vor der Aktivierung. „Übernehmen“ speichert die "
            L"Auswahl und lässt das Fenster geöffnet. Aktivierungsfehler löschen keine gespeicherte "
            L"Auswahl.\r\n\r\nAbbrechen: Verwirft noch nicht angewendete Änderungen.\r\n\r\nDie gewählte "
            L"Registerkarte und der Fensterzustand werden im gewählten Speicher gespeichert. Das Mausrad "
            L"über überlaufenden Registerköpfen verschiebt die Köpfe, ohne die gewählte Registerkarte zu "
            L"ändern.\r\n\r\nBeim Schließen der Einstellungen mit ungespeicherten Änderungen wird gefragt, "
            L"ob sie gespeichert werden sollen. Die Warnung ist standardmäßig aktiviert und kann auf der "
            L"Registerkarte Allgemein deaktiviert werden.\r\n\r\nFENSTER\r\nAlt+Tab im Stil von Windows 10: "
            L"Unabhängiger Alt+Tab-Fensterwechsler mit Vorschauen. Ausschalten stellt den vorherigen "
            L"Fensterwechsler wieder her.\r\n\r\nEckige Fenster: Ersetzt abgerundete Fensterecken durch "
            L"eckige.\r\n\r\nFENSTERDARSTELLUNG\r\n1. Systemstandard\r\n2. Titelleisten ohne Design\r\n3. "
            L"Windows-Basic-Titelleisten\r\n4. Windows Standard-Titelleisten\r\n5. Windows "
            L"Classic-Titelleisten\r\n\r\n„Systemstandard“ stellt den Systemrahmen wieder her. "
            L"„Windows-Basic-Titelleisten“, „Windows Standard-Titelleisten“ und „Windows "
            L"Classic-Titelleisten“ ändern nur Titelleisten und Rahmen, nicht die Steuerelemente im "
            L"Fenster.\r\n\r\nTitelleisten ohne Design: Ändert nur Titelleisten und Fensterrahmen. Die "
            L"Steuerelemente im Fenster bleiben unverändert.\r\n\r\nExplorer-Ordnerfenster bleiben "
            L"ausgenommen.\r\n\r\nTASKLEISTE\r\nKompakte Taskleiste: Macht die Taskleiste von Windows 11 "
            L"kompakter. Ausschalten oder Beenden stellt das ursprüngliche Layout wieder "
            L"her.\r\n\r\nRetro-Lautstärkeregelung verwenden: Aktiviert: ursprünglicher Lautstärkeregler von "
            L"Windows 7. Deaktiviert: Regler von Windows 10. Erfordert die kompakte Taskleiste.\r\n\r\nPfeil "
            L"für ausgeblendete Symbole animieren: Ohne diese Option bleibt der Pfeil für ausgeblendete "
            L"Symbole unbewegt.\r\n\r\nEin Fortschrittsfenster erscheint nur beim Herunterladen benötigter "
            L"Dateien nach einem manuellen Start. Beim Verwenden gespeicherter Dateien erscheint es "
            L"nicht.\r\n\r\nSTARTMENÜ\r\nZeigt das ursprüngliche Startmenü von Windows 10 unabhängig von der "
            L"Taskleiste an. Beim Ausschalten oder Beenden wird der vorherige Modus wiederhergestellt. "
            L"Erfordert Windows 11 x64. Im kompakten Startmenü schaltet „Flüssiges Scrollen deaktivieren“ "
            L"das flüssige Scrollen mit dem Mausrad aus; ohne Häkchen bleibt das ursprüngliche "
            L"Scrollverhalten erhalten.\r\n\r\nBildlaufleisten immer anzeigen: Standardmäßig eingeschaltet. "
            L"In der kompakten Startansicht bleiben benötigte Bildlaufleisten ohne Mausbewegung sichtbar. "
            L"Ausgeschaltet gilt die Windows-Einstellung. Beim Anwenden dieser Änderung wird Start neu "
            L"geladen.\r\n\r\nDateispeicherort öffnen immer anbieten: Fügt dem Anwendungsmenü einen Befehl "
            L"zum Öffnen des Dateispeicherorts hinzu.\r\n\r\nEinstellungssymbol: Standardmäßig "
            L"eingeschaltet. Zeigt die ursprüngliche Schaltfläche Einstellungen in der linken Leiste des "
            L"kompakten Startmenüs. Sie öffnet dieselben Windows-Einstellungen wie "
            L"Win+I.\r\n\r\nEXPLORER\r\nImmersive Windows-10-Kontextmenüs und das Ausblenden von Titel und "
            L"Symbol der Ordnerfenster sind separate Optionen in den Einstellungen. Beide werden "
            L"gespeichert; Titel und Symbol bleiben standardmäßig sichtbar.\r\n\r\nDateien und Ordner mit "
            L"führendem Punkt ausblenden: Namen mit führendem Punkt (z. B. .git) werden in Verzeichnislisten "
            L"als versteckt gemeldet. Attribute auf dem Datenträger bleiben unverändert. Die Auswahl wird "
            L"gespeichert und ist anfangs aktiviert. Aktualisieren Sie danach den Ordner; die Anzeige "
            L"versteckter Dateien macht die Einträge wieder sichtbar.\r\n\r\nALLGEMEIN\r\nWählen Sie die "
            L"Sprache in den Einstellungen; die Auswahl wird für den nächsten Start gespeichert. Anfangs "
            L"gilt die Sprache der Windows-Oberfläche, ersatzweise US-Englisch. Die eingebettete Hilfe "
            L"funktioniert ohne Internetverbindung.\r\n\r\nMit Windows starten: Startet Pilox automatisch "
            L"bei der Anmeldung bei Windows.\r\n\r\nEINSTELLUNGEN IN XML "
            L"SPEICHERN\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nDer Export sichert die "
            L"Einstellungen in einer gewählten XML-Datei. Der Import lädt und speichert Einstellungen aus "
            L"einer XML-Datei.\r\n\r\nHILFE\r\nF1 — Hilfe.\r\n\r\nIn Hilfe und Info öffnet Strg+F die Suche, "
            L"F3 und Umschalt+F3 suchen den nächsten und vorherigen Treffer, Strg+P öffnet den Druckdialog. "
            L"Windows 11 verwendet den neuen Systemdruckdialog. Beim Schließen dieser Fenster läuft Pilox "
            L"weiter.\r\n\r\nKOMPATIBILITÄT\r\nPilox ist für Windows 8, Windows Server 2012 und neuer "
            L"vorgesehen. Einige Funktionen erfordern Windows 11 x64. Auf dem jeweiligen System nicht "
            L"anwendbare Optionen sind ausgegraut und nicht verfügbar."
        },
    }),
    DefineLanguage(LANG_FR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING,
            L"Pilox est déjà en cours d’exécution dans la zone de notification."
        },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ce programme ne prend pas en charge la version de Windows utilisée sur votre ordinateur."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Téléchargement des fichiers nécessaires…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Barres de titre Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barres de titre sans thème" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Barres de titre Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Barres de titre Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Fenêtres" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Barre des tâches" },
        LocalizedText{ TXT_START_TAB, L"Menu Démarrer" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorateur" },
        LocalizedText{ TXT_GENERAL_TAB, L"Général" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importer &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exporter X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Document texte (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE,
            L"Le fichier ne contient pas de paramètres Pilox valides."
        },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Impossible d’exporter les paramètres." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Avertir en cas de modifications non enregistrées" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Voulez-vous enregistrer les modifications des paramètres avant de fermer ?\r\n\r\nSinon, "
            L"toutes les modifications non enregistrées seront perdues."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Enregistrer les paramètres au format &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Démarrer avec &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Échec de l’impression." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Rechercher en arrière" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Fin de ligne" },
        LocalizedText{ TXT_FIND_FAILED, L"La recherche a échoué." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Respecter la casse" },
        LocalizedText{ TXT_FIND_NEXT, L"Suivant" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texte introuvable." },
        LocalizedText{ TXT_FIND_REGEX, L"Expression régulière" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expression régulière incorrecte.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Début de ligne" },
        LocalizedText{ TXT_FIND_TITLE, L"Rechercher — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Mots entiers" },
        LocalizedText{ TXT_FIND_WHAT, L"Rechercher :" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Échec de la mise en page." },
        LocalizedText{ TXT_REGEX_INVALID, L"Expression régulière incorrecte." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Séquence d’échappement incorrecte." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Crochet manquant ou inattendu." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Parenthèse manquante ou inattendue." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Répétition incorrecte." },
        LocalizedText{ TXT_REGEX_RANGE, L"Plage de caractères incorrecte." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"L’expression est trop complexe." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animer la flèche des icônes masquées" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab dans le style de Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus contextuels immersifs de Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Masquer le titre et l’icône de l’Explorateur" },
        LocalizedText{ TXT_COMPACT_START, L"Menu Démarrer compact" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Désactiver le défilement fluide" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Toujours afficher les barres de défilement" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Icône Paramètres" },
        LocalizedText{ TXT_START_FILE_LOCATION,
            L"Toujours proposer l’ouverture de l’emplacement du fichier"
        },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centre de notifications" },
        LocalizedText{ TXT_SETTINGS, L"Paramètres" },
        LocalizedText{ TXT_SAVE, L"Enregistrer" },
        LocalizedText{ TXT_CANCEL, L"Annuler" },
        LocalizedText{ TXT_APPLY, L"Appliquer" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Système" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Apparence des fenêtres" },
        LocalizedText{ TXT_HELP, L"Aide" },
        LocalizedText{ TXT_ABOUT, L"À propos" },
        LocalizedText{ TXT_CLOSE, L"Fermer" },
        LocalizedText{ TXT_LANGUAGE, L"&Langue de l’application :" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version :" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Plateforme cible :" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Site web :" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Aide" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visiter le site web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Impossible d’ouvrir le site dans le navigateur par défaut."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Impossible de copier l’URL dans le presse-papiers." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Impossible de copier les informations dans le presse-papiers."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"La ressource de licence est indisponible." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Ouvrir dans le navigateur par défaut" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copier l’&URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copier les &informations" },
        LocalizedText{ TXT_DESCRIPTION, L"Personnalisation native de Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Coins de fenêtre carrés" },
        LocalizedText{ TXT_BASIC_THEME, L"Barres de titre Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Masquer les fichiers et dossiers commençant par un point" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barre des tâches compacte" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Utiliser le réglage de volume rétro" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Coins de fenêtre d’origine" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Des bibliothèques Pilox plus anciennes sont encore utilisées. La mise à jour sera terminée "
            L"après le redémarrage de Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"L’opération n’a pas pu être terminée." },
        LocalizedText{ TXT_EXIT, L"Quitter" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Français" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"fr-FR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILISATION\r\nPilox s’exécute dans la zone de notification. Un clic droit sur son icône ouvre "
            L"le menu.\r\n\r\nParamètres · Aide · À propos · Quitter\r\n\r\nPARAMÈTRES\r\n« Enregistrer » "
            L"enregistre les choix et ferme la fenêtre avant leur activation. « Appliquer » enregistre les "
            L"choix sans fermer la fenêtre. Un échec d’activation n’efface pas les choix "
            L"enregistrés.\r\n\r\nAnnuler: Abandonne les modifications qui n’ont pas encore été "
            L"appliquées.\r\n\r\nL’onglet sélectionné et l’état des fenêtres sont enregistrés dans le "
            L"stockage choisi. La molette sur les en-têtes d’onglets qui débordent les fait défiler sans "
            L"changer l’onglet sélectionné.\r\n\r\nLa fermeture des paramètres avec des modifications non "
            L"enregistrées demande de les enregistrer. Cet avertissement est activé par défaut et peut être "
            L"désactivé dans l’onglet Général.\r\n\r\nFENÊTRES\r\nAlt+Tab dans le style de Windows 10: "
            L"Sélecteur Alt+Tab indépendant avec aperçus des fenêtres. La désactivation rétablit le "
            L"sélecteur précédent.\r\n\r\nCoins de fenêtre carrés: Remplace les coins arrondis des fenêtres "
            L"par des coins carrés.\r\n\r\nAPPARENCE DES FENÊTRES\r\n1. Système\r\n2. Barres de titre sans "
            L"thème\r\n3. Barres de titre Windows Basic\r\n4. Barres de titre Windows Standard\r\n5. Barres "
            L"de titre Windows Classic\r\n\r\n« Système » rétablit le cadre du système. « Barres de titre "
            L"Windows Basic », « Barres de titre Windows Standard » et « Barres de titre Windows Classic » "
            L"modifient uniquement les barres de titre et les cadres, sans modifier les contrôles "
            L"internes.\r\n\r\nBarres de titre sans thème: Modifie uniquement les barres de titre et les "
            L"cadres des fenêtres. Les contrôles internes restent inchangés.\r\n\r\nLes fenêtres de dossiers "
            L"de l’Explorateur restent exclues.\r\n\r\nBARRE DES TÂCHES\r\nBarre des tâches compacte: Rend "
            L"la barre des tâches de Windows 11 plus compacte. La désactivation ou la fermeture rétablit la "
            L"disposition initiale.\r\n\r\nUtiliser le réglage de volume rétro: Coché : contrôle du volume "
            L"d’origine de Windows 7. Décoché : contrôle de Windows 10. Nécessite la barre des tâches "
            L"compacte.\r\n\r\nAnimer la flèche des icônes masquées: La désactivation laisse immobile la "
            L"flèche des icônes masquées.\r\n\r\nUne fenêtre de progression apparaît uniquement lors du "
            L"téléchargement des fichiers nécessaires après un lancement manuel. La réutilisation des "
            L"fichiers enregistrés ne l’affiche pas.\r\n\r\nMENU DÉMARRER\r\nAffiche le menu Démarrer "
            L"original de Windows 10 indépendamment de la barre des tâches. La désactivation ou la fermeture "
            L"restaure le mode précédent. Nécessite Windows 11 x64. Dans le menu Démarrer compact, « "
            L"Désactiver le défilement fluide » désactive le défilement fluide à la molette ; laissez cette "
            L"case décochée pour conserver le défilement d’origine.\r\n\r\nToujours afficher les barres de "
            L"défilement: Activé par défaut. Dans le menu Démarrer compact, les barres de défilement "
            L"nécessaires restent visibles sans survol. Désactivez cette option pour suivre le réglage de "
            L"Windows. Son application recharge Démarrer.\r\n\r\nToujours proposer l’ouverture de "
            L"l’emplacement du fichier: Ajoute au menu d’une application une commande permettant d’ouvrir "
            L"l’emplacement de son fichier.\r\n\r\nIcône Paramètres: Activé par défaut. Affiche le bouton "
            L"Paramètres d’origine dans la colonne gauche du menu Démarrer compact. Il ouvre les mêmes "
            L"paramètres Windows que Win+I.\r\n\r\nEXPLORATEUR\r\nMenus contextuels immersifs de Windows 10 "
            L"et le masquage du titre et de l’icône des fenêtres de dossiers sont deux options distinctes "
            L"dans les paramètres. Elles sont mémorisées ; le masquage est désactivé par "
            L"défaut.\r\n\r\nMasquer les fichiers et dossiers commençant par un point: Les noms commençant "
            L"par un point (comme .git) sont signalés comme masqués dans les listes. Les attributs sur le "
            L"disque restent inchangés. Le choix est enregistré et activé initialement. Actualisez le "
            L"dossier après modification ; afficher les fichiers masqués révèle toujours ces "
            L"éléments.\r\n\r\nGÉNÉRAL\r\nChoisissez la langue dans les paramètres ; votre choix sera "
            L"conservé. La langue initiale suit l’interface Windows, avec l’anglais américain en secours. "
            L"L’aide intégrée fonctionne hors connexion.\r\n\r\nDémarrer avec Windows: Lance Pilox "
            L"automatiquement à l’ouverture de session Windows.\r\n\r\nENREGISTRER LES PARAMÈTRES AU FORMAT "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nL’exportation enregistre une copie des "
            L"paramètres dans un fichier XML choisi. L’importation charge et enregistre les paramètres d’un "
            L"fichier XML.\r\n\r\nAIDE\r\nF1 — Aide.\r\n\r\nDans Aide et À propos, Ctrl+F ouvre la "
            L"recherche, F3 et Maj+F3 recherchent les occurrences suivante et précédente, et Ctrl+P ouvre "
            L"l’impression. Windows 11 utilise la nouvelle boîte de dialogue d’impression du système. Fermer "
            L"ces fenêtres laisse Pilox en cours d’exécution.\r\n\r\nCOMPATIBILITÉ\r\nPilox est conçu pour "
            L"Windows 8, Windows Server 2012 et les versions ultérieures. Certaines fonctions nécessitent "
            L"Windows 11 x64. Les options inapplicables au système sont grisées et indisponibles."
        },
    }),
    DefineLanguage(LANG_ES, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox ya se está ejecutando en el área de notificación." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Este programa no es compatible con la versión de Windows que se ejecuta en su equipo."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Descargando los archivos necesarios…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Títulos de Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barras de título sin tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Títulos de Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Títulos de Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Ventanas" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Barra de tareas" },
        LocalizedText{ TXT_START_TAB, L"Menú Inicio" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorador" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importar &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportar X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Documento de texto (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE,
            L"El archivo no contiene una configuración válida de Pilox."
        },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"No se pudo exportar la configuración." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Advertir de cambios sin guardar" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"¿Desea guardar los cambios en la configuración antes de cerrar?\r\n\r\nSi no los guarda, se "
            L"perderán todos los cambios sin guardar."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Guardar la configuración en &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Iniciar con &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"La impresión falló." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Buscar hacia atrás" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Final de línea" },
        LocalizedText{ TXT_FIND_FAILED, L"La búsqueda falló." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Distinguir mayúsculas" },
        LocalizedText{ TXT_FIND_NEXT, L"Buscar siguiente" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"No se encontró el texto." },
        LocalizedText{ TXT_FIND_REGEX, L"Expresión regular" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expresión regular no válida.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Inicio de línea" },
        LocalizedText{ TXT_FIND_TITLE, L"Buscar — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Palabras completas" },
        LocalizedText{ TXT_FIND_WHAT, L"Buscar:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"La configuración de página falló." },
        LocalizedText{ TXT_REGEX_INVALID, L"Expresión regular no válida." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Secuencia de escape no válida." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Corchete ausente o inesperado." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Paréntesis ausente o inesperado." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Repetición no válida." },
        LocalizedText{ TXT_REGEX_RANGE, L"Intervalo de caracteres no válido." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"La expresión es demasiado compleja." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animar la flecha de iconos ocultos" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab al estilo de Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menús contextuales inmersivos de Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ocultar título e icono del Explorador" },
        LocalizedText{ TXT_COMPACT_START, L"Menú Inicio compacto" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Desactivar el desplazamiento suave" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Mostrar siempre las barras de desplazamiento" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Icono de Configuración" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Ofrecer siempre abrir la ubicación del archivo" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centro de notificaciones" },
        LocalizedText{ TXT_SETTINGS, L"Configuración" },
        LocalizedText{ TXT_SAVE, L"Guardar" },
        LocalizedText{ TXT_CANCEL, L"Cancelar" },
        LocalizedText{ TXT_APPLY, L"Aplicar" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistema" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Apariencia de las ventanas" },
        LocalizedText{ TXT_HELP, L"Ayuda" },
        LocalizedText{ TXT_ABOUT, L"Acerca de" },
        LocalizedText{ TXT_CLOSE, L"Cerrar" },
        LocalizedText{ TXT_LANGUAGE, L"&Idioma de la aplicación:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versión:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Plataforma de destino:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Sitio web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Ayuda" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visitar el sitio web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"No se puede abrir el sitio en el navegador predeterminado."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"No se pudo copiar la URL al portapapeles." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"No se pudo copiar la información al portapapeles."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"El recurso de licencia no está disponible." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Abrir en el navegador predeterminado" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiar &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiar &información" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalización nativa de Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Esquinas de ventana cuadradas" },
        LocalizedText{ TXT_BASIC_THEME, L"Títulos de Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ocultar archivos y carpetas que empiezan por un punto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra de tareas compacta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usar el control de volumen retro" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Esquinas de ventana originales" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Las bibliotecas anteriores de Pilox siguen en uso. La actualización se completará después de "
            L"reiniciar Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"No se pudo completar la operación." },
        LocalizedText{ TXT_EXIT, L"Salir" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Español" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"es-ES" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox se ejecuta en el área de notificación. Haga clic con el botón derecho en su icono "
            L"para abrir el menú.\r\n\r\nConfiguración · Ayuda · Acerca de · "
            L"Salir\r\n\r\nCONFIGURACIÓN\r\n«Guardar» guarda las opciones y cierra la ventana antes de "
            L"activarlas. «Aplicar» guarda las opciones y mantiene la ventana abierta. Los errores de "
            L"activación no borran las opciones guardadas.\r\n\r\nCancelar: Descarta los cambios que aún no "
            L"se han aplicado.\r\n\r\nLa pestaña seleccionada y el estado de las ventanas se guardan en el "
            L"almacenamiento elegido. La rueda sobre los encabezados de pestañas desbordados los desplaza "
            L"sin cambiar la pestaña seleccionada.\r\n\r\nAl cerrar Configuración con cambios sin guardar se "
            L"pregunta si desea guardarlos. El aviso está activado de forma predeterminada y se puede "
            L"desactivar en la pestaña General.\r\n\r\nVENTANAS\r\nAlt+Tab al estilo de Windows 10: Selector "
            L"Alt+Tab independiente con vistas previas. Al desactivarlo se restaura el selector "
            L"anterior.\r\n\r\nEsquinas de ventana cuadradas: Cambia las esquinas redondeadas de las "
            L"ventanas por esquinas cuadradas.\r\n\r\nAPARIENCIA DE LAS VENTANAS\r\n1. Sistema\r\n2. Barras "
            L"de título sin tema\r\n3. Títulos de Windows Basic\r\n4. Títulos de Windows Standard\r\n5. "
            L"Títulos de Windows Classic\r\n\r\n«Sistema» restaura el marco del sistema. «Títulos de Windows "
            L"Basic», «Títulos de Windows Standard» y «Títulos de Windows Classic» solo cambian las barras "
            L"de título y los marcos, sin modificar los controles internos.\r\n\r\nBarras de título sin "
            L"tema: Cambia solo las barras de título y los marcos de las ventanas. Los controles internos no "
            L"cambian.\r\n\r\nLas ventanas de carpetas del Explorador siguen excluidas.\r\n\r\nBARRA DE "
            L"TAREAS\r\nBarra de tareas compacta: Hace más compacta la barra de tareas de Windows 11. Al "
            L"desactivar o salir se restaura la distribución original.\r\n\r\nUsar el control de volumen "
            L"retro: Marcado: control de volumen original de Windows 7. Desmarcado: control de Windows 10. "
            L"Requiere la barra de tareas compacta.\r\n\r\nAnimar la flecha de iconos ocultos: Al "
            L"desactivarla, la flecha de iconos ocultos permanece inmóvil.\r\n\r\nLa ventana de progreso "
            L"solo aparece al descargar archivos necesarios tras un inicio manual. No aparece al reutilizar "
            L"archivos guardados.\r\n\r\nMENÚ INICIO\r\nMuestra el menú Inicio original de Windows 10 "
            L"independientemente de la barra de tareas. Al desactivarlo o salir se restaura el modo "
            L"anterior. Requiere Windows 11 x64. En el menú Inicio compacto, «Desactivar el desplazamiento "
            L"suave» desactiva el desplazamiento suave con la rueda; deje la casilla sin marcar para "
            L"conservar el desplazamiento original.\r\n\r\nMostrar siempre las barras de desplazamiento: "
            L"Activado de forma predeterminada. En Inicio compacto, las barras necesarias permanecen "
            L"visibles sin pasar el puntero. Desactívelo para seguir el ajuste de Windows. Aplicar este "
            L"cambio vuelve a cargar Inicio.\r\n\r\nOfrecer siempre abrir la ubicación del archivo: Añade al "
            L"menú de una aplicación un comando para abrir la ubicación de su archivo.\r\n\r\nIcono de "
            L"Configuración: Activado de forma predeterminada. Muestra el botón original de Configuración en "
            L"la columna izquierda de Inicio compacto. Abre la misma Configuración de Windows que "
            L"Win+I.\r\n\r\nEXPLORADOR\r\nMenús contextuales inmersivos de Windows 10 y la ocultación del "
            L"título y el icono de las ventanas de carpetas son opciones independientes en Configuración. "
            L"Ambas se guardan; la ocultación está desactivada de forma predeterminada.\r\n\r\nOcultar "
            L"archivos y carpetas que empiezan por un punto: Los nombres que empiezan por un punto (como "
            L".git) aparecen como ocultos en los listados. Los atributos del disco no cambian. La opción se "
            L"guarda y está activada inicialmente. Actualice la carpeta tras cambiarla; mostrar archivos "
            L"ocultos permite ver estos elementos.\r\n\r\nGENERAL\r\nSeleccione el idioma en Configuración; "
            L"se guardará para el próximo inicio. Inicialmente se usa el idioma de la interfaz de Windows o, "
            L"si no es compatible, el inglés de Estados Unidos. La ayuda integrada funciona sin "
            L"conexión.\r\n\r\nIniciar con Windows: Inicia Pilox automáticamente al iniciar sesión en "
            L"Windows.\r\n\r\nGUARDAR LA CONFIGURACIÓN EN "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nLa exportación guarda una copia de los "
            L"ajustes en un archivo XML elegido. La importación carga y guarda los ajustes de un archivo "
            L"XML.\r\n\r\nAYUDA\r\nF1 — Ayuda.\r\n\r\nEn Ayuda y Acerca de, Ctrl+F abre la búsqueda, F3 y "
            L"Mayús+F3 buscan la coincidencia siguiente y anterior, y Ctrl+P abre la impresión. Windows 11 "
            L"utiliza el nuevo diálogo de impresión del sistema. Cerrar estos formularios no cierra "
            L"Pilox.\r\n\r\nCOMPATIBILIDAD\r\nPilox está diseñado para Windows 8, Windows Server 2012 y "
            L"versiones posteriores. Algunas funciones requieren Windows 11 x64. Las opciones no aplicables "
            L"al sistema aparecen atenuadas y no están disponibles."
        },
    }),
    DefineLanguage(LANG_IT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox è già in esecuzione nell’area di notifica." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Questo programma non supporta la versione di Windows in esecuzione sul computer."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Download dei file necessari…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Titoli Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barre del titolo senza tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Titoli Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Titoli Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Finestre" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Barra delle applicazioni" },
        LocalizedText{ TXT_START_TAB, L"Menu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Esplora file" },
        LocalizedText{ TXT_GENERAL_TAB, L"Generale" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importa &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Esporta X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Documento di testo (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Il file non contiene impostazioni Pilox valide." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Impossibile esportare le impostazioni." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Avvisa in caso di modifiche non salvate" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Salvare le modifiche alle impostazioni prima di chiudere?\r\n\r\nSe non vengono salvate, tutte "
            L"le modifiche non salvate andranno perse."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Salva le impostazioni in &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Avvia con &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Stampa non riuscita." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Cerca all’indietro" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Fine riga" },
        LocalizedText{ TXT_FIND_FAILED, L"Ricerca non riuscita." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Maiuscole/minuscole" },
        LocalizedText{ TXT_FIND_NEXT, L"Trova successivo" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Testo non trovato." },
        LocalizedText{ TXT_FIND_REGEX, L"Espressione regolare" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Espressione regolare non valida.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Inizio riga" },
        LocalizedText{ TXT_FIND_TITLE, L"Trova — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Parole intere" },
        LocalizedText{ TXT_FIND_WHAT, L"Trova:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Impostazione pagina non riuscita." },
        LocalizedText{ TXT_REGEX_INVALID, L"Espressione regolare non valida." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Sequenza di escape non valida." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Parentesi quadra mancante o inattesa." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Parentesi mancante o inattesa." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ripetizione non valida." },
        LocalizedText{ TXT_REGEX_RANGE, L"Intervallo di caratteri non valido." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"L’espressione è troppo complessa." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Anima la freccia delle icone nascoste" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab nello stile di Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menu contestuali immersivi di Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Nascondi titolo e icona di Esplora file" },
        LocalizedText{ TXT_COMPACT_START, L"Menu Start compatto" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Disattiva lo scorrimento fluido" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Mostra sempre le barre di scorrimento" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Icona Impostazioni" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Offri sempre l’apertura del percorso del file" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centro notifiche" },
        LocalizedText{ TXT_SETTINGS, L"Impostazioni" },
        LocalizedText{ TXT_SAVE, L"Salva" },
        LocalizedText{ TXT_CANCEL, L"Annulla" },
        LocalizedText{ TXT_APPLY, L"Applica" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistema" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Aspetto delle finestre" },
        LocalizedText{ TXT_HELP, L"Guida" },
        LocalizedText{ TXT_ABOUT, L"Informazioni" },
        LocalizedText{ TXT_CLOSE, L"Chiudi" },
        LocalizedText{ TXT_LANGUAGE, L"&Lingua applicazione:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versione:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Piattaforma di destinazione:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Sito web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Guida" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visita il sito web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Impossibile aprire il sito nel browser predefinito." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Impossibile copiare l’URL negli Appunti." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Impossibile copiare le informazioni negli Appunti."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"La risorsa della licenza non è disponibile." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Apri nel browser predefinito" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copia &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copia &informazioni" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizzazione nativa di Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Angoli delle finestre squadrati" },
        LocalizedText{ TXT_BASIC_THEME, L"Titoli Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Nascondi file e cartelle che iniziano con un punto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra delle applicazioni compatta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usa il controllo del volume retrò" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Angoli delle finestre originali" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Le librerie precedenti di Pilox sono ancora in uso. L’aggiornamento verrà completato dopo il "
            L"riavvio di Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Impossibile completare l’operazione." },
        LocalizedText{ TXT_EXIT, L"Esci" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Italiano" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"it-IT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox viene eseguito nell’area di notifica. Fare clic con il pulsante destro sulla sua "
            L"icona per aprire il menu.\r\n\r\nImpostazioni · Guida · Informazioni · "
            L"Esci\r\n\r\nIMPOSTAZIONI\r\n«Salva» salva le scelte e chiude la finestra prima "
            L"dell’attivazione. «Applica» salva le scelte e lascia aperta la finestra. Gli errori di "
            L"attivazione non eliminano le scelte salvate.\r\n\r\nAnnulla: Annulla le modifiche non ancora "
            L"applicate.\r\n\r\nLa scheda selezionata e lo stato delle finestre vengono salvati "
            L"nell’archivio scelto. La rotellina sulle intestazioni delle schede che non rientrano le scorre "
            L"senza cambiare la scheda selezionata.\r\n\r\nChiudendo le impostazioni con modifiche non "
            L"salvate viene chiesto se salvarle. L’avviso è attivo per impostazione predefinita e può essere "
            L"disattivato nella scheda Generale.\r\n\r\nFINESTRE\r\nAlt+Tab nello stile di Windows 10: "
            L"Selettore Alt+Tab indipendente con anteprime delle finestre. Disattivandolo si ripristina il "
            L"selettore precedente.\r\n\r\nAngoli delle finestre squadrati: Sostituisce gli angoli "
            L"arrotondati delle finestre con angoli squadrati.\r\n\r\nASPETTO DELLE FINESTRE\r\n1. "
            L"Sistema\r\n2. Barre del titolo senza tema\r\n3. Titoli Windows Basic\r\n4. Titoli Windows "
            L"Standard\r\n5. Titoli Windows Classic\r\n\r\n«Sistema» ripristina la cornice di sistema. "
            L"«Titoli Windows Basic», «Titoli Windows Standard» e «Titoli Windows Classic» cambiano solo "
            L"barre del titolo e cornici, senza modificare i controlli interni.\r\n\r\nBarre del titolo "
            L"senza tema: Modifica solo le barre del titolo e le cornici delle finestre. I controlli interni "
            L"restano invariati.\r\n\r\nLe finestre delle cartelle di Esplora file restano "
            L"escluse.\r\n\r\nBARRA DELLE APPLICAZIONI\r\nBarra delle applicazioni compatta: Rende più "
            L"compatta la barra delle applicazioni di Windows 11. La disattivazione o la chiusura ripristina "
            L"la disposizione originale.\r\n\r\nUsa il controllo del volume retrò: Selezionato: controllo "
            L"del volume originale di Windows 7. Non selezionato: controllo di Windows 10. Richiede la barra "
            L"delle applicazioni compatta.\r\n\r\nAnima la freccia delle icone nascoste: Disattivando "
            L"l’opzione, la freccia delle icone nascoste rimane ferma.\r\n\r\nLa finestra di avanzamento "
            L"appare solo durante il download dei file necessari dopo un avvio manuale. Il riutilizzo dei "
            L"file salvati non mostra la finestra.\r\n\r\nMENU START\r\nMostra il menu Start originale di "
            L"Windows 10 indipendentemente dalla barra delle applicazioni. Disattivandolo o uscendo si "
            L"ripristina la modalità precedente. Richiede Windows 11 x64. Nel menu Start compatto, "
            L"«Disattiva lo scorrimento fluido» disattiva lo scorrimento fluido con la rotellina; lascia la "
            L"casella deselezionata per mantenere lo scorrimento originale.\r\n\r\nMostra sempre le barre di "
            L"scorrimento: Attivo per impostazione predefinita. In Start compatto, le barre necessarie "
            L"restano visibili senza passare il puntatore. Disattivare per seguire l’impostazione di "
            L"Windows. Applicando questa modifica, Start viene ricaricato.\r\n\r\nOffri sempre l’apertura "
            L"del percorso del file: Aggiunge al menu di un’applicazione un comando per aprire il percorso "
            L"del relativo file.\r\n\r\nIcona Impostazioni: Attiva per impostazione predefinita. Mostra il "
            L"pulsante Impostazioni originale nella colonna sinistra di Start compatto. Apre le stesse "
            L"Impostazioni di Windows di Win+I.\r\n\r\nESPLORA FILE\r\nMenu contestuali immersivi di Windows "
            L"10 e la possibilità di nascondere titolo e icona delle finestre delle cartelle sono opzioni "
            L"separate nelle impostazioni. Entrambe vengono salvate; titolo e icona restano visibili per "
            L"impostazione predefinita.\r\n\r\nNascondi file e cartelle che iniziano con un punto: I nomi "
            L"che iniziano con un punto (come .git) risultano nascosti negli elenchi. Gli attributi sul "
            L"disco non cambiano. La scelta viene salvata ed è inizialmente attivata. Aggiornare la cartella "
            L"dopo la modifica; la visualizzazione dei file nascosti rivela questi "
            L"elementi.\r\n\r\nGENERALE\r\nScegliere la lingua nelle impostazioni; la scelta viene salvata "
            L"per il prossimo avvio. La lingua iniziale segue l’interfaccia di Windows, altrimenti viene "
            L"usato l’inglese americano. La guida integrata funziona senza connessione.\r\n\r\nAvvia con "
            L"Windows: Avvia Pilox automaticamente all’accesso a Windows.\r\n\r\nSALVA LE IMPOSTAZIONI IN "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nL’esportazione salva una copia delle "
            L"impostazioni in un file XML scelto. L’importazione carica e salva le impostazioni da un file "
            L"XML.\r\n\r\nGUIDA\r\nF1 — Guida.\r\n\r\nIn Guida e Informazioni, Ctrl+F apre la ricerca, F3 e "
            L"Maiusc+F3 cercano la corrispondenza successiva e precedente, e Ctrl+P apre la stampa. Windows "
            L"11 usa la nuova finestra di stampa di sistema. Chiudere questi moduli lascia Pilox in "
            L"esecuzione.\r\n\r\nCOMPATIBILITÀ\r\nPilox è destinato a Windows 8, Windows Server 2012 e "
            L"versioni successive. Alcune funzioni richiedono Windows 11 x64. Le opzioni non applicabili al "
            L"sistema sono disattivate e visualizzate in grigio."
        },
    }),
    DefineLanguage(LANG_PT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox já está em execução na área de notificação." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Este programa não suporta a versão do Windows em execução no seu computador."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"A transferir os ficheiros necessários…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Títulos Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barras de título sem tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Títulos Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Títulos Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Janelas" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Barra de tarefas" },
        LocalizedText{ TXT_START_TAB, L"Menu Iniciar" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorador" },
        LocalizedText{ TXT_GENERAL_TAB, L"Geral" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importar &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportar X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Documento de Texto (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"O ficheiro não contém definições válidas do Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Não foi possível exportar as definições." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Avisar sobre alterações não guardadas" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Pretende guardar as alterações às definições antes de fechar?\r\n\r\nSe não as guardar, todas "
            L"as alterações não guardadas serão perdidas."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Guardar as definições em &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Iniciar com o &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"A impressão falhou." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Pesquisar para trás" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Fim da linha" },
        LocalizedText{ TXT_FIND_FAILED, L"A pesquisa falhou." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Distinguir maiúsculas" },
        LocalizedText{ TXT_FIND_NEXT, L"Localizar seguinte" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texto não encontrado." },
        LocalizedText{ TXT_FIND_REGEX, L"Expressão regular" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expressão regular inválida.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Início da linha" },
        LocalizedText{ TXT_FIND_TITLE, L"Localizar — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Palavras inteiras" },
        LocalizedText{ TXT_FIND_WHAT, L"Localizar:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"A configuração da página falhou." },
        LocalizedText{ TXT_REGEX_INVALID, L"Expressão regular inválida." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Sequência de escape inválida." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Parêntese reto em falta ou inesperado." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Parêntese em falta ou inesperado." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Repetição inválida." },
        LocalizedText{ TXT_REGEX_RANGE, L"Intervalo de caracteres inválido." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"A expressão é demasiado complexa." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animar a seta dos ícones ocultos" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab ao estilo do Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus de contexto imersivos do Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ocultar título e ícone do Explorador" },
        LocalizedText{ TXT_COMPACT_START, L"Menu Iniciar compacto" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Desativar o deslocamento suave" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Mostrar sempre as barras de deslocamento" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ícone Definições" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Oferecer sempre abrir a localização do ficheiro" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centro de notificações" },
        LocalizedText{ TXT_SETTINGS, L"Definições" },
        LocalizedText{ TXT_SAVE, L"Guardar" },
        LocalizedText{ TXT_CANCEL, L"Cancelar" },
        LocalizedText{ TXT_APPLY, L"Aplicar" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistema" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Aspeto das janelas" },
        LocalizedText{ TXT_HELP, L"Ajuda" },
        LocalizedText{ TXT_ABOUT, L"Acerca de" },
        LocalizedText{ TXT_CLOSE, L"Fechar" },
        LocalizedText{ TXT_LANGUAGE, L"&Idioma da aplicação:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versão:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Plataforma de destino:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Site:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Ajuda" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Visitar o site %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Não é possível abrir o sítio no navegador predefinido." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED,
            L"Não foi possível copiar o URL para a área de transferência."
        },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Não foi possível copiar as informações para a área de transferência."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"O recurso da licença não está disponível." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Abrir no navegador predefinido" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiar &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiar &informações" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalização nativa do Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Cantos das janelas quadrados" },
        LocalizedText{ TXT_BASIC_THEME, L"Títulos Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ocultar ficheiros e pastas cujo nome começa por um ponto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra de tarefas compacta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usar o controlo de volume retro" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Cantos das janelas originais" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"As bibliotecas anteriores do Pilox ainda estão em utilização. A atualização será concluída "
            L"após reiniciar o Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Não foi possível concluir a operação." },
        LocalizedText{ TXT_EXIT, L"Sair" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Português" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"pt-PT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILIZAÇÃO\r\nO Pilox funciona na área de notificação. Clique com o botão direito no ícone "
            L"para abrir o menu.\r\n\r\nDefinições · Ajuda · Acerca de · Sair\r\n\r\nDEFINIÇÕES\r\n«Guardar» "
            L"guarda as opções e fecha a janela antes da ativação. «Aplicar» guarda as opções e mantém a "
            L"janela aberta. As falhas de ativação não apagam as opções guardadas.\r\n\r\nCancelar: Descarta "
            L"as alterações que ainda não foram aplicadas.\r\n\r\nO separador selecionado e o estado das "
            L"janelas são guardados no armazenamento escolhido. A roda sobre os cabeçalhos dos separadores "
            L"que não cabem desloca-os sem mudar o separador selecionado.\r\n\r\nAo fechar as definições com "
            L"alterações por guardar, é perguntado se pretende guardá-las. Este aviso está ativado por "
            L"predefinição e pode ser desativado no separador Geral.\r\n\r\nJANELAS\r\nAlt+Tab ao estilo do "
            L"Windows 10: Alternador Alt+Tab independente com pré-visualizações de janelas. Desativar "
            L"restaura o alternador anterior.\r\n\r\nCantos das janelas quadrados: Altera os cantos "
            L"arredondados das janelas para cantos retos.\r\n\r\nASPETO DAS JANELAS\r\n1. Sistema\r\n2. "
            L"Barras de título sem tema\r\n3. Títulos Windows Basic\r\n4. Títulos Windows Standard\r\n5. "
            L"Títulos Windows Classic\r\n\r\n«Sistema» repõe a moldura do sistema. «Títulos Windows Basic», "
            L"«Títulos Windows Standard» e «Títulos Windows Classic» alteram apenas as barras de título e as "
            L"molduras, sem modificar os controlos internos.\r\n\r\nBarras de título sem tema: Altera apenas "
            L"as barras de título e as molduras das janelas. Os controlos internos permanecem "
            L"inalterados.\r\n\r\nAs janelas de pastas do Explorador continuam excluídas.\r\n\r\nBARRA DE "
            L"TAREFAS\r\nBarra de tarefas compacta: Torna a barra de tarefas do Windows 11 mais compacta. "
            L"Desativar ou sair repõe a disposição original.\r\n\r\nUsar o controlo de volume retro: "
            L"Selecionado: controlo de volume original do Windows 7. Não selecionado: controlo do Windows "
            L"10. Requer a barra de tarefas compacta.\r\n\r\nAnimar a seta dos ícones ocultos: Desativar "
            L"mantém imóvel a seta dos ícones ocultos.\r\n\r\nA janela de progresso só aparece durante a "
            L"transferência de ficheiros necessários após um início manual. A reutilização de ficheiros "
            L"guardados não apresenta a janela.\r\n\r\nMENU INICIAR\r\nMostra o menu Iniciar original do "
            L"Windows 10 independentemente da barra de tarefas. Desativar ou sair restaura o modo anterior. "
            L"Requer Windows 11 x64. No menu Iniciar compacto, «Desativar o deslocamento suave» desativa o "
            L"deslocamento suave com a roda do rato; deixe a caixa desmarcada para manter o deslocamento "
            L"original.\r\n\r\nMostrar sempre as barras de deslocamento: Ativado por predefinição. No "
            L"Iniciar compacto, as barras necessárias permanecem visíveis sem passar o ponteiro. Desative "
            L"para seguir a definição do Windows. Aplicar esta alteração recarrega o "
            L"Iniciar.\r\n\r\nOferecer sempre abrir a localização do ficheiro: Adiciona ao menu de uma "
            L"aplicação um comando para abrir a localização do respetivo ficheiro.\r\n\r\nÍcone Definições: "
            L"Ativado por predefinição. Mostra o botão Definições original na coluna esquerda do Iniciar "
            L"compacto. Abre as mesmas Definições do Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenus de "
            L"contexto imersivos do Windows 10 e a ocultação do título e ícone das janelas de pastas são "
            L"opções independentes nas Definições. Ambas são guardadas; a ocultação está desativada por "
            L"predefinição.\r\n\r\nOcultar ficheiros e pastas cujo nome começa por um ponto: Os nomes que "
            L"começam por um ponto (como .git) são indicados como ocultos nas listagens. Os atributos no "
            L"disco não mudam. A escolha é guardada e começa ativada. Atualize a pasta após mudar a opção; "
            L"mostrar ficheiros ocultos continua a revelar estes elementos.\r\n\r\nGERAL\r\nEscolha o idioma "
            L"nas definições; a seleção será guardada. Inicialmente é usado o idioma da interface do Windows "
            L"ou, se não for suportado, o inglês dos Estados Unidos. A ajuda integrada funciona sem ligação "
            L"à Internet.\r\n\r\nIniciar com o Windows: Inicia o Pilox automaticamente ao iniciar sessão no "
            L"Windows.\r\n\r\nGUARDAR AS DEFINIÇÕES EM "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nA exportação guarda uma cópia das "
            L"definições num ficheiro XML escolhido. A importação carrega e guarda as definições de um "
            L"ficheiro XML.\r\n\r\nAJUDA\r\nF1 — Ajuda.\r\n\r\nNa Ajuda e em Acerca de, Ctrl+F abre a "
            L"pesquisa, F3 e Shift+F3 procuram a correspondência seguinte e anterior, e Ctrl+P abre a "
            L"impressão. O Windows 11 utiliza o novo diálogo de impressão do sistema. Fechar estes "
            L"formulários mantém o Pilox em execução.\r\n\r\nCOMPATIBILIDADE\r\nO Pilox destina-se ao "
            L"Windows 8, Windows Server 2012 e versões posteriores. Algumas funções exigem o Windows 11 x64. "
            L"As opções não aplicáveis ao sistema estão esbatidas e indisponíveis."
        },
    }),
    DefineLanguage(LANG_PL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox jest już uruchomiony w obszarze powiadomień." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ten program nie obsługuje wersji systemu Windows uruchomionej na tym komputerze."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Pobieranie wymaganych plików…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Paski tytułu Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Paski tytułu bez motywu" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Paski tytułu Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Paski tytułu Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Okna" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Pasek zadań" },
        LocalizedText{ TXT_START_TAB, L"Menu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Eksplorator" },
        LocalizedText{ TXT_GENERAL_TAB, L"Ogólne" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importuj &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Eksportuj X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Dokument tekstowy (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Plik nie zawiera prawidłowych ustawień Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nie udało się wyeksportować ustawień." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Ostrzegaj o niezapisanych zmianach" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Czy zapisać zmiany w ustawieniach przed zamknięciem?\r\n\r\nJeśli ich nie zapiszesz, wszystkie "
            L"niezapisane zmiany zostaną utracone."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Zapisuj ustawienia w formacie &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Uruchamiaj z &systemem Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Drukowanie nie powiodło się." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Szukaj wstecz" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Koniec wiersza" },
        LocalizedText{ TXT_FIND_FAILED, L"Wyszukiwanie nie powiodło się." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Uwzględnij wielkość liter" },
        LocalizedText{ TXT_FIND_NEXT, L"Znajdź następny" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Nie znaleziono tekstu." },
        LocalizedText{ TXT_FIND_REGEX, L"Wyrażenie regularne" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Nieprawidłowe wyrażenie regularne.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Początek wiersza" },
        LocalizedText{ TXT_FIND_TITLE, L"Znajdź — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Całe wyrazy" },
        LocalizedText{ TXT_FIND_WHAT, L"Znajdź:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Ustawienie strony nie powiodło się." },
        LocalizedText{ TXT_REGEX_INVALID, L"Nieprawidłowe wyrażenie regularne." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Nieprawidłowa sekwencja ucieczki." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Brakujący lub nieoczekiwany nawias kwadratowy." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Brakujący lub nieoczekiwany nawias okrągły." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Nieprawidłowe powtórzenie." },
        LocalizedText{ TXT_REGEX_RANGE, L"Nieprawidłowy zakres znaków." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Wyrażenie jest zbyt złożone." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animuj strzałkę ukrytych ikon" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab w stylu Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Immersyjne menu kontekstowe Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ukryj tytuł i ikonę Eksploratora" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktowe menu Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Wyłącz płynne przewijanie" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Zawsze pokazuj paski przewijania" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona Ustawienia" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Zawsze oferuj otwarcie lokalizacji pliku" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centrum powiadomień" },
        LocalizedText{ TXT_SETTINGS, L"Ustawienia" },
        LocalizedText{ TXT_SAVE, L"Zapisz" },
        LocalizedText{ TXT_CANCEL, L"Anuluj" },
        LocalizedText{ TXT_APPLY, L"Zastosuj" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systemowy" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Wygląd okien" },
        LocalizedText{ TXT_HELP, L"Pomoc" },
        LocalizedText{ TXT_ABOUT, L"O programie" },
        LocalizedText{ TXT_CLOSE, L"Zamknij" },
        LocalizedText{ TXT_LANGUAGE, L"Język &aplikacji:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Wersja:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Platforma docelowa:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Witryna:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoc" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Odwiedź witrynę %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Nie można otworzyć witryny w domyślnej przeglądarce." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Nie można skopiować adresu URL do schowka." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Nie można skopiować informacji do schowka." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Zasób licencji jest niedostępny." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otwórz w domyślnej przeglądarce" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiuj &adres URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiuj &informacje" },
        LocalizedText{ TXT_DESCRIPTION, L"Natywne dostosowywanie systemu Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Ostre narożniki okien" },
        LocalizedText{ TXT_BASIC_THEME, L"Paski tytułu Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ukrywaj pliki i foldery z nazwą zaczynającą się od kropki" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktowy pasek zadań" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Używaj regulatora głośności w stylu retro" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pierwotne narożniki okien" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starsze biblioteki Pilox są nadal używane. Aktualizacja zostanie ukończona po ponownym "
            L"uruchomieniu systemu Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nie można ukończyć operacji." },
        LocalizedText{ TXT_EXIT, L"Zakończ" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Polski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"pl-PL" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UŻYCIE\r\nPilox działa w obszarze powiadomień. Kliknij jego ikonę prawym przyciskiem myszy, "
            L"aby otworzyć menu.\r\n\r\nUstawienia · Pomoc · O programie · "
            L"Zakończ\r\n\r\nUSTAWIENIA\r\n„Zapisz” zapisuje wybór i zamyka okno przed aktywacją. „Zastosuj” "
            L"zapisuje wybór i pozostawia okno otwarte. Błędy aktywacji nie usuwają zapisanych "
            L"ustawień.\r\n\r\nAnuluj: Odrzuca zmiany, które nie zostały jeszcze zastosowane.\r\n\r\nWybrana "
            L"karta i stan okien są zapisywane w wybranym miejscu przechowywania. Kółko myszy nad "
            L"niemieszczącymi się nagłówkami kart przewija je bez zmiany wybranej karty.\r\n\r\nZamknięcie "
            L"ustawień z niezapisanymi zmianami wyświetla pytanie o ich zapisanie. Ostrzeżenie jest "
            L"domyślnie włączone i można je wyłączyć na karcie Ogólne.\r\n\r\nOKNA\r\nAlt+Tab w stylu "
            L"Windows 10: Niezależny przełącznik Alt+Tab z podglądem okien. Wyłączenie przywraca poprzedni "
            L"przełącznik.\r\n\r\nOstre narożniki okien: Zmienia zaokrąglone narożniki okien na "
            L"ostre.\r\n\r\nWYGLĄD OKIEN\r\n1. Systemowy\r\n2. Paski tytułu bez motywu\r\n3. Paski tytułu "
            L"Windows Basic\r\n4. Paski tytułu Windows Standard\r\n5. Paski tytułu Windows "
            L"Classic\r\n\r\n„Systemowy” przywraca ramkę systemową. „Paski tytułu Windows Basic”, „Paski "
            L"tytułu Windows Standard” i „Paski tytułu Windows Classic” zmieniają tylko paski tytułu i "
            L"ramki, bez zmiany elementów wewnątrz okien.\r\n\r\nPaski tytułu bez motywu: Zmienia tylko "
            L"paski tytułu i ramki okien. Wewnętrzne elementy sterujące pozostają bez zmian.\r\n\r\nOkna "
            L"folderów Eksploratora pozostają wykluczone.\r\n\r\nPASEK ZADAŃ\r\nKompaktowy pasek zadań: "
            L"Zmniejsza pasek zadań systemu Windows 11. Wyłączenie lub zamknięcie przywraca pierwotny "
            L"układ.\r\n\r\nUżywaj regulatora głośności w stylu retro: Zaznaczone: oryginalny regulator "
            L"głośności Windows 7. Niezaznaczone: regulator Windows 10. Wymaga kompaktowego paska "
            L"zadań.\r\n\r\nAnimuj strzałkę ukrytych ikon: Wyłączenie pozostawia strzałkę ukrytych ikon "
            L"nieruchomą.\r\n\r\nOkno postępu pojawia się tylko podczas pobierania wymaganych plików po "
            L"ręcznym uruchomieniu. Korzystanie z zapisanych plików nie wyświetla okna.\r\n\r\nMENU "
            L"START\r\nWyświetla oryginalne menu Start systemu Windows 10 niezależnie od paska zadań. "
            L"Wyłączenie lub zakończenie przywraca poprzedni tryb. Wymaga Windows 11 x64. W kompaktowym menu "
            L"Start opcja „Wyłącz płynne przewijanie” wyłącza płynne przewijanie kółkiem myszy; pozostaw ją "
            L"niezaznaczoną, aby zachować oryginalne przewijanie.\r\n\r\nZawsze pokazuj paski przewijania: "
            L"Domyślnie włączone. W kompaktowym menu Start potrzebne paski przewijania są widoczne bez "
            L"najeżdżania wskaźnikiem. Wyłącz tę opcję, aby używać ustawienia Windows. Zastosowanie zmiany "
            L"ponownie ładuje Start.\r\n\r\nZawsze oferuj otwarcie lokalizacji pliku: Dodaje do menu "
            L"aplikacji polecenie otwierające lokalizację jej pliku.\r\n\r\nIkona Ustawienia: Domyślnie "
            L"włączona. Pokazuje oryginalny przycisk Ustawienia w lewej kolumnie kompaktowego menu Start. "
            L"Otwiera te same ustawienia Windows co Win+I.\r\n\r\nEKSPLORATOR\r\nImmersyjne menu kontekstowe "
            L"Windows 10 oraz ukrywanie tytułów i ikon okien folderów to osobne opcje w Ustawieniach. Obie "
            L"są zapisywane; ukrywanie jest domyślnie wyłączone.\r\n\r\nUkrywaj pliki i foldery z nazwą "
            L"zaczynającą się od kropki: Nazwy zaczynające się od kropki (np. .git) są zgłaszane na listach "
            L"jako ukryte. Atrybuty na dysku nie zmieniają się. Wybór jest zapisywany i początkowo włączony. "
            L"Po przełączeniu odśwież folder; włączenie pokazywania ukrytych plików nadal je "
            L"ujawnia.\r\n\r\nOGÓLNE\r\nWybierz język w ustawieniach; wybór zostanie zapisany na następne "
            L"uruchomienie. Początkowo używany jest język interfejsu Windows lub amerykański angielski. "
            L"Wbudowana pomoc działa bez Internetu.\r\n\r\nUruchamiaj z systemem Windows: Uruchamia Pilox "
            L"automatycznie po zalogowaniu do systemu Windows.\r\n\r\nZAPISUJ USTAWIENIA W FORMACIE "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksport zapisuje kopię ustawień w "
            L"wybranym pliku XML. Import wczytuje i zapisuje ustawienia z pliku XML.\r\n\r\nPOMOC\r\nF1 — "
            L"Pomoc.\r\n\r\nW Pomocy i oknie O programie Ctrl+F otwiera wyszukiwanie, F3 i Shift+F3 szukają "
            L"następnego i poprzedniego dopasowania, a Ctrl+P otwiera drukowanie. Windows 11 używa nowego "
            L"systemowego okna drukowania. Zamknięcie tych formularzy nie zamyka "
            L"Piloxa.\r\n\r\nZGODNOŚĆ\r\nPilox jest przeznaczony dla systemów Windows 8, Windows Server 2012 "
            L"i nowszych. Niektóre funkcje wymagają Windows 11 x64. Opcje nieodpowiednie dla danego systemu "
            L"są wyszarzone i niedostępne."
        },
    }),
    DefineLanguage(LANG_SK, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox už beží v oblasti oznámení." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Tento program nepodporuje verziu systému Windows, ktorú používate."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Prebieha sťahovanie potrebných súborov…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Záhlavia Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Záhlavia bez motívu" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Záhlavia Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Záhlavia Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Okná" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Panel úloh" },
        LocalizedText{ TXT_START_TAB, L"Ponuka Štart" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Prieskumník" },
        LocalizedText{ TXT_GENERAL_TAB, L"Všeobecné" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importovať &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportovať X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textový dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Súbor neobsahuje platné nastavenia Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nastavenia sa nepodarilo exportovať." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozorniť na neuložené zmeny" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Chcete pred zatvorením uložiť zmeny nastavení?\r\n\r\nAk ich neuložíte, všetky neuložené zmeny "
            L"sa stratia."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Nastavenia ukladať do &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Spúšťať s &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Dokument sa nepodarilo vytlačiť." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Hľadať &dozadu" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"K&oniec riadka" },
        LocalizedText{ TXT_FIND_FAILED, L"Hľadanie sa nepodarilo dokončiť." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Rozlišovať &veľkosť písmen" },
        LocalizedText{ TXT_FIND_NEXT, L"Hľadať ď&alej" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Nebola nájdená žiadna zhoda." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regulárny výraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulárny výraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Začiato&k riadka" },
        LocalizedText{ TXT_FIND_TITLE, L"%s — Hľadať" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Iba &celé slová" },
        LocalizedText{ TXT_FIND_WHAT, L"&Hľadať:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Vzhľad strany sa nepodarilo otvoriť." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neplatný regulárny výraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neplatná riadiaca sekvencia." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Chýbajúca alebo nadbytočná hranatá zátvorka." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Chýbajúca alebo nadbytočná okrúhla zátvorka." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neplatný zápis opakovania." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neplatný rozsah znakov." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Výraz je na vyhodnotenie príliš zložitý." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animovať šípku skrytých ikon" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab v štýle Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Pohlcujúce kontextové ponuky Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Skryť titulok a ikonu Prieskumníka" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktná ponuka Štart" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Vypnúť plynulé posúvanie" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vždy zobrazovať posúvače" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona Nastavenia" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Vždy ponúkať otvorenie umiestnenia súboru" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centrum oznámení" },
        LocalizedText{ TXT_SETTINGS, L"Nastavenia" },
        LocalizedText{ TXT_SAVE, L"Uložiť" },
        LocalizedText{ TXT_CANCEL, L"Zrušiť" },
        LocalizedText{ TXT_APPLY, L"Použiť" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systémový" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Vzhľad okien" },
        LocalizedText{ TXT_HELP, L"Pomoc" },
        LocalizedText{ TXT_ABOUT, L"O programe" },
        LocalizedText{ TXT_CLOSE, L"Zavrieť" },
        LocalizedText{ TXT_LANGUAGE, L"&Jazyk aplikácie:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verzia:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Cieľová platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoc" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Navštíviť web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Web nemožno otvoriť v predvolenom prehliadači." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Adresu URL nemožno skopírovať do schránky." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Informácie nemožno skopírovať do schránky." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Prostriedok s licenciou nie je k dispozícii." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvoriť v predvolenom prehliadači" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopírovať &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopírovať &informácie" },
        LocalizedText{ TXT_DESCRIPTION, L"Natívne úpravy prostredia Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Ostré rohy okien" },
        LocalizedText{ TXT_BASIC_THEME, L"Záhlavia Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skryť súbory a priečinky začínajúce bodkou" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktný panel úloh" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Použiť retro ovládač hlasitosti" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pôvodné rohy okien" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Staršie knižnice Piloxu sa stále používajú. Aktualizácia sa dokončí po reštartovaní Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operáciu sa nepodarilo dokončiť." },
        LocalizedText{ TXT_EXIT, L"Koniec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenčina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sk-SK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITIE\r\nPilox beží v oblasti oznámení. Kliknutím pravým tlačidlom na jeho ikonu otvoríte "
            L"ponuku.\r\n\r\nNastavenia · Pomoc · O programe · Koniec\r\n\r\nNASTAVENIA\r\n„Uložiť“ uloží "
            L"voľby a zatvorí okno pred ich aktiváciou. „Použiť“ uloží voľby a ponechá okno otvorené. "
            L"Zlyhanie aktivácie nemaže uložené voľby.\r\n\r\nZrušiť: Zahodí zmeny, ktoré ešte neboli "
            L"použité.\r\n\r\nZvolená karta a stav okien sa ukladajú do vybraného úložiska. Koliesko nad "
            L"pretekajúcimi záhlaviami kariet posúva záhlavia bez zmeny vybranej karty.\r\n\r\nPri zatváraní "
            L"nastavení s neuloženými zmenami sa zobrazí otázka, či sa majú uložiť. Upozornenie je "
            L"predvolene zapnuté a možno ho vypnúť na karte Všeobecné.\r\n\r\nOKNÁ\r\nAlt+Tab v štýle "
            L"Windows 10: Samostatný prepínač Alt+Tab v štýle Windows 10. Vypnutie obnoví predchádzajúci "
            L"prepínač.\r\n\r\nOstré rohy okien: Zmení zaoblené rohy okien na ostré.\r\n\r\nVZHĽAD "
            L"OKIEN\r\n1. Systémový\r\n2. Záhlavia bez motívu\r\n3. Záhlavia Windows Basic\r\n4. Záhlavia "
            L"Windows Standard\r\n5. Záhlavia Windows Classic\r\n\r\n„Systémový“ obnoví systémový rám. "
            L"„Záhlavia Windows Basic“, „Záhlavia Windows Standard“ a „Záhlavia Windows Classic“ menia iba "
            L"záhlavia a rámy, nie vnútorné ovládacie prvky.\r\n\r\nZáhlavia bez motívu: Mení iba záhlavia a "
            L"rámy okien. Vnútorné ovládacie prvky zostávajú bez zmeny.\r\n\r\nOkná priečinkov Prieskumníka "
            L"zostávajú vynechané.\r\n\r\nPANEL ÚLOH\r\nKompaktný panel úloh: Zmenší panel úloh Windows 11. "
            L"Vypnutie alebo ukončenie obnoví pôvodné rozloženie.\r\n\r\nPoužiť retro ovládač hlasitosti: "
            L"Začiarknuté: pôvodný ovládač hlasitosti Windows 7. Nezačiarknuté: ovládač Windows 10. Vyžaduje "
            L"kompaktný panel úloh.\r\n\r\nAnimovať šípku skrytých ikon: Vypnutie ponechá šípku skrytých "
            L"ikon bez animácie.\r\n\r\nOkno priebehu sa zobrazí len pri sťahovaní potrebných súborov po "
            L"ručnom spustení. Použitie uložených súborov okno nezobrazuje.\r\n\r\nPONUKA ŠTART\r\nZobrazí "
            L"pôvodnú ponuku Štart Windows 10 nezávisle od hlavného panela. Vypnutie alebo ukončenie obnoví "
            L"predchádzajúci režim. Vyžaduje Windows 11 x64. V kompaktnej ponuke Štart voľba „Vypnúť plynulé "
            L"posúvanie“ vypína plynulé posúvanie kolieskom; nezaškrtnutá zachová pôvodné "
            L"posúvanie.\r\n\r\nVždy zobrazovať posúvače: Predvolene zapnuté. V kompaktnej ponuke Štart "
            L"zostávajú potrebné posúvače viditeľné bez prejdenia myšou. Po vypnutí sa použije nastavenie "
            L"Windows. Použitie tejto zmeny znovu načíta ponuku Štart.\r\n\r\nVždy ponúkať otvorenie "
            L"umiestnenia súboru: Pridá do ponuky aplikácie príkaz na otvorenie umiestnenia jej "
            L"súboru.\r\n\r\nIkona Nastavenia: Predvolene zapnuté. Zobrazuje pôvodné tlačidlo Nastavenia v "
            L"ľavom stĺpci kompaktnej ponuky Štart. Otvorí rovnaké systémové Nastavenia ako "
            L"Win+I.\r\n\r\nPRIESKUMNÍK\r\nPohlcujúce kontextové ponuky Windows 10 a skrývanie titulku a "
            L"ikony okien priečinkov sú samostatné voľby v Nastaveniach. Obe sa ukladajú; skrývanie je "
            L"predvolene vypnuté.\r\n\r\nSkryť súbory a priečinky začínajúce bodkou: Názvy začínajúce bodkou "
            L"(napr. .git) sa vo výpisoch hlásia ako skryté. Atribúty na disku sa nemenia. Voľba sa ukladá a "
            L"je spočiatku zapnutá. Po prepnutí obnovte priečinok; zobrazenie skrytých súborov ich naďalej "
            L"sprístupní.\r\n\r\nVŠEOBECNÉ\r\nJazyk vyberiete v Nastaveniach; voľba sa uloží na ďalšie "
            L"spustenie. Prvýkrát sa použije jazyk rozhrania Windows alebo americká angličtina. Zabudovaný "
            L"pomocník funguje bez internetu.\r\n\r\nSpúšťať s Windows: Spustí Pilox automaticky po "
            L"prihlásení do Windows.\r\n\r\nNASTAVENIA UKLADAŤ DO "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport uloží kópiu nastavení do "
            L"vybraného súboru XML. Import načíta a uloží nastavenia zo súboru XML.\r\n\r\nPOMOC\r\nF1 — "
            L"Pomoc.\r\n\r\nV Pomoci a O programe otvorí Ctrl+F hľadanie, F3 a Shift+F3 hľadajú ďalšiu a "
            L"predchádzajúcu zhodu a Ctrl+P otvorí tlač. Windows 11 používa nový systémový tlačový dialóg. "
            L"Zatvorenie týchto formulárov neukončí Pilox.\r\n\r\nKOMPATIBILITA\r\nPilox je určený pre "
            L"Windows 8, Windows Server 2012 a novšie. Niektoré funkcie vyžadujú Windows 11 x64. Voľby "
            L"nepoužiteľné v danom systéme sú sivé a neaktívne."
        },
    }),
    DefineLanguage(LANG_DA, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox kører allerede i meddelelsesområdet." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dette program understøtter ikke den version af Windows, der kører på din computer."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Nødvendige filer hentes…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-titellinjer" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Titellinjer uden tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic-titellinjer" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-titellinjer" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Vinduer" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Proceslinje" },
        LocalizedText{ TXT_START_TAB, L"Menuen Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Stifinder" },
        LocalizedText{ TXT_GENERAL_TAB, L"Generelt" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importer &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Eksporter X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstdokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Filen indeholder ikke gyldige Pilox-indstillinger." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Indstillingerne kunne ikke eksporteres." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Advar om ændringer, der ikke er gemt" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Vil du gemme ændringerne i indstillingerne, før du lukker?\r\n\r\nHvis du ikke gemmer dem, går "
            L"alle ændringer, der ikke er gemt, tabt."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Gem indstillinger i &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Start med &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Udskrivning mislykkedes." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Søg baglæns" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Linjeslut" },
        LocalizedText{ TXT_FIND_FAILED, L"Søgningen mislykkedes." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Forskel på store og små bogstaver" },
        LocalizedText{ TXT_FIND_NEXT, L"Find næste" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksten blev ikke fundet." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulært udtryk" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ugyldigt regulært udtryk.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Linjestart" },
        LocalizedText{ TXT_FIND_TITLE, L"Find — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Kun hele ord" },
        LocalizedText{ TXT_FIND_WHAT, L"Find:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Sideopsætning mislykkedes." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ugyldigt regulært udtryk." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ugyldig escape-sekvens." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Manglende eller uventet kantparentes." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Manglende eller uventet parentes." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ugyldig gentagelse." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ugyldigt tegninterval." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Udtrykket er for komplekst." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animér pilen for skjulte ikoner" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Fordybende genvejsmenuer fra Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Skjul Stifinders titel og ikon" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt startmenu" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Deaktiver jævn rulning" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vis altid rullepaneler" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikonet Indstillinger" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Tilbyd altid at åbne filplaceringen" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Meddelelsescenter" },
        LocalizedText{ TXT_SETTINGS, L"Indstillinger" },
        LocalizedText{ TXT_SAVE, L"Gem" },
        LocalizedText{ TXT_CANCEL, L"Annuller" },
        LocalizedText{ TXT_APPLY, L"Anvend" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systemstandard" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Vinduers udseende" },
        LocalizedText{ TXT_HELP, L"Hjælp" },
        LocalizedText{ TXT_ABOUT, L"Om" },
        LocalizedText{ TXT_CLOSE, L"Luk" },
        LocalizedText{ TXT_LANGUAGE, L"Program&sprog:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Målplatform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Websted:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Hjælp" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Besøg webstedet %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Webstedet kan ikke åbnes i standardbrowseren." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-adressen kunne ikke kopieres til udklipsholderen." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Oplysningerne kunne ikke kopieres til udklipsholderen."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licensressourcen er ikke tilgængelig." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Åbn i standardbrowseren" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiér &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiér &oplysninger" },
        LocalizedText{ TXT_DESCRIPTION, L"Tilpasning af Windows med Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Firkantede vindueshjørner" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-titellinjer" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skjul filer og mapper, der begynder med et punktum" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt proceslinje" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Brug lydstyrkekontrollen i retrostil" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Oprindelige vindueshjørner" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Ældre Pilox-biblioteker er stadig i brug. Opdateringen fuldføres, når Windows er genstartet."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Handlingen kunne ikke fuldføres." },
        LocalizedText{ TXT_EXIT, L"Afslut" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Dansk" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"da-DK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"BRUG\r\nPilox kører i meddelelsesområdet. Højreklik på ikonet for at åbne "
            L"menuen.\r\n\r\nIndstillinger · Hjælp · Om · Afslut\r\n\r\nINDSTILLINGER\r\nGem gemmer valgene "
            L"og lukker vinduet før aktivering. Anvend gemmer valgene og holder vinduet åbent. "
            L"Aktiveringsfejl sletter ikke gemte valg.\r\n\r\nAnnuller: Kasserer ændringer, der endnu ikke "
            L"er anvendt.\r\n\r\nDen valgte fane og vinduernes tilstand gemmes i det valgte lager. "
            L"Musehjulet over faneoverskrifter, der ikke kan være der, ruller overskrifterne uden at ændre "
            L"den valgte fane.\r\n\r\nNår indstillinger lukkes med ugemte ændringer, spørges der, om de skal "
            L"gemmes. Advarslen er som standard slået til og kan slås fra på fanen "
            L"Generelt.\r\n\r\nVINDUER\r\nAlt+Tab i Windows 10-stil: Uafhængig Alt+Tab-vinduesskifter med "
            L"miniaturevisninger. Deaktivering gendanner den tidligere vinduesskifter.\r\n\r\nFirkantede "
            L"vindueshjørner: Ændrer afrundede vindueshjørner til firkantede.\r\n\r\nVINDUERS UDSEENDE\r\n1. "
            L"Systemstandard\r\n2. Titellinjer uden tema\r\n3. Windows Basic-titellinjer\r\n4. Windows "
            L"Standard-titellinjer\r\n5. Windows Classic-titellinjer\r\n\r\nSystemstandard gendanner "
            L"systemets ramme. Windows Basic-titellinjer, Windows Standard-titellinjer og Windows "
            L"Classic-titellinjer ændrer kun titellinjer og rammer, ikke kontrolelementerne inde i "
            L"vinduerne.\r\n\r\nTitellinjer uden tema: Ændrer kun titellinjer og vinduesrammer. "
            L"Kontrolelementerne i vinduerne forbliver uændrede.\r\n\r\nStifinders mappevinduer er fortsat "
            L"undtaget.\r\n\r\nPROCESLINJE\r\nKompakt proceslinje: Gør proceslinjen i Windows 11 mere "
            L"kompakt. Deaktivering eller afslutning gendanner det oprindelige layout.\r\n\r\nBrug "
            L"lydstyrkekontrollen i retrostil: Markeret: den oprindelige lydstyrkekontrol fra Windows 7. "
            L"Ikke markeret: kontrollen fra Windows 10. Kræver den kompakte proceslinje.\r\n\r\nAnimér pilen "
            L"for skjulte ikoner: Deaktivering holder pilen til skjulte ikoner stille.\r\n\r\nEt "
            L"statusvindue vises kun ved hentning af nødvendige filer efter manuel start. Genbrug af gemte "
            L"filer viser ikke vinduet.\r\n\r\nMENUEN START\r\nViser den oprindelige startmenu fra Windows "
            L"10 uafhængigt af proceslinjen. Deaktivering eller afslutning gendanner den tidligere tilstand. "
            L"Kræver Windows 11 x64. I den kompakte startmenu slår “Deaktiver jævn rulning” jævn rulning med "
            L"musehjulet fra; lad feltet være umarkeret for at bevare den oprindelige rulning.\r\n\r\nVis "
            L"altid rullepaneler: Som standard slået til. I den kompakte Start-menu er nødvendige "
            L"rullepaneler synlige uden at holde markøren over dem. Slå fra for at følge "
            L"Windows-indstillingen. Anvendelse af ændringen genindlæser Start.\r\n\r\nTilbyd altid at åbne "
            L"filplaceringen: Føjer en kommando til en apps menu, som åbner placeringen af dens "
            L"fil.\r\n\r\nIkonet Indstillinger: Som standard slået til. Viser den oprindelige knap "
            L"Indstillinger i venstre kolonne i den kompakte Start-menu. Den åbner de samme "
            L"Windows-indstillinger som Win+I.\r\n\r\nSTIFINDER\r\nFordybende genvejsmenuer fra Windows 10 "
            L"og skjulte titler og ikoner i mappevinduer er separate valg i Indstillinger. Begge gemmes; "
            L"skjulning er som standard slået fra.\r\n\r\nSkjul filer og mapper, der begynder med et "
            L"punktum: Navne, der begynder med et punktum (f.eks. .git), angives som skjulte i mappelister. "
            L"Attributter på disken ændres ikke. Valget gemmes og er aktiveret fra start. Opdater mappen "
            L"efter ændringen; visning af skjulte filer viser stadig disse "
            L"elementer.\r\n\r\nGENERELT\r\nVælg sproget i indstillingerne; valget gemmes til næste start. "
            L"Første gang bruges Windows-grænsefladens sprog eller amerikansk engelsk. Den indbyggede hjælp "
            L"fungerer uden internet.\r\n\r\nStart med Windows: Starter Pilox automatisk, når du logger på "
            L"Windows.\r\n\r\nGEM INDSTILLINGER I "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksport gemmer en kopi af "
            L"indstillingerne i en valgt XML-fil. Import indlæser og gemmer indstillinger fra en "
            L"XML-fil.\r\n\r\nHJÆLP\r\nF1 — Hjælp.\r\n\r\nI Hjælp og Om åbner Ctrl+F søgning, F3 og Skift+F3 "
            L"finder næste og forrige forekomst, og Ctrl+P åbner udskrivning. Windows 11 bruger systemets "
            L"nye udskriftsdialog. Lukning af disse formularer afslutter ikke "
            L"Pilox.\r\n\r\nKOMPATIBILITET\r\nPilox er beregnet til Windows 8, Windows Server 2012 og nyere. "
            L"Nogle funktioner kræver Windows 11 x64. Indstillinger, der ikke kan bruges på systemet, er "
            L"nedtonede og utilgængelige."
        },
    }),
    DefineLanguage(LANG_FI, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox on jo käynnissä ilmaisinalueella." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Tämä ohjelma ei tue tietokoneessasi käytössä olevaa Windows-versiota."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Ladataan tarvittavia tiedostoja…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic -otsikot" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Otsikkopalkit ilman teemaa" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic -otsikot" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard -otsikot" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Ikkunat" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Tehtäväpalkki" },
        LocalizedText{ TXT_START_TAB, L"Käynnistä-valikko" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Resurssienhallinta" },
        LocalizedText{ TXT_GENERAL_TAB, L"Yleiset" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Tuo &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Vie X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstitiedosto (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Tiedosto ei sisällä kelvollisia Pilox-asetuksia." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Asetuksia ei voitu viedä." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Varoita tallentamattomista muutoksista" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Haluatko tallentaa asetuksiin tehdyt muutokset ennen sulkemista?\r\n\r\nJos et tallenna niitä, "
            L"kaikki tallentamattomat muutokset menetetään."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Tallenna asetukset &XML-muodossa" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Käynnistä &Windowsin mukana" },
        LocalizedText{ TXT_PRINT_FAILED, L"Tulostus epäonnistui." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Etsi taaksepäin" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rivin loppu" },
        LocalizedText{ TXT_FIND_FAILED, L"Haku epäonnistui." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Erota kirjainkoko" },
        LocalizedText{ TXT_FIND_NEXT, L"Etsi seuraava" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekstiä ei löytynyt." },
        LocalizedText{ TXT_FIND_REGEX, L"Säännöllinen lauseke" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Virheellinen säännöllinen lauseke.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Rivin alku" },
        LocalizedText{ TXT_FIND_TITLE, L"Etsi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Vain kokonaiset sanat" },
        LocalizedText{ TXT_FIND_WHAT, L"Etsittävä teksti:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Sivun asetusten muuttaminen epäonnistui." },
        LocalizedText{ TXT_REGEX_INVALID, L"Virheellinen säännöllinen lauseke." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Virheellinen escape-sekvenssi." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Puuttuva tai odottamaton hakasulje." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Puuttuva tai odottamaton sulje." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Virheellinen toisto." },
        LocalizedText{ TXT_REGEX_RANGE, L"Virheellinen merkkialue." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Lauseke on liian monimutkainen." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animoi piilotettujen kuvakkeiden nuoli" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab Windows 10 -tyyliin" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10:n immersiiviset pikavalikot" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Piilota Resurssienhallinnan nimi ja kuvake" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakti Käynnistä-valikko" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Poista pehmeä vieritys käytöstä" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Näytä vierityspalkit aina" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Asetukset-kuvake" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Tarjoa aina tiedoston sijainnin avaaminen" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Ilmoituskeskus" },
        LocalizedText{ TXT_SETTINGS, L"Asetukset" },
        LocalizedText{ TXT_SAVE, L"Tallenna" },
        LocalizedText{ TXT_CANCEL, L"Peruuta" },
        LocalizedText{ TXT_APPLY, L"Käytä" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Järjestelmä" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Ikkunoiden ulkoasu" },
        LocalizedText{ TXT_HELP, L"Ohje" },
        LocalizedText{ TXT_ABOUT, L"Tietoja" },
        LocalizedText{ TXT_CLOSE, L"Sulje" },
        LocalizedText{ TXT_LANGUAGE, L"Sovelluksen &kieli:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versio:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Kohdealusta:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Verkkosivusto:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Ohje" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Käy verkkosivustolla %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Sivustoa ei voi avata oletusselaimessa." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-osoitetta ei voitu kopioida leikepöydälle." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Tietoja ei voitu kopioida leikepöydälle." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisenssiresurssi ei ole käytettävissä." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Avaa oletusselaimessa" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopioi &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopioi &tiedot" },
        LocalizedText{ TXT_DESCRIPTION, L"Windowsin natiivi mukautus." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Suorakulmaiset ikkunankulmat" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic -otsikot" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Piilota pisteellä alkavat tiedostot ja kansiot" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Tiivis tehtäväpalkki" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Käytä retrotyylistä äänenvoimakkuuden säädintä" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Alkuperäiset ikkunankulmat" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Piloxin vanhemmat kirjastot ovat yhä käytössä. Päivitys valmistuu, kun Windows käynnistetään "
            L"uudelleen."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimintoa ei voitu suorittaa loppuun." },
        LocalizedText{ TXT_EXIT, L"Lopeta" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Suomi" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"fi-FI" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KÄYTTÖ\r\nPilox toimii ilmoitusalueella. Avaa valikko napsauttamalla kuvaketta hiiren oikealla "
            L"painikkeella.\r\n\r\nAsetukset · Ohje · Tietoja · Lopeta\r\n\r\nASETUKSET\r\nTallenna "
            L"tallentaa valinnat ja sulkee ikkunan ennen käyttöönottoa. Käytä tallentaa valinnat ja jättää "
            L"ikkunan auki. Käyttöönoton virheet eivät poista tallennettuja valintoja.\r\n\r\nPeruuta: "
            L"Hylkää muutokset, joita ei ole vielä otettu käyttöön.\r\n\r\nValittu välilehti ja ikkunoiden "
            L"tila tallennetaan valittuun tallennuspaikkaan. Hiiren rulla vierittää tilan ylittäviä "
            L"välilehtien otsakkeita muuttamatta valittua välilehteä.\r\n\r\nAsetusten sulkeminen "
            L"tallentamattomien muutosten jälkeen kysyy, tallennetaanko muutokset. Varoitus on oletuksena "
            L"käytössä, ja sen voi poistaa käytöstä Yleiset-välilehdellä.\r\n\r\nIKKUNAT\r\nAlt+Tab Windows "
            L"10 -tyyliin: Erillinen Alt+Tab-ikkunanvaihtaja esikatselukuvilla. Poistaminen käytöstä "
            L"palauttaa edellisen ikkunanvaihtajan.\r\n\r\nSuorakulmaiset ikkunankulmat: Muuttaa pyöristetyt "
            L"ikkunankulmat suorakulmaisiksi.\r\n\r\nIKKUNOIDEN ULKOASU\r\n1. Järjestelmä\r\n2. "
            L"Otsikkopalkit ilman teemaa\r\n3. Windows Basic -otsikot\r\n4. Windows Standard -otsikot\r\n5. "
            L"Windows Classic -otsikot\r\n\r\nJärjestelmä palauttaa järjestelmän kehyksen. Windows Basic "
            L"-otsikot, Windows Standard -otsikot ja Windows Classic -otsikot muuttavat vain otsikkopalkkeja "
            L"ja kehyksiä, eivät ikkunoiden sisäisiä ohjausobjekteja.\r\n\r\nOtsikkopalkit ilman teemaa: "
            L"Muuttaa vain otsikkopalkkeja ja ikkunoiden kehyksiä. Ikkunoiden sisäiset ohjaimet pysyvät "
            L"ennallaan.\r\n\r\nResurssienhallinnan kansioikkunat ohitetaan "
            L"edelleen.\r\n\r\nTEHTÄVÄPALKKI\r\nTiivis tehtäväpalkki: Tekee Windows 11:n tehtäväpalkista "
            L"pienemmän. Poistaminen käytöstä tai sulkeminen palauttaa alkuperäisen asettelun.\r\n\r\nKäytä "
            L"retrotyylistä äänenvoimakkuuden säädintä: Valittu: alkuperäinen Windows 7:n "
            L"äänenvoimakkuussäädin. Ei valittu: Windows 10:n säädin. Edellyttää tiivistä "
            L"tehtäväpalkkia.\r\n\r\nAnimoi piilotettujen kuvakkeiden nuoli: Kun asetus on pois käytöstä, "
            L"piilotettujen kuvakkeiden nuoli pysyy paikallaan.\r\n\r\nEdistymisikkuna näkyy vain "
            L"tarvittavien tiedostojen lataamisen aikana manuaalisen käynnistyksen jälkeen. Tallennettujen "
            L"tiedostojen käyttö ei avaa ikkunaa.\r\n\r\nKÄYNNISTÄ-VALIKKO\r\nNäyttää alkuperäisen Windows "
            L"10:n Käynnistä-valikon tehtäväpalkista riippumatta. Poistaminen käytöstä tai lopettaminen "
            L"palauttaa aiemman tilan. Vaatii Windows 11 x64:n. Kompaktissa Käynnistä-valikossa ”Poista "
            L"pehmeä vieritys käytöstä” poistaa hiiren rullan pehmeän vierityksen; jätä valinta pois "
            L"käytöstä säilyttääksesi alkuperäisen vierityksen.\r\n\r\nNäytä vierityspalkit aina: Oletuksena "
            L"käytössä. Tiiviissä Käynnistä-valikossa tarvittavat vierityspalkit näkyvät ilman hiiren "
            L"osoitusta. Poista käytöstä, jos haluat noudattaa Windowsin asetusta. Muutoksen käyttäminen "
            L"lataa Käynnistä-valikon uudelleen.\r\n\r\nTarjoa aina tiedoston sijainnin avaaminen: Lisää "
            L"sovelluksen valikkoon komennon, joka avaa sen tiedoston sijainnin.\r\n\r\nAsetukset-kuvake: "
            L"Oletuksena käytössä. Näyttää alkuperäisen Asetukset-painikkeen tiiviin Käynnistä-valikon "
            L"vasemmassa sarakkeessa. Se avaa samat Windowsin asetukset kuin "
            L"Win+I.\r\n\r\nRESURSSIENHALLINTA\r\nWindows 10:n immersiiviset pikavalikot ja kansioikkunoiden "
            L"otsikoiden ja kuvakkeiden piilotus ovat erillisiä asetuksia. Molemmat tallennetaan; piilotus "
            L"on oletuksena pois käytöstä.\r\n\r\nPiilota pisteellä alkavat tiedostot ja kansiot: Pisteellä "
            L"alkavat nimet (kuten .git) ilmoitetaan hakemistoluetteloissa piilotetuiksi. Levyn määritteet "
            L"eivät muutu. Valinta tallennetaan ja on aluksi käytössä. Päivitä kansio vaihdon jälkeen; "
            L"piilotettujen tiedostojen näyttäminen näyttää nämäkin kohteet.\r\n\r\nYLEISET\r\nValitse kieli "
            L"asetuksista; valinta tallennetaan seuraavaa käynnistystä varten. Aluksi käytetään Windowsin "
            L"käyttöliittymän kieltä tai amerikanenglantia. Sisäinen ohje toimii ilman "
            L"verkkoyhteyttä.\r\n\r\nKäynnistä Windowsin mukana: Käynnistää Piloxin automaattisesti, kun "
            L"kirjaudut Windowsiin.\r\n\r\nTALLENNA ASETUKSET "
            L"XML-MUODOSSA\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nVienti tallentaa asetusten "
            L"kopion valitsemaasi XML-tiedostoon. Tuonti lataa ja tallentaa asetukset "
            L"XML-tiedostosta.\r\n\r\nOHJE\r\nF1 — Ohje.\r\n\r\nOhje- ja Tietoja-ikkunoissa Ctrl+F avaa "
            L"haun, F3 ja Vaihto+F3 etsivät seuraavan ja edellisen osuman ja Ctrl+P avaa tulostuksen. "
            L"Windows 11 käyttää järjestelmän uutta tulostusikkunaa. Näiden ikkunoiden sulkeminen ei sulje "
            L"Piloxia.\r\n\r\nYHTEENSOPIVUUS\r\nPilox on tarkoitettu Windows 8:lle, Windows Server 2012:lle "
            L"ja uudemmille. Jotkin toiminnot vaativat Windows 11 x64:n. Järjestelmään soveltumattomat "
            L"asetukset näkyvät harmaina eivätkä ole käytettävissä."
        },
    }),
    DefineLanguage(LANG_IS, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox er þegar í gangi á tilkynningasvæðinu." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Þetta forrit styður ekki útgáfu Windows sem er í gangi á tölvunni þinni."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Niðurhal nauðsynlegra skráa er í gangi…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic titilstikur" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Titilstikur án þema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic titilstikur" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard titilstikur" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Gluggar" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Verkstika" },
        LocalizedText{ TXT_START_TAB, L"Upphafsvalmynd" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Skráasafn" },
        LocalizedText{ TXT_GENERAL_TAB, L"Almennt" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Flytja inn &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Flytja út X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textaskjal (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Skráin inniheldur ekki gildar Pilox-stillingar." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Ekki tókst að flytja stillingarnar út." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Vara við óvistuðum breytingum" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Viltu vista breytingar á stillingum áður en þú lokar?\r\n\r\nEf þú vistar þær ekki glatast "
            L"allar óvistaðar breytingar."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Vista stillingar á &XML-sniði" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Ræsa með &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Prentun mistókst." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Leita afturábak" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Lok línu" },
        LocalizedText{ TXT_FIND_FAILED, L"Leitin mistókst." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Greina á milli há- og lágstafa" },
        LocalizedText{ TXT_FIND_NEXT, L"Finna næsta" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Textinn fannst ekki." },
        LocalizedText{ TXT_FIND_REGEX, L"Regluleg segð" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ógild regluleg segð.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Upphaf línu" },
        LocalizedText{ TXT_FIND_TITLE, L"Finna — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Aðeins heil orð" },
        LocalizedText{ TXT_FIND_WHAT, L"Leita að:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Síðuuppsetning mistókst." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ógild regluleg segð." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ógild undankomuruna." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Hornklofa vantar eða hann er óvæntur." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Sviga vantar eða hann er óvæntur." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ógild endurtekning." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ógilt stafabil." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Segðin er of flókin." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Hreyfa ör falinna tákna" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab í stíl Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Yfirgripsmiklar samhengisvalmyndir Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Fela titil og tákn í File Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Þétt upphafsvalmynd" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Slökkva á mjúkri skrunun" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Sýna alltaf skrunstikur" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Stillingatákn" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Bjóða alltaf að opna staðsetningu skráar" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Tilkynningamiðstöð" },
        LocalizedText{ TXT_SETTINGS, L"Stillingar" },
        LocalizedText{ TXT_SAVE, L"Vista" },
        LocalizedText{ TXT_CANCEL, L"Hætta við" },
        LocalizedText{ TXT_APPLY, L"Nota" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Kerfissjálfgefið" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Útlit glugga" },
        LocalizedText{ TXT_HELP, L"Hjálp" },
        LocalizedText{ TXT_ABOUT, L"Um" },
        LocalizedText{ TXT_CLOSE, L"Loka" },
        LocalizedText{ TXT_LANGUAGE, L"&Tungumál forrits:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Útgáfa:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Markvettvangur:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Vefsvæði:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Hjálp" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Heimsækja vefsvæði %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Ekki er hægt að opna vefsvæðið í sjálfgefnum vafra." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Ekki tókst að afrita vefslóðina á klippispjaldið." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Ekki tókst að afrita upplýsingarnar á klippispjaldið."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Leyfistilfangið er ekki tiltækt." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Opna í sjálfgefnum vafra" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Afrita &vefslóð" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Afrita &upplýsingar" },
        LocalizedText{ TXT_DESCRIPTION, L"Aðlögun Windows með Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Rétt horn á gluggum" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic titilstikur" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Fela skrár og möppur sem byrja á punkti" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Þétt verkstika" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Nota hljóðstyrkstýringu í retróstíl" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Upprunaleg gluggahorn" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Eldri Pilox-söfn eru enn í notkun. Uppfærslunni verður lokið eftir að Windows hefur verið "
            L"endurræst."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Ekki tókst að ljúka aðgerðinni." },
        LocalizedText{ TXT_EXIT, L"Loka" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Íslenska" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"is-IS" },
        LocalizedText{ TXT_HELP_TEXT,
            L"NOTKUN\r\nPilox keyrir á tilkynningasvæðinu. Hægrismelltu á táknið til að opna "
            L"valmyndina.\r\n\r\nStillingar · Hjálp · Um · Loka\r\n\r\nSTILLINGAR\r\nVista vistar val og "
            L"lokar glugganum áður en það er virkjað. Nota vistar val og heldur glugganum opnum. Villa við "
            L"virkjun eyðir ekki vistuðu vali.\r\n\r\nHætta við: Hendir breytingum sem hafa ekki verið "
            L"virkjaðar.\r\n\r\nValinn flipi og staða glugga eru vistuð í valinni geymslu. Músarhjólið yfir "
            L"flipahausum sem komast ekki fyrir flettir hausunum án þess að skipta um valinn "
            L"flipa.\r\n\r\nÞegar stillingum er lokað með óvistaðar breytingar er spurt hvort eigi að vista "
            L"þær. Viðvörunin er sjálfgefið virk og hægt er að slökkva á henni á flipanum "
            L"Almennt.\r\n\r\nGLUGGAR\r\nAlt+Tab í stíl Windows 10: Sjálfstæður Alt+Tab-gluggaskiptir með "
            L"forskoðun glugga. Afvirkjun endurheimtir fyrri gluggaskipti.\r\n\r\nRétt horn á gluggum: "
            L"Breytir ávölum gluggahornum í rétt horn.\r\n\r\nÚTLIT GLUGGA\r\n1. Kerfissjálfgefið\r\n2. "
            L"Titilstikur án þema\r\n3. Windows Basic titilstikur\r\n4. Windows Standard titilstikur\r\n5. "
            L"Windows Classic titilstikur\r\n\r\nKerfissjálfgefið endurheimtir kerfisrammann. Windows Basic "
            L"titilstikur, Windows Standard titilstikur og Windows Classic titilstikur breyta aðeins "
            L"titilstikum og römmum, ekki stýringum inni í gluggum.\r\n\r\nTitilstikur án þema: Breytir "
            L"aðeins titilstikum og gluggarömmum. Stýringar innan glugganna haldast "
            L"óbreyttar.\r\n\r\nMöppugluggar File Explorer eru áfram undanskildir.\r\n\r\nVERKSTIKA\r\nÞétt "
            L"verkstika: Gerir verkstiku Windows 11 þéttari. Slökkt er á breytingunum við afvirkjun eða "
            L"lokun.\r\n\r\nNota hljóðstyrkstýringu í retróstíl: Valið: upprunaleg hljóðstyrksstýring "
            L"Windows 7. Óvalið: stýring Windows 10. Krefst þéttrar verkstiku.\r\n\r\nHreyfa ör falinna "
            L"tákna: Þegar slökkt er á valkostinum helst örin fyrir falin tákn kyrr.\r\n\r\nFramvindugluggi "
            L"birtist aðeins þegar nauðsynlegar skrár eru sóttar eftir handvirka ræsingu. Endurnýting "
            L"vistaðra skráa birtir ekki gluggann.\r\n\r\nUPPHAFSVALMYND\r\nSýnir upprunalega upphafsvalmynd "
            L"Windows 10 óháð verkstikunni. Þegar slökkt er á henni eða forritinu lokað er fyrri stilling "
            L"endurheimt. Krefst Windows 11 x64. Í þéttu upphafsvalmyndinni slekkur „Slökkva á mjúkri "
            L"skrunun“ á mjúkri skrunun með músarhjólinu; hafðu reitinn ómerktan til að halda upprunalegri "
            L"skrunun.\r\n\r\nSýna alltaf skrunstikur: Sjálfgefið virkt. Nauðsynlegar skrunstikur í þéttri "
            L"Start-valmynd sjást án þess að færa músina yfir þær. Slökktu til að fylgja stillingu Windows. "
            L"Breytingin endurhleður Start þegar hún er virkjuð.\r\n\r\nBjóða alltaf að opna staðsetningu "
            L"skráar: Bætir skipun í valmynd forrits til að opna staðsetningu skrár "
            L"þess.\r\n\r\nStillingatákn: Sjálfgefið virkt. Sýnir upprunalega stillingahnappinn í vinstri "
            L"dálki þéttu Start-valmyndarinnar. Hann opnar sömu Windows-stillingar og "
            L"Win+I.\r\n\r\nSKRÁASAFN\r\nYfirgripsmiklar samhengisvalmyndir Windows 10 og faldir titlar og "
            L"tákn möppuglugga eru aðskildir valkostir í stillingum. Báðir vistast; felun er sjálfgefið "
            L"óvirk.\r\n\r\nFela skrár og möppur sem byrja á punkti: Nöfn sem byrja á punkti (eins og .git) "
            L"eru merkt falin í skráalista. Eiginleikum á diski er ekki breytt. Valið er vistað og er virkt "
            L"í upphafi. Endurnýjaðu möppuna eftir breytingu; birting falinna skráa sýnir þessi atriði "
            L"áfram.\r\n\r\nALMENNT\r\nVeldu tungumál í stillingum; valið vistast fyrir næstu ræsingu. Fyrst "
            L"er notað tungumál Windows-viðmótsins eða bandarísk enska. Innbyggð hjálp virkar án "
            L"nettengingar.\r\n\r\nRæsa með Windows: Ræsir Pilox sjálfkrafa þegar þú skráir þig inn í "
            L"Windows.\r\n\r\nVISTA STILLINGAR Á "
            L"XML-SNIÐI\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nÚtflutningur vistar afrit af "
            L"stillingum í valda XML-skrá. Innflutningur les og vistar stillingar úr "
            L"XML-skrá.\r\n\r\nHJÁLP\r\nF1 — Hjálp.\r\n\r\nÍ Hjálp og Um opnar Ctrl+F leit, F3 og Shift+F3 "
            L"finna næstu og fyrri samsvörun og Ctrl+P opnar prentun. Windows 11 notar nýjan prentglugga "
            L"kerfisins. Pilox heldur áfram að keyra þegar þessum gluggum er lokað.\r\n\r\nSAMHÆFNI\r\nPilox "
            L"er ætlað fyrir Windows 8, Windows Server 2012 og nýrri útgáfur. Sumar aðgerðir krefjast "
            L"Windows 11 x64. Valkostir sem eiga ekki við um kerfið eru gráir og óvirkir."
        },
    }),
    DefineLanguage(LANG_NB, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox kjører allerede i systemstatusfeltet." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dette programmet støtter ikke Windows-versjonen som kjører på datamaskinen din."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Nødvendige filer lastes ned…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-tittellinjer" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Tittellinjer uten tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic-tittellinjer" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-tittellinjer" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Vinduer" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Oppgavelinje" },
        LocalizedText{ TXT_START_TAB, L"Start-meny" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Filutforsker" },
        LocalizedText{ TXT_GENERAL_TAB, L"Generelt" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importer &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Eksporter X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstdokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Filen inneholder ikke gyldige Pilox-innstillinger." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Innstillingene kunne ikke eksporteres." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Advar om ulagrede endringer" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Vil du lagre endringene i innstillingene før du lukker?\r\n\r\nHvis du ikke lagrer dem, går "
            L"alle ulagrede endringer tapt."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Lagre innstillinger i &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Start med &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Utskriften mislyktes." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Søk bakover" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Linjeslutt" },
        LocalizedText{ TXT_FIND_FAILED, L"Søket mislyktes." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Skill mellom store og små bokstaver" },
        LocalizedText{ TXT_FIND_NEXT, L"Finn neste" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksten ble ikke funnet." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulært uttrykk" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ugyldig regulært uttrykk.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Linjestart" },
        LocalizedText{ TXT_FIND_TITLE, L"Finn — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Bare hele ord" },
        LocalizedText{ TXT_FIND_WHAT, L"Søk etter:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Sideoppsettet mislyktes." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ugyldig regulært uttrykk." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ugyldig escape-sekvens." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Manglende eller uventet hakeparentes." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Manglende eller uventet parentes." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ugyldig gjentakelse." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ugyldig tegnområde." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Uttrykket er for komplisert." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animer pilen for skjulte ikoner" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Engasjerende hurtigmenyer fra Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Skjul tittel og ikon i Filutforsker" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt Start-meny" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Deaktiver jevn rulling" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vis alltid rullefelt" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Innstillinger-ikon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Tilby alltid å åpne filplasseringen" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Varslingssenter" },
        LocalizedText{ TXT_SETTINGS, L"Innstillinger" },
        LocalizedText{ TXT_SAVE, L"Lagre" },
        LocalizedText{ TXT_CANCEL, L"Avbryt" },
        LocalizedText{ TXT_APPLY, L"Bruk" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systemstandard" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Vindusutseende" },
        LocalizedText{ TXT_HELP, L"Hjelp" },
        LocalizedText{ TXT_ABOUT, L"Om" },
        LocalizedText{ TXT_CLOSE, L"Lukk" },
        LocalizedText{ TXT_LANGUAGE, L"Program&språk:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versjon:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Målplattform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Nettsted:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Hjelp" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Besøk nettstedet %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Nettstedet kan ikke åpnes i standardnettleseren." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-adressen kunne ikke kopieres til utklippstavlen." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Informasjonen kunne ikke kopieres til utklippstavlen."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisensressursen er ikke tilgjengelig." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Åpne i standardnettleseren" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopier &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopier &informasjon" },
        LocalizedText{ TXT_DESCRIPTION, L"Innebygd tilpasning av Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Firkantede vindushjørner" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-tittellinjer" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skjul filer og mapper som begynner med punktum" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt oppgavelinje" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Bruk volumkontrollen i retrostil" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Opprinnelige vindushjørner" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Eldre Pilox-biblioteker er fortsatt i bruk. Oppdateringen fullføres etter at Windows er "
            L"startet på nytt."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operasjonen kunne ikke fullføres." },
        LocalizedText{ TXT_EXIT, L"Avslutt" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Norsk (bokmål)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"nb-NO" },
        LocalizedText{ TXT_HELP_TEXT,
            L"BRUK\r\nPilox kjører i systemstatusfeltet. Høyreklikk på ikonet for å åpne "
            L"menyen.\r\n\r\nInnstillinger · Hjelp · Om · Avslutt\r\n\r\nINNSTILLINGER\r\nLagre lagrer "
            L"valgene og lukker vinduet før aktivering. Bruk lagrer valgene og holder vinduet åpent. "
            L"Aktiveringsfeil sletter ikke lagrede valg.\r\n\r\nAvbryt: Forkaster endringer som ikke er tatt "
            L"i bruk.\r\n\r\nDen valgte fanen og vinduenes tilstand lagres i det valgte lageret. Musehjulet "
            L"over faneoverskrifter som ikke får plass, ruller overskriftene uten å endre den valgte "
            L"fanen.\r\n\r\nNår innstillinger lukkes med ulagrede endringer, blir du spurt om å lagre dem. "
            L"Advarselen er aktivert som standard og kan slås av på fanen "
            L"Generelt.\r\n\r\nVINDUER\r\nAlt+Tab i Windows 10-stil: Uavhengig Alt+Tab-vindusbytter med "
            L"forhåndsvisninger. Deaktivering gjenoppretter den tidligere vindusbytteren.\r\n\r\nFirkantede "
            L"vindushjørner: Endrer avrundede vindushjørner til firkantede.\r\n\r\nVINDUSUTSEENDE\r\n1. "
            L"Systemstandard\r\n2. Tittellinjer uten tema\r\n3. Windows Basic-tittellinjer\r\n4. Windows "
            L"Standard-tittellinjer\r\n5. Windows Classic-tittellinjer\r\n\r\nSystemstandard gjenoppretter "
            L"systemrammen. Windows Basic-tittellinjer, Windows Standard-tittellinjer og Windows "
            L"Classic-tittellinjer endrer bare tittellinjer og rammer, ikke kontrollene inne i "
            L"vinduene.\r\n\r\nTittellinjer uten tema: Endrer bare tittellinjer og vindusrammer. "
            L"Kontrollelementene i vinduene forblir uendret.\r\n\r\nMappevinduene i Filutforsker er fortsatt "
            L"unntatt.\r\n\r\nOPPGAVELINJE\r\nKompakt oppgavelinje: Gjør oppgavelinjen i Windows 11 mer "
            L"kompakt. Deaktivering eller avslutning gjenoppretter det opprinnelige oppsettet.\r\n\r\nBruk "
            L"volumkontrollen i retrostil: Avkrysset: den opprinnelige volumkontrollen fra Windows 7. Ikke "
            L"avkrysset: kontrollen fra Windows 10. Krever den kompakte oppgavelinjen.\r\n\r\nAnimer pilen "
            L"for skjulte ikoner: Deaktivering holder pilen for skjulte ikoner i ro.\r\n\r\nEt "
            L"fremdriftsvindu vises bare når nødvendige filer lastes ned etter manuell oppstart. Gjenbruk av "
            L"lagrede filer viser ikke vinduet.\r\n\r\nSTART-MENY\r\nViser den opprinnelige Start-menyen fra "
            L"Windows 10 uavhengig av oppgavelinjen. Deaktivering eller avslutning gjenoppretter forrige "
            L"modus. Krever Windows 11 x64. I den kompakte Start-menyen slår «Deaktiver jevn rulling» av "
            L"jevn rulling med musehjulet; la boksen være umerket for å beholde den opprinnelige "
            L"rullingen.\r\n\r\nVis alltid rullefelt: Slått på som standard. Nødvendige rullefelt i kompakt "
            L"Start forblir synlige uten at pekeren holdes over dem. Slå av for å følge "
            L"Windows-innstillingen. Når endringen tas i bruk, lastes Start inn på nytt.\r\n\r\nTilby alltid "
            L"å åpne filplasseringen: Legger til en kommando i appens meny som åpner plasseringen til "
            L"filen.\r\n\r\nInnstillinger-ikon: Slått på som standard. Viser den opprinnelige "
            L"Innstillinger-knappen i venstre kolonne i kompakt Start. Den åpner de samme "
            L"Windows-innstillingene som Win+I.\r\n\r\nFILUTFORSKER\r\nEngasjerende hurtigmenyer fra Windows "
            L"10 og skjuling av titler og ikoner i mappevinduer er separate valg i Innstillinger. Begge "
            L"lagres; skjuling er som standard av.\r\n\r\nSkjul filer og mapper som begynner med punktum: "
            L"Navn som begynner med punktum (som .git), rapporteres som skjulte i mappelister. Attributtene "
            L"på disken endres ikke. Valget lagres og er aktivert i utgangspunktet. Oppdater mappen etter "
            L"endringen; visning av skjulte filer viser fortsatt disse elementene.\r\n\r\nGENERELT\r\nVelg "
            L"språk i innstillingene; valget lagres til neste oppstart. Første gang brukes språket i "
            L"Windows-grensesnittet eller amerikansk engelsk. Den innebygde hjelpen fungerer uten "
            L"nettforbindelse.\r\n\r\nStart med Windows: Starter Pilox automatisk når du logger på "
            L"Windows.\r\n\r\nLAGRE INNSTILLINGER I "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksport lagrer en kopi av "
            L"innstillingene i en valgt XML-fil. Import laster inn og lagrer innstillinger fra en "
            L"XML-fil.\r\n\r\nHJELP\r\nF1 — Hjelp.\r\n\r\nI Hjelp og Om åpner Ctrl+F søk, F3 og Skift+F3 "
            L"finner neste og forrige treff, og Ctrl+P åpner utskrift. Windows 11 bruker systemets nye "
            L"utskriftsdialog. Pilox fortsetter å kjøre når disse skjemaene "
            L"lukkes.\r\n\r\nKOMPATIBILITET\r\nPilox er beregnet på Windows 8, Windows Server 2012 og nyere. "
            L"Noen funksjoner krever Windows 11 x64. Alternativer som ikke gjelder for systemet, er nedtonet "
            L"og utilgjengelige."
        },
    }),
    DefineLanguage(LANG_SV, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox körs redan i meddelandefältet." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Det här programmet stöder inte den version av Windows som körs på datorn."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Nödvändiga filer hämtas…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-namnlister" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Namnlister utan tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic-namnlister" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-namnlister" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Fönster" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Aktivitetsfält" },
        LocalizedText{ TXT_START_TAB, L"Start-menyn" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Utforskaren" },
        LocalizedText{ TXT_GENERAL_TAB, L"Allmänt" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importera &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportera X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textdokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Filen innehåller inte giltiga Pilox-inställningar." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Inställningarna kunde inte exporteras." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Varna för osparade ändringar" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Vill du spara ändringarna i inställningarna innan du stänger?\r\n\r\nOm du inte sparar dem går "
            L"alla osparade ändringar förlorade."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Spara inställningar i &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Starta med &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Utskriften misslyckades." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Sök bakåt" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Radslut" },
        LocalizedText{ TXT_FIND_FAILED, L"Sökningen misslyckades." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Matcha gemener och versaler" },
        LocalizedText{ TXT_FIND_NEXT, L"Sök nästa" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texten hittades inte." },
        LocalizedText{ TXT_FIND_REGEX, L"Reguljärt uttryck" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ogiltigt reguljärt uttryck.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Radbörjan" },
        LocalizedText{ TXT_FIND_TITLE, L"Sök — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Endast hela ord" },
        LocalizedText{ TXT_FIND_WHAT, L"Sök efter:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Sidinställningen misslyckades." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ogiltigt reguljärt uttryck." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ogiltig escape-sekvens." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Saknad eller oväntad hakparentes." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Saknad eller oväntad parentes." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ogiltig upprepning." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ogiltigt teckenintervall." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Uttrycket är för komplext." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animera pilen för dolda ikoner" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10:s immersiva snabbmenyer" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Dölj Utforskarens titel och ikon" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt Start-meny" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Inaktivera mjuk rullning" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Visa alltid rullningslister" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikonen Inställningar" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Erbjud alltid att öppna filsökvägen" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Aviseringscenter" },
        LocalizedText{ TXT_SETTINGS, L"Inställningar" },
        LocalizedText{ TXT_SAVE, L"Spara" },
        LocalizedText{ TXT_CANCEL, L"Avbryt" },
        LocalizedText{ TXT_APPLY, L"Verkställ" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systemstandard" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Fönsterutseende" },
        LocalizedText{ TXT_HELP, L"Hjälp" },
        LocalizedText{ TXT_ABOUT, L"Om" },
        LocalizedText{ TXT_CLOSE, L"Stäng" },
        LocalizedText{ TXT_LANGUAGE, L"Program&språk:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Version:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Målplattform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Webbplats:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Hjälp" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Besök webbplatsen %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Webbplatsen kan inte öppnas i standardwebbläsaren." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-adressen kunde inte kopieras till Urklipp." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Informationen kunde inte kopieras till Urklipp."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licensresursen är inte tillgänglig." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Öppna i standardwebbläsaren" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiera &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiera &information" },
        LocalizedText{ TXT_DESCRIPTION, L"Inbyggd anpassning av Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Fyrkantiga fönsterhörn" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-namnlister" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Dölj filer och mappar som börjar med en punkt" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt aktivitetsfält" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Använd volymkontrollen i retrostil" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Ursprungliga fönsterhörn" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Äldre Pilox-bibliotek används fortfarande. Uppdateringen slutförs när Windows har startats om."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Åtgärden kunde inte slutföras." },
        LocalizedText{ TXT_EXIT, L"Avsluta" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Svenska" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sv-SE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ANVÄNDNING\r\nPilox körs i meddelandefältet. Högerklicka på ikonen för att öppna "
            L"menyn.\r\n\r\nInställningar · Hjälp · Om · Avsluta\r\n\r\nINSTÄLLNINGAR\r\nSpara sparar valen "
            L"och stänger fönstret före aktivering. Verkställ sparar valen och håller fönstret öppet. "
            L"Aktiveringsfel tar inte bort sparade val.\r\n\r\nAvbryt: Ignorerar ändringar som ännu inte har "
            L"verkställts.\r\n\r\nDen valda fliken och fönstrens tillstånd sparas i den valda lagringen. "
            L"Mushjulet över flikrubriker som inte får plats rullar rubrikerna utan att ändra den valda "
            L"fliken.\r\n\r\nNär inställningarna stängs med osparade ändringar visas en fråga om de ska "
            L"sparas. Varningen är aktiverad som standard och kan stängas av på fliken "
            L"Allmänt.\r\n\r\nFÖNSTER\r\nAlt+Tab i Windows 10-stil: Oberoende Alt+Tab-fönsterväxlare med "
            L"förhandsvisningar. Inaktivering återställer den tidigare fönsterväxlaren.\r\n\r\nFyrkantiga "
            L"fönsterhörn: Ändrar rundade fönsterhörn till fyrkantiga.\r\n\r\nFÖNSTERUTSEENDE\r\n1. "
            L"Systemstandard\r\n2. Namnlister utan tema\r\n3. Windows Basic-namnlister\r\n4. Windows "
            L"Standard-namnlister\r\n5. Windows Classic-namnlister\r\n\r\nSystemstandard återställer "
            L"systemramen. Windows Basic-namnlister, Windows Standard-namnlister och Windows "
            L"Classic-namnlister ändrar bara namnlister och ramar, inte kontrollerna inne i "
            L"fönstren.\r\n\r\nNamnlister utan tema: Ändrar bara namnlister och fönsterramar. Kontrollerna i "
            L"fönstren förblir oförändrade.\r\n\r\nUtforskarens mappfönster är fortsatt "
            L"undantagna.\r\n\r\nAKTIVITETSFÄLT\r\nKompakt aktivitetsfält: Gör aktivitetsfältet i Windows 11 "
            L"mer kompakt. Inaktivering eller avslut återställer den ursprungliga layouten.\r\n\r\nAnvänd "
            L"volymkontrollen i retrostil: Markerat: den ursprungliga volymkontrollen i Windows 7. "
            L"Avmarkerat: kontrollen i Windows 10. Kräver det kompakta aktivitetsfältet.\r\n\r\nAnimera "
            L"pilen för dolda ikoner: Om alternativet stängs av förblir pilen för dolda ikoner "
            L"stilla.\r\n\r\nEtt förloppsfönster visas bara när nödvändiga filer hämtas efter manuell start. "
            L"Återanvändning av sparade filer visar inte fönstret.\r\n\r\nSTART-MENYN\r\nVisar den "
            L"ursprungliga Start-menyn från Windows 10 oberoende av aktivitetsfältet. Avaktivering eller "
            L"avslutning återställer föregående läge. Kräver Windows 11 x64. I den kompakta Start-menyn "
            L"stänger ”Inaktivera mjuk rullning” av mjuk rullning med mushjulet; lämna rutan omarkerad för "
            L"att behålla den ursprungliga rullningen.\r\n\r\nVisa alltid rullningslister: Aktiverat som "
            L"standard. I kompakt Start förblir nödvändiga rullningslister synliga utan att muspekaren hålls "
            L"över dem. Stäng av för att följa Windows-inställningen. När ändringen tillämpas läses Start in "
            L"på nytt.\r\n\r\nErbjud alltid att öppna filsökvägen: Lägger till ett kommando i appens meny "
            L"som öppnar filens plats.\r\n\r\nIkonen Inställningar: Aktiverat som standard. Visar den "
            L"ursprungliga knappen Inställningar i vänsterspalten i kompakt Start. Den öppnar samma "
            L"Windows-inställningar som Win+I.\r\n\r\nUTFORSKAREN\r\nWindows 10:s immersiva snabbmenyer och "
            L"dolda titlar och ikoner i mappfönster är separata val i Inställningar. Båda sparas; döljning "
            L"är avstängd som standard.\r\n\r\nDölj filer och mappar som börjar med en punkt: Namn som "
            L"börjar med en punkt (som .git) rapporteras som dolda i mapplistor. Attributen på disken ändras "
            L"inte. Valet sparas och är aktiverat från början. Uppdatera mappen efter ändringen; visning av "
            L"dolda filer visar fortfarande dessa objekt.\r\n\r\nALLMÄNT\r\nVälj språk i inställningarna; "
            L"valet sparas till nästa start. Första gången används Windows-gränssnittets språk eller "
            L"amerikansk engelska. Den inbyggda hjälpen fungerar utan internetanslutning.\r\n\r\nStarta med "
            L"Windows: Startar Pilox automatiskt när du loggar in i Windows.\r\n\r\nSPARA INSTÄLLNINGAR I "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExport sparar en kopia av "
            L"inställningarna i en vald XML-fil. Import läser in och sparar inställningar från en "
            L"XML-fil.\r\n\r\nHJÄLP\r\nF1 — Hjälp.\r\n\r\nI Hjälp och Om öppnar Ctrl+F sökning, F3 och "
            L"Skift+F3 hittar nästa och föregående träff och Ctrl+P öppnar utskrift. Windows 11 använder "
            L"systemets nya utskriftsdialog. Pilox fortsätter att köras när dessa formulär "
            L"stängs.\r\n\r\nKOMPATIBILITET\r\nPilox är avsett för Windows 8, Windows Server 2012 och "
            L"senare. Vissa funktioner kräver Windows 11 x64. Alternativ som inte gäller för systemet är "
            L"nedtonade och otillgängliga."
        },
    }),
    DefineLanguage(LANG_TR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox zaten bildirim alanında çalışıyor." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Bu program, bilgisayarınızda çalışan Windows sürümünü desteklemiyor."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Gerekli dosyalar indiriliyor…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic başlıkları" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Temasız başlık çubukları" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic başlıkları" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard başlıkları" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Pencereler" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Görev çubuğu" },
        LocalizedText{ TXT_START_TAB, L"Başlat menüsü" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Dosya Gezgini" },
        LocalizedText{ TXT_GENERAL_TAB, L"Genel" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&XML içe aktar…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"X&ML dışa aktar…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Metin belgesi (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Dosya geçerli Pilox ayarları içermiyor." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Ayarlar dışa aktarılamadı." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Kaydedilmemiş değişiklikler için uyar" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Kapatmadan önce ayarlardaki değişiklikleri kaydetmek istiyor musunuz?\r\n\r\nKaydetmezseniz "
            L"kaydedilmemiş tüm değişiklikler kaybolacak."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Ayarları &XML biçiminde kaydet" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"&Windows ile başlat" },
        LocalizedText{ TXT_PRINT_FAILED, L"Yazdırma başarısız oldu." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Geriye doğru ara" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Satır sonu" },
        LocalizedText{ TXT_FIND_FAILED, L"Arama başarısız oldu." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Büyük/küçük harfe duyarlı" },
        LocalizedText{ TXT_FIND_NEXT, L"Sonrakini bul" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Metin bulunamadı." },
        LocalizedText{ TXT_FIND_REGEX, L"Düzenli ifade" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Geçersiz düzenli ifade.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Satır başı" },
        LocalizedText{ TXT_FIND_TITLE, L"Bul — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Yalnızca tam sözcükler" },
        LocalizedText{ TXT_FIND_WHAT, L"Aranan:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Sayfa ayarı başarısız oldu." },
        LocalizedText{ TXT_REGEX_INVALID, L"Geçersiz düzenli ifade." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Geçersiz kaçış dizisi." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Eksik veya beklenmeyen köşeli parantez." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Eksik veya beklenmeyen parantez." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Geçersiz yineleme." },
        LocalizedText{ TXT_REGEX_RANGE, L"Geçersiz karakter aralığı." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"İfade değerlendirilemeyecek kadar karmaşık." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Gizli simgeler okunu canlandır" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Windows 10 tarzında Alt+Tab" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 sürükleyici bağlam menüleri" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Dosya Gezgini başlığını ve simgesini gizle" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt Başlat menüsü" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Yumuşak kaydırmayı devre dışı bırak" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Kaydırma çubuklarını her zaman göster" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ayarlar simgesi" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Dosya konumunu açmayı her zaman sun" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Bildirim merkezi" },
        LocalizedText{ TXT_SETTINGS, L"Ayarlar" },
        LocalizedText{ TXT_SAVE, L"Kaydet" },
        LocalizedText{ TXT_CANCEL, L"İptal" },
        LocalizedText{ TXT_APPLY, L"Uygula" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistem" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Pencere görünümü" },
        LocalizedText{ TXT_HELP, L"Yardım" },
        LocalizedText{ TXT_ABOUT, L"Hakkında" },
        LocalizedText{ TXT_CLOSE, L"Kapat" },
        LocalizedText{ TXT_LANGUAGE, L"Uygulama &dili:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Sürüm:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Hedef platform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Web sitesi:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Yardım" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"%ls web sitesini ziyaret et" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Web sitesi varsayılan tarayıcıda açılamıyor." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL panoya kopyalanamadı." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Bilgiler panoya kopyalanamadı." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisans kaynağı kullanılamıyor." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"Varsayılan tarayıcıda &aç" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&URL'yi kopyala" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Bilgileri kopyala" },
        LocalizedText{ TXT_DESCRIPTION, L"Yerel Windows özelleştirmesi." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kare pencere köşeleri" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic başlıkları" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Noktayla başlayan dosya ve klasörleri gizle" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt görev çubuğu" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Retro ses düzeyi denetimini kullan" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Özgün pencere köşeleri" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Eski Pilox kitaplıkları hâlâ kullanımda. Güncelleme, Windows yeniden başlatıldıktan sonra "
            L"tamamlanacak."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"İşlem tamamlanamadı." },
        LocalizedText{ TXT_EXIT, L"Çıkış" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Türkçe" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"tr-TR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KULLANIM\r\nPilox bildirim alanında çalışır. Menüyü açmak için simgesine sağ "
            L"tıklayın.\r\n\r\nAyarlar · Yardım · Hakkında · Çıkış\r\n\r\nAYARLAR\r\nKaydet, seçimleri "
            L"kaydeder ve etkinleştirmeden önce pencereyi kapatır. Uygula, seçimleri kaydeder ve pencereyi "
            L"açık tutar. Etkinleştirme hataları kaydedilmiş seçimleri silmez.\r\n\r\nİptal: Henüz "
            L"uygulanmamış değişiklikleri iptal eder.\r\n\r\nSeçilen sekme ve pencere durumu, seçilen "
            L"depolama konumuna kaydedilir. Taşan sekme başlıkları üzerindeki fare tekerleği, seçili sekmeyi "
            L"değiştirmeden başlıkları kaydırır.\r\n\r\nKaydedilmemiş değişikliklerle ayarlar kapatılırken "
            L"değişikliklerin kaydedilip kaydedilmeyeceği sorulur. Bu uyarı varsayılan olarak açıktır ve "
            L"Genel sekmesinden kapatılabilir.\r\n\r\nPENCERELER\r\nWindows 10 tarzında Alt+Tab: Pencere "
            L"önizlemeleri sunan bağımsız Alt+Tab değiştiricisi. Kapatıldığında önceki değiştirici geri "
            L"yüklenir.\r\n\r\nKare pencere köşeleri: Yuvarlatılmış pencere köşelerini keskin köşelere "
            L"dönüştürür.\r\n\r\nPENCERE GÖRÜNÜMÜ\r\n1. Sistem\r\n2. Temasız başlık çubukları\r\n3. Windows "
            L"Basic başlıkları\r\n4. Windows Standard başlıkları\r\n5. Windows Classic "
            L"başlıkları\r\n\r\nSistem, sistem çerçevesini geri yükler. Windows Basic başlıkları, Windows "
            L"Standard başlıkları ve Windows Classic başlıkları yalnızca başlık çubuklarını ve çerçeveleri "
            L"değiştirir; pencerelerin içindeki denetimleri değiştirmez.\r\n\r\nTemasız başlık çubukları: "
            L"Yalnızca başlık çubuklarını ve pencere çerçevelerini değiştirir. İç denetimler "
            L"değişmez.\r\n\r\nDosya Gezgini klasör pencereleri hariç tutulmaya devam eder.\r\n\r\nGÖREV "
            L"ÇUBUĞU\r\nKompakt görev çubuğu: Windows 11 görev çubuğunu daha kompakt hâle getirir. Kapatma "
            L"veya çıkış özgün düzeni geri yükler.\r\n\r\nRetro ses düzeyi denetimini kullan: İşaretli: "
            L"özgün Windows 7 ses denetimi. İşaretsiz: Windows 10 denetimi. Kompakt görev çubuğu "
            L"gerektirir.\r\n\r\nGizli simgeler okunu canlandır: Kapatıldığında gizli simgeler oku sabit "
            L"kalır.\r\n\r\nİlerleme penceresi yalnızca elle başlatmanın ardından gerekli dosyalar "
            L"indirilirken görünür. Kayıtlı dosyalar yeniden kullanılırken pencere "
            L"gösterilmez.\r\n\r\nBAŞLAT MENÜSÜ\r\nGörev çubuğundan bağımsız olarak özgün Windows 10 Başlat "
            L"menüsünü gösterir. Devre dışı bırakmak veya çıkmak önceki modu geri yükler. Windows 11 x64 "
            L"gerektirir. Kompakt Başlat menüsünde “Yumuşak kaydırmayı devre dışı bırak” fare tekerleğiyle "
            L"yumuşak kaydırmayı kapatır; özgün kaydırmayı korumak için kutuyu işaretsiz "
            L"bırakın.\r\n\r\nKaydırma çubuklarını her zaman göster: Varsayılan olarak açıktır. Kompakt "
            L"Başlat’ta gerekli kaydırma çubukları, imleç üzerine getirilmeden görünür kalır. Windows "
            L"ayarını izlemek için kapatın. Bu değişikliği uygulamak Başlat’ı yeniden yükler.\r\n\r\nDosya "
            L"konumunu açmayı her zaman sun: Uygulamanın menüsüne dosya konumunu açan bir komut "
            L"ekler.\r\n\r\nAyarlar simgesi: Varsayılan olarak açıktır. Kompakt Başlat’ın sol sütununda "
            L"özgün Ayarlar düğmesini gösterir. Win+I ile aynı Windows Ayarlarını açar.\r\n\r\nDOSYA "
            L"GEZGİNİ\r\nWindows 10 sürükleyici bağlam menüleri ile klasör pencerelerinin başlıklarını ve "
            L"simgelerini gizleme, Ayarlar içinde ayrı seçeneklerdir. İkisi de kaydedilir; gizleme "
            L"varsayılan olarak kapalıdır.\r\n\r\nNoktayla başlayan dosya ve klasörleri gizle: Noktayla "
            L"başlayan adlar (.git gibi) dizin listelerinde gizli olarak bildirilir. Diskteki öznitelikler "
            L"değişmez. Seçim kaydedilir ve başlangıçta açıktır. Değişiklikten sonra klasörü yenileyin; "
            L"gizli dosyaları gösterme seçeneği bu öğeleri yine gösterir.\r\n\r\nGENEL\r\nAyarlardan dili "
            L"seçin; seçiminiz sonraki başlatma için kaydedilir. Başlangıçta Windows arayüzünün dili, "
            L"desteklenmiyorsa ABD İngilizcesi kullanılır. Yerleşik yardım çevrimdışı "
            L"çalışır.\r\n\r\nWindows ile başlat: Windows oturumu açıldığında Pilox’u otomatik olarak "
            L"başlatır.\r\n\r\nAYARLARI XML BİÇİMİNDE "
            L"KAYDET\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nDışa aktarma, ayarların bir "
            L"kopyasını seçilen XML dosyasına kaydeder. İçe aktarma, ayarları bir XML dosyasından yükleyip "
            L"kaydeder.\r\n\r\nYARDIM\r\nF1 — Yardım.\r\n\r\nYardım ve Hakkında pencerelerinde Ctrl+F "
            L"aramayı açar, F3 ve Shift+F3 sonraki ve önceki eşleşmeyi bulur, Ctrl+P yazdırmayı açar. "
            L"Windows 11 yeni sistem yazdırma iletişim kutusunu kullanır. Bu pencereleri kapatmak Pilox’u "
            L"kapatmaz.\r\n\r\nUYUMLULUK\r\nPilox, Windows 8, Windows Server 2012 ve sonrası için "
            L"tasarlanmıştır. Bazı özellikler Windows 11 x64 gerektirir. Sisteme uygulanamayan seçenekler "
            L"gri ve devre dışı gösterilir."
        },
    }),
    DefineLanguage(LANG_ET, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox töötab juba olekualal." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"See programm ei toeta teie arvutis töötavat Windowsi versiooni."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Vajalike failide allalaadimine…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic tiitliribad" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Kujunduseta tiitliribad" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basicu tiitliribad" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard tiitliribad" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Aknad" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Tegumiriba" },
        LocalizedText{ TXT_START_TAB, L"Menüü Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Failihaldur" },
        LocalizedText{ TXT_GENERAL_TAB, L"Üldine" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Impordi &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Ekspordi X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstidokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Fail ei sisalda sobivaid Piloxi sätteid." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Sätteid ei saanud eksportida." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Hoiata salvestamata muudatuste eest" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Kas soovite enne sulgemist sätete muudatused salvestada?\r\n\r\nKui te neid ei salvesta, "
            L"lähevad kõik salvestamata muudatused kaotsi."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Salvesta sätted &XML-vormingus" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Käivita koos &Windowsiga" },
        LocalizedText{ TXT_PRINT_FAILED, L"Printimine nurjus." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Otsi tagasi" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rea lõpp" },
        LocalizedText{ TXT_FIND_FAILED, L"Otsing nurjus." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Tõstutundlik" },
        LocalizedText{ TXT_FIND_NEXT, L"Otsi järgmine" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksti ei leitud." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulaaravaldis" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Vigane regulaaravaldis.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Rea algus" },
        LocalizedText{ TXT_FIND_TITLE, L"Otsi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Ainult terved sõnad" },
        LocalizedText{ TXT_FIND_WHAT, L"Otsitav tekst:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Lehe häälestus nurjus." },
        LocalizedText{ TXT_REGEX_INVALID, L"Vigane regulaaravaldis." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Vigane paojada." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Puuduv või ootamatu nurksulg." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Puuduv või ootamatu ümarsulg." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Vigane kordus." },
        LocalizedText{ TXT_REGEX_RANGE, L"Vigane märgivahemik." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Avaldis on liiga keeruline." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animeeri peidetud ikoonide noolt" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab Windows 10 stiilis" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 kaasahaaravad kontekstimenüüd" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Peida Exploreri pealkiri ja ikoon" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktne Start-menüü" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Keela sujuv kerimine" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Kuva kerimisribad alati" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Sätete ikoon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Paku alati faili asukoha avamist" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Teavituskeskus" },
        LocalizedText{ TXT_SETTINGS, L"Sätted" },
        LocalizedText{ TXT_SAVE, L"Salvesta" },
        LocalizedText{ TXT_CANCEL, L"Loobu" },
        LocalizedText{ TXT_APPLY, L"Rakenda" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Süsteemne" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Akende kujundus" },
        LocalizedText{ TXT_HELP, L"Spikker" },
        LocalizedText{ TXT_ABOUT, L"Teave" },
        LocalizedText{ TXT_CLOSE, L"Sule" },
        LocalizedText{ TXT_LANGUAGE, L"Rakenduse &keel:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versioon:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Sihtplatvorm:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Veebisait:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Spikker" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Ava veebisait %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Veebisaiti ei saa vaikebrauseris avada." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-i ei saanud lõikelauale kopeerida." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Teavet ei saanud lõikelauale kopeerida." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Litsentsiressurss pole saadaval." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Ava vaikebrauseris" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopeeri &aadress" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopeeri &teave" },
        LocalizedText{ TXT_DESCRIPTION, L"Windowsi kohandamine Win32-rakendusega." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kandilised aknanurgad" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basicu tiitliribad" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Peida punktiga algavad failid ja kaustad" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktne tegumiriba" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Kasuta retrostiilis helitugevuse regulaatorit" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Algsed aknanurgad" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Piloxi vanemad teegid on endiselt kasutusel. Värskendus viiakse lõpule pärast Windowsi "
            L"taaskäivitamist."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimingut ei õnnestunud lõpule viia." },
        LocalizedText{ TXT_EXIT, L"Välju" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Eesti" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"et-EE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KASUTAMINE\r\nPilox töötab teavitusalal. Menüü avamiseks paremklõpsake selle "
            L"ikoonil.\r\n\r\nSätted · Spikker · Teave · Välju\r\n\r\nSÄTTED\r\nSalvesta salvestab valikud "
            L"ja sulgeb akna enne rakendamist. Rakenda salvestab valikud ja jätab akna avatuks. "
            L"Rakendamisvead ei kustuta salvestatud valikuid.\r\n\r\nLoobu: Loobub muudatustest, mida pole "
            L"veel rakendatud.\r\n\r\nValitud vahekaart ja akende olek salvestatakse valitud salvestuskohta. "
            L"Hiireratas üleulatuvate vahekaardipäiste kohal kerib päiseid valitud vahekaarti "
            L"muutmata.\r\n\r\nSalvestamata muudatustega sätete sulgemisel küsitakse, kas muudatused "
            L"salvestada. Hoiatus on vaikimisi sisse lülitatud ja selle saab vahekaardil Üldine välja "
            L"lülitada.\r\n\r\nAKNAD\r\nAlt+Tab Windows 10 stiilis: Sõltumatu Alt+Tab-aknavahetaja akende "
            L"eelvaadetega. Väljalülitamine taastab eelmise aknavahetaja.\r\n\r\nKandilised aknanurgad: "
            L"Muudab ümarad aknanurgad kandiliseks.\r\n\r\nAKENDE KUJUNDUS\r\n1. Süsteemne\r\n2. Kujunduseta "
            L"tiitliribad\r\n3. Windows Basicu tiitliribad\r\n4. Windows Standard tiitliribad\r\n5. Windows "
            L"Classic tiitliribad\r\n\r\nSüsteemne taastab süsteemi aknaraami. Windows Basicu tiitliribad, "
            L"Windows Standard tiitliribad ja Windows Classic tiitliribad muudavad ainult tiitliribasid ja "
            L"raame, mitte akende sisemisi juhtelemente.\r\n\r\nKujunduseta tiitliribad: Muudab ainult "
            L"tiitliribasid ja aknaraame. Akende sisemised juhtelemendid jäävad muutmata.\r\n\r\nFile "
            L"Exploreri kaustaaknad jäävad välja.\r\n\r\nTEGUMIRIBA\r\nKompaktne tegumiriba: Muudab Windows "
            L"11 tegumiriba kompaktsemaks. Keelamine või väljumine taastab algse paigutuse.\r\n\r\nKasuta "
            L"retrostiilis helitugevuse regulaatorit: Märgitud: Windows 7 algne helitugevuse juhtimine. "
            L"Märkimata: Windows 10 juhtimine. Vajab kompaktset tegumiriba.\r\n\r\nAnimeeri peidetud "
            L"ikoonide noolt: Keelamisel jääb peidetud ikoonide nool liikumatuks.\r\n\r\nEdenemisaken "
            L"kuvatakse ainult vajalike failide allalaadimisel pärast käsitsi käivitamist. Salvestatud "
            L"failide taaskasutamisel akent ei kuvata.\r\n\r\nMENÜÜ START\r\nKuvab Windows 10 algse "
            L"Start-menüü tegumiribast sõltumatult. Väljalülitamine või väljumine taastab eelmise režiimi. "
            L"Vajalik on Windows 11 x64. Kompaktses Start-menüüs lülitab „Keela sujuv kerimine“ sujuva "
            L"hiirerattaga kerimise välja; algse kerimise säilitamiseks jätke ruut märkimata.\r\n\r\nKuva "
            L"kerimisribad alati: Vaikimisi sisse lülitatud. Kompaktses Start-menüüs jäävad vajalikud "
            L"kerimisribad nähtavaks ka ilma hiirega osutamata. Lülita välja, et järgida Windowsi sätet. "
            L"Muudatuse rakendamine laadib Start-menüü uuesti.\r\n\r\nPaku alati faili asukoha avamist: "
            L"Lisab rakenduse menüüsse käsu selle faili asukoha avamiseks.\r\n\r\nSätete ikoon: Vaikimisi "
            L"sisse lülitatud. Kuvab kompaktse Start-menüü vasakus veerus algse sätete nupu. See avab samad "
            L"Windowsi sätted nagu Win+I.\r\n\r\nFAILIHALDUR\r\nWindows 10 kaasahaaravad kontekstimenüüd "
            L"ning kaustaakende pealkirjade ja ikoonide peitmine on seadetes eraldi valikud. Mõlemad "
            L"salvestatakse; peitmine on vaikimisi välja lülitatud.\r\n\r\nPeida punktiga algavad failid ja "
            L"kaustad: Punktiga algavad nimed (nt .git) kuvatakse kaustaloendis peidetuna. Kettal olevaid "
            L"atribuute ei muudeta. Valik salvestatakse ja on alguses sisse lülitatud. Pärast muutmist "
            L"värskendage kausta; peidetud failide kuvamine näitab ka neid üksusi.\r\n\r\nÜLDINE\r\nValige "
            L"keel sätetest; valik salvestatakse järgmiseks käivituseks. Algul kasutatakse Windowsi "
            L"kasutajaliidese keelt või USA inglise keelt. Sisseehitatud abi töötab "
            L"võrguühenduseta.\r\n\r\nKäivita koos Windowsiga: Käivitab Piloxi automaatselt Windowsi "
            L"sisselogimisel.\r\n\r\nSALVESTA SÄTTED "
            L"XML-VORMINGUS\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksport salvestab sätete "
            L"koopia valitud XML-faili. Import laadib ja salvestab sätted XML-failist.\r\n\r\nSPIKKER\r\nF1 "
            L"— Spikker.\r\n\r\nSpikris ja teabeaknas avab Ctrl+F otsingu, F3 ja Shift+F3 leiavad järgmise "
            L"ja eelmise vaste ning Ctrl+P avab printimise. Windows 11 kasutab süsteemi uut "
            L"printimisdialoogi. Nende akende sulgemine ei sulge Piloxit.\r\n\r\nÜHILDUVUS\r\nPilox on "
            L"mõeldud Windows 8, Windows Server 2012 ja uuemate jaoks. Mõni funktsioon nõuab Windows 11 x64. "
            L"Süsteemile sobimatud valikud on hallid ja keelatud."
        },
    }),
    DefineLanguage(LANG_GA, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Tá Pilox ag rith sa limistéar fógraí cheana féin." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ní thacaíonn an clár seo leis an leagan de Windows atá ag rith ar do ríomhaire."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Na comhaid riachtanacha á n-íoslódáil…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Teidil Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barraí teidil gan téama" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Teidil Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Teidil Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Fuinneoga" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Tascbharra" },
        LocalizedText{ TXT_START_TAB, L"Roghchlár Tosaigh" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Taiscéalaí" },
        LocalizedText{ TXT_GENERAL_TAB, L"Ginearálta" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Iompórtáil &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Easpórtáil X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Doiciméad téacs (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Níl socruithe bailí Pilox sa chomhad." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Níorbh fhéidir na socruithe a easpórtáil." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Tabhair rabhadh faoi athruithe gan sábháil" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Ar mhaith leat na hathruithe ar na socruithe a shábháil roimh dhúnadh?\r\n\r\nMura sábhálann "
            L"tú iad, caillfear gach athrú gan sábháil."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Sábháil socruithe in &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Tosaigh le &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Theip ar an bpriontáil." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Cuardaigh ar gcúl" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Deireadh líne" },
        LocalizedText{ TXT_FIND_FAILED, L"Theip ar an gcuardach." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Cás-íogair" },
        LocalizedText{ TXT_FIND_NEXT, L"Aimsigh an chéad cheann eile" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Níor aimsíodh an téacs." },
        LocalizedText{ TXT_FIND_REGEX, L"Slonn ionadaíochta" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Slonn ionadaíochta neamhbhailí.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Tús líne" },
        LocalizedText{ TXT_FIND_TITLE, L"Aimsigh — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Focail iomlána amháin" },
        LocalizedText{ TXT_FIND_WHAT, L"Aimsigh:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Theip ar shocrú an leathanaigh." },
        LocalizedText{ TXT_REGEX_INVALID, L"Slonn ionadaíochta neamhbhailí." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Seicheamh éalaithe neamhbhailí." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Lúibín cearnach ar iarraidh nó gan choinne." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Lúibín ar iarraidh nó gan choinne." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Athrá neamhbhailí." },
        LocalizedText{ TXT_REGEX_RANGE, L"Raon carachtar neamhbhailí." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Tá an slonn róchasta." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Beoigh saighead na ndeilbhíní folaithe" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab i stíl Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Roghchláir chomhthéacs tumthacha Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Folaigh teideal agus deilbhín Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Roghchlár Tosaigh dlúth" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Díchumasaigh scrollú mín" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Taispeáin barraí scrollaithe i gcónaí" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Deilbhín Socruithe" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Tairg suíomh an chomhaid a oscailt i gcónaí" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Ionad fógraí" },
        LocalizedText{ TXT_SETTINGS, L"Socruithe" },
        LocalizedText{ TXT_SAVE, L"Sábháil" },
        LocalizedText{ TXT_CANCEL, L"Cealaigh" },
        LocalizedText{ TXT_APPLY, L"Cuir i bhfeidhm" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Réamhshocrú córais" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Cuma na bhfuinneog" },
        LocalizedText{ TXT_HELP, L"Cabhair" },
        LocalizedText{ TXT_ABOUT, L"Maidir leis" },
        LocalizedText{ TXT_CLOSE, L"Dún" },
        LocalizedText{ TXT_LANGUAGE, L"&Teanga an fheidhmchláir:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Leagan:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Sprioc-ardán:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Suíomh gréasáin:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Cabhair" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Oscail an suíomh gréasáin %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Ní féidir an suíomh a oscailt sa bhrabhsálaí réamhshocraithe."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED,
            L"Níorbh fhéidir an URL a chóipeáil go dtí an ghearrthaisce."
        },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Níorbh fhéidir an fhaisnéis a chóipeáil go dtí an ghearrthaisce."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Níl acmhainn an cheadúnais ar fáil." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Oscail sa bhrabhsálaí réamhshocraithe" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Cóipeáil an &seoladh" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Cóipeáil an &fhaisnéis" },
        LocalizedText{ TXT_DESCRIPTION, L"Saincheapadh dúchasach Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Cúinní cearnacha fuinneog" },
        LocalizedText{ TXT_BASIC_THEME, L"Teidil Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Folaigh comhaid agus fillteáin a thosaíonn le ponc" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Tascbharra dlúth" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Úsáid an rialtán fuaime i stíl retró" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Cúinní bunaidh fuinneog" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Tá leabharlanna níos sine de chuid Pilox fós in úsáid. Críochnófar an nuashonrú tar éis "
            L"Windows a atosú."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Níorbh fhéidir an oibríocht a chríochnú." },
        LocalizedText{ TXT_EXIT, L"Scoir" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Gaeilge" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ga-IE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ÚSÁID\r\nRitheann Pilox sa limistéar fógraí. Deaschliceáil ar a dheilbhín chun an roghchlár a "
            L"oscailt.\r\n\r\nSocruithe · Cabhair · Maidir leis · Scoir\r\n\r\nSOCRUITHE\r\nSábhálann "
            L"Sábháil na roghanna agus dúnann sé an fhuinneog roimh ghníomhachtú. Sábhálann Cuir i bhfeidhm "
            L"na roghanna agus coinníonn sé an fhuinneog ar oscailt. Ní scriosann teipeanna gníomhachtaithe "
            L"roghanna sábháilte.\r\n\r\nCealaigh: Cuireann sé athruithe nár cuireadh i bhfeidhm fós ar "
            L"ceal.\r\n\r\nSábháiltear an cluaisín roghnaithe agus staid na bhfuinneog sa stóras roghnaithe. "
            L"Scrollálann roth na luiche thar cheanntásca cluaisíní nach bhfuil spás dóibh gan an cluaisín "
            L"roghnaithe a athrú.\r\n\r\nNuair a dhúntar Socruithe le hathruithe gan sábháil, fiafraítear an "
            L"bhfuil siad le sábháil. Tá an rabhadh seo cumasaithe de réir réamhshocraithe agus is féidir é "
            L"a mhúchadh ar an gcluaisín Ginearálta.\r\n\r\nFUINNEOGA\r\nAlt+Tab i stíl Windows 10: "
            L"Malartóir fuinneog Alt+Tab neamhspleách le réamhamhairc. Athchóirítear an seanmhalartóir nuair "
            L"a dhíchumasaítear é.\r\n\r\nCúinní cearnacha fuinneog: Athraíonn sé coirnéil chruinne fuinneog "
            L"go coirnéil chearnacha.\r\n\r\nCUMA NA BHFUINNEOG\r\n1. Réamhshocrú córais\r\n2. Barraí teidil "
            L"gan téama\r\n3. Teidil Windows Basic\r\n4. Teidil Windows Standard\r\n5. Teidil Windows "
            L"Classic\r\n\r\nAthchóiríonn Réamhshocrú córais fráma an chórais. Ní athraíonn Teidil Windows "
            L"Basic, Teidil Windows Standard agus Teidil Windows Classic ach barraí teidil agus frámaí, gan "
            L"na rialtáin laistigh de na fuinneoga a athrú.\r\n\r\nBarraí teidil gan téama: Ní athraíonn sé "
            L"ach barraí teidil agus frámaí fuinneog. Fanann na rialtáin laistigh de na fuinneoga gan "
            L"athrú.\r\n\r\nFanann fuinneoga fillteán File Explorer eisiata.\r\n\r\nTASCBHARRA\r\nTascbharra "
            L"dlúth: Déanann sé tascbharra Windows 11 níos dlúithe. Athchóirítear an leagan amach bunaidh "
            L"nuair a dhíchumasaítear é nó nuair a scoirtear.\r\n\r\nÚsáid an rialtán fuaime i stíl retró: "
            L"Ticeáilte: bunrialtán airde fuaime Windows 7. Gan tic: rialtán Windows 10. Teastaíonn an "
            L"tascbharra dlúth.\r\n\r\nBeoigh saighead na ndeilbhíní folaithe: Fágann díchumasú an tsaighead "
            L"deilbhíní folaithe ina stad.\r\n\r\nNí thaispeántar fuinneog dul chun cinn ach nuair a "
            L"íoslódáiltear comhaid riachtanacha tar éis tosú de láimh. Ní thaispeántar í nuair a "
            L"athúsáidtear comhaid shábháilte.\r\n\r\nROGHCHLÁR TOSAIGH\r\nTaispeánann sé roghchlár Tosaigh "
            L"bunaidh Windows 10 go neamhspleách ar an tascbharra. Athchóirítear an modh roimhe nuair a "
            L"dhíchumasaítear é nó nuair a scoirtear. Teastaíonn Windows 11 x64. Sa roghchlár Tosaigh dlúth, "
            L"múchann “Díchumasaigh scrollú mín” scrollú mín le roth na luiche; fág an bosca gan tic chun an "
            L"bunscrollú a choinneáil.\r\n\r\nTaispeáin barraí scrollaithe i gcónaí: Cumasaithe de réir "
            L"réamhshocraithe. Fanann barraí scrollaithe riachtanacha le feiceáil i Start dlúth gan an "
            L"pointeoir a chur os a gcionn. Díchumasaigh é chun socrú Windows a leanúint. Athlódálann cur i "
            L"bhfeidhm an athraithe seo Start.\r\n\r\nTairg suíomh an chomhaid a oscailt i gcónaí: Cuireann "
            L"sé ordú le roghchlár feidhmchláir chun suíomh a chomhaid a oscailt.\r\n\r\nDeilbhín Socruithe: "
            L"Cumasaithe de réir réamhshocraithe. Taispeánann sé an cnaipe Socruithe bunaidh sa cholún ar "
            L"chlé de Start dlúth. Osclaíonn sé na Socruithe Windows céanna le "
            L"Win+I.\r\n\r\nTAISCÉALAÍ\r\nIs roghanna ar leith sna Socruithe iad roghchláir chomhthéacs "
            L"tumthacha Windows 10 agus teidil agus deilbhíní fhuinneoga fillteán a fholú. Sábháiltear an dá "
            L"rogha; bíonn folú díchumasaithe de réir réamhshocraithe.\r\n\r\nFolaigh comhaid agus fillteáin "
            L"a thosaíonn le ponc: Tuairiscítear ainmneacha a thosaíonn le ponc (mar .git) mar ainmneacha "
            L"folaithe i liostaí eolaire. Ní athraítear tréithe ar an diosca. Sábháiltear an rogha agus "
            L"bíonn sí casta air ar dtús. Athnuaigh an fillteán ina dhiaidh; taispeánfar iad fós má "
            L"thaispeántar comhaid fholaithe.\r\n\r\nGINEARÁLTA\r\nRoghnaigh an teanga sna socruithe; "
            L"sábhálfar í don chéad tosú eile. Úsáidtear teanga chomhéadan Windows ar dtús, nó Béarla SAM "
            L"mura dtacaítear léi. Oibríonn an chabhair ionsuite as líne.\r\n\r\nTosaigh le Windows: "
            L"Tosaíonn sé Pilox go huathoibríoch nuair a shíníonn tú isteach i Windows.\r\n\r\nSÁBHÁIL "
            L"SOCRUITHE IN XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nSábhálann easpórtáil cóip "
            L"de na socruithe i gcomhad XML roghnaithe. Lódálann agus sábhálann iompórtáil socruithe ó "
            L"chomhad XML.\r\n\r\nCABHAIR\r\nF1 — Cabhair.\r\n\r\nIn Cabhair agus Maidir leis, osclaíonn "
            L"Ctrl+F an cuardach, aimsíonn F3 agus Shift+F3 an chéad mheaitseáil eile agus an mheaitseáil "
            L"roimhe, agus osclaíonn Ctrl+P priontáil. Úsáideann Windows 11 dialóg nua priontála an chórais. "
            L"Leanann Pilox ag rith nuair a dhúntar na foirmeacha seo.\r\n\r\nCOMHOIRIÚNACHT\r\nTá Pilox "
            L"dírithe ar Windows 8, Windows Server 2012 agus leaganacha níos nuaí. Teastaíonn Windows 11 x64 "
            L"ó roinnt gnéithe. Bíonn roghanna nach mbaineann leis an gcóras liath agus díchumasaithe."
        },
    }),
    DefineLanguage(LANG_LT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox jau veikia pranešimų srityje." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ši programa nepalaiko jūsų kompiuteryje veikiančios Windows versijos."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Atsiunčiami reikalingi failai…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic antraštės" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Antraštės be temos" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic antraštės" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard antraštės" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Langai" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Užduočių juosta" },
        LocalizedText{ TXT_START_TAB, L"Pradžios meniu" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Failų naršyklė" },
        LocalizedText{ TXT_GENERAL_TAB, L"Bendrosios" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importuoti &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Eksportuoti X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstinis dokumentas (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Faile nėra tinkamų „Pilox“ parametrų." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nepavyko eksportuoti parametrų." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Įspėti apie neįrašytus pakeitimus" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Ar norite prieš uždarydami įrašyti parametrų pakeitimus?\r\n\r\nJei jų neįrašysite, visi "
            L"neįrašyti pakeitimai bus prarasti."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Įrašyti parametrus &XML formatu" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Paleisti kartu su &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Spausdinti nepavyko." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Ieškoti atgal" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Eilutės pabaiga" },
        LocalizedText{ TXT_FIND_FAILED, L"Paieška nepavyko." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Skirti didžiąsias ir mažąsias raides" },
        LocalizedText{ TXT_FIND_NEXT, L"Rasti kitą" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekstas nerastas." },
        LocalizedText{ TXT_FIND_REGEX, L"Reguliarusis reiškinys" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Netinkamas reguliarusis reiškinys.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Eilutės pradžia" },
        LocalizedText{ TXT_FIND_TITLE, L"Rasti — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Tik pilni žodžiai" },
        LocalizedText{ TXT_FIND_WHAT, L"Ko ieškoti:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Puslapio sąranka nepavyko." },
        LocalizedText{ TXT_REGEX_INVALID, L"Netinkamas reguliarusis reiškinys." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Netinkama kaitos seka." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Trūksta laužtinio skliausto arba jis netikėtas." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Trūksta skliausto arba jis netikėtas." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Netinkamas kartojimas." },
        LocalizedText{ TXT_REGEX_RANGE, L"Netinkamas simbolių intervalas." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Reiškinys per sudėtingas." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animuoti paslėptų piktogramų rodyklę" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Windows 10 stiliaus Alt+Tab" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Įtraukieji Windows 10 kontekstiniai meniu" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Slėpti naršyklės pavadinimą ir piktogramą" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktiškas meniu Pradėti" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Išjungti sklandų slinkimą" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Visada rodyti slinkties juostas" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Parametrų piktograma" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Visada siūlyti atverti failo vietą" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Pranešimų centras" },
        LocalizedText{ TXT_SETTINGS, L"Parametrai" },
        LocalizedText{ TXT_SAVE, L"Įrašyti" },
        LocalizedText{ TXT_CANCEL, L"Atšaukti" },
        LocalizedText{ TXT_APPLY, L"Taikyti" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistemos" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Langų išvaizda" },
        LocalizedText{ TXT_HELP, L"Žinynas" },
        LocalizedText{ TXT_ABOUT, L"Apie" },
        LocalizedText{ TXT_CLOSE, L"Uždaryti" },
        LocalizedText{ TXT_LANGUAGE, L"Programos &kalba:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versija:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Tikslinė platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Svetainė:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Žinynas" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Atidaryti svetainę %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Nepavyko atverti svetainės numatytojoje naršyklėje." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Nepavyko nukopijuoti URL į iškarpinę." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Nepavyko nukopijuoti informacijos į iškarpinę." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licencijos išteklius nepasiekiamas." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Atidaryti numatytojoje naršyklėje" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopijuoti &adresą" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopijuoti &informaciją" },
        LocalizedText{ TXT_DESCRIPTION, L"Savasis Windows pritaikymas." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Statūs langų kampai" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic antraštės" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Slėpti tašku prasidedančius failus ir aplankus" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktiška užduočių juosta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Naudoti retro stiliaus garsumo valdiklį" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pradiniai langų kampai" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Senesnės „Pilox“ bibliotekos vis dar naudojamos. Atnaujinimas bus baigtas paleidus „Windows“ "
            L"iš naujo."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nepavyko užbaigti operacijos." },
        LocalizedText{ TXT_EXIT, L"Išeiti" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Lietuvių" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"lt-LT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"NAUDOJIMAS\r\n„Pilox“ veikia pranešimų srityje. Meniu atversite dešiniuoju pelės mygtuku "
            L"spustelėję jo piktogramą.\r\n\r\nParametrai · Žinynas · Apie · "
            L"Išeiti\r\n\r\nPARAMETRAI\r\n„Įrašyti“ išsaugo pasirinkimus ir uždaro langą prieš juos "
            L"pritaikant. „Taikyti“ išsaugo pasirinkimus ir palieka langą atvertą. Pritaikymo klaidos "
            L"neištrina išsaugotų pasirinkimų.\r\n\r\nAtšaukti: Atmeta dar nepritaikytus "
            L"pakeitimus.\r\n\r\nPasirinktas skirtukas ir langų būsena įrašomi pasirinktoje saugykloje. "
            L"Pelės ratukas virš netelpančių skirtukų antraščių jas slenka nekeisdamas pasirinkto "
            L"skirtuko.\r\n\r\nUždarant nuostatas su neįrašytais pakeitimais klausiama, ar juos įrašyti. Šis "
            L"įspėjimas įjungtas pagal numatytuosius nustatymus ir gali būti išjungtas skirtuke "
            L"Bendrosios.\r\n\r\nLANGAI\r\nWindows 10 stiliaus Alt+Tab: Nepriklausomas Alt+Tab langų "
            L"perjungiklis su peržiūromis. Išjungus atkuriamas ankstesnis perjungiklis.\r\n\r\nStatūs langų "
            L"kampai: Pakeičia užapvalintus langų kampus stačiais.\r\n\r\nLANGŲ IŠVAIZDA\r\n1. "
            L"Sistemos\r\n2. Antraštės be temos\r\n3. Windows Basic antraštės\r\n4. Windows Standard "
            L"antraštės\r\n5. Windows Classic antraštės\r\n\r\n„Sistemos“ atkuria sistemos rėmelį. „Windows "
            L"Basic antraštės“, „Windows Standard antraštės“ ir „Windows Classic antraštės“ keičia tik "
            L"pavadinimų juostas ir rėmelius, bet ne langų vidinius valdiklius.\r\n\r\nAntraštės be temos: "
            L"Keičia tik antraščių juostas ir langų rėmelius. Vidiniai valdikliai lieka "
            L"nepakeisti.\r\n\r\nFailų naršyklės aplankų langai lieka neįtraukti.\r\n\r\nUŽDUOČIŲ "
            L"JUOSTA\r\nKompaktiška užduočių juosta: Padaro „Windows 11“ užduočių juostą kompaktiškesnę. "
            L"Išjungus ar užvėrus atkuriamas pradinis išdėstymas.\r\n\r\nNaudoti retro stiliaus garsumo "
            L"valdiklį: Pažymėta: originalus Windows 7 garsumo valdiklis. Nepažymėta: Windows 10 valdiklis. "
            L"Reikalinga kompaktiška užduočių juosta.\r\n\r\nAnimuoti paslėptų piktogramų rodyklę: Išjungus "
            L"paslėptų piktogramų rodyklė lieka nejudanti.\r\n\r\nEigos langas rodomas tik atsisiunčiant "
            L"reikalingus failus po paleidimo rankiniu būdu. Naudojant išsaugotus failus langas "
            L"nerodomas.\r\n\r\nPRADŽIOS MENIU\r\nRodo originalų Windows 10 meniu Pradėti nepriklausomai nuo "
            L"užduočių juostos. Išjungus arba uždarius atkuriamas ankstesnis režimas. Reikia Windows 11 x64. "
            L"Kompaktiškame meniu Pradėti parinktis „Išjungti sklandų slinkimą“ išjungia sklandų slinkimą "
            L"pelės ratuku; palikite ją nepažymėtą, kad išsaugotumėte pradinį slinkimą.\r\n\r\nVisada rodyti "
            L"slinkties juostas: Įjungta pagal numatytąją nuostatą. Kompaktiškame pradžios meniu reikalingos "
            L"slinkties juostos matomos neužvedus žymiklio. Išjunkite, kad būtų taikoma Windows nuostata. "
            L"Pritaikius pakeitimą pradžios meniu įkeliamas iš naujo.\r\n\r\nVisada siūlyti atverti failo "
            L"vietą: Į programos meniu įtraukia komandą jos failo vietai atverti.\r\n\r\nParametrų "
            L"piktograma: Įjungta pagal numatytąją nuostatą. Rodo originalų parametrų mygtuką kompaktiško "
            L"pradžios meniu kairiajame stulpelyje. Jis atveria tuos pačius Windows parametrus kaip "
            L"Win+I.\r\n\r\nFAILŲ NARŠYKLĖ\r\nĮtraukieji Windows 10 kontekstiniai meniu ir aplankų langų "
            L"pavadinimų bei piktogramų slėpimas yra atskiros nuostatos. Abi išsaugomos; slėpimas pagal "
            L"numatytąją nuostatą išjungtas.\r\n\r\nSlėpti tašku prasidedančius failus ir aplankus: Tašku "
            L"prasidedantys vardai (pvz., .git) katalogų sąrašuose pateikiami kaip paslėpti. Atributai diske "
            L"nekeičiami. Pasirinkimas išsaugomas ir iš pradžių yra įjungtas. Pakeitę atnaujinkite aplanką; "
            L"įjungus paslėptų failų rodymą šie elementai vėl matomi.\r\n\r\nBENDROSIOS\r\nKalbą pasirinkite "
            L"nuostatose; pasirinkimas išsaugomas kitam paleidimui. Iš pradžių naudojama Windows sąsajos "
            L"kalba arba JAV anglų kalba. Įtaisytasis žinynas veikia be interneto.\r\n\r\nPaleisti kartu su "
            L"Windows: Automatiškai paleidžia „Pilox“ prisijungus prie „Windows“.\r\n\r\nĮRAŠYTI PARAMETRUS "
            L"XML FORMATU\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksportavimas išsaugo nustatymų "
            L"kopiją pasirinktame XML faile. Importavimas įkelia ir išsaugo nustatymus iš XML "
            L"failo.\r\n\r\nŽINYNAS\r\nF1 — Žinynas.\r\n\r\nŽinyno ir informacijos apie programą languose "
            L"Ctrl+F atveria paiešką, F3 ir Shift+F3 randa kitą ir ankstesnę atitiktį, o Ctrl+P atveria "
            L"spausdinimą. Windows 11 naudoja naują sistemos spausdinimo dialogą. Uždarius šiuos langus, "
            L"Pilox veikia toliau.\r\n\r\nSUDERINAMUMAS\r\n„Pilox“ skirtas „Windows 8“, „Windows Server "
            L"2012“ ir naujesnėms versijoms. Kai kurioms funkcijoms reikia „Windows 11 x64“. Sistemai "
            L"netinkamos parinktys yra papilkintos ir nepasiekiamos."
        },
    }),
    DefineLanguage(LANG_LV, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox jau darbojas paziņojumu apgabalā." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Šī programma neatbalsta jūsu datorā izmantoto Windows versiju."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Notiek nepieciešamo failu lejupielāde…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic virsraksti" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Virsrakstjoslas bez dizaina" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic virsraksti" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard virsraksti" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Logi" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Uzdevumjosla" },
        LocalizedText{ TXT_START_TAB, L"Sākuma izvēlne" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Failu pārlūks" },
        LocalizedText{ TXT_GENERAL_TAB, L"Vispārīgi" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importēt &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Eksportēt X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Teksta dokuments (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Fails nesatur derīgus Pilox iestatījumus." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Neizdevās eksportēt iestatījumus." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Brīdināt par nesaglabātām izmaiņām" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Vai pirms aizvēršanas saglabāt iestatījumu izmaiņas?\r\n\r\nJa tās nesaglabāsiet, visas "
            L"nesaglabātās izmaiņas tiks zaudētas."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Saglabāt iestatījumus &XML formātā" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Palaist kopā ar &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Drukāšana neizdevās." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Meklēt atpakaļ" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rindas beigas" },
        LocalizedText{ TXT_FIND_FAILED, L"Meklēšana neizdevās." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Reģistrjutīgs" },
        LocalizedText{ TXT_FIND_NEXT, L"Atrast nākamo" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksts nav atrasts." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulārā izteiksme" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Nederīga regulārā izteiksme.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Rindas sākums" },
        LocalizedText{ TXT_FIND_TITLE, L"Atrast — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Tikai veseli vārdi" },
        LocalizedText{ TXT_FIND_WHAT, L"Meklēt:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Lappuses iestatīšana neizdevās." },
        LocalizedText{ TXT_REGEX_INVALID, L"Nederīga regulārā izteiksme." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Nederīga atsoļa secība." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Trūkst kvadrātiekavas vai tā ir negaidīta." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Trūkst iekavas vai tā ir negaidīta." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Nederīgs atkārtojums." },
        LocalizedText{ TXT_REGEX_RANGE, L"Nederīgs rakstzīmju diapazons." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Izteiksme ir pārāk sarežģīta." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animēt slēpto ikonu bultiņu" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab Windows 10 stilā" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Ieskaujošās Windows 10 kontekstizvēlnes" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Paslēpt Explorer virsrakstu un ikonu" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakta sākuma izvēlne" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Atspējot vienmērīgu ritināšanu" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vienmēr rādīt ritjoslas" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Iestatījumu ikona" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Vienmēr piedāvāt atvērt faila atrašanās vietu" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Paziņojumu centrs" },
        LocalizedText{ TXT_SETTINGS, L"Iestatījumi" },
        LocalizedText{ TXT_SAVE, L"Saglabāt" },
        LocalizedText{ TXT_CANCEL, L"Atcelt" },
        LocalizedText{ TXT_APPLY, L"Lietot" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistēmas" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Logu izskats" },
        LocalizedText{ TXT_HELP, L"Palīdzība" },
        LocalizedText{ TXT_ABOUT, L"Par programmu" },
        LocalizedText{ TXT_CLOSE, L"Aizvērt" },
        LocalizedText{ TXT_LANGUAGE, L"Programmas &valoda:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versija:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Mērķa platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Tīmekļa vietne:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Palīdzība" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Atvērt tīmekļa vietni %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Nevar atvērt vietni noklusējuma pārlūkā." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Neizdevās kopēt URL starpliktuvē." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Neizdevās kopēt informāciju starpliktuvē." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licences resurss nav pieejams." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Atvērt noklusējuma pārlūkprogrammā" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopēt &adresi" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopēt &informāciju" },
        LocalizedText{ TXT_DESCRIPTION, L"Windows pielāgošana ar Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Taisni logu stūri" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic virsraksti" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Slēpt failus un mapes, kuru nosaukums sākas ar punktu" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakta uzdevumjosla" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Lietot retro stila skaļuma vadību" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Sākotnējie logu stūri" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Vecākās Pilox bibliotēkas joprojām tiek izmantotas. Atjaunināšana tiks pabeigta pēc Windows "
            L"restartēšanas."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Darbību neizdevās pabeigt." },
        LocalizedText{ TXT_EXIT, L"Iziet" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Latviešu" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"lv-LV" },
        LocalizedText{ TXT_HELP_TEXT,
            L"LIETOŠANA\r\nPilox darbojas paziņojumu apgabalā. Lai atvērtu izvēlni, ar peles labo pogu "
            L"noklikšķiniet uz tā ikonas.\r\n\r\nIestatījumi · Palīdzība · Par programmu · "
            L"Iziet\r\n\r\nIESTATĪJUMI\r\n„Saglabāt“ saglabā izvēles un aizver logu pirms to lietošanas. "
            L"„Lietot“ saglabā izvēles un atstāj logu atvērtu. Lietošanas kļūdas neizdzēš saglabātās "
            L"izvēles.\r\n\r\nAtcelt: Atmet vēl nelietotās izmaiņas.\r\n\r\nAtlasītā cilne un logu stāvoklis "
            L"tiek saglabāti izvēlētajā krātuvē. Peles ritenītis virs cilņu virsrakstiem, kas neietilpst, "
            L"tos ritina, nemainot atlasīto cilni.\r\n\r\nAizverot iestatījumus ar nesaglabātām izmaiņām, "
            L"tiek jautāts, vai tās saglabāt. Šis brīdinājums pēc noklusējuma ir ieslēgts, un to var izslēgt "
            L"cilnē Vispārīgi.\r\n\r\nLOGI\r\nAlt+Tab Windows 10 stilā: Neatkarīgs Alt+Tab logu pārslēdzējs "
            L"ar priekšskatījumiem. Izslēgšana atjauno iepriekšējo pārslēdzēju.\r\n\r\nTaisni logu stūri: "
            L"Maina noapaļotus logu stūrus uz taisniem.\r\n\r\nLOGU IZSKATS\r\n1. Sistēmas\r\n2. "
            L"Virsrakstjoslas bez dizaina\r\n3. Windows Basic virsraksti\r\n4. Windows Standard "
            L"virsraksti\r\n5. Windows Classic virsraksti\r\n\r\n„Sistēmas“ atjauno sistēmas rāmi. „Windows "
            L"Basic virsraksti“, „Windows Standard virsraksti“ un „Windows Classic virsraksti“ maina tikai "
            L"virsrakstjoslas un rāmjus, nevis logu iekšējās vadīklas.\r\n\r\nVirsrakstjoslas bez dizaina: "
            L"Maina tikai virsrakstjoslas un logu rāmjus. Iekšējās vadīklas paliek nemainītas.\r\n\r\nFailu "
            L"pārlūka mapju logi paliek izslēgti.\r\n\r\nUZDEVUMJOSLA\r\nKompakta uzdevumjosla: Padara "
            L"Windows 11 uzdevumjoslu kompaktāku. Izslēgšana vai aizvēršana atjauno sākotnējo "
            L"izkārtojumu.\r\n\r\nLietot retro stila skaļuma vadību: Atzīmēts: sākotnējā Windows 7 skaļuma "
            L"vadīkla. Nav atzīmēts: Windows 10 vadīkla. Nepieciešama kompaktā uzdevumjosla.\r\n\r\nAnimēt "
            L"slēpto ikonu bultiņu: Izslēdzot šo opciju, paslēpto ikonu bultiņa paliek "
            L"nekustīga.\r\n\r\nNorises logs tiek rādīts tikai nepieciešamo failu lejupielādes laikā pēc "
            L"manuālas palaišanas. Izmantojot saglabātos failus, logs netiek rādīts.\r\n\r\nSĀKUMA "
            L"IZVĒLNE\r\nParāda sākotnējo Windows 10 sākuma izvēlni neatkarīgi no uzdevumjoslas. Izslēdzot "
            L"vai aizverot tiek atjaunots iepriekšējais režīms. Nepieciešama Windows 11 x64. Kompaktajā "
            L"sākuma izvēlnē “Atspējot vienmērīgu ritināšanu” izslēdz vienmērīgu ritināšanu ar peles "
            L"ritenīti; atstājiet izvēles rūtiņu neatzīmētu, lai saglabātu sākotnējo "
            L"ritināšanu.\r\n\r\nVienmēr rādīt ritjoslas: Pēc noklusējuma ieslēgts. Kompaktajā Sākuma "
            L"izvēlnē nepieciešamās ritjoslas paliek redzamas bez peles kursora novietošanas virs tām. "
            L"Izslēdziet, lai izmantotu Windows iestatījumu. Izmaiņu lietošana atkārtoti ielādē Sākuma "
            L"izvēlni.\r\n\r\nVienmēr piedāvāt atvērt faila atrašanās vietu: Pievieno lietotnes izvēlnei "
            L"komandu tās faila atrašanās vietas atvēršanai.\r\n\r\nIestatījumu ikona: Pēc noklusējuma "
            L"ieslēgta. Rāda sākotnējo iestatījumu pogu kompaktās Sākuma izvēlnes kreisajā kolonnā. Tā atver "
            L"tos pašus Windows iestatījumus kā Win+I.\r\n\r\nFAILU PĀRLŪKS\r\nIeskaujošās Windows 10 "
            L"kontekstizvēlnes un mapju logu virsrakstu un ikonu paslēpšana ir atsevišķas opcijas "
            L"iestatījumos. Abas tiek saglabātas; paslēpšana pēc noklusējuma ir izslēgta.\r\n\r\nSlēpt "
            L"failus un mapes, kuru nosaukums sākas ar punktu: Nosaukumi, kas sākas ar punktu (piemēram, "
            L".git), sarakstos tiek norādīti kā slēpti. Atribūti diskā nemainās. Izvēle tiek saglabāta un "
            L"sākotnēji ir ieslēgta. Pēc maiņas atsvaidziniet mapi; slēpto failu rādīšana joprojām atklāj "
            L"šos vienumus.\r\n\r\nVISPĀRĪGI\r\nIzvēlieties valodu iestatījumos; tā tiks saglabāta nākamajai "
            L"palaišanai. Sākumā tiek izmantota Windows saskarnes valoda vai ASV angļu valoda. Iebūvētā "
            L"palīdzība darbojas bez interneta.\r\n\r\nPalaist kopā ar Windows: Automātiski palaiž Pilox, "
            L"piesakoties Windows.\r\n\r\nSAGLABĀT IESTATĪJUMUS XML "
            L"FORMĀTĀ\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nEksportēšana saglabā iestatījumu "
            L"kopiju izvēlētā XML failā. Importēšana ielādē un saglabā iestatījumus no XML "
            L"faila.\r\n\r\nPALĪDZĪBA\r\nF1 — Palīdzība.\r\n\r\nPalīdzības un programmas informācijas logos "
            L"Ctrl+F atver meklēšanu, F3 un Shift+F3 atrod nākamo un iepriekšējo atbilstību, bet Ctrl+P "
            L"atver drukāšanu. Windows 11 izmanto jauno sistēmas drukāšanas dialogu. Šo logu aizvēršana "
            L"neaizver Pilox.\r\n\r\nSADERĪBA\r\nPilox ir paredzēts Windows 8, Windows Server 2012 un "
            L"jaunākām versijām. Dažām funkcijām nepieciešama Windows 11 x64. Sistēmai nepiemērotās opcijas "
            L"ir pelēkotas un nav pieejamas."
        },
    }),
    DefineLanguage(LANG_HU, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"A Pilox már fut az értesítési területen." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ez a program nem támogatja a számítógépen futó Windows-verziót."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Szükséges fájlok letöltése…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-címsorok" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Téma nélküli címsorok" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic-címsorok" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-címsorok" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Ablakok" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Tálca" },
        LocalizedText{ TXT_START_TAB, L"Start menü" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Fájlkezelő" },
        LocalizedText{ TXT_GENERAL_TAB, L"Általános" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&XML importálása…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"X&ML exportálása…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Szöveges dokumentum (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"A fájl nem tartalmaz érvényes Pilox-beállításokat." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nem sikerült exportálni a beállításokat." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Figyelmeztetés a nem mentett módosításokra" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Szeretné menteni a beállítások módosításait bezárás előtt?\r\n\r\nHa nem menti őket, minden "
            L"nem mentett módosítás elvész."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Beállítások mentése &XML-formátumban" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Indítás a &Windowszal" },
        LocalizedText{ TXT_PRINT_FAILED, L"A nyomtatás sikertelen." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Keresés visszafelé" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Sor vége" },
        LocalizedText{ TXT_FIND_FAILED, L"A keresés sikertelen." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Kis- és nagybetűk megkülönböztetése" },
        LocalizedText{ TXT_FIND_NEXT, L"Következő keresése" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"A szöveg nem található." },
        LocalizedText{ TXT_FIND_REGEX, L"Reguláris kifejezés" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Érvénytelen reguláris kifejezés.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Sor eleje" },
        LocalizedText{ TXT_FIND_TITLE, L"Keresés — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Csak teljes szavak" },
        LocalizedText{ TXT_FIND_WHAT, L"Keresett szöveg:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Az oldalbeállítás sikertelen." },
        LocalizedText{ TXT_REGEX_INVALID, L"Érvénytelen reguláris kifejezés." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Érvénytelen escape-sorozat." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Hiányzó vagy váratlan szögletes zárójel." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Hiányzó vagy váratlan zárójel." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Érvénytelen ismétlés." },
        LocalizedText{ TXT_REGEX_RANGE, L"Érvénytelen karaktertartomány." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"A kifejezés túl összetett." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Rejtett ikonok nyilának animálása" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab a Windows 10 stílusában" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"A Windows 10 immerzív helyi menüi" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Intéző címének és ikonjának elrejtése" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt Start menü" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Finom görgetés kikapcsolása" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Görgetősávok állandó megjelenítése" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Gépház ikon" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Mindig legyen elérhető a fájl helyének megnyitása" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Értesítési központ" },
        LocalizedText{ TXT_SETTINGS, L"Beállítások" },
        LocalizedText{ TXT_SAVE, L"Mentés" },
        LocalizedText{ TXT_CANCEL, L"Mégse" },
        LocalizedText{ TXT_APPLY, L"Alkalmaz" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Rendszer szerinti" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Ablakok megjelenése" },
        LocalizedText{ TXT_HELP, L"Súgó" },
        LocalizedText{ TXT_ABOUT, L"Névjegy" },
        LocalizedText{ TXT_CLOSE, L"Bezárás" },
        LocalizedText{ TXT_LANGUAGE, L"Alkalmazás &nyelve:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verzió:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Célplatform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Webhely:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Súgó" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Webhely megnyitása: %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"A webhely nem nyitható meg az alapértelmezett böngészőben."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Az URL nem másolható a vágólapra." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Az információ nem másolható a vágólapra." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"A licenc erőforrása nem érhető el." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Megnyitás az alapértelmezett böngészőben" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Cím másolása" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Információ másolása" },
        LocalizedText{ TXT_DESCRIPTION, L"A Windows natív testreszabása." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Szögletes ablaksarkok" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-címsorok" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ponttal kezdődő fájlok és mappák elrejtése" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt tálca" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"A retró hangerőszabályzó használata" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Eredeti ablaksarkok" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"A Pilox régebbi könyvtárai még használatban vannak. A frissítés a Windows újraindítása után "
            L"fejeződik be."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"A művelet nem fejezhető be." },
        LocalizedText{ TXT_EXIT, L"Kilépés" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Magyar" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"hu-HU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"HASZNÁLAT\r\nA Pilox az értesítési területen fut. A menü megnyitásához kattintson jobb gombbal "
            L"az ikonjára.\r\n\r\nBeállítások · Súgó · Névjegy · Kilépés\r\n\r\nBEÁLLÍTÁSOK\r\nA(z) Mentés "
            L"menti a beállításokat, és az alkalmazásuk előtt bezárja az ablakot. A(z) Alkalmaz menti a "
            L"beállításokat, és nyitva hagyja az ablakot. Az alkalmazási hibák nem törlik a mentett "
            L"beállításokat.\r\n\r\nMégse: Elveti a még nem alkalmazott módosításokat.\r\n\r\nA kiválasztott "
            L"lap és az ablakok állapota a kiválasztott tárolóba kerül. Az egérgörgő a nem látható "
            L"lapfüleket görgeti a kiválasztott lap megváltoztatása nélkül.\r\n\r\nA beállítások mentetlen "
            L"módosításokkal történő bezárásakor a program rákérdez a mentésre. A figyelmeztetés "
            L"alapértelmezés szerint be van kapcsolva, és az Általános lapon "
            L"kikapcsolható.\r\n\r\nABLAKOK\r\nAlt+Tab a Windows 10 stílusában: Önálló Alt+Tab ablakváltó "
            L"ablakelőnézetekkel. Kikapcsoláskor visszaállítja az előző ablakváltót.\r\n\r\nSzögletes "
            L"ablaksarkok: A lekerekített ablaksarkokat szögletesre változtatja.\r\n\r\nABLAKOK "
            L"MEGJELENÉSE\r\n1. Rendszer szerinti\r\n2. Téma nélküli címsorok\r\n3. Windows "
            L"Basic-címsorok\r\n4. Windows Standard-címsorok\r\n5. Windows Classic-címsorok\r\n\r\nA(z) "
            L"Rendszer szerinti visszaállítja a rendszer ablakkeretét. A(z) Windows Basic-címsorok, Windows "
            L"Standard-címsorok és Windows Classic-címsorok csak a címsorokat és kereteket módosítja, az "
            L"ablakok belső vezérlőelemeit nem.\r\n\r\nTéma nélküli címsorok: Csak a címsorokat és az "
            L"ablakkereteket módosítja. Az ablakok belső vezérlőelemei változatlanok maradnak.\r\n\r\nA "
            L"Fájlkezelő mappaablakai továbbra is kimaradnak.\r\n\r\nTÁLCA\r\nKompakt tálca: Kompaktabbá "
            L"teszi a Windows 11 tálcáját. Kikapcsoláskor vagy kilépéskor visszaáll az eredeti "
            L"elrendezés.\r\n\r\nA retró hangerőszabályzó használata: Bejelölve: az eredeti Windows 7-es "
            L"hangerőszabályzó. Nincs bejelölve: a Windows 10-es szabályzó. Kompakt tálcát "
            L"igényel.\r\n\r\nRejtett ikonok nyilának animálása: Kikapcsolva a rejtett ikonok nyila "
            L"mozdulatlan marad.\r\n\r\nA folyamatjelző ablak csak kézi indítás után, a szükséges fájlok "
            L"letöltése közben jelenik meg. A mentett fájlok újbóli használatakor nem jelenik "
            L"meg.\r\n\r\nSTART MENÜ\r\nA Windows 10 eredeti Start menüjét jeleníti meg a tálcától "
            L"függetlenül. Kikapcsoláskor vagy kilépéskor visszaáll az előző mód. Windows 11 x64 szükséges. "
            L"A kompakt Start menüben a „Finom görgetés kikapcsolása” letiltja az egérgörgő finom "
            L"görgetését; az eredeti görgetéshez hagyja üresen a jelölőnégyzetet.\r\n\r\nGörgetősávok "
            L"állandó megjelenítése: Alapértelmezés szerint bekapcsolva. A kompakt Start szükséges "
            L"görgetősávjai rámutatás nélkül is láthatók. Kikapcsolva a Windows beállítása érvényes. A "
            L"módosítás alkalmazása újratölti a Start menüt.\r\n\r\nMindig legyen elérhető a fájl helyének "
            L"megnyitása: A fájl helyének megnyitására szolgáló parancsot ad az alkalmazás "
            L"menüjéhez.\r\n\r\nGépház ikon: Alapértelmezés szerint bekapcsolva. Megjeleníti az eredeti "
            L"Gépház gombot a kompakt Start menü bal oldali oszlopában. Ugyanazt a Windows Gépházat nyitja "
            L"meg, mint a Win+I.\r\n\r\nFÁJLKEZELŐ\r\nA Windows 10 immerzív helyi menüi és a mappaablakok "
            L"címének és ikonjának elrejtése külön beállítások. Mindkettő mentődik; az elrejtés "
            L"alapértelmezés szerint ki van kapcsolva.\r\n\r\nPonttal kezdődő fájlok és mappák elrejtése: A "
            L"ponttal kezdődő nevek (például .git) rejtettként jelennek meg a könyvtárlistákban. A lemezen "
            L"tárolt attribútumok nem változnak. A választás mentésre kerül, és kezdetben be van kapcsolva. "
            L"Váltás után frissítse a mappát; a rejtett fájlok megjelenítése ezeket az elemeket is láthatóvá "
            L"teszi.\r\n\r\nÁLTALÁNOS\r\nVálasszon nyelvet a beállításokban; a választás a következő "
            L"indításra is megmarad. Kezdetben a Windows felületének nyelve vagy az amerikai angol "
            L"használatos. A beépített súgó internet nélkül is működik.\r\n\r\nIndítás a Windowszal: A "
            L"Windowsba való bejelentkezéskor automatikusan elindítja a Piloxot.\r\n\r\nBEÁLLÍTÁSOK MENTÉSE "
            L"XML-FORMÁTUMBAN\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nAz exportálás a beállítások "
            L"másolatát egy kiválasztott XML-fájlba menti. Az importálás XML-fájlból tölti be és menti a "
            L"beállításokat.\r\n\r\nSÚGÓ\r\nF1 — Súgó.\r\n\r\nA Súgó és a Névjegy ablakban a Ctrl+F "
            L"megnyitja a keresést, az F3 és a Shift+F3 a következő és előző találatra lép, a Ctrl+P pedig "
            L"megnyitja a nyomtatást. Windows 11-en az új rendszerbeli nyomtatási párbeszédablak jelenik "
            L"meg. Ezeknek az ablakoknak a bezárása nem állítja le a Piloxot.\r\n\r\nKOMPATIBILITÁS\r\nA "
            L"Pilox Windows 8, Windows Server 2012 és újabb rendszerekhez készült. Egyes funkciókhoz Windows "
            L"11 x64 szükséges. Az adott rendszeren nem használható beállítások szürkék és nem érhetők el."
        },
    }),
    DefineLanguage(LANG_MT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox diġà qed jaħdem fiż-żona tan-notifika." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dan il-programm ma jappoġġjax il-verżjoni tal-Windows li qed taħdem fuq il-kompjuter tiegħek."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Qed jitniżżlu l-fajls meħtieġa…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Titli Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Vireg tat-titlu mingħajr tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Titli Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Titli Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Twieqi" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Strixxa tal-kompiti" },
        LocalizedText{ TXT_START_TAB, L"Menu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Esploratur" },
        LocalizedText{ TXT_GENERAL_TAB, L"Ġenerali" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Importa &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Esporta X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Dokument tat-test (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Il-fajl ma fihx settings validi ta’ Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Is-settings ma setgħux jiġu esportati." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Avża dwar bidliet mhux issejvjati" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Trid tissejvja l-bidliet fis-settings qabel tagħlaq?\r\n\r\nJekk ma tissejvjahomx, jintilfu "
            L"l-bidliet kollha mhux issejvjati."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Issejvja s-settings f’&XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Ibda mal-&Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"L-istampar falla." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Fittex lura" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Tmiem tal-linja" },
        LocalizedText{ TXT_FIND_FAILED, L"It-tfittxija falliet." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Iddistingwi l-ittri kapitali" },
        LocalizedText{ TXT_FIND_NEXT, L"Sib li jmiss" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"It-test ma nstabx." },
        LocalizedText{ TXT_FIND_REGEX, L"Espressjoni regolari" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Espressjoni regolari mhux valida.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Bidu tal-linja" },
        LocalizedText{ TXT_FIND_TITLE, L"Sib — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Kliem sħaħ biss" },
        LocalizedText{ TXT_FIND_WHAT, L"Fittex:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"L-issettjar tal-paġna falla." },
        LocalizedText{ TXT_REGEX_INVALID, L"Espressjoni regolari mhux valida." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Sekwenza ta’ ħarba mhux valida." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Parentesi kwadra nieqsa jew mhux mistennija." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Parentesi nieqsa jew mhux mistennija." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ripetizzjoni mhux valida." },
        LocalizedText{ TXT_REGEX_RANGE, L"Firxa ta’ karattri mhux valida." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"L-espressjoni hija kumplessa wisq." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Anima l-vleġġa tal-ikoni moħbija" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab fl-istil ta’ Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus tal-kuntest immersivi ta’ Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Aħbi t-titlu u l-ikona ta’ Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Menu Start kompatt" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Iddiżattiva l-iskrolljar bla xkiel" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Dejjem uri l-vireg tal-iskrolljar" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona tal-Issettjar" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Dejjem offri li tiftaħ il-post tal-fajl" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Ċentru tan-notifiki" },
        LocalizedText{ TXT_SETTINGS, L"Issettjar" },
        LocalizedText{ TXT_SAVE, L"Issejvja" },
        LocalizedText{ TXT_CANCEL, L"Ikkanċella" },
        LocalizedText{ TXT_APPLY, L"Applika" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Tas-sistema" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Dehra tat-twieqi" },
        LocalizedText{ TXT_HELP, L"Għajnuna" },
        LocalizedText{ TXT_ABOUT, L"Dwar" },
        LocalizedText{ TXT_CLOSE, L"Agħlaq" },
        LocalizedText{ TXT_LANGUAGE, L"&Lingwa tal-applikazzjoni:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verżjoni:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Pjattaforma fil-mira:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Sit web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Għajnuna" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Iftaħ is-sit web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Is-sit ma jistax jinfetaħ fil-brawżer predefinit." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Il-URL ma setax jiġi kkupjat fil-clipboard." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"L-informazzjoni ma setgħetx tiġi kkupjata fil-clipboard."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ir-riżorsa tal-liċenzja mhijiex disponibbli." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Iftaħ fil-brawżer default" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Ikkopja l-&indirizz" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Ikkopja l-&informazzjoni" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizzazzjoni nattiva tal-Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kantunieri kwadri tat-twieqi" },
        LocalizedText{ TXT_BASIC_THEME, L"Titli Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Aħbi fajls u folders li jibdew b’punt" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Taskbar kompatta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Uża l-kontroll tal-volum retro" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Kantunieri oriġinali tat-twieqi" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Libreriji eqdem ta’ Pilox għadhom qed jintużaw. L-aġġornament jitlesta wara li jerġa’ jinbeda "
            L"Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"L-operazzjoni ma setgħetx titlesta." },
        LocalizedText{ TXT_EXIT, L"Oħroġ" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Malti" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"mt-MT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UŻU\r\nPilox jaħdem fiż-żona tan-notifika. Ikklikkja bil-lemin fuq l-ikona tiegħu biex tiftaħ "
            L"il-menu.\r\n\r\nIssettjar · Għajnuna · Dwar · Oħroġ\r\n\r\nISSETTJAR\r\nIssejvja isalva "
            L"l-għażliet u jagħlaq it-tieqa qabel l-attivazzjoni. Applika isalva l-għażliet u jżomm it-tieqa "
            L"miftuħa. Żbalji fl-attivazzjoni ma jħassrux l-għażliet salvati.\r\n\r\nIkkanċella: Jarmi "
            L"l-bidliet li għadhom ma ġewx applikati.\r\n\r\nIt-tab magħżula u l-istat tat-twieqi jiġu "
            L"ssejvjati fil-ħażna magħżula. Ir-rota tal-maws fuq l-intestaturi tat-tabs li ma jidħlux "
            L"tiskrolljahom mingħajr ma tbiddel it-tab magħżula.\r\n\r\nMeta tagħlaq is-settings b’bidliet "
            L"mhux issejvjati, tintalab tissejvjahom. Din it-twissija hija attivata b’mod awtomatiku u "
            L"tista’ titfiha mit-tab Ġenerali.\r\n\r\nTWIEQI\r\nAlt+Tab fl-istil ta’ Windows 10: Swiċċer "
            L"tat-twieqi Alt+Tab indipendenti bi previżjonijiet. Id-diżattivazzjoni tirrestawra s-swiċċer "
            L"preċedenti.\r\n\r\nKantunieri kwadri tat-twieqi: Jibdel il-kantunieri ttondjati tat-twieqi "
            L"f’kantunieri kwadri.\r\n\r\nDEHRA TAT-TWIEQI\r\n1. Tas-sistema\r\n2. Vireg tat-titlu mingħajr "
            L"tema\r\n3. Titli Windows Basic\r\n4. Titli Windows Standard\r\n5. Titli Windows "
            L"Classic\r\n\r\nTas-sistema jirrestawra l-qafas tas-sistema. Titli Windows Basic, Titli Windows "
            L"Standard u Titli Windows Classic jibdlu biss l-istrixxi tat-titlu u l-oqfsa, mhux il-kontrolli "
            L"ġewwa t-twieqi.\r\n\r\nVireg tat-titlu mingħajr tema: Jibdel biss l-istrixxi tat-titlu u "
            L"l-gwarniċi tat-twieqi. Il-kontrolli interni jibqgħu l-istess.\r\n\r\nIt-twieqi tal-folders ta’ "
            L"File Explorer jibqgħu esklużi.\r\n\r\nSTRIXXA TAL-KOMPITI\r\nTaskbar kompatta: Jagħmel "
            L"it-taskbar ta’ Windows 11 aktar kompatta. Id-diżattivazzjoni jew il-ħruġ jirrestawra t-tqassim "
            L"oriġinali.\r\n\r\nUża l-kontroll tal-volum retro: Immarkat: il-kontroll oriġinali tal-volum "
            L"ta’ Windows 7. Mhux immarkat: il-kontroll ta’ Windows 10. Jeħtieġ l-istrixxa tal-kompiti "
            L"kompatta.\r\n\r\nAnima l-vleġġa tal-ikoni moħbija: Meta tkun mitfija, il-vleġġa tal-ikoni "
            L"moħbija tibqa’ wieqfa.\r\n\r\nIt-tieqa tal-progress tidher biss waqt it-tniżżil tal-fajls "
            L"meħtieġa wara tnedija manwali. L-użu mill-ġdid tal-fajls salvati ma jurix "
            L"it-tieqa.\r\n\r\nMENU START\r\nJuri l-menu Start oriġinali ta’ Windows 10 indipendentement "
            L"mit-taskbar. Meta jiġi diżattivat jew jingħalaq il-programm, jerġa’ lura l-mod preċedenti. "
            L"Jeħtieġ Windows 11 x64. Fil-menu Start kompatt, “Iddiżattiva l-iskrolljar bla xkiel” jitfi "
            L"l-iskrolljar bla xkiel bir-rota tal-maws; ħalli l-kaxxa mhux immarkata biex iżżomm "
            L"l-iskrolljar oriġinali.\r\n\r\nDejjem uri l-vireg tal-iskrolljar: Attivat b’mod awtomatiku. "
            L"Il-vireg meħtieġa jibqgħu jidhru fi Start kompatt mingħajr ma tpoġġi l-pointer fuqhom. Itfih "
            L"biex issegwi l-issettjar tal-Windows. L-applikazzjoni tal-bidla terġa’ ttella’ "
            L"Start.\r\n\r\nDejjem offri li tiftaħ il-post tal-fajl: Iżid kmand fil-menu ta’ applikazzjoni "
            L"biex tiftaħ il-post tal-fajl tagħha.\r\n\r\nIkona tal-Issettjar: Attivata b’mod awtomatiku. "
            L"Turi l-buttuna oriġinali tal-issettjar fil-kolonna tax-xellug ta’ Start kompatt. Tiftaħ "
            L"l-istess issettjar tal-Windows bħal Win+I.\r\n\r\nESPLORATUR\r\nMenus tal-kuntest immersivi "
            L"ta’ Windows 10 u l-ħabi tat-titli u l-ikoni tat-twieqi tal-folders huma għażliet separati "
            L"fis-Settings. It-tnejn jiġu ssejvjati; il-ħabi huwa diżattivat b’mod awtomatiku.\r\n\r\nAħbi "
            L"fajls u folders li jibdew b’punt: Ismijiet li jibdew b’punt (bħal .git) jiġu rrappurtati bħala "
            L"moħbija fil-listi. L-attributi fuq id-diska ma jinbidlux. L-għażla tiġi ssejvjata u fil-bidu "
            L"tkun mixgħula. Aġġorna l-folder wara l-bidla; il-wiri ta’ fajls moħbija xorta juri dawn "
            L"l-oġġetti.\r\n\r\nĠENERALI\r\nAgħżel il-lingwa mis-settings; l-għażla tiġi ssejvjata "
            L"għall-bidu li jmiss. Għall-ewwel tintuża l-lingwa tal-interface tal-Windows, jew l-Ingliż "
            L"Amerikan. L-għajnuna integrata taħdem mingħajr internet.\r\n\r\nIbda mal-Windows: Jibda Pilox "
            L"awtomatikament meta tidħol f’Windows.\r\n\r\nISSEJVJA S-SETTINGS "
            L"F’XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nL-esportazzjoni ssalva kopja "
            L"tas-settings f’fajl XML magħżul. L-importazzjoni ttella’ u ssalva s-settings minn fajl "
            L"XML.\r\n\r\nGĦAJNUNA\r\nF1 — Għajnuna.\r\n\r\nFl-Għajnuna u Dwar, Ctrl+F jiftaħ it-tiftix, F3 "
            L"u Shift+F3 isibu l-qbil li jmiss u ta’ qabel, u Ctrl+P jiftaħ l-istampar. Windows 11 juża "
            L"d-djalogu l-ġdid tal-istampar tas-sistema. Meta tagħlaq dawn il-formoli, Pilox jibqa’ "
            L"jaħdem.\r\n\r\nKOMPATIBBILTÀ\r\nPilox huwa maħsub għal Windows 8, Windows Server 2012 u "
            L"verżjonijiet aktar ġodda. Xi funzjonijiet jeħtieġu Windows 11 x64. Għażliet li ma japplikawx "
            L"għas-sistema jidhru bil-griż u ma jkunux disponibbli."
        },
    }),
    DefineLanguage(LANG_NL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox wordt al uitgevoerd in het systeemvak." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dit programma ondersteunt de Windows-versie op uw computer niet."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Vereiste bestanden worden gedownload…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic-titelbalken" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Titelbalken zonder thema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic-titelbalken" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard-titelbalken" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Vensters" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Taakbalk" },
        LocalizedText{ TXT_START_TAB, L"Startmenu" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Verkenner" },
        LocalizedText{ TXT_GENERAL_TAB, L"Algemeen" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&XML importeren…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"X&ML exporteren…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstdocument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Het bestand bevat geen geldige Pilox-instellingen." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"De instellingen kunnen niet worden geëxporteerd." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Waarschuwen voor niet-opgeslagen wijzigingen" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Wilt u de wijzigingen in de instellingen opslaan voordat u sluit?\r\n\r\nAls u ze niet "
            L"opslaat, gaan alle niet-opgeslagen wijzigingen verloren."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Instellingen opslaan in &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Starten met &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Afdrukken is mislukt." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Achteruit zoeken" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Einde van regel" },
        LocalizedText{ TXT_FIND_FAILED, L"Zoeken is mislukt." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Hoofdlettergevoelig" },
        LocalizedText{ TXT_FIND_NEXT, L"Volgende zoeken" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst niet gevonden." },
        LocalizedText{ TXT_FIND_REGEX, L"Reguliere expressie" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Ongeldige reguliere expressie.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Begin van regel" },
        LocalizedText{ TXT_FIND_TITLE, L"Zoeken — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Alleen hele woorden" },
        LocalizedText{ TXT_FIND_WHAT, L"Zoeken naar:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Pagina-instelling is mislukt." },
        LocalizedText{ TXT_REGEX_INVALID, L"Ongeldige reguliere expressie." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Ongeldige escape-reeks." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Ontbrekend of onverwacht vierkant haakje." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Ontbrekend of onverwacht rond haakje." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Ongeldige herhaling." },
        LocalizedText{ TXT_REGEX_RANGE, L"Ongeldig tekenbereik." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"De expressie is te complex." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Pijl voor verborgen pictogrammen animeren" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab in Windows 10-stijl" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Immersieve contextmenu’s van Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Titel en pictogram van Verkenner verbergen" },
        LocalizedText{ TXT_COMPACT_START, L"Compact startmenu" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Vloeiend scrollen uitschakelen" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Schuifbalken altijd weergeven" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Pictogram Instellingen" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Altijd aanbieden om de bestandslocatie te openen" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Meldingencentrum" },
        LocalizedText{ TXT_SETTINGS, L"Instellingen" },
        LocalizedText{ TXT_SAVE, L"Opslaan" },
        LocalizedText{ TXT_CANCEL, L"Annuleren" },
        LocalizedText{ TXT_APPLY, L"Toepassen" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Systeemstandaard" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Vensterweergave" },
        LocalizedText{ TXT_HELP, L"Help" },
        LocalizedText{ TXT_ABOUT, L"Info" },
        LocalizedText{ TXT_CLOSE, L"Sluiten" },
        LocalizedText{ TXT_LANGUAGE, L"&Taal van toepassing:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versie:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Doelplatform:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Website:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Help" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Website %ls openen" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Kan de website niet in de standaardbrowser openen." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"De URL kon niet naar het klembord worden gekopieerd." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"De informatie kon niet naar het klembord worden gekopieerd."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"De licentiebron is niet beschikbaar." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Openen in standaardbrowser" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Adres kopiëren" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Informatie kopiëren" },
        LocalizedText{ TXT_DESCRIPTION, L"Windows aanpassen met een native toepassing." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Rechte vensterhoeken" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-titelbalken" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Bestanden en mappen die met een punt beginnen verbergen" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Compacte taakbalk" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"De volumeregeling in retrostijl gebruiken" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Oorspronkelijke vensterhoeken" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Oudere Pilox-bibliotheken zijn nog in gebruik. De update wordt voltooid nadat Windows opnieuw "
            L"is opgestart."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"De bewerking kon niet worden voltooid." },
        LocalizedText{ TXT_EXIT, L"Afsluiten" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Nederlands" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"nl-NL" },
        LocalizedText{ TXT_HELP_TEXT,
            L"GEBRUIK\r\nPilox draait in het systeemvak. Klik met de rechtermuisknop op het pictogram om het "
            L"menu te openen.\r\n\r\nInstellingen · Help · Info · Afsluiten\r\n\r\nINSTELLINGEN\r\nOpslaan "
            L"slaat de keuzes op en sluit het venster voordat ze worden toegepast. Toepassen slaat de keuzes "
            L"op en houdt het venster open. Fouten bij het toepassen verwijderen geen opgeslagen "
            L"keuzes.\r\n\r\nAnnuleren: Verwerpt wijzigingen die nog niet zijn toegepast.\r\n\r\nHet "
            L"geselecteerde tabblad en de vensterstatus worden in de gekozen opslag bewaard. Het muiswiel "
            L"boven tabbladkoppen die niet passen, verschuift de koppen zonder het geselecteerde tabblad te "
            L"wijzigen.\r\n\r\nBij het sluiten van Instellingen met niet-opgeslagen wijzigingen wordt "
            L"gevraagd of u deze wilt opslaan. Deze waarschuwing is standaard ingeschakeld en kan worden "
            L"uitgezet op het tabblad Algemeen.\r\n\r\nVENSTERS\r\nAlt+Tab in Windows 10-stijl: "
            L"Onafhankelijke Alt+Tab-vensterwisselaar met voorbeelden. Uitschakelen herstelt de vorige "
            L"vensterwisselaar.\r\n\r\nRechte vensterhoeken: Vervangt afgeronde vensterhoeken door rechte "
            L"hoeken.\r\n\r\nVENSTERWEERGAVE\r\n1. Systeemstandaard\r\n2. Titelbalken zonder thema\r\n3. "
            L"Windows Basic-titelbalken\r\n4. Windows Standard-titelbalken\r\n5. Windows "
            L"Classic-titelbalken\r\n\r\nSysteemstandaard herstelt het systeemkader. Windows "
            L"Basic-titelbalken, Windows Standard-titelbalken en Windows Classic-titelbalken wijzigen alleen "
            L"titelbalken en kaders, niet de besturingselementen in de vensters.\r\n\r\nTitelbalken zonder "
            L"thema: Wijzigt alleen titelbalken en vensterranden. De besturingselementen in de vensters "
            L"blijven ongewijzigd.\r\n\r\nMapvensters van Verkenner blijven "
            L"uitgesloten.\r\n\r\nTAAKBALK\r\nCompacte taakbalk: Maakt de taakbalk van Windows 11 compacter. "
            L"Uitschakelen of afsluiten herstelt de oorspronkelijke indeling.\r\n\r\nDe volumeregeling in "
            L"retrostijl gebruiken: Aangevinkt: de oorspronkelijke volumeregeling van Windows 7. Niet "
            L"aangevinkt: de regeling van Windows 10. Vereist de compacte taakbalk.\r\n\r\nPijl voor "
            L"verborgen pictogrammen animeren: Bij uitschakeling blijft het pijltje voor verborgen "
            L"pictogrammen stilstaan.\r\n\r\nEen voortgangsvenster verschijnt alleen wanneer vereiste "
            L"bestanden na een handmatige start worden gedownload. Bij hergebruik van opgeslagen bestanden "
            L"verschijnt het venster niet.\r\n\r\nSTARTMENU\r\nToont het oorspronkelijke startmenu van "
            L"Windows 10 onafhankelijk van de taakbalk. Uitschakelen of afsluiten herstelt de vorige modus. "
            L"Vereist Windows 11 x64. In het compacte startmenu schakelt “Vloeiend scrollen uitschakelen” "
            L"vloeiend scrollen met het muiswiel uit; laat het vakje uitgevinkt voor het oorspronkelijke "
            L"scrollgedrag.\r\n\r\nSchuifbalken altijd weergeven: Standaard ingeschakeld. Benodigde "
            L"schuifbalken blijven in Compact Start zichtbaar zonder de aanwijzer erboven te houden. Schakel "
            L"uit om de Windows-instelling te volgen. Deze wijziging toepassen laadt Start "
            L"opnieuw.\r\n\r\nAltijd aanbieden om de bestandslocatie te openen: Voegt een opdracht aan het "
            L"menu van een app toe om de bestandslocatie te openen.\r\n\r\nPictogram Instellingen: Standaard "
            L"ingeschakeld. Toont de oorspronkelijke knop Instellingen in de linkerkolom van Compact Start. "
            L"De knop opent dezelfde Windows-instellingen als Win+I.\r\n\r\nVERKENNER\r\nImmersieve "
            L"contextmenu’s van Windows 10 en het verbergen van titels en pictogrammen van mapvensters zijn "
            L"aparte opties in Instellingen. Beide worden opgeslagen; verbergen staat standaard "
            L"uit.\r\n\r\nBestanden en mappen die met een punt beginnen verbergen: Namen die met een punt "
            L"beginnen (zoals .git) worden in mappenlijsten als verborgen gemeld. Kenmerken op schijf "
            L"blijven ongewijzigd. De keuze wordt opgeslagen en is aanvankelijk ingeschakeld. Vernieuw de "
            L"map na het wijzigen; verborgen bestanden weergeven maakt deze items nog steeds "
            L"zichtbaar.\r\n\r\nALGEMEEN\r\nKies de taal in de instellingen; de keuze wordt voor de volgende "
            L"start opgeslagen. Aanvankelijk wordt de taal van de Windows-interface gebruikt, met Amerikaans "
            L"Engels als alternatief. De ingebouwde help werkt offline.\r\n\r\nStarten met Windows: Start "
            L"Pilox automatisch wanneer u zich aanmeldt bij Windows.\r\n\r\nINSTELLINGEN OPSLAAN IN "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExporteren bewaart een kopie van de "
            L"instellingen in een gekozen XML-bestand. Importeren laadt en bewaart instellingen uit een "
            L"XML-bestand.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help en Over opent Ctrl+F de zoekfunctie, "
            L"zoeken F3 en Shift+F3 de volgende en vorige overeenkomst en opent Ctrl+P het afdrukken. "
            L"Windows 11 gebruikt het nieuwe systeemdialoogvenster voor afdrukken. Na het sluiten van deze "
            L"formulieren blijft Pilox actief.\r\n\r\nCOMPATIBILITEIT\r\nPilox is bedoeld voor Windows 8, "
            L"Windows Server 2012 en nieuwer. Sommige functies vereisen Windows 11 x64. Opties die niet van "
            L"toepassing zijn op het systeem, zijn grijs en niet beschikbaar."
        },
    }),
    DefineLanguage(LANG_RO, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox rulează deja în zona de notificare." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Acest program nu acceptă versiunea de Windows care rulează pe computerul dvs."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Se descarcă fișierele necesare…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Titluri Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Bare de titlu fără temă" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Titluri Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Titluri Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Ferestre" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Bară de activități" },
        LocalizedText{ TXT_START_TAB, L"Meniu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorator" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Import &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Document text (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Fișierul nu conține setări Pilox valide." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Setările nu au putut fi exportate." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Avertizează despre modificările nesalvate" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Doriți să salvați modificările setărilor înainte de închidere?\r\n\r\nDacă nu le salvați, "
            L"toate modificările nesalvate se vor pierde."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Salvează setările în &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Pornire odată cu &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Imprimarea a eșuat." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Caută înapoi" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Sfârșit de linie" },
        LocalizedText{ TXT_FIND_FAILED, L"Căutarea a eșuat." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Potrivire majuscule/minuscule" },
        LocalizedText{ TXT_FIND_NEXT, L"Găsește următorul" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Textul nu a fost găsit." },
        LocalizedText{ TXT_FIND_REGEX, L"Expresie regulată" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expresie regulată nevalidă.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Început de linie" },
        LocalizedText{ TXT_FIND_TITLE, L"Căutare — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Numai cuvinte întregi" },
        LocalizedText{ TXT_FIND_WHAT, L"Caută:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Configurarea paginii a eșuat." },
        LocalizedText{ TXT_REGEX_INVALID, L"Expresie regulată nevalidă." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Secvență de evitare nevalidă." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Paranteză dreaptă lipsă sau neașteptată." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Paranteză lipsă sau neașteptată." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Repetare nevalidă." },
        LocalizedText{ TXT_REGEX_RANGE, L"Interval de caractere nevalid." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Expresia este prea complexă." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animează săgeata pictogramelor ascunse" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab în stilul Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Meniuri contextuale imersive din Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ascunde titlul și pictograma Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Meniu Start compact" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Dezactivează derularea lină" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Afișează întotdeauna barele de defilare" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Pictograma Setări" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Oferă întotdeauna deschiderea locației fișierului" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centru de notificări" },
        LocalizedText{ TXT_SETTINGS, L"Setări" },
        LocalizedText{ TXT_SAVE, L"Salvare" },
        LocalizedText{ TXT_CANCEL, L"Anulare" },
        LocalizedText{ TXT_APPLY, L"Se aplică" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistem" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Aspectul ferestrelor" },
        LocalizedText{ TXT_HELP, L"Ajutor" },
        LocalizedText{ TXT_ABOUT, L"Despre" },
        LocalizedText{ TXT_CLOSE, L"Închidere" },
        LocalizedText{ TXT_LANGUAGE, L"&Limba aplicației:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Versiune:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Platformă țintă:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Site web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Ajutor" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Deschidere site web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Site-ul nu poate fi deschis în browserul implicit." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-ul nu a putut fi copiat în clipboard." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Informațiile nu au putut fi copiate în clipboard."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Resursa licenței nu este disponibilă." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Deschidere în browserul implicit" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiere &adresă" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiere &informații" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizare nativă Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Colțuri drepte ale ferestrelor" },
        LocalizedText{ TXT_BASIC_THEME, L"Titluri Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ascunde fișierele și folderele care încep cu punct" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Bară de activități compactă" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Folosește controlul retro al volumului" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Colțuri originale ale ferestrelor" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Bibliotecile Pilox mai vechi sunt încă în uz. Actualizarea se va finaliza după repornirea "
            L"Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operația nu a putut fi finalizată." },
        LocalizedText{ TXT_EXIT, L"Ieșire" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Română" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ro-RO" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILIZARE\r\nPilox rulează în zona de notificare. Faceți clic dreapta pe pictograma sa pentru "
            L"a deschide meniul.\r\n\r\nSetări · Ajutor · Despre · Ieșire\r\n\r\nSETĂRI\r\nSalvare salvează "
            L"opțiunile și închide fereastra înainte de activare. Se aplică salvează opțiunile și păstrează "
            L"fereastra deschisă. Erorile de activare nu șterg opțiunile salvate.\r\n\r\nAnulare: Renunță la "
            L"modificările care nu au fost încă aplicate.\r\n\r\nFila selectată și starea ferestrelor sunt "
            L"salvate în spațiul de stocare ales. Rotița deasupra antetelor de file care nu încap le "
            L"derulează fără a schimba fila selectată.\r\n\r\nLa închiderea setărilor cu modificări "
            L"nesalvate se solicită salvarea acestora. Avertismentul este activat implicit și poate fi "
            L"dezactivat în fila General.\r\n\r\nFERESTRE\r\nAlt+Tab în stilul Windows 10: Comutator Alt+Tab "
            L"independent cu previzualizări ale ferestrelor. Dezactivarea restabilește comutatorul "
            L"anterior.\r\n\r\nColțuri drepte ale ferestrelor: Înlocuiește colțurile rotunjite ale "
            L"ferestrelor cu colțuri drepte.\r\n\r\nASPECTUL FERESTRELOR\r\n1. Sistem\r\n2. Bare de titlu "
            L"fără temă\r\n3. Titluri Windows Basic\r\n4. Titluri Windows Standard\r\n5. Titluri Windows "
            L"Classic\r\n\r\nSistem restabilește cadrul sistemului. Titluri Windows Basic, Titluri Windows "
            L"Standard și Titluri Windows Classic modifică numai barele de titlu și cadrele, fără a modifica "
            L"elementele de control din interiorul ferestrelor.\r\n\r\nBare de titlu fără temă: Modifică "
            L"doar barele de titlu și cadrele ferestrelor. Controalele interioare rămân "
            L"neschimbate.\r\n\r\nFerestrele de foldere Explorer rămân excluse.\r\n\r\nBARĂ DE "
            L"ACTIVITĂȚI\r\nBară de activități compactă: Face bara de activități din Windows 11 mai "
            L"compactă. Dezactivarea sau închiderea restabilește aspectul inițial.\r\n\r\nFolosește "
            L"controlul retro al volumului: Bifat: controlul de volum original din Windows 7. Debifat: "
            L"controlul din Windows 10. Necesită bara de activități compactă.\r\n\r\nAnimează săgeata "
            L"pictogramelor ascunse: Dezactivarea lasă nemișcată săgeata pictogramelor "
            L"ascunse.\r\n\r\nFereastra de progres apare doar la descărcarea fișierelor necesare după o "
            L"pornire manuală. Reutilizarea fișierelor salvate nu afișează fereastra.\r\n\r\nMENIU "
            L"START\r\nAfișează meniul Start original din Windows 10 independent de bara de activități. "
            L"Dezactivarea sau închiderea restabilește modul anterior. Necesită Windows 11 x64. În meniul "
            L"Start compact, „Dezactivează derularea lină” oprește derularea lină cu rotița mouse-ului; "
            L"lăsați caseta debifată pentru a păstra derularea inițială.\r\n\r\nAfișează întotdeauna barele "
            L"de defilare: Activat implicit. În Start compact, barele necesare rămân vizibile fără a trece "
            L"indicatorul peste ele. Dezactivați pentru a urma setarea Windows. Aplicarea modificării "
            L"reîncarcă Start.\r\n\r\nOferă întotdeauna deschiderea locației fișierului: Adaugă în meniul "
            L"unei aplicații o comandă pentru a deschide locația fișierului său.\r\n\r\nPictograma Setări: "
            L"Activată implicit. Afișează butonul Setări original în coloana din stânga a meniului Start "
            L"compact. Deschide aceleași Setări Windows ca Win+I.\r\n\r\nEXPLORATOR\r\nMeniuri contextuale "
            L"imersive din Windows 10 și ascunderea titlului și pictogramei ferestrelor de foldere sunt "
            L"opțiuni separate în Setări. Ambele se salvează; ascunderea este dezactivată "
            L"implicit.\r\n\r\nAscunde fișierele și folderele care încep cu punct: Numele care încep cu "
            L"punct (precum .git) sunt raportate ca ascunse în listele de directoare. Atributele de pe disc "
            L"nu se schimbă. Alegerea se salvează și este inițial activată. Reîmprospătați folderul după "
            L"schimbare; afișarea fișierelor ascunse dezvăluie în continuare aceste "
            L"elemente.\r\n\r\nGENERAL\r\nAlegeți limba din setări; selecția este salvată pentru următoarea "
            L"pornire. Inițial se folosește limba interfeței Windows sau engleza americană. Ajutorul "
            L"integrat funcționează fără internet.\r\n\r\nPornire odată cu Windows: Pornește Pilox automat "
            L"la conectarea în Windows.\r\n\r\nSALVEAZĂ SETĂRILE ÎN "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nExportul salvează o copie a setărilor "
            L"într-un fișier XML ales. Importul încarcă și salvează setările dintr-un fișier "
            L"XML.\r\n\r\nAJUTOR\r\nF1 — Ajutor.\r\n\r\nÎn Ajutor și Despre, Ctrl+F deschide căutarea, F3 și "
            L"Shift+F3 găsesc potrivirea următoare și anterioară, iar Ctrl+P deschide imprimarea. Windows 11 "
            L"utilizează noul dialog de imprimare al sistemului. Închiderea acestor formulare nu închide "
            L"Pilox.\r\n\r\nCOMPATIBILITATE\r\nPilox este destinat sistemelor Windows 8, Windows Server 2012 "
            L"și versiunilor ulterioare. Unele funcții necesită Windows 11 x64. Opțiunile neaplicabile "
            L"sistemului sunt estompate și indisponibile."
        },
    }),
    DefineLanguage(LANG_EL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Το Pilox εκτελείται ήδη στην περιοχή ειδοποιήσεων." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Αυτό το πρόγραμμα δεν υποστηρίζει την έκδοση των Windows που εκτελείται στον υπολογιστή σας."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Λήψη απαραίτητων αρχείων…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Τίτλοι Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Γραμμές τίτλου χωρίς θέμα" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Τίτλοι Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Τίτλοι Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Παράθυρα" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Γραμμή εργασιών" },
        LocalizedText{ TXT_START_TAB, L"Μενού Έναρξη" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Εξερεύνηση" },
        LocalizedText{ TXT_GENERAL_TAB, L"Γενικά" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Εισαγωγή &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Εξαγωγή X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Έγγραφο κειμένου (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Το αρχείο δεν περιέχει έγκυρες ρυθμίσεις Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Δεν ήταν δυνατή η εξαγωγή των ρυθμίσεων." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Προειδοποίηση για μη αποθηκευμένες αλλαγές" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Θέλετε να αποθηκεύσετε τις αλλαγές στις ρυθμίσεις πριν από το κλείσιμο;\r\n\r\nΑν δεν τις "
            L"αποθηκεύσετε, όλες οι μη αποθηκευμένες αλλαγές θα χαθούν."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Αποθήκευση ρυθμίσεων σε &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Εκκίνηση με τα &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Η εκτύπωση απέτυχε." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Αναζήτηση προς τα πίσω" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Τέλος γραμμής" },
        LocalizedText{ TXT_FIND_FAILED, L"Η αναζήτηση απέτυχε." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Διάκριση πεζών-κεφαλαίων" },
        LocalizedText{ TXT_FIND_NEXT, L"Εύρεση επόμενου" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Το κείμενο δεν βρέθηκε." },
        LocalizedText{ TXT_FIND_REGEX, L"Κανονική έκφραση" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Μη έγκυρη κανονική έκφραση.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Αρχή γραμμής" },
        LocalizedText{ TXT_FIND_TITLE, L"Εύρεση — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Ολόκληρες λέξεις" },
        LocalizedText{ TXT_FIND_WHAT, L"Εύρεση:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Η διαμόρφωση σελίδας απέτυχε." },
        LocalizedText{ TXT_REGEX_INVALID, L"Μη έγκυρη κανονική έκφραση." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Μη έγκυρη ακολουθία διαφυγής." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Αγκύλη που λείπει ή δεν αναμένεται." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Παρένθεση που λείπει ή δεν αναμένεται." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Μη έγκυρη επανάληψη." },
        LocalizedText{ TXT_REGEX_RANGE, L"Μη έγκυρο εύρος χαρακτήρων." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Η έκφραση είναι υπερβολικά σύνθετη." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Κίνηση του βέλους κρυφών εικονιδίων" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab στο στυλ των Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Καθηλωτικά μενού περιβάλλοντος των Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Απόκρυψη τίτλου και εικονιδίου Εξερεύνησης" },
        LocalizedText{ TXT_COMPACT_START, L"Συμπαγές μενού Έναρξη" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Απενεργοποίηση ομαλής κύλισης" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Να εμφανίζονται πάντα οι γραμμές κύλισης" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Εικονίδιο Ρυθμίσεων" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Να προσφέρεται πάντα άνοιγμα της θέσης αρχείου" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Κέντρο ειδοποιήσεων" },
        LocalizedText{ TXT_SETTINGS, L"Ρυθμίσεις" },
        LocalizedText{ TXT_SAVE, L"Αποθήκευση" },
        LocalizedText{ TXT_CANCEL, L"Άκυρο" },
        LocalizedText{ TXT_APPLY, L"Εφαρμογή" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Συστήματος" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Εμφάνιση παραθύρων" },
        LocalizedText{ TXT_HELP, L"Βοήθεια" },
        LocalizedText{ TXT_ABOUT, L"Πληροφορίες" },
        LocalizedText{ TXT_CLOSE, L"Κλείσιμο" },
        LocalizedText{ TXT_LANGUAGE, L"&Γλώσσα εφαρμογής:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Έκδοση:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Πλατφόρμα προορισμού:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Τοποθεσία web:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Βοήθεια" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Άνοιγμα τοποθεσίας web %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Αδυναμία ανοίγματος του ιστοτόπου στον προεπιλεγμένο περιηγητή."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Δεν ήταν δυνατή η αντιγραφή του URL στο πρόχειρο." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Δεν ήταν δυνατή η αντιγραφή των πληροφοριών στο πρόχειρο."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ο πόρος άδειας χρήσης δεν είναι διαθέσιμος." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Άνοιγμα στο προεπιλεγμένο πρόγραμμα περιήγησης" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Αντιγραφή &διεύθυνσης" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Αντιγραφή &πληροφοριών" },
        LocalizedText{ TXT_DESCRIPTION, L"Εγγενής προσαρμογή των Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Τετράγωνες γωνίες παραθύρων" },
        LocalizedText{ TXT_BASIC_THEME, L"Τίτλοι Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Απόκρυψη αρχείων και φακέλων που αρχίζουν με τελεία" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Συμπαγής γραμμή εργασιών" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Χρήση του ρετρό ελέγχου έντασης" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Αρχικές γωνίες παραθύρων" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Παλιότερες βιβλιοθήκες του Pilox εξακολουθούν να χρησιμοποιούνται. Η ενημέρωση θα ολοκληρωθεί "
            L"μετά την επανεκκίνηση των Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Δεν ήταν δυνατή η ολοκλήρωση της λειτουργίας." },
        LocalizedText{ TXT_EXIT, L"Έξοδος" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Ελληνικά" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"el-GR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ΧΡΉΣΗ\r\nΤο Pilox εκτελείται στην περιοχή ειδοποιήσεων. Κάντε δεξί κλικ στο εικονίδιό του για "
            L"να ανοίξετε το μενού.\r\n\r\nΡυθμίσεις · Βοήθεια · Πληροφορίες · Έξοδος\r\n\r\nΡΥΘΜΊΣΕΙΣ\r\nΗ "
            L"επιλογή «Αποθήκευση» αποθηκεύει τις ρυθμίσεις και κλείνει το παράθυρο πριν από την "
            L"ενεργοποίηση. Η επιλογή «Εφαρμογή» αποθηκεύει τις ρυθμίσεις και διατηρεί το παράθυρο ανοιχτό. "
            L"Τα σφάλματα ενεργοποίησης δεν διαγράφουν τις αποθηκευμένες ρυθμίσεις.\r\n\r\nΆκυρο: Απορρίπτει "
            L"τις αλλαγές που δεν έχουν ακόμη εφαρμοστεί.\r\n\r\nΗ επιλεγμένη καρτέλα και η κατάσταση των "
            L"παραθύρων αποθηκεύονται στον επιλεγμένο χώρο. Ο τροχός πάνω από κεφαλίδες καρτελών που δεν "
            L"χωρούν τις μετακινεί χωρίς να αλλάζει την επιλεγμένη καρτέλα.\r\n\r\nΤο κλείσιμο των ρυθμίσεων "
            L"με μη αποθηκευμένες αλλαγές ζητά την αποθήκευσή τους. Η προειδοποίηση είναι ενεργή από "
            L"προεπιλογή και μπορεί να απενεργοποιηθεί στην καρτέλα Γενικά.\r\n\r\nΠΑΡΆΘΥΡΑ\r\nAlt+Tab στο "
            L"στυλ των Windows 10: Ανεξάρτητη εναλλαγή Alt+Tab με προεπισκοπήσεις παραθύρων. Η "
            L"απενεργοποίηση επαναφέρει την προηγούμενη εναλλαγή.\r\n\r\nΤετράγωνες γωνίες παραθύρων: "
            L"Αλλάζει τις στρογγυλεμένες γωνίες των παραθύρων σε τετράγωνες.\r\n\r\nΕΜΦΆΝΙΣΗ ΠΑΡΑΘΎΡΩΝ\r\n1. "
            L"Συστήματος\r\n2. Γραμμές τίτλου χωρίς θέμα\r\n3. Τίτλοι Windows Basic\r\n4. Τίτλοι Windows "
            L"Standard\r\n5. Τίτλοι Windows Classic\r\n\r\nΗ επιλογή «Συστήματος» επαναφέρει το πλαίσιο του "
            L"συστήματος. Οι επιλογές «Τίτλοι Windows Basic», «Τίτλοι Windows Standard» και «Τίτλοι Windows "
            L"Classic» αλλάζουν μόνο τις γραμμές τίτλου και τα πλαίσια, όχι τα εσωτερικά στοιχεία "
            L"ελέγχου.\r\n\r\nΓραμμές τίτλου χωρίς θέμα: Αλλάζει μόνο τις γραμμές τίτλου και τα πλαίσια των "
            L"παραθύρων. Τα εσωτερικά στοιχεία ελέγχου παραμένουν αμετάβλητα.\r\n\r\nΟι φάκελοι της "
            L"Εξερεύνησης αρχείων παραμένουν εκτός.\r\n\r\nΓΡΑΜΜΉ ΕΡΓΑΣΙΏΝ\r\nΣυμπαγής γραμμή εργασιών: "
            L"Κάνει τη γραμμή εργασιών των Windows 11 πιο συμπαγή. Η απενεργοποίηση ή έξοδος επαναφέρει την "
            L"αρχική διάταξη.\r\n\r\nΧρήση του ρετρό ελέγχου έντασης: Επιλεγμένο: ο αρχικός έλεγχος έντασης "
            L"των Windows 7. Μη επιλεγμένο: ο έλεγχος των Windows 10. Απαιτεί τη συμπαγή γραμμή "
            L"εργασιών.\r\n\r\nΚίνηση του βέλους κρυφών εικονιδίων: Η απενεργοποίηση αφήνει ακίνητο το βέλος "
            L"των κρυφών εικονιδίων.\r\n\r\nΤο παράθυρο προόδου εμφανίζεται μόνο κατά τη λήψη απαραίτητων "
            L"αρχείων μετά από μη αυτόματη εκκίνηση. Η επαναχρησιμοποίηση αποθηκευμένων αρχείων δεν "
            L"εμφανίζει το παράθυρο.\r\n\r\nΜΕΝΟΎ ΈΝΑΡΞΗ\r\nΕμφανίζει το αρχικό μενού Έναρξη των Windows 10 "
            L"ανεξάρτητα από τη γραμμή εργασιών. Η απενεργοποίηση ή η έξοδος επαναφέρει την προηγούμενη "
            L"λειτουργία. Απαιτούνται Windows 11 x64. Στο συμπαγές μενού Έναρξη, η επιλογή «Απενεργοποίηση "
            L"ομαλής κύλισης» απενεργοποιεί την ομαλή κύλιση με τη ροδέλα· αφήστε την ανενεργή για την "
            L"αρχική συμπεριφορά κύλισης.\r\n\r\nΝα εμφανίζονται πάντα οι γραμμές κύλισης: Ενεργό από "
            L"προεπιλογή. Οι απαραίτητες γραμμές κύλισης στη συμπαγή Έναρξη παραμένουν ορατές χωρίς "
            L"κατάδειξη. Απενεργοποιήστε το για να ακολουθείται η ρύθμιση των Windows. Η εφαρμογή της "
            L"αλλαγής επαναφορτώνει την Έναρξη.\r\n\r\nΝα προσφέρεται πάντα άνοιγμα της θέσης αρχείου: "
            L"Προσθέτει στο μενού μιας εφαρμογής εντολή για το άνοιγμα της θέσης του αρχείου "
            L"της.\r\n\r\nΕικονίδιο Ρυθμίσεων: Ενεργό από προεπιλογή. Εμφανίζει το αρχικό κουμπί Ρυθμίσεων "
            L"στην αριστερή στήλη της συμπαγούς Έναρξης. Ανοίγει τις ίδιες Ρυθμίσεις των Windows με το "
            L"Win+I.\r\n\r\nΕΞΕΡΕΎΝΗΣΗ\r\nΚαθηλωτικά μενού περιβάλλοντος των Windows 10 και η απόκρυψη "
            L"τίτλων και εικονιδίων των παραθύρων φακέλων είναι ξεχωριστές επιλογές στις ρυθμίσεις. "
            L"Αποθηκεύονται και οι δύο· η απόκρυψη είναι απενεργοποιημένη από προεπιλογή.\r\n\r\nΑπόκρυψη "
            L"αρχείων και φακέλων που αρχίζουν με τελεία: Τα ονόματα που αρχίζουν με τελεία (όπως .git) "
            L"αναφέρονται ως κρυφά στις λίστες καταλόγων. Τα χαρακτηριστικά στον δίσκο δεν αλλάζουν. Η "
            L"επιλογή αποθηκεύεται και αρχικά είναι ενεργή. Ανανεώστε τον φάκελο μετά την αλλαγή· η εμφάνιση "
            L"κρυφών αρχείων αποκαλύπτει και αυτά τα στοιχεία.\r\n\r\nΓΕΝΙΚΆ\r\nΕπιλέξτε γλώσσα από τις "
            L"ρυθμίσεις· η επιλογή αποθηκεύεται για την επόμενη εκκίνηση. Αρχικά χρησιμοποιείται η γλώσσα "
            L"των Windows ή τα αγγλικά ΗΠΑ. Η ενσωματωμένη βοήθεια λειτουργεί χωρίς σύνδεση.\r\n\r\nΕκκίνηση "
            L"με τα Windows: Ξεκινά αυτόματα το Pilox όταν συνδέεστε στα Windows.\r\n\r\nΑΠΟΘΉΚΕΥΣΗ "
            L"ΡΥΘΜΊΣΕΩΝ ΣΕ XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nΗ εξαγωγή αποθηκεύει "
            L"αντίγραφο των ρυθμίσεων σε επιλεγμένο αρχείο XML. Η εισαγωγή φορτώνει και αποθηκεύει ρυθμίσεις "
            L"από αρχείο XML.\r\n\r\nΒΟΉΘΕΙΑ\r\nF1 — Βοήθεια.\r\n\r\nΣτη Βοήθεια και τις Πληροφορίες, το "
            L"Ctrl+F ανοίγει την αναζήτηση, τα F3 και Shift+F3 βρίσκουν την επόμενη και την προηγούμενη "
            L"αντιστοιχία και το Ctrl+P ανοίγει την εκτύπωση. Τα Windows 11 χρησιμοποιούν τον νέο διάλογο "
            L"εκτύπωσης του συστήματος. Το κλείσιμο αυτών των παραθύρων δεν τερματίζει το "
            L"Pilox.\r\n\r\nΣΥΜΒΑΤΌΤΗΤΑ\r\nΤο Pilox προορίζεται για Windows 8, Windows Server 2012 και "
            L"νεότερα. Ορισμένες λειτουργίες απαιτούν Windows 11 x64. Οι επιλογές που δεν ισχύουν για το "
            L"σύστημα εμφανίζονται γκρι και δεν είναι διαθέσιμες."
        },
    }),
    DefineLanguage(LANG_BS, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox je već pokrenut u području obavijesti." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ovaj program ne podržava verziju Windowsa koja radi na vašem računaru."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Preuzimanje potrebnih datoteka…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Zaglavlja Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Zaglavlja Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Traka zadataka" },
        LocalizedText{ TXT_START_TAB, L"Meni Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Istraživač" },
        LocalizedText{ TXT_GENERAL_TAB, L"Općenito" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Uvezi &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Izvezi X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstualni dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Datoteka ne sadrži valjane postavke programa Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nije moguće izvesti postavke." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozori na nesačuvane promjene" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Želite li sačuvati promjene postavki prije zatvaranja?\r\n\r\nAko ih ne sačuvate, sve "
            L"nesačuvane promjene bit će izgubljene."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Čuvaj postavke u &XML formatu" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Pokreni uz &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Štampanje nije uspjelo." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži unazad" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Kraj reda" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraga nije uspjela." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Neispravan regularni izraz.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Početak reda" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"Traži:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Postavljanje stranice nije uspjelo." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neispravan regularni izraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neispravan escape niz." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Nedostaje uglasta zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Nedostaje zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neispravno ponavljanje." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neispravan raspon znakova." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Izraz je previše složen." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animiraj strelicu skrivenih ikona" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab u stilu Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Imerzivni kontekstni meniji Windowsa 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Explorera" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktni meni Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Isključi glatko pomicanje" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Uvijek prikazuj klizače" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona postavki" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Uvijek ponudi otvaranje lokacije datoteke" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centar za obavještenja" },
        LocalizedText{ TXT_SETTINGS, L"Postavke" },
        LocalizedText{ TXT_SAVE, L"Sačuvaj" },
        LocalizedText{ TXT_CANCEL, L"Otkaži" },
        LocalizedText{ TXT_APPLY, L"Primijeni" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistemski" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Izgled prozora" },
        LocalizedText{ TXT_HELP, L"Pomoć" },
        LocalizedText{ TXT_ABOUT, L"O programu" },
        LocalizedText{ TXT_CLOSE, L"Zatvori" },
        LocalizedText{ TXT_LANGUAGE, L"&Jezik programa:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verzija:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Ciljna platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Web-mjesto:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoć" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Posjeti web-mjesto %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Nije moguće otvoriti stranicu u podrazumijevanom pregledniku."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Nije moguće kopirati URL u međuspremnik." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Nije moguće kopirati informacije u međuspremnik."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Resurs licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u podrazumijevanom pregledniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &informacije" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagođavanje Windowsa." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri uglovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i mape čiji naziv počinje tačkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna traka zadataka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi retro kontrolu jačine zvuka" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni uglovi prozora" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starije biblioteke Piloxa još su u upotrebi. Ažuriranje će biti dovršeno nakon ponovnog "
            L"pokretanja Windowsa."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Bosanski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"bs-Latn-BA" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u području obavijesti. Desnim klikom na njegovu ikonu otvara se "
            L"meni.\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\n„Sačuvaj“ sprema odabir "
            L"i zatvara prozor prije aktiviranja. „Primijeni“ sprema odabir i ostavlja prozor otvorenim. "
            L"Greške pri aktiviranju ne brišu spremljeni odabir.\r\n\r\nOtkaži: Odbacuje promjene koje još "
            L"nisu primijenjene.\r\n\r\nOdabrana kartica i stanje prozora čuvaju se u odabranom spremištu. "
            L"Točkić miša iznad zaglavlja kartica koja ne stanu pomjera zaglavlja bez promjene odabrane "
            L"kartice.\r\n\r\nPri zatvaranju postavki s nesačuvanim promjenama postavlja se pitanje o "
            L"čuvanju. Ovo upozorenje je podrazumijevano uključeno i može se isključiti na kartici "
            L"Općenito.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10: Nezavisni Alt+Tab prebacivač s "
            L"pregledima prozora. Isključivanje vraća prethodni prebacivač.\r\n\r\nOštri uglovi prozora: "
            L"Mijenja zaobljene uglove prozora u oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne "
            L"trake bez teme\r\n3. Zaglavlja Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja "
            L"Windows Classic\r\n\r\n„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, "
            L"„Zaglavlja Windows Standard“ i „Zaglavlja Windows Classic“ mijenjaju samo naslovne trake i "
            L"okvire, a ne unutrašnje kontrole prozora.\r\n\r\nNaslovne trake bez teme: Mijenja samo "
            L"naslovne trake i okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.\r\n\r\nProzori "
            L"mapa Explorera ostaju izuzeti.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka: Smanjuje "
            L"traku zadataka u Windowsu 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi "
            L"retro kontrolu jačine zvuka: Označeno: izvorna kontrola glasnoće iz Windowsa 7. Neoznačeno: "
            L"kontrola iz Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\nAnimiraj strelicu "
            L"skrivenih ikona: Isključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nProzor "
            L"napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon ručnog pokretanja. Ponovna "
            L"upotreba sačuvanih datoteka ne prikazuje prozor.\r\n\r\nMENI START\r\nPrikazuje izvorni meni "
            L"Start sistema Windows 10 nezavisno od trake zadataka. Isključivanje ili izlazak vraća "
            L"prethodni režim. Zahtijeva Windows 11 x64. U kompaktnom meniju Start opcija „Isključi glatko "
            L"pomicanje“ isključuje glatko pomicanje kotačićem miša; ostavite je neoznačenu za izvorno "
            L"pomicanje.\r\n\r\nUvijek prikazuj klizače: Početno uključeno. Potrebni klizači u kompaktnom "
            L"Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za korištenje postavke Windowsa. "
            L"Primjena promjene ponovo učitava Start.\r\n\r\nUvijek ponudi otvaranje lokacije datoteke: "
            L"Dodaje u meni aplikacije naredbu za otvaranje lokacije njene datoteke.\r\n\r\nIkona postavki: "
            L"Početno uključeno. Prikazuje izvorno dugme postavki u lijevoj koloni kompaktnog Starta. Otvara "
            L"iste postavke Windowsa kao Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa 10 "
            L"i skrivanje naslova i ikona prozora mapa odvojene su opcije u Postavkama. Obje se čuvaju; "
            L"skrivanje je početno isključeno.\r\n\r\nSakrij datoteke i mape čiji naziv počinje tačkom: "
            L"Nazivi koji počinju tačkom (npr. .git) prijavljuju se kao skriveni u listama direktorija. "
            L"Atributi na disku ostaju nepromijenjeni. Izbor se čuva i početno je uključen. Nakon promjene "
            L"osvježite mapu; prikaz skrivenih datoteka i dalje otkriva ove "
            L"stavke.\r\n\r\nOPĆENITO\r\nOdaberite jezik u postavkama; izbor se čuva za sljedeće pokretanje. "
            L"Prvi put koristi se jezik Windows interfejsa ili američki engleski. Ugrađena pomoć radi bez "
            L"interneta.\r\n\r\nPokreni uz Windows: Automatski pokreće Pilox nakon prijave u "
            L"Windows.\r\n\r\nČUVAJ POSTAVKE U XML "
            L"FORMATU\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nIzvoz čuva kopiju postavki u "
            L"odabranu XML datoteku. Uvoz učitava i čuva postavke iz XML datoteke.\r\n\r\nPOMOĆ\r\nF1 — "
            L"Pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i "
            L"prethodno podudaranje, a Ctrl+P otvara štampanje. Windows 11 koristi novi sistemski dijalog za "
            L"štampanje. Zatvaranje ovih obrazaca ne zatvara Pilox.\r\n\r\nKOMPATIBILNOST\r\nPilox je "
            L"namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 "
            L"x64. Opcije koje nisu primjenjive na sistem su sive i nedostupne."
        },
    }),
    DefineLanguage(LANG_HR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox je već pokrenut u području obavijesti." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ovaj program ne podržava inačicu sustava Windows koja se izvodi na vašem računalu."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Preuzimanje potrebnih datoteka…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Zaglavlja Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Zaglavlja Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Programska traka" },
        LocalizedText{ TXT_START_TAB, L"Izbornik Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorer" },
        LocalizedText{ TXT_GENERAL_TAB, L"Općenito" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Uvezi &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Izvezi X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstni dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Datoteka ne sadrži valjane postavke programa Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nije moguće izvesti postavke." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozori na nespremljene promjene" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Želite li spremiti promjene postavki prije zatvaranja?\r\n\r\nAko ih ne spremite, sve "
            L"nespremljene promjene bit će izgubljene."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Spremaj postavke u &XML formatu" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Pokreni sa sustavom &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Ispis nije uspio." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži unatrag" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Kraj retka" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraživanje nije uspjelo." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Neispravan regularni izraz.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Početak retka" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"Traži:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Postavljanje stranice nije uspjelo." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neispravan regularni izraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neispravan izlazni slijed." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Nedostaje uglata zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Nedostaje zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neispravno ponavljanje." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neispravan raspon znakova." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Izraz je previše složen." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animiraj strelicu skrivenih ikona" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab u stilu Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Uranjajući kontekstni izbornici sustava Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Explorera" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktni izbornik Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Isključi glatko pomicanje" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Uvijek prikazuj klizače" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona Postavki" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Uvijek ponudi otvaranje mjesta datoteke" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centar za obavijesti" },
        LocalizedText{ TXT_SETTINGS, L"Postavke" },
        LocalizedText{ TXT_SAVE, L"Spremi" },
        LocalizedText{ TXT_CANCEL, L"Odustani" },
        LocalizedText{ TXT_APPLY, L"Primijeni" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistemski" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Izgled prozora" },
        LocalizedText{ TXT_HELP, L"Pomoć" },
        LocalizedText{ TXT_ABOUT, L"O programu" },
        LocalizedText{ TXT_CLOSE, L"Zatvori" },
        LocalizedText{ TXT_LANGUAGE, L"&Jezik programa:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verzija:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Ciljna platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Web-mjesto:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoć" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Posjeti web-mjesto %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Nije moguće otvoriti stranicu u zadanom pregledniku." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Nije moguće kopirati URL u međuspremnik." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Nije moguće kopirati informacije u međuspremnik."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Resurs licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u zadanom pregledniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &informacije" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorna prilagodba sustava Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri kutovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i mape čiji naziv počinje točkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna programska traka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi retro kontrolu glasnoće" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni kutovi prozora" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starije biblioteke Piloxa još su u upotrebi. Ažuriranje će biti dovršeno nakon ponovnog "
            L"pokretanja Windowsa."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nije moguće dovršiti radnju." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Hrvatski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"hr-HR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u području obavijesti. Desnim klikom na njegovu ikonu otvara se "
            L"izbornik.\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\n„Spremi” sprema "
            L"odabir i zatvara prozor prije aktiviranja. „Primijeni” sprema odabir i ostavlja prozor "
            L"otvorenim. Pogreške pri aktiviranju ne brišu spremljeni odabir.\r\n\r\nOdustani: Odbacuje "
            L"promjene koje još nisu primijenjene.\r\n\r\nOdabrana kartica i stanje prozora spremaju se u "
            L"odabrano spremište. Kotačić miša iznad zaglavlja kartica koja ne stanu pomiče zaglavlja bez "
            L"promjene odabrane kartice.\r\n\r\nPri zatvaranju postavki s nespremljenim promjenama postavlja "
            L"se pitanje o spremanju. Ovo je upozorenje uključeno prema zadanim postavkama i može se "
            L"isključiti na kartici Općenito.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10: Neovisni "
            L"Alt+Tab prebacivač s pretpregledima prozora. Isključivanje vraća prethodni "
            L"prebacivač.\r\n\r\nOštri kutovi prozora: Mijenja zaobljene kutove prozora u "
            L"oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne trake bez teme\r\n3. Zaglavlja "
            L"Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja Windows "
            L"Classic\r\n\r\n„Sistemski” vraća okvir sustava. „Zaglavlja Windows Basic”, „Zaglavlja Windows "
            L"Standard” i „Zaglavlja Windows Classic” mijenjaju samo naslovne trake i okvire, a ne unutarnje "
            L"kontrole prozora.\r\n\r\nNaslovne trake bez teme: Mijenja samo naslovne trake i okvire "
            L"prozora. Unutarnje kontrole ostaju nepromijenjene.\r\n\r\nProzori mapa Explorera ostaju "
            L"izuzeti.\r\n\r\nPROGRAMSKA TRAKA\r\nKompaktna programska traka: Smanjuje programsku traku u "
            L"sustavu Windows 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi retro "
            L"kontrolu glasnoće: Označeno: izvorna kontrola glasnoće iz sustava Windows 7. Neoznačeno: "
            L"kontrola iz sustava Windows 10. Zahtijeva kompaktnu programsku traku.\r\n\r\nAnimiraj strelicu "
            L"skrivenih ikona: Isključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nProzor "
            L"napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon ručnog pokretanja. Ponovna "
            L"uporaba spremljenih datoteka ne prikazuje prozor.\r\n\r\nIZBORNIK START\r\nPrikazuje izvorni "
            L"izbornik Start sustava Windows 10 neovisno o programskoj traci. Isključivanje ili izlazak "
            L"vraća prethodni način rada. Zahtijeva Windows 11 x64. U kompaktnom izborniku Start opcija "
            L"„Isključi glatko pomicanje” isključuje glatko pomicanje kotačićem miša; ostavite je neoznačenu "
            L"za izvorno pomicanje.\r\n\r\nUvijek prikazuj klizače: Zadano uključeno. Potrebni klizači u "
            L"kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za primjenu postavke "
            L"sustava Windows. Primjena promjene ponovno učitava Start.\r\n\r\nUvijek ponudi otvaranje "
            L"mjesta datoteke: Dodaje u izbornik aplikacije naredbu za otvaranje mjesta njezine "
            L"datoteke.\r\n\r\nIkona Postavki: Zadano uključeno. Prikazuje izvorni gumb Postavki u lijevom "
            L"stupcu kompaktnog Starta. Otvara iste postavke sustava Windows kao "
            L"Win+I.\r\n\r\nEXPLORER\r\nUranjajući kontekstni izbornici sustava Windows 10 i skrivanje "
            L"naslova i ikona prozora mapa zasebne su mogućnosti u Postavkama. Obje se spremaju; skrivanje "
            L"je zadano isključeno.\r\n\r\nSakrij datoteke i mape čiji naziv počinje točkom: Nazivi koji "
            L"počinju točkom (npr. .git) prijavljuju se kao skriveni u popisima direktorija. Atributi na "
            L"disku ostaju nepromijenjeni. Odabir se sprema i početno je uključen. Nakon promjene osvježite "
            L"mapu; prikaz skrivenih datoteka i dalje otkriva te stavke.\r\n\r\nOPĆENITO\r\nOdaberite jezik "
            L"u postavkama; odabir se sprema za sljedeće pokretanje. Prvi se put koristi jezik sučelja "
            L"Windowsa ili američki engleski. Ugrađena pomoć radi bez interneta.\r\n\r\nPokreni sa sustavom "
            L"Windows: Automatski pokreće Pilox nakon prijave u Windows.\r\n\r\nSPREMAJ POSTAVKE U XML "
            L"FORMATU\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nIzvoz sprema kopiju postavki u "
            L"odabranu XML datoteku. Uvoz učitava i sprema postavke iz XML datoteke.\r\n\r\nPOMOĆ\r\nF1 — "
            L"Pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretraživanje, F3 i Shift+F3 pronalaze "
            L"sljedeće i prethodno podudaranje, a Ctrl+P otvara ispis. Windows 11 koristi novi dijaloški "
            L"okvir sustava za ispis. Zatvaranje ovih obrazaca ne zatvara "
            L"Pilox.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, Windows Server 2012 i "
            L"novije. Neke funkcije zahtijevaju Windows 11 x64. Mogućnosti koje nisu primjenjive na sustav "
            L"sive su i nedostupne."
        },
    }),
    DefineLanguage(LANG_SL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox se že izvaja v območju za obvestila." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ta program ne podpira različice sistema Windows, ki se izvaja v vašem računalniku."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Prenašanje potrebnih datotek…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Glave Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne vrstice brez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Glave Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Glave Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Okna" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Opravilna vrstica" },
        LocalizedText{ TXT_START_TAB, L"Meni Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Raziskovalec" },
        LocalizedText{ TXT_GENERAL_TAB, L"Splošno" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Uvozi &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Izvozi X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Besedilni dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Datoteka ne vsebuje veljavnih nastavitev Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nastavitev ni mogoče izvoziti." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Opozori na neshranjene spremembe" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Ali želite pred zapiranjem shraniti spremembe nastavitev?\r\n\r\nČe jih ne shranite, bodo vse "
            L"neshranjene spremembe izgubljene."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Shranjuj nastavitve v obliki &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Zaženi s sistemom &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Tiskanje ni uspelo." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Išči nazaj" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Konec vrstice" },
        LocalizedText{ TXT_FIND_FAILED, L"Iskanje ni uspelo." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Razlikuj velike in male črke" },
        LocalizedText{ TXT_FIND_NEXT, L"Najdi naslednje" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Besedila ni mogoče najti." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Neveljaven regularni izraz.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Začetek vrstice" },
        LocalizedText{ TXT_FIND_TITLE, L"Najdi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Samo cele besede" },
        LocalizedText{ TXT_FIND_WHAT, L"Išči:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Priprava strani ni uspela." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neveljaven regularni izraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neveljavno ubežno zaporedje." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Manjkajoči ali nepričakovani oglati oklepaj." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Manjkajoči ali nepričakovani oklepaj." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neveljavna ponovitev." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neveljaven obseg znakov." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Izraz je preveč zapleten." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animiraj puščico skritih ikon" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab v slogu sistema Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Potopni priročni meniji sistema Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Skrij naslov in ikono Raziskovalca" },
        LocalizedText{ TXT_COMPACT_START, L"Strnjen meni Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Onemogoči gladko pomikanje" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Vedno pokaži drsne trakove" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona Nastavitev" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Vedno ponudi odpiranje mesta datoteke" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Središče za obvestila" },
        LocalizedText{ TXT_SETTINGS, L"Nastavitve" },
        LocalizedText{ TXT_SAVE, L"Shrani" },
        LocalizedText{ TXT_CANCEL, L"Prekliči" },
        LocalizedText{ TXT_APPLY, L"Uporabi" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistemski" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Videz oken" },
        LocalizedText{ TXT_HELP, L"Pomoč" },
        LocalizedText{ TXT_ABOUT, L"O programu" },
        LocalizedText{ TXT_CLOSE, L"Zapri" },
        LocalizedText{ TXT_LANGUAGE, L"&Jezik programa:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Različica:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Ciljna platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Spletno mesto:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoč" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Obišči spletno mesto %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Spletnega mesta ni mogoče odpreti v privzetem brskalniku."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL-ja ni bilo mogoče kopirati v odložišče." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Podatkov ni bilo mogoče kopirati v odložišče." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Vir licence ni na voljo." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Odpri v privzetem brskalniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &naslov" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &podatke" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagajanje sistema Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Ostri vogali oken" },
        LocalizedText{ TXT_BASIC_THEME, L"Glave Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skrij datoteke in mape, katerih ime se začne s piko" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna opravilna vrstica" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Uporabi retro nadzor glasnosti" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Prvotni vogali oken" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starejše knjižnice Piloxa so še vedno v uporabi. Posodobitev bo dokončana po ponovnem zagonu "
            L"sistema Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Dejanja ni bilo mogoče dokončati." },
        LocalizedText{ TXT_EXIT, L"Izhod" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenščina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sl-SI" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPORABA\r\nPilox deluje v območju za obvestila. Z desnim klikom njegove ikone odprete "
            L"meni.\r\n\r\nNastavitve · Pomoč · O programu · Izhod\r\n\r\nNASTAVITVE\r\nMožnost »Shrani« "
            L"shrani izbire in zapre okno pred uveljavitvijo. Možnost »Uporabi« shrani izbire in pusti okno "
            L"odprto. Napake pri uveljavljanju ne izbrišejo shranjenih izbir.\r\n\r\nPrekliči: Zavrže "
            L"spremembe, ki še niso bile uporabljene.\r\n\r\nIzbrani zavihek in stanje oken se shranita v "
            L"izbrano shrambo. Miškino kolesce nad glavami zavihkov, ki ne gredo v prostor, premika glave "
            L"brez spremembe izbranega zavihka.\r\n\r\nOb zapiranju nastavitev z neshranjenimi spremembami "
            L"se pojavi vprašanje o shranjevanju. Opozorilo je privzeto vklopljeno in ga je mogoče izklopiti "
            L"na zavihku Splošno.\r\n\r\nOKNA\r\nAlt+Tab v slogu sistema Windows 10: Samostojen preklopnik "
            L"Alt+Tab s predogledi oken. Izklop obnovi prejšnji preklopnik.\r\n\r\nOstri vogali oken: "
            L"Spremeni zaobljene vogale oken v ostre.\r\n\r\nVIDEZ OKEN\r\n1. Sistemski\r\n2. Naslovne "
            L"vrstice brez teme\r\n3. Glave Windows Basic\r\n4. Glave Windows Standard\r\n5. Glave Windows "
            L"Classic\r\n\r\nMožnost »Sistemski« obnovi sistemski okvir. Možnosti »Glave Windows Basic«, "
            L"»Glave Windows Standard« in »Glave Windows Classic« spremenijo samo naslovne vrstice in "
            L"okvirje, ne pa notranjih kontrolnikov oken.\r\n\r\nNaslovne vrstice brez teme: Spreminja samo "
            L"naslovne vrstice in okvire oken. Notranji kontrolniki ostanejo nespremenjeni.\r\n\r\nOkna map "
            L"Raziskovalca ostanejo izključena.\r\n\r\nOPRAVILNA VRSTICA\r\nKompaktna opravilna vrstica: "
            L"Zmanjša opravilno vrstico sistema Windows 11. Izklop ali izhod obnovi prvotno "
            L"postavitev.\r\n\r\nUporabi retro nadzor glasnosti: Označeno: izvirni nadzor glasnosti iz "
            L"sistema Windows 7. Neoznačeno: nadzor iz sistema Windows 10. Zahteva strnjeno opravilno "
            L"vrstico.\r\n\r\nAnimiraj puščico skritih ikon: Če možnost izklopite, ostane puščica skritih "
            L"ikon nepremična.\r\n\r\nOkno napredka se prikaže samo med prenosom potrebnih datotek po ročnem "
            L"zagonu. Pri ponovni uporabi shranjenih datotek se okno ne prikaže.\r\n\r\nMENI "
            L"START\r\nPrikaže izvirni meni Start sistema Windows 10 neodvisno od opravilne vrstice. Izklop "
            L"ali izhod obnovi prejšnji način. Zahteva Windows 11 x64. V strnjenem meniju Start možnost "
            L"»Onemogoči gladko pomikanje« izklopi gladko pomikanje s kolescem miške; pustite jo neoznačeno "
            L"za izvirno pomikanje.\r\n\r\nVedno pokaži drsne trakove: Privzeto vklopljeno. Potrebni drsni "
            L"trakovi v strnjenem meniju Start ostanejo vidni brez kazalca miške nad njimi. Izklopite za "
            L"uporabo nastavitve sistema Windows. Uveljavitev spremembe znova naloži Start.\r\n\r\nVedno "
            L"ponudi odpiranje mesta datoteke: V meni aplikacije doda ukaz za odpiranje mesta njene "
            L"datoteke.\r\n\r\nIkona Nastavitev: Privzeto vklopljeno. Prikaže izvirni gumb Nastavitev v "
            L"levem stolpcu strnjenega menija Start. Odpre iste nastavitve sistema Windows kot "
            L"Win+I.\r\n\r\nRAZISKOVALEC\r\nPotopni priročni meniji sistema Windows 10 in skrivanje naslovov "
            L"in ikon oken map so ločene možnosti v Nastavitvah. Obe se shranita; skrivanje je privzeto "
            L"izklopljeno.\r\n\r\nSkrij datoteke in mape, katerih ime se začne s piko: Imena, ki se začnejo "
            L"s piko (npr. .git), so na seznamih map označena kot skrita. Atributi na disku ostanejo "
            L"nespremenjeni. Izbira se shrani in je sprva vklopljena. Po spremembi osvežite mapo; prikaz "
            L"skritih datotek še vedno razkrije te elemente.\r\n\r\nSPLOŠNO\r\nJezik izberite v nastavitvah; "
            L"izbira se shrani za naslednji zagon. Sprva se uporabi jezik vmesnika Windows ali ameriška "
            L"angleščina. Vgrajena pomoč deluje brez interneta.\r\n\r\nZaženi s sistemom Windows: Samodejno "
            L"zažene Pilox ob prijavi v Windows.\r\n\r\nSHRANJUJ NASTAVITVE V OBLIKI "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nIzvoz shrani kopijo nastavitev v "
            L"izbrano datoteko XML. Uvoz naloži in shrani nastavitve iz datoteke XML.\r\n\r\nPOMOČ\r\nF1 — "
            L"Pomoč.\r\n\r\nV Pomoči in O programu Ctrl+F odpre iskanje, F3 in Shift+F3 poiščeta naslednje "
            L"in prejšnje ujemanje, Ctrl+P pa odpre tiskanje. Windows 11 uporablja novo sistemsko pogovorno "
            L"okno za tiskanje. Zapiranje teh obrazcev ne zapre Piloxa.\r\n\r\nZDRUŽLJIVOST\r\nPilox je "
            L"namenjen sistemom Windows 8, Windows Server 2012 in novejšim. Nekatere funkcije zahtevajo "
            L"Windows 11 x64. Možnosti, ki ne veljajo za sistem, so sive in niso na voljo."
        },
    }),
    DefineLanguage(LANG_CNR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox je već pokrenut u oblasti obavještenja." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ovaj program ne podržava verziju Windowsa koja radi na vašem računaru."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Preuzimanje potrebnih datoteka…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Zaglavlja Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Zaglavlja Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Traka zadataka" },
        LocalizedText{ TXT_START_TAB, L"Meni Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Istraživač" },
        LocalizedText{ TXT_GENERAL_TAB, L"Opšte" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Uvezi &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Izvezi X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Tekstualni dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Datoteka ne sadrži ispravna podešavanja za Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nije moguće izvesti podešavanja." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozori na nesačuvane izmjene" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Želite li sačuvati izmjene podešavanja prije zatvaranja?\r\n\r\nAko ih ne sačuvate, sve "
            L"nesačuvane izmjene biće izgubljene."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Čuvaj podešavanja u &XML formatu" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Pokreni uz &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Štampanje nije uspjelo." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži unazad" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Kraj reda" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraga nije uspjela." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Neispravan regularni izraz.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Početak reda" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"Traži:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Podešavanje stranice nije uspjelo." },
        LocalizedText{ TXT_REGEX_INVALID, L"Neispravan regularni izraz." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Neispravna escape sekvenca." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Nedostaje uglasta zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Nedostaje zagrada ili je neočekivana." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Neispravno ponavljanje." },
        LocalizedText{ TXT_REGEX_RANGE, L"Neispravan opseg znakova." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Izraz je previše složen." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Animiraj strelicu skrivenih ikona" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab u stilu Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Imerzivni kontekstni meniji Windowsa 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Explorera" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktni meni Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Isključi glatko pomjeranje" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Uvijek prikazuj klizače" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona podešavanja" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Uvijek ponudi otvaranje lokacije datoteke" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centar za obavještenja" },
        LocalizedText{ TXT_SETTINGS, L"Podešavanja" },
        LocalizedText{ TXT_SAVE, L"Sačuvaj" },
        LocalizedText{ TXT_CANCEL, L"Otkaži" },
        LocalizedText{ TXT_APPLY, L"Primijeni" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Sistemski" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Izgled prozora" },
        LocalizedText{ TXT_HELP, L"Pomoć" },
        LocalizedText{ TXT_ABOUT, L"O programu" },
        LocalizedText{ TXT_CLOSE, L"Zatvori" },
        LocalizedText{ TXT_LANGUAGE, L"&Jezik programa:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Verzija:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Ciljna platforma:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Veb-sajt:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Pomoć" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Otvori veb-sajt %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Nije moguće otvoriti stranicu u podrazumijevanom pregledaču."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Nije moguće kopirati URL u međuspremnik." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Nije moguće kopirati podatke u međuspremnik." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Resurs licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u podrazumijevanom pregledaču" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &podatke" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagođavanje Windowsa." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri uglovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Zaglavlja Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i fascikle čiji naziv počinje tačkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna traka zadataka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi retro kontrolu jačine zvuka" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni uglovi prozora" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Starije biblioteke Piloxa još su u upotrebi. Ažuriranje će biti dovršeno nakon ponovnog "
            L"pokretanja Windowsa."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Crnogorski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sr-Latn-ME" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u oblasti obavještenja. Desnim klikom na njegovu ikonu otvara se "
            L"meni.\r\n\r\nPodešavanja · Pomoć · O programu · Izlaz\r\n\r\nPODEŠAVANJA\r\n„Sačuvaj“ čuva "
            L"izbor i zatvara prozor prije aktiviranja. „Primijeni“ čuva izbor i ostavlja prozor otvorenim. "
            L"Greške pri aktiviranju ne brišu sačuvani izbor.\r\n\r\nOtkaži: Odbacuje izmjene koje još "
            L"nijesu primijenjene.\r\n\r\nIzabrana kartica i stanje prozora čuvaju se u izabranom skladištu. "
            L"Točkić miša iznad zaglavlja kartica koja ne stanu pomjera zaglavlja bez promjene izabrane "
            L"kartice.\r\n\r\nPri zatvaranju podešavanja s nesačuvanim promjenama postavlja se pitanje o "
            L"čuvanju. Ovo upozorenje je podrazumijevano uključeno i može se isključiti na kartici "
            L"Opšte.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10: Nezavisni Alt+Tab prebacivač s "
            L"pregledima prozora. Isključivanje vraća prethodni prebacivač.\r\n\r\nOštri uglovi prozora: "
            L"Mijenja zaobljene uglove prozora u oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne "
            L"trake bez teme\r\n3. Zaglavlja Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja "
            L"Windows Classic\r\n\r\n„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, "
            L"„Zaglavlja Windows Standard“ i „Zaglavlja Windows Classic“ mijenjaju samo naslovne trake i "
            L"okvire, a ne unutrašnje kontrole prozora.\r\n\r\nNaslovne trake bez teme: Mijenja samo "
            L"naslovne trake i okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.\r\n\r\nProzori "
            L"fascikli Explorera ostaju izuzeti.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka: Smanjuje "
            L"traku zadataka u Windowsu 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi "
            L"retro kontrolu jačine zvuka: Označeno: izvorna kontrola jačine zvuka iz Windowsa 7. "
            L"Neoznačeno: kontrola iz Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\nAnimiraj "
            L"strelicu skrivenih ikona: Isključivanje ostavlja strelicu skrivenih ikona "
            L"nepomičnom.\r\n\r\nProzor napretka prikazuje se samo pri preuzimanju potrebnih datoteka nakon "
            L"ručnog pokretanja. Ponovna upotreba sačuvanih datoteka ne prikazuje prozor.\r\n\r\nMENI "
            L"START\r\nPrikazuje izvorni meni Start sistema Windows 10 nezavisno od trake zadataka. "
            L"Isključivanje ili izlazak vraća prethodni režim. Zahtijeva Windows 11 x64. U kompaktnom meniju "
            L"Start opcija „Isključi glatko pomjeranje“ isključuje glatko pomjeranje točkićem miša; ostavite "
            L"je neoznačenu za izvorno pomjeranje.\r\n\r\nUvijek prikazuj klizače: Podrazumijevano "
            L"uključeno. Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. "
            L"Isključite za korišćenje podešavanja Windowsa. Primjena promjene ponovo učitava "
            L"Start.\r\n\r\nUvijek ponudi otvaranje lokacije datoteke: Dodaje u meni aplikacije naredbu za "
            L"otvaranje lokacije njene datoteke.\r\n\r\nIkona podešavanja: Podrazumijevano uključeno. "
            L"Prikazuje izvorno dugme podešavanja u lijevoj koloni kompaktnog Starta. Otvara ista "
            L"podešavanja Windowsa kao Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa 10 i "
            L"skrivanje naslova i ikona prozora fascikli odvojene su opcije u Podešavanjima. Obje se čuvaju; "
            L"skrivanje je podrazumijevano isključeno.\r\n\r\nSakrij datoteke i fascikle čiji naziv počinje "
            L"tačkom: Nazivi koji počinju tačkom (npr. .git) prijavljuju se kao skriveni u listama "
            L"direktorijuma. Atributi na disku ostaju nepromijenjeni. Izbor se čuva i početno je uključen. "
            L"Nakon promjene osvježite fasciklu; prikaz skrivenih datoteka i dalje otkriva ove "
            L"stavke.\r\n\r\nOPŠTE\r\nIzaberite jezik u podešavanjima; izbor se čuva za sljedeće pokretanje. "
            L"Prvi put koristi se jezik Windows interfejsa ili američki engleski. Ugrađena pomoć radi bez "
            L"interneta.\r\n\r\nPokreni uz Windows: Automatski pokreće Pilox nakon prijave u "
            L"Windows.\r\n\r\nČUVAJ PODEŠAVANJA U XML "
            L"FORMATU\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nIzvoz čuva kopiju podešavanja u "
            L"izabranu XML datoteku. Uvoz učitava i čuva podešavanja iz XML datoteke.\r\n\r\nPOMOĆ\r\nF1 — "
            L"Pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i "
            L"prethodno poklapanje, a Ctrl+P otvara štampanje. Windows 11 koristi novi sistemski dijalog za "
            L"štampanje. Zatvaranje ovih obrazaca ne zatvara Pilox.\r\n\r\nKOMPATIBILNOST\r\nPilox je "
            L"namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 "
            L"x64. Opcije koje nijesu primjenjive na sistem su sive i nedostupne."
        },
    }),
    DefineLanguage(LANG_BE, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox ужо працуе ў вобласці апавяшчэнняў." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Гэтая праграма не падтрымлівае версію Windows, якая працуе на вашым камп’ютары."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Спампоўваюцца патрэбныя файлы…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Загалоўкі Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Загалоўкі без тэмы" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Загалоўкі Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Загалоўкі Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Вокны" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Панэль задач" },
        LocalizedText{ TXT_START_TAB, L"Меню «Пуск»" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Правадыр" },
        LocalizedText{ TXT_GENERAL_TAB, L"Агульныя" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Імпартаваць &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Экспартаваць X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Тэкставы дакумент (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Файл не змяшчае карэктных налад Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Не ўдалося экспартаваць налады." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Папярэджваць пра незахаваныя змены" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Захаваць змены налад перад закрыццём?\r\n\r\nКалі іх не захаваць, усе незахаваныя змены будуць "
            L"страчаны."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Захоўваць налады ў фармаце &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Запускаць разам з &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Друк не ўдаўся." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Шукаць назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Канец радка" },
        LocalizedText{ TXT_FIND_FAILED, L"Пошук не ўдаўся." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Улічваць рэгістр" },
        LocalizedText{ TXT_FIND_NEXT, L"Знайсці далей" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Тэкст не знойдзены." },
        LocalizedText{ TXT_FIND_REGEX, L"Рэгулярны выраз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Няправільны рэгулярны выраз.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Пачатак радка" },
        LocalizedText{ TXT_FIND_TITLE, L"Знайсці — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Толькі цэлыя словы" },
        LocalizedText{ TXT_FIND_WHAT, L"Знайсці:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Налада старонкі не ўдалася." },
        LocalizedText{ TXT_REGEX_INVALID, L"Няправільны рэгулярны выраз." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Няправільная экрануючая паслядоўнасць." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Адсутнічае або нечаканая квадратная дужка." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Адсутнічае або нечаканая круглая дужка." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Няправільнае паўтарэнне." },
        LocalizedText{ TXT_REGEX_RANGE, L"Няправільны дыяпазон сімвалаў." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Выраз занадта складаны." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анімаваць стрэлку схаваных значкоў" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab у стылі Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Імерсіўныя кантэкстныя меню Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Схаваць загаловак і значок Правадыра" },
        LocalizedText{ TXT_COMPACT_START, L"Кампактнае меню Пуск" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Адключыць плаўную пракрутку" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Заўсёды паказваць палосы пракруткі" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Значок Параметраў" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Заўсёды прапаноўваць адкрыццё месца файла" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Цэнтр апавяшчэнняў" },
        LocalizedText{ TXT_SETTINGS, L"Налады" },
        LocalizedText{ TXT_SAVE, L"Захаваць" },
        LocalizedText{ TXT_CANCEL, L"Скасаваць" },
        LocalizedText{ TXT_APPLY, L"Ужыць" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Сістэмны" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Выгляд вокнаў" },
        LocalizedText{ TXT_HELP, L"Даведка" },
        LocalizedText{ TXT_ABOUT, L"Пра праграму" },
        LocalizedText{ TXT_CLOSE, L"Закрыць" },
        LocalizedText{ TXT_LANGUAGE, L"&Мова праграмы:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Версія:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Мэтавая платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Вэб-сайт:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Даведка" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Адкрыць вэб-сайт %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Немагчыма адкрыць сайт у прадвызначаным браўзеры." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Не ўдалося скапіяваць URL у буфер абмену." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Не ўдалося скапіяваць звесткі ў буфер абмену." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Рэсурс ліцэнзіі недаступны." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Адкрыць у прадвызначаным браўзеры" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Капіяваць &адрас" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Капіяваць &звесткі" },
        LocalizedText{ TXT_DESCRIPTION, L"Натыўнае наладжванне Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Вострыя вуглы вокнаў" },
        LocalizedText{ TXT_BASIC_THEME, L"Загалоўкі Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Хаваць файлы і папкі, назвы якіх пачынаюцца з кропкі" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Кампактная панэль задач" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Выкарыстоўваць рэгулятар гучнасці ў стылі рэтра" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Першапачатковыя вуглы вокнаў" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Старыя бібліятэкі Pilox усё яшчэ выкарыстоўваюцца. Абнаўленне будзе завершана пасля "
            L"перазапуску Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не ўдалося завяршыць аперацыю." },
        LocalizedText{ TXT_EXIT, L"Выйсці" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Беларуская" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"be-BY" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ВЫКАРЫСТАННЕ\r\nPilox працуе ў вобласці апавяшчэнняў. Каб адкрыць меню, пстрыкніце яго значок "
            L"правай кнопкай мышы.\r\n\r\nНалады · Даведка · Пра праграму · "
            L"Выйсці\r\n\r\nНАЛАДЫ\r\n«Захаваць» захоўвае выбар і закрывае акно перад актывацыяй. «Ужыць» "
            L"захоўвае выбар і пакідае акно адкрытым. Памылкі актывацыі не выдаляюць захаваны "
            L"выбар.\r\n\r\nСкасаваць: Адхіляе змены, якія яшчэ не былі ўжытыя.\r\n\r\nВыбраная ўкладка і "
            L"стан вокнаў захоўваюцца ў выбраным сховішчы. Кола мышы над загалоўкамі ўкладак, якія не "
            L"змяшчаюцца, пракручвае іх без змены выбранай укладкі.\r\n\r\nПры закрыцці налад з незахаванымі "
            L"зменамі прапануецца захаваць іх. Папярэджанне ўключана па змаўчанні; яго можна выключыць на "
            L"ўкладцы Агульныя.\r\n\r\nВОКНЫ\r\nAlt+Tab у стылі Windows 10: Незалежны пераключальнік Alt+Tab "
            L"з папярэднім праглядам вокнаў. Выключэнне аднаўляе папярэдні пераключальнік.\r\n\r\nВострыя "
            L"вуглы вокнаў: Замяняе закругленыя вуглы вокнаў на прамыя.\r\n\r\nВЫГЛЯД ВОКНАЎ\r\n1. "
            L"Сістэмны\r\n2. Загалоўкі без тэмы\r\n3. Загалоўкі Windows Basic\r\n4. Загалоўкі Windows "
            L"Standard\r\n5. Загалоўкі Windows Classic\r\n\r\n«Сістэмны» аднаўляе сістэмную рамку. "
            L"«Загалоўкі Windows Basic», «Загалоўкі Windows Standard» і «Загалоўкі Windows Classic» змяняюць "
            L"толькі загалоўкі і рамкі, але не ўнутраныя элементы кіравання вокнаў.\r\n\r\nЗагалоўкі без "
            L"тэмы: Змяняе толькі загалоўкі і рамкі вокнаў. Унутраныя элементы кіравання застаюцца "
            L"нязменнымі.\r\n\r\nВокны папак Правадыра застаюцца выключанымі.\r\n\r\nПАНЭЛЬ "
            L"ЗАДАЧ\r\nКампактная панэль задач: Робіць панэль задач Windows 11 больш кампактнай. Адключэнне "
            L"або выхад аднаўляе зыходнае размяшчэнне.\r\n\r\nВыкарыстоўваць рэгулятар гучнасці ў стылі "
            L"рэтра: Пазначана: зыходны рэгулятар гучнасці Windows 7. Не пазначана: рэгулятар Windows 10. "
            L"Патрабуе кампактнай панэлі задач.\r\n\r\nАнімаваць стрэлку схаваных значкоў: Пры адключэнні "
            L"стрэлка схаваных значкоў застаецца нерухомай.\r\n\r\nАкно ходу працы паказваецца толькі падчас "
            L"спампоўвання патрэбных файлаў пасля ручнога запуску. Пры выкарыстанні захаваных файлаў акно не "
            L"паказваецца.\r\n\r\nМЕНЮ «ПУСК»\r\nПаказвае арыгінальнае меню Пуск Windows 10 незалежна ад "
            L"панэлі задач. Выключэнне або выхад аднаўляе папярэдні рэжым. Патрабуецца Windows 11 x64. У "
            L"кампактным меню Пуск параметр «Адключыць плаўную пракрутку» адключае плаўную пракрутку колам "
            L"мышы; пакіньце яго непазначаным для зыходнай пракруткі.\r\n\r\nЗаўсёды паказваць палосы "
            L"пракруткі: Спачатку ўключана. Патрэбныя палосы пракруткі ў кампактным меню Пуск бачныя без "
            L"навядзення ўказальніка. Выключыце, каб выкарыстоўваць наладу Windows. Ужыванне змены "
            L"перазагружае меню Пуск.\r\n\r\nЗаўсёды прапаноўваць адкрыццё месца файла: Дадае ў меню "
            L"праграмы каманду адкрыцця размяшчэння яе файла.\r\n\r\nЗначок Параметраў: Спачатку ўключана. "
            L"Паказвае зыходную кнопку Параметраў у левым слупку кампактнага меню Пуск. Яна адкрывае тыя ж "
            L"параметры Windows, што і Win+I.\r\n\r\nПРАВАДЫР\r\nІмерсіўныя кантэкстныя меню Windows 10 і "
            L"хаванне загалоўкаў і значкоў вокнаў папак — асобныя параметры ў наладах. Абодва захоўваюцца; "
            L"хаванне спачатку выключана.\r\n\r\nХаваць файлы і папкі, назвы якіх пачынаюцца з кропкі: "
            L"Назвы, якія пачынаюцца з кропкі (напрыклад .git), у спісах пазначаюцца як схаваныя. Атрыбуты "
            L"на дыску не змяняюцца. Выбар захоўваецца і спачатку ўключаны. Пасля пераключэння абнавіце "
            L"папку; паказ схаваных файлаў па-ранейшаму адкрывае гэтыя элементы.\r\n\r\nАГУЛЬНЫЯ\r\nВыберыце "
            L"мову ў наладах; выбар захоўваецца для наступнага запуску. Спачатку выкарыстоўваецца мова "
            L"інтэрфейсу Windows або амерыканская англійская. Убудаваная даведка працуе без "
            L"інтэрнэту.\r\n\r\nЗапускаць разам з Windows: Аўтаматычна запускае Pilox пасля ўваходу ў "
            L"Windows.\r\n\r\nЗАХОЎВАЦЬ НАЛАДЫ Ў ФАРМАЦЕ "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nЭкспарт захоўвае копію налад у выбраным "
            L"файле XML. Імпарт загружае і захоўвае налады з файла XML.\r\n\r\nДАВЕДКА\r\nF1 — "
            L"Даведка.\r\n\r\nУ Даведцы і Пра праграму Ctrl+F адкрывае пошук, F3 і Shift+F3 знаходзяць "
            L"наступнае і папярэдняе супадзенне, а Ctrl+P адкрывае друк. Windows 11 выкарыстоўвае новы "
            L"сістэмны дыялог друку. Закрыццё гэтых форм не закрывае Pilox.\r\n\r\nСУМЯШЧАЛЬНАСЦЬ\r\nPilox "
            L"прызначаны для Windows 8, Windows Server 2012 і навейшых сістэм. Некаторыя функцыі патрабуюць "
            L"Windows 11 x64. Непрыдатныя для сістэмы параметры паказваюцца шэрымі і недаступныя."
        },
    }),
    DefineLanguage(LANG_BG, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox вече работи в областта за уведомяване." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Тази програма не поддържа версията на Windows, която работи на вашия компютър."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Изтегляне на необходимите файлове…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заглавия Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Заглавни ленти без тема" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заглавия Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заглавия Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Прозорци" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Лента на задачите" },
        LocalizedText{ TXT_START_TAB, L"Меню „Старт“" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Файлов мениджър" },
        LocalizedText{ TXT_GENERAL_TAB, L"Общи" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Импортирай &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Експортирай X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Текстов документ (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Файлът не съдържа валидни настройки на Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Настройките не могат да бъдат експортирани." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Предупреждавай за незаписани промени" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Искате ли да запишете промените в настройките преди затваряне?\r\n\r\nАко не ги запишете, "
            L"всички незаписани промени ще бъдат загубени."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Записвай настройките във формат &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Стартирай с &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Печатът е неуспешен." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Търси назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Край на ред" },
        LocalizedText{ TXT_FIND_FAILED, L"Търсенето е неуспешно." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Различаване на регистъра" },
        LocalizedText{ TXT_FIND_NEXT, L"Намери следващото" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текстът не е намерен." },
        LocalizedText{ TXT_FIND_REGEX, L"Регулярен израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Невалиден регулярен израз.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Начало на ред" },
        LocalizedText{ TXT_FIND_TITLE, L"Намери — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Само цели думи" },
        LocalizedText{ TXT_FIND_WHAT, L"Търсене на:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Настройката на страницата е неуспешна." },
        LocalizedText{ TXT_REGEX_INVALID, L"Невалиден регулярен израз." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Невалидна escape последователност." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Липсваща или неочаквана квадратна скоба." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Липсваща или неочаквана кръгла скоба." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Невалидно повторение." },
        LocalizedText{ TXT_REGEX_RANGE, L"Невалиден диапазон от знаци." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Изразът е твърде сложен." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анимирай стрелката на скритите икони" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab в стила на Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Поглъщащи контекстни менюта на Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Скриване на заглавието и иконата на Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Компактно меню Старт" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Изключване на плавното превъртане" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Винаги показвай лентите за превъртане" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Икона Настройки" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Винаги предлагай отваряне на местоположението на файла" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Център за известия" },
        LocalizedText{ TXT_SETTINGS, L"Настройки" },
        LocalizedText{ TXT_SAVE, L"Запази" },
        LocalizedText{ TXT_CANCEL, L"Отказ" },
        LocalizedText{ TXT_APPLY, L"Приложи" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Системен" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Облик на прозорците" },
        LocalizedText{ TXT_HELP, L"Помощ" },
        LocalizedText{ TXT_ABOUT, L"За програмата" },
        LocalizedText{ TXT_CLOSE, L"Затвори" },
        LocalizedText{ TXT_LANGUAGE, L"&Език на програмата:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Версия:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Целева платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Уебсайт:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Помощ" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Отвори уебсайта %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Сайтът не може да се отвори в браузъра по подразбиране." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"URL адресът не можа да се копира в клипборда." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Информацията не можа да се копира в клипборда." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ресурсът на лиценза не е наличен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори в браузъра по подразбиране" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирай &адреса" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирай &информацията" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативно персонализиране на Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Правоъгълни ъгли на прозорците" },
        LocalizedText{ TXT_BASIC_THEME, L"Заглавия Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Скриване на файлове и папки с имена, започващи с точка" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна лента на задачите" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Използвай ретро регулатора на силата на звука" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Първоначални ъгли на прозорците" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"По-стари библиотеки на Pilox все още се използват. Актуализацията ще завърши след рестартиране "
            L"на Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцията не можа да бъде завършена." },
        LocalizedText{ TXT_EXIT, L"Изход" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Български" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"bg-BG" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox работи в областта за уведомяване. Щракнете с десния бутон върху иконата му, "
            L"за да отворите менюто.\r\n\r\nНастройки · Помощ · За програмата · "
            L"Изход\r\n\r\nНАСТРОЙКИ\r\n„Запази“ записва избора и затваря прозореца преди активирането. "
            L"„Приложи“ записва избора и оставя прозореца отворен. Грешките при активиране не изтриват "
            L"записания избор.\r\n\r\nОтказ: Отхвърля промените, които още не са приложени.\r\n\r\nИзбраният "
            L"раздел и състоянието на прозорците се запазват в избраното хранилище. Колелцето над заглавията "
            L"на разделите, които не се побират, ги превърта, без да сменя избрания раздел.\r\n\r\nПри "
            L"затваряне на настройките с незаписани промени се пита дали да бъдат записани. Предупреждението "
            L"е включено по подразбиране и може да се изключи в раздела Общи.\r\n\r\nПРОЗОРЦИ\r\nAlt+Tab в "
            L"стила на Windows 10: Независим превключвател Alt+Tab с визуализации на прозорци. Изключването "
            L"възстановява предишния превключвател.\r\n\r\nПравоъгълни ъгли на прозорците: Заменя заоблените "
            L"ъгли на прозорците с прави.\r\n\r\nОБЛИК НА ПРОЗОРЦИТЕ\r\n1. Системен\r\n2. Заглавни ленти без "
            L"тема\r\n3. Заглавия Windows Basic\r\n4. Заглавия Windows Standard\r\n5. Заглавия Windows "
            L"Classic\r\n\r\n„Системен“ възстановява системната рамка. „Заглавия Windows Basic“, „Заглавия "
            L"Windows Standard“ и „Заглавия Windows Classic“ променят само заглавните ленти и рамките, без "
            L"вътрешните контроли на прозорците.\r\n\r\nЗаглавни ленти без тема: Променя само заглавните "
            L"ленти и рамките на прозорците. Вътрешните контроли остават непроменени.\r\n\r\nПрозорците на "
            L"папки в Explorer остават изключени.\r\n\r\nЛЕНТА НА ЗАДАЧИТЕ\r\nКомпактна лента на задачите: "
            L"Прави лентата на задачите в Windows 11 по-компактна. Изключването или изходът възстановява "
            L"първоначалното оформление.\r\n\r\nИзползвай ретро регулатора на силата на звука: Отметнато: "
            L"оригиналното управление на силата на звука от Windows 7. Неотметнато: управлението от Windows "
            L"10. Изисква компактната лента на задачите.\r\n\r\nАнимирай стрелката на скритите икони: "
            L"Изключването оставя стрелката на скритите икони неподвижна.\r\n\r\nПрозорецът за напредъка се "
            L"показва само при изтегляне на необходимите файлове след ръчно стартиране. При повторно "
            L"използване на запазени файлове прозорецът не се показва.\r\n\r\nМЕНЮ „СТАРТ“\r\nПоказва "
            L"оригиналното меню Старт на Windows 10 независимо от лентата на задачите. Изключването или "
            L"излизането възстановява предишния режим. Изисква Windows 11 x64. В компактното меню Старт "
            L"„Изключване на плавното превъртане“ изключва плавното превъртане с колелцето на мишката; "
            L"оставете отметката изчистена за първоначалното превъртане.\r\n\r\nВинаги показвай лентите за "
            L"превъртане: Включено по подразбиране. Нужните ленти за превъртане в компактното меню Старт "
            L"остават видими без посочване с мишката. Изключете за използване на настройката на Windows. "
            L"Прилагането на промяната презарежда Старт.\r\n\r\nВинаги предлагай отваряне на "
            L"местоположението на файла: Добавя в менюто на приложение команда за отваряне на "
            L"местоположението на неговия файл.\r\n\r\nИкона Настройки: Включено по подразбиране. Показва "
            L"оригиналния бутон Настройки в лявата колона на компактното меню Старт. Отваря същите настройки "
            L"на Windows като Win+I.\r\n\r\nФАЙЛОВ МЕНИДЖЪР\r\nПоглъщащи контекстни менюта на Windows 10 и "
            L"скриването на заглавията и иконите на прозорците на папки са отделни настройки. И двете се "
            L"запазват; скриването е изключено по подразбиране.\r\n\r\nСкриване на файлове и папки с имена, "
            L"започващи с точка: Имената, започващи с точка (например .git), се отчитат като скрити в "
            L"списъците. Атрибутите на диска не се променят. Изборът се запазва и първоначално е включен. "
            L"След промяна обновете папката; показването на скрити файлове продължава да разкрива тези "
            L"елементи.\r\n\r\nОБЩИ\r\nИзберете език от настройките; изборът се запазва за следващото "
            L"стартиране. Първоначално се използва езикът на интерфейса на Windows или американски "
            L"английски. Вградената помощ работи без интернет.\r\n\r\nСтартирай с Windows: Стартира Pilox "
            L"автоматично при влизане в Windows.\r\n\r\nЗАПИСВАЙ НАСТРОЙКИТЕ ВЪВ ФОРМАТ "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nЕкспортирането записва копие на "
            L"настройките в избран XML файл. Импортирането зарежда и записва настройки от XML "
            L"файл.\r\n\r\nПОМОЩ\r\nF1 — Помощ.\r\n\r\nВ Помощ и Относно Ctrl+F отваря търсенето, F3 и "
            L"Shift+F3 намират следващото и предишното съвпадение, а Ctrl+P отваря печатането. Windows 11 "
            L"използва новия системен диалог за печат. Затварянето на тези формуляри не затваря "
            L"Pilox.\r\n\r\nСЪВМЕСТИМОСТ\r\nPilox е предназначен за Windows 8, Windows Server 2012 и по-нови "
            L"версии. Някои функции изискват Windows 11 x64. Неприложимите за системата опции са сиви и "
            L"недостъпни."
        },
    }),
    DefineLanguage(LANG_MK, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox веќе работи во областа за известување." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Оваа програма не ја поддржува верзијата на Windows што работи на вашиот компјутер."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Преземање на потребните датотеки…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заглавија Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Насловни ленти без тема" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заглавија Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заглавија Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Прозорци" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Лента со задачи" },
        LocalizedText{ TXT_START_TAB, L"Мени Старт" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Истражувач" },
        LocalizedText{ TXT_GENERAL_TAB, L"Општо" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Увези &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Извези X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Текстуален документ (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Датотеката не содржи важечки поставки за Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Поставките не може да се извезат." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Предупреди за незачувани промени" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Дали сакате да ги зачувате промените на поставките пред затворање?\r\n\r\nАко не ги зачувате, "
            L"сите незачувани промени ќе бидат изгубени."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Зачувувај ги поставките во формат &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Стартувај со &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Печатењето не успеа." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Барај наназад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Крај на ред" },
        LocalizedText{ TXT_FIND_FAILED, L"Пребарувањето не успеа." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Разликувај големи и мали букви" },
        LocalizedText{ TXT_FIND_NEXT, L"Најди следно" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текстот не е пронајден." },
        LocalizedText{ TXT_FIND_REGEX, L"Регуларен израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Неважечки регуларен израз.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Почеток на ред" },
        LocalizedText{ TXT_FIND_TITLE, L"Најди — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Само цели зборови" },
        LocalizedText{ TXT_FIND_WHAT, L"Барај:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Поставувањето на страницата не успеа." },
        LocalizedText{ TXT_REGEX_INVALID, L"Неважечки регуларен израз." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Неважечка escape низа." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Недостасува или е неочекувана аглеста заграда." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Недостасува или е неочекувана заграда." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Неважечко повторување." },
        LocalizedText{ TXT_REGEX_RANGE, L"Неважечки опсег на знаци." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Изразот е премногу сложен." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анимирај ја стрелката за скриени икони" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab во стилот на Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Имерзивни контекстни менија на Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Скриј наслов и икона на Explorer" },
        LocalizedText{ TXT_COMPACT_START, L"Компактно мени Старт" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Исклучи мазно лизгање" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Секогаш прикажувај ленти за лизгање" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Икона Поставки" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Секогаш понуди отворање на локацијата на датотеката" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Центар за известувања" },
        LocalizedText{ TXT_SETTINGS, L"Поставки" },
        LocalizedText{ TXT_SAVE, L"Зачувај" },
        LocalizedText{ TXT_CANCEL, L"Откажи" },
        LocalizedText{ TXT_APPLY, L"Примени" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Системски" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Изглед на прозорците" },
        LocalizedText{ TXT_HELP, L"Помош" },
        LocalizedText{ TXT_ABOUT, L"За програмата" },
        LocalizedText{ TXT_CLOSE, L"Затвори" },
        LocalizedText{ TXT_LANGUAGE, L"&Јазик на програмата:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Верзија:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Целна платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Веб-страница:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Помош" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Отвори ја веб-страницата %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Веб-страницата не може да се отвори во стандардниот прелистувач."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED,
            L"URL-адресата не можеше да се копира во таблата со исечоци."
        },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Информациите не можеа да се копираат во таблата со исечоци."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ресурсот за лиценцата не е достапен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори во стандардниот прелистувач" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирај ја &адресата" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирај ги &информациите" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативно приспособување на Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Остри агли на прозорците" },
        LocalizedText{ TXT_BASIC_THEME, L"Заглавија Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Сокриј датотеки и папки чии имиња почнуваат со точка" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна лента со задачи" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Користи ја ретро контролата за јачина на звук" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Првобитни агли на прозорците" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Постарите библиотеки на Pilox сè уште се користат. Ажурирањето ќе заврши по рестартирањето на "
            L"Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцијата не можеше да се заврши." },
        LocalizedText{ TXT_EXIT, L"Излез" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Македонски" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"mk-MK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox работи во областа за известувања. Со десен клик на неговата икона се отвора "
            L"менито.\r\n\r\nПоставки · Помош · За програмата · Излез\r\n\r\nПОСТАВКИ\r\n„Зачувај“ го "
            L"зачувува изборот и го затвора прозорецот пред активирањето. „Примени“ го зачувува изборот и го "
            L"остава прозорецот отворен. Грешките при активирање не го бришат зачуваниот "
            L"избор.\r\n\r\nОткажи: Ги отфрла промените што сè уште не се применети.\r\n\r\nИзбраното јазиче "
            L"и состојбата на прозорците се зачувуваат во избраното складиште. Тркалцето над заглавијата на "
            L"јазичињата што не се собираат ги лизга без да го менува избраното јазиче.\r\n\r\nПри затворање "
            L"на поставките со незачувани промени се поставува прашање дали да се зачуваат. Предупредувањето "
            L"е стандардно вклучено и може да се исклучи во јазичето Општо.\r\n\r\nПРОЗОРЦИ\r\nAlt+Tab во "
            L"стилот на Windows 10: Независен префрлувач Alt+Tab со прегледи на прозорци. Исклучувањето го "
            L"враќа претходниот префрлувач.\r\n\r\nОстри агли на прозорците: Ги менува заоблените агли на "
            L"прозорците во прави.\r\n\r\nИЗГЛЕД НА ПРОЗОРЦИТЕ\r\n1. Системски\r\n2. Насловни ленти без "
            L"тема\r\n3. Заглавија Windows Basic\r\n4. Заглавија Windows Standard\r\n5. Заглавија Windows "
            L"Classic\r\n\r\n„Системски“ ја враќа системската рамка. „Заглавија Windows Basic“, „Заглавија "
            L"Windows Standard“ и „Заглавија Windows Classic“ ги менуваат само насловните ленти и рамките, а "
            L"не внатрешните контроли на прозорците.\r\n\r\nНасловни ленти без тема: Ги менува само "
            L"насловните ленти и рамките на прозорците. Внатрешните контроли остануваат "
            L"непроменети.\r\n\r\nПрозорците на папки во Explorer остануваат исклучени.\r\n\r\nЛЕНТА СО "
            L"ЗАДАЧИ\r\nКомпактна лента со задачи: Ја прави лентата со задачи во Windows 11 покомпактна. "
            L"Исклучувањето или излезот го враќа првобитниот распоред.\r\n\r\nКористи ја ретро контролата за "
            L"јачина на звук: Означено: првичната контрола за јачина на звукот од Windows 7. Неозначено: "
            L"контролата од Windows 10. Ја бара компактната лента со задачи.\r\n\r\nАнимирај ја стрелката за "
            L"скриени икони: Исклучувањето ја остава стрелката на скриените икони "
            L"неподвижна.\r\n\r\nПрозорецот за напредок се прикажува само при преземање потребни датотеки по "
            L"рачно стартување. Повторното користење зачувани датотеки не го прикажува "
            L"прозорецот.\r\n\r\nМЕНИ СТАРТ\r\nГо прикажува изворното мени Старт на Windows 10 независно од "
            L"лентата со задачи. Исклучувањето или излезот го враќа претходниот режим. Потребен е Windows 11 "
            L"x64. Во компактното мени Старт, „Исклучи мазно лизгање“ го исклучува мазното лизгање со "
            L"тркалцето на глувчето; оставете го полето неозначено за изворното лизгање.\r\n\r\nСекогаш "
            L"прикажувај ленти за лизгање: Стандардно вклучено. Потребните ленти за лизгање во компактното "
            L"Старт-мени остануваат видливи без покажување со глувчето. Исклучете за да се следи поставката "
            L"на Windows. Примената на промената повторно го вчитува Старт.\r\n\r\nСекогаш понуди отворање "
            L"на локацијата на датотеката: Додава во менито на апликацијата команда за отворање на "
            L"локацијата на нејзината датотека.\r\n\r\nИкона Поставки: Стандардно вклучено. Го прикажува "
            L"изворното копче Поставки во левата колона на компактното Старт-мени. Ги отвора истите поставки "
            L"на Windows како Win+I.\r\n\r\nИСТРАЖУВАЧ\r\nИмерзивни контекстни менија на Windows 10 и "
            L"криењето на насловите и иконите на прозорците на папки се посебни опции во поставките. Двете "
            L"се зачувуваат; криењето е стандардно исклучено.\r\n\r\nСокриј датотеки и папки чии имиња "
            L"почнуваат со точка: Имињата што почнуваат со точка (на пример .git) се пријавуваат како "
            L"скриени во списоците. Атрибутите на дискот не се менуваат. Изборот се зачувува и првично е "
            L"вклучен. По промената освежете ја папката; приказот на скриени датотеки и понатаму ги открива "
            L"овие ставки.\r\n\r\nОПШТО\r\nИзберете јазик од поставките; изборот се зачувува за следното "
            L"стартување. Првично се користи јазикот на интерфејсот на Windows или американски англиски. "
            L"Вградената помош работи без интернет.\r\n\r\nСтартувај со Windows: Автоматски го стартува "
            L"Pilox по најавувањето во Windows.\r\n\r\nЗАЧУВУВАЈ ГИ ПОСТАВКИТЕ ВО ФОРМАТ "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nИзвезувањето зачувува копија од "
            L"поставките во избрана XML-датотека. Увезувањето ги вчитува и зачувува поставките од "
            L"XML-датотека.\r\n\r\nПОМОШ\r\nF1 — Помош.\r\n\r\nВо Помош и За програмата Ctrl+F отвора "
            L"пребарување, F3 и Shift+F3 го наоѓаат следното и претходното совпаѓање, а Ctrl+P отвора "
            L"печатење. Windows 11 го користи новиот системски дијалог за печатење. Затворањето на овие "
            L"формулари не го затвора Pilox.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox е наменет за Windows 8, Windows "
            L"Server 2012 и понови верзии. Некои функции бараат Windows 11 x64. Опциите што не се применливи "
            L"за системот се сиви и недостапни."
        },
    }),
    DefineLanguage(LANG_SR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox је већ покренут у области обавештења." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Овај програм не подржава верзију Windows-а која ради на вашем рачунару."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Преузимање потребних датотека…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заглавља Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Насловне траке без теме" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заглавља Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заглавља Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Прозори" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Трака задатака" },
        LocalizedText{ TXT_START_TAB, L"Мени Старт" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Истраживач" },
        LocalizedText{ TXT_GENERAL_TAB, L"Опште" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Увези &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Извези X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Текстуални документ (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Датотека не садржи исправна подешавања за Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Није могуће извести подешавања." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Упозори на несачуване измене" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Желите ли да сачувате измене подешавања пре затварања?\r\n\r\nАко их не сачувате, све "
            L"несачуване измене биће изгубљене."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Чувај подешавања у &XML формату" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Покрени уз &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Штампање није успело." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Тражи уназад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Крај реда" },
        LocalizedText{ TXT_FIND_FAILED, L"Претрага није успела." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Разликуј велика и мала слова" },
        LocalizedText{ TXT_FIND_NEXT, L"Пронађи следеће" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст није пронађен." },
        LocalizedText{ TXT_FIND_REGEX, L"Регуларни израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Неисправан регуларни израз.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Почетак реда" },
        LocalizedText{ TXT_FIND_TITLE, L"Пронађи — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Само целе речи" },
        LocalizedText{ TXT_FIND_WHAT, L"Тражи:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Подешавање странице није успело." },
        LocalizedText{ TXT_REGEX_INVALID, L"Неисправан регуларни израз." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Неисправна escape секвенца." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Недостаје угласта заграда или је неочекивана." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Недостаје заграда или је неочекивана." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Неисправно понављање." },
        LocalizedText{ TXT_REGEX_RANGE, L"Неисправан опсег знакова." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Израз је превише сложен." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анимирај стрелицу скривених икона" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab у стилу Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Имерзивни контекстни менији Windows-а 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Сакриј наслов и икону Explorera" },
        LocalizedText{ TXT_COMPACT_START, L"Компактни мени Старт" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Искључи глатко померање" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Увек приказуј траке за померање" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Икона Подешавања" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Увек понуди отварање локације датотеке" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Центар за обавештења" },
        LocalizedText{ TXT_SETTINGS, L"Подешавања" },
        LocalizedText{ TXT_SAVE, L"Сачувај" },
        LocalizedText{ TXT_CANCEL, L"Откажи" },
        LocalizedText{ TXT_APPLY, L"Примени" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Системски" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Изглед прозора" },
        LocalizedText{ TXT_HELP, L"Помоћ" },
        LocalizedText{ TXT_ABOUT, L"О програму" },
        LocalizedText{ TXT_CLOSE, L"Затвори" },
        LocalizedText{ TXT_LANGUAGE, L"&Језик програма:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Верзија:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Циљна платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Веб-сајт:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Помоћ" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Отвори веб-сајт %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED,
            L"Није могуће отворити страницу у подразумеваном прегледачу."
        },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Није могуће копирати URL у оставу." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED, L"Није могуће копирати податке у оставу." },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ресурс лиценце није доступан." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори у подразумеваном прегледачу" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирај &адресу" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирај &податке" },
        LocalizedText{ TXT_DESCRIPTION, L"Изворно прилагођавање Windows-а." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Оштри углови прозора" },
        LocalizedText{ TXT_BASIC_THEME, L"Заглавља Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Сакриј датотеке и фасцикле чији назив почиње тачком" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна трака задатака" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Користи ретро контролу јачине звука" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Изворни углови прозора" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Старије библиотеке Pilox-а још су у употреби. Ажурирање ће бити довршено након поновног "
            L"покретања Windows-а."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцију није могуће довршити." },
        LocalizedText{ TXT_EXIT, L"Излаз" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Српски" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sr-Cyrl-RS" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox ради у области обавештења. Десним кликом на његову икону отвара се "
            L"мени.\r\n\r\nПодешавања · Помоћ · О програму · Излаз\r\n\r\nПОДЕШАВАЊА\r\n„Сачувај“ чува избор "
            L"и затвара прозор пре активирања. „Примени“ чува избор и оставља прозор отвореним. Грешке при "
            L"активирању не бришу сачувани избор.\r\n\r\nОткажи: Одбацује промене које још нису "
            L"примењене.\r\n\r\nИзабрана картица и стање прозора чувају се у изабраном складишту. Точкић "
            L"миша изнад заглавља картица која не стају помера заглавља без промене изабране "
            L"картице.\r\n\r\nПри затварању подешавања са несачуваним променама поставља се питање о чувању. "
            L"Ово упозорење је подразумевано укључено и може се искључити на картици "
            L"Опште.\r\n\r\nПРОЗОРИ\r\nAlt+Tab у стилу Windowsa 10: Независни Alt+Tab пребацивач с "
            L"прегледима прозора. Искључивање враћа претходни пребацивач.\r\n\r\nОштри углови прозора: Мења "
            L"заобљене углове прозора у оштре.\r\n\r\nИЗГЛЕД ПРОЗОРА\r\n1. Системски\r\n2. Насловне траке "
            L"без теме\r\n3. Заглавља Windows Basic\r\n4. Заглавља Windows Standard\r\n5. Заглавља Windows "
            L"Classic\r\n\r\n„Системски“ враћа системски оквир. „Заглавља Windows Basic“, „Заглавља Windows "
            L"Standard“ и „Заглавља Windows Classic“ мењају само насловне траке и оквире, а не унутрашње "
            L"контроле прозора.\r\n\r\nНасловне траке без теме: Мења само насловне траке и оквире прозора. "
            L"Унутрашње контроле остају непромењене.\r\n\r\nПрозори фасцикли Explorera остају "
            L"изузети.\r\n\r\nТРАКА ЗАДАТАКА\r\nКомпактна трака задатака: Смањује траку задатака у Windows-у "
            L"11. Искључивање или излазак враћа изворни распоред.\r\n\r\nКористи ретро контролу јачине "
            L"звука: Означено: изворна контрола јачине звука из Windows-а 7. Неозначено: контрола из "
            L"Windows-а 10. Захтева компактну траку задатака.\r\n\r\nАнимирај стрелицу скривених икона: "
            L"Искључивање оставља стрелицу скривених икона непомичном.\r\n\r\nПрозор напретка приказује се "
            L"само при преузимању потребних датотека након ручног покретања. Поновна употреба сачуваних "
            L"датотека не приказује прозор.\r\n\r\nМЕНИ СТАРТ\r\nПриказује изворни мени Старт система "
            L"Windows 10 независно од траке задатака. Искључивање или излазак враћа претходни режим. Захтева "
            L"Windows 11 x64. У компактном менију Старт опција „Искључи глатко померање“ искључује глатко "
            L"померање точкићем миша; оставите је неозначену за изворно померање.\r\n\r\nУвек приказуј траке "
            L"за померање: Подразумевано укључено. Потребне траке за померање у компактном Старту остају "
            L"видљиве без преласка показивачем. Искључите за примену поставке Windows-а. Примена промене "
            L"поново учитава Старт.\r\n\r\nУвек понуди отварање локације датотеке: Додаје у мени апликације "
            L"наредбу за отварање локације њене датотеке.\r\n\r\nИкона Подешавања: Подразумевано укључено. "
            L"Приказује изворно дугме Подешавања у левој колони компактног Старта. Отвара иста подешавања "
            L"Windows-а као Win+I.\r\n\r\nИСТРАЖИВАЧ\r\nИмерзивни контекстни менији Windows-а 10 и скривање "
            L"наслова и икона прозора фасцикли засебне су опције у подешавањима. Обе се чувају; скривање је "
            L"подразумевано искључено.\r\n\r\nСакриј датотеке и фасцикле чији назив почиње тачком: Називи "
            L"који почињу тачком (нпр. .git) пријављују се као скривени у списковима директоријума. Атрибути "
            L"на диску остају непромењени. Избор се чува и почетно је укључен. Након промене освежите "
            L"фасциклу; приказ скривених датотека и даље открива ове ставке.\r\n\r\nОПШТЕ\r\nИзаберите језик "
            L"у подешавањима; избор се чува за следеће покретање. Први пут користи се језик Windows "
            L"интерфејса или амерички енглески. Уграђена помоћ ради без интернета.\r\n\r\nПокрени уз "
            L"Windows: Аутоматски покреће Pilox после пријаве у Windows.\r\n\r\nЧУВАЈ ПОДЕШАВАЊА У XML "
            L"ФОРМАТУ\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nИзвоз чува копију подешавања у "
            L"изабрану XML датотеку. Увоз учитава и чува подешавања из XML датотеке.\r\n\r\nПОМОЋ\r\nF1 — "
            L"Помоћ.\r\n\r\nУ Помоћи и О програму Ctrl+F отвара претрагу, F3 и Shift+F3 проналазе следеће и "
            L"претходно поклапање, а Ctrl+P отвара штампање. Windows 11 користи нови системски дијалог за "
            L"штампање. Затварање ових образаца не затвара Pilox.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox је намењен "
            L"за Windows 8, Windows Server 2012 и новије. Неке функције захтевају Windows 11 x64. Опције "
            L"које нису применљиве на систем сиве су и недоступне."
        },
    }),
    DefineLanguage(LANG_UK, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox уже працює в області сповіщень." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ця програма не підтримує версію Windows, яка працює на вашому комп’ютері."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Завантаження потрібних файлів…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заголовки Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Рядки заголовків без теми" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заголовки Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заголовки Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Вікна" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Панель завдань" },
        LocalizedText{ TXT_START_TAB, L"Меню «Пуск»" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Провідник" },
        LocalizedText{ TXT_GENERAL_TAB, L"Загальні" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Імпортувати &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Експортувати X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Текстовий документ (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Файл не містить коректних налаштувань Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Не вдалося експортувати налаштування." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Попереджати про незбережені зміни" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Зберегти зміни налаштувань перед закриттям?\r\n\r\nЯкщо їх не зберегти, усі незбережені зміни "
            L"буде втрачено."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Зберігати налаштування у форматі &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Запускати разом із &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Друк не вдався." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Шукати назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Кінець рядка" },
        LocalizedText{ TXT_FIND_FAILED, L"Пошук не вдався." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Враховувати регістр" },
        LocalizedText{ TXT_FIND_NEXT, L"Знайти далі" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст не знайдено." },
        LocalizedText{ TXT_FIND_REGEX, L"Регулярний вираз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Неприпустимий регулярний вираз.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Початок рядка" },
        LocalizedText{ TXT_FIND_TITLE, L"Знайти — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Лише цілі слова" },
        LocalizedText{ TXT_FIND_WHAT, L"Знайти:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Налаштування сторінки не вдалося." },
        LocalizedText{ TXT_REGEX_INVALID, L"Неприпустимий регулярний вираз." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Неприпустима керівна послідовність." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Відсутня або неочікувана квадратна дужка." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Відсутня або неочікувана кругла дужка." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Неприпустиме повторення." },
        LocalizedText{ TXT_REGEX_RANGE, L"Неприпустимий діапазон символів." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Вираз надто складний." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анімувати стрілку прихованих піктограм" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab у стилі Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Імерсивні контекстні меню Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Приховати заголовок і піктограму Провідника" },
        LocalizedText{ TXT_COMPACT_START, L"Компактне меню Пуск" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Вимкнути плавне прокручування" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Завжди показувати смуги прокручування" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Піктограма Параметрів" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Завжди пропонувати відкриття розташування файлу" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Центр сповіщень" },
        LocalizedText{ TXT_SETTINGS, L"Налаштування" },
        LocalizedText{ TXT_SAVE, L"Зберегти" },
        LocalizedText{ TXT_CANCEL, L"Скасувати" },
        LocalizedText{ TXT_APPLY, L"Застосувати" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Системний" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Вигляд вікон" },
        LocalizedText{ TXT_HELP, L"Довідка" },
        LocalizedText{ TXT_ABOUT, L"Про програму" },
        LocalizedText{ TXT_CLOSE, L"Закрити" },
        LocalizedText{ TXT_LANGUAGE, L"&Мова програми:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Версія:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Цільова платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Вебсайт:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Довідка" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Відкрити вебсайт %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Не вдається відкрити сайт у типовому браузері." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Не вдалося скопіювати URL у буфер обміну." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Не вдалося скопіювати відомості в буфер обміну."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ресурс ліцензії недоступний." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Відкрити в типовому браузері" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копіювати &адресу" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копіювати &відомості" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативне налаштування Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Прямі кути вікон" },
        LocalizedText{ TXT_BASIC_THEME, L"Заголовки Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Приховувати файли й папки, назви яких починаються з крапки" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна панель завдань" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Використовувати регулятор гучності в стилі ретро" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Початкові кути вікон" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Старіші бібліотеки Pilox досі використовуються. Оновлення буде завершено після перезапуску "
            L"Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не вдалося завершити операцію." },
        LocalizedText{ TXT_EXIT, L"Вийти" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Українська" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"uk-UA" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ВИКОРИСТАННЯ\r\nPilox працює в області сповіщень. Щоб відкрити меню, клацніть його піктограму "
            L"правою кнопкою миші.\r\n\r\nНалаштування · Довідка · Про програму · "
            L"Вийти\r\n\r\nНАЛАШТУВАННЯ\r\n«Зберегти» зберігає вибір і закриває вікно перед активацією. "
            L"«Застосувати» зберігає вибір і залишає вікно відкритим. Помилки активації не видаляють "
            L"збережений вибір.\r\n\r\nСкасувати: Відкидає зміни, які ще не були застосовані.\r\n\r\nВибрана "
            L"вкладка та стан вікон зберігаються у вибраному сховищі. Коліщатко над заголовками вкладок, які "
            L"не вміщуються, прокручує їх, не змінюючи вибраної вкладки.\r\n\r\nПід час закриття налаштувань "
            L"із незбереженими змінами пропонується зберегти їх. Попередження ввімкнено за замовчуванням; "
            L"його можна вимкнути на вкладці Загальні.\r\n\r\nВІКНА\r\nAlt+Tab у стилі Windows 10: "
            L"Незалежний перемикач Alt+Tab із попереднім переглядом вікон. Вимкнення відновлює попередній "
            L"перемикач.\r\n\r\nПрямі кути вікон: Замінює заокруглені кути вікон на прямі.\r\n\r\nВИГЛЯД "
            L"ВІКОН\r\n1. Системний\r\n2. Рядки заголовків без теми\r\n3. Заголовки Windows Basic\r\n4. "
            L"Заголовки Windows Standard\r\n5. Заголовки Windows Classic\r\n\r\n«Системний» відновлює "
            L"системну рамку. «Заголовки Windows Basic», «Заголовки Windows Standard» і «Заголовки Windows "
            L"Classic» змінюють лише заголовки й рамки, а не внутрішні елементи керування "
            L"вікнами.\r\n\r\nРядки заголовків без теми: Змінює лише заголовки та рамки вікон. Внутрішні "
            L"елементи керування залишаються без змін.\r\n\r\nВікна папок Провідника залишаються "
            L"виключеними.\r\n\r\nПАНЕЛЬ ЗАВДАНЬ\r\nКомпактна панель завдань: Робить панель завдань Windows "
            L"11 компактнішою. Вимкнення або вихід відновлює початкове розташування.\r\n\r\nВикористовувати "
            L"регулятор гучності в стилі ретро: Позначено: початковий регулятор гучності Windows 7. Не "
            L"позначено: регулятор Windows 10. Потребує компактної панелі завдань.\r\n\r\nАнімувати стрілку "
            L"прихованих піктограм: Якщо вимкнути цю опцію, стрілка прихованих піктограм залишається "
            L"нерухомою.\r\n\r\nВікно перебігу відображається лише під час завантаження потрібних файлів "
            L"після ручного запуску. Повторне використання збережених файлів не показує вікно.\r\n\r\nМЕНЮ "
            L"«ПУСК»\r\nПоказує оригінальне меню Пуск Windows 10 незалежно від панелі завдань. Вимкнення або "
            L"вихід відновлює попередній режим. Потрібна Windows 11 x64. У компактному меню Пуск параметр "
            L"«Вимкнути плавне прокручування» вимикає плавне прокручування коліщатком миші; залиште його "
            L"непозначеним для початкового прокручування.\r\n\r\nЗавжди показувати смуги прокручування: "
            L"Типово ввімкнено. Потрібні смуги прокручування в компактному меню Пуск залишаються видимими "
            L"без наведення вказівника. Вимкніть, щоб використовувати параметр Windows. Застосування зміни "
            L"перезавантажує меню Пуск.\r\n\r\nЗавжди пропонувати відкриття розташування файлу: Додає до "
            L"меню програми команду для відкриття розташування її файлу.\r\n\r\nПіктограма Параметрів: "
            L"Типово ввімкнено. Показує початкову кнопку Параметрів у лівому стовпці компактного меню Пуск. "
            L"Відкриває ті самі параметри Windows, що й Win+I.\r\n\r\nПРОВІДНИК\r\nІмерсивні контекстні меню "
            L"Windows 10 та приховування заголовків і піктограм вікон папок — окремі параметри в "
            L"налаштуваннях. Обидва зберігаються; приховування типово вимкнене.\r\n\r\nПриховувати файли й "
            L"папки, назви яких починаються з крапки: Назви, які починаються з крапки (наприклад .git), у "
            L"списках позначаються як приховані. Атрибути на диску не змінюються. Вибір зберігається і "
            L"спочатку ввімкнений. Після зміни оновіть папку; показ прихованих файлів і далі відкриває ці "
            L"елементи.\r\n\r\nЗАГАЛЬНІ\r\nВиберіть мову у налаштуваннях; вибір зберігається для наступного "
            L"запуску. Спочатку використовується мова інтерфейсу Windows або американська англійська. "
            L"Вбудована довідка працює без інтернету.\r\n\r\nЗапускати разом із Windows: Автоматично "
            L"запускає Pilox після входу до Windows.\r\n\r\nЗБЕРІГАТИ НАЛАШТУВАННЯ У ФОРМАТІ "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nЕкспорт зберігає копію налаштувань у "
            L"вибраному файлі XML. Імпорт завантажує та зберігає налаштування з файлу "
            L"XML.\r\n\r\nДОВІДКА\r\nF1 — Довідка.\r\n\r\nУ Довідці та Про програму Ctrl+F відкриває пошук, "
            L"F3 і Shift+F3 знаходять наступний і попередній збіг, а Ctrl+P відкриває друк. Windows 11 "
            L"використовує новий системний діалог друку. Закриття цих форм не закриває "
            L"Pilox.\r\n\r\nСУМІСНІСТЬ\r\nPilox призначено для Windows 8, Windows Server 2012 і новіших "
            L"систем. Деякі функції потребують Windows 11 x64. Непридатні для поточної системи параметри "
            L"сірі та недоступні."
        },
    }),
    DefineLanguage(LANG_RU, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox уже работает в области уведомлений." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Эта программа не поддерживает версию Windows, работающую на вашем компьютере."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Загрузка необходимых файлов…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заголовки Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Заголовки без темы" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заголовки Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заголовки Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Окна" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Панель задач" },
        LocalizedText{ TXT_START_TAB, L"Меню «Пуск»" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Проводник" },
        LocalizedText{ TXT_GENERAL_TAB, L"Общие" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Импортировать &XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Экспортировать X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Текстовый документ (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Файл не содержит корректных настроек Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Не удалось экспортировать настройки." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Предупреждать о несохранённых изменениях" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Сохранить изменения настроек перед закрытием?\r\n\r\nЕсли их не сохранить, все несохранённые "
            L"изменения будут потеряны."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Сохранять настройки в формате &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Запускать вместе с &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Печать не удалась." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Искать назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Конец строки" },
        LocalizedText{ TXT_FIND_FAILED, L"Поиск не удался." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Учитывать регистр" },
        LocalizedText{ TXT_FIND_NEXT, L"Найти далее" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст не найден." },
        LocalizedText{ TXT_FIND_REGEX, L"Регулярное выражение" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Недопустимое регулярное выражение.\r\n%s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Начало строки" },
        LocalizedText{ TXT_FIND_TITLE, L"Найти — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"Только слова целиком" },
        LocalizedText{ TXT_FIND_WHAT, L"Найти:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Настройка страницы не удалась." },
        LocalizedText{ TXT_REGEX_INVALID, L"Недопустимое регулярное выражение." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Недопустимая escape-последовательность." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Отсутствует или неожиданная квадратная скобка." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Отсутствует или неожиданная круглая скобка." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Недопустимое повторение." },
        LocalizedText{ TXT_REGEX_RANGE, L"Недопустимый диапазон символов." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Выражение слишком сложное." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анимировать стрелку скрытых значков" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab в стиле Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Иммерсивные контекстные меню Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Скрыть заголовок и значок Проводника" },
        LocalizedText{ TXT_COMPACT_START, L"Компактное меню Пуск" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Отключить плавную прокрутку" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Всегда показывать полосы прокрутки" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Значок Параметров" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Всегда предлагать открытие расположения файла" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Центр уведомлений" },
        LocalizedText{ TXT_SETTINGS, L"Настройки" },
        LocalizedText{ TXT_SAVE, L"Сохранить" },
        LocalizedText{ TXT_CANCEL, L"Отмена" },
        LocalizedText{ TXT_APPLY, L"Применить" },
        LocalizedText{ TXT_NATIVE_STYLES, L"Системный" },
        LocalizedText{ TXT_VISUAL_STYLES_GROUP, L"Вид окон" },
        LocalizedText{ TXT_HELP, L"Справка" },
        LocalizedText{ TXT_ABOUT, L"О программе" },
        LocalizedText{ TXT_CLOSE, L"Закрыть" },
        LocalizedText{ TXT_LANGUAGE, L"&Язык программы:" },
        LocalizedText{ TXT_ABOUT_VERSION_LABEL, L"Версия:" },
        LocalizedText{ TXT_ABOUT_PLATFORM_LABEL, L"Целевая платформа:" },
        LocalizedText{ TXT_ABOUT_WEBSITE_LABEL, L"Веб-сайт:" },
        LocalizedText{ TXT_HELP_WINDOW_TITLES, L"Pilox — Справка" },
        LocalizedText{ TXT_ABOUT_VISIT_TOOLTIP, L"Открыть веб-сайт %ls" },
        LocalizedText{ TXT_ABOUT_WEBSITE_FAILED, L"Не удаётся открыть сайт в браузере по умолчанию." },
        LocalizedText{ TXT_ABOUT_COPY_URL_FAILED, L"Не удалось скопировать URL в буфер обмена." },
        LocalizedText{ TXT_ABOUT_COPY_INFORMATION_FAILED,
            L"Не удалось скопировать сведения в буфер обмена."
        },
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Ресурс лицензии недоступен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Открыть в браузере по умолчанию" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копировать &адрес" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копировать &сведения" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативная настройка Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Прямые углы окон" },
        LocalizedText{ TXT_BASIC_THEME, L"Заголовки Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Скрывать файлы и папки, имена которых начинаются с точки" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактная панель задач" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Использовать регулятор громкости в стиле ретро" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Исходные углы окон" },
        LocalizedText{ TXT_RESTART_REQUIRED,
            L"Старые библиотеки Pilox всё ещё используются. Обновление завершится после перезапуска Windows."
        },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не удалось завершить операцию." },
        LocalizedText{ TXT_EXIT, L"Выход" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Русский" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ru-RU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ИСПОЛЬЗОВАНИЕ\r\nPilox работает в области уведомлений. Чтобы открыть меню, щёлкните его значок "
            L"правой кнопкой мыши.\r\n\r\nНастройки · Справка · О программе · "
            L"Выход\r\n\r\nНАСТРОЙКИ\r\n«Сохранить» сохраняет выбор и закрывает окно перед активацией. "
            L"«Применить» сохраняет выбор и оставляет окно открытым. Ошибки активации не удаляют сохранённый "
            L"выбор.\r\n\r\nОтмена: Отменяет ещё не применённые изменения.\r\n\r\nВыбранная вкладка и "
            L"состояние окон сохраняются в выбранном хранилище. Колесо над заголовками вкладок, которые не "
            L"помещаются, прокручивает их, не меняя выбранную вкладку.\r\n\r\nПри закрытии настроек с "
            L"несохранёнными изменениями предлагается сохранить их. Предупреждение включено по умолчанию; "
            L"его можно отключить на вкладке Общие.\r\n\r\nОКНА\r\nAlt+Tab в стиле Windows 10: Независимый "
            L"переключатель Alt+Tab с предпросмотром окон. Выключение восстанавливает предыдущий "
            L"переключатель.\r\n\r\nПрямые углы окон: Заменяет скруглённые углы окон прямыми.\r\n\r\nВИД "
            L"ОКОН\r\n1. Системный\r\n2. Заголовки без темы\r\n3. Заголовки Windows Basic\r\n4. Заголовки "
            L"Windows Standard\r\n5. Заголовки Windows Classic\r\n\r\n«Системный» восстанавливает системную "
            L"рамку. «Заголовки Windows Basic», «Заголовки Windows Standard» и «Заголовки Windows Classic» "
            L"изменяют только заголовки и рамки, но не внутренние элементы управления "
            L"окнами.\r\n\r\nЗаголовки без темы: Меняет только заголовки и рамки окон. Внутренние элементы "
            L"управления остаются без изменений.\r\n\r\nОкна папок Проводника остаются "
            L"исключёнными.\r\n\r\nПАНЕЛЬ ЗАДАЧ\r\nКомпактная панель задач: Делает панель задач Windows 11 "
            L"компактнее. Отключение или выход восстанавливает исходное расположение.\r\n\r\nИспользовать "
            L"регулятор громкости в стиле ретро: Отмечено: исходный регулятор громкости Windows 7. Не "
            L"отмечено: регулятор Windows 10. Требуется компактная панель задач.\r\n\r\nАнимировать стрелку "
            L"скрытых значков: При отключении стрелка скрытых значков остаётся неподвижной.\r\n\r\nОкно хода "
            L"выполнения отображается только при загрузке необходимых файлов после ручного запуска. При "
            L"повторном использовании сохранённых файлов окно не показывается.\r\n\r\nМЕНЮ "
            L"«ПУСК»\r\nПоказывает исходное меню Пуск Windows 10 независимо от панели задач. Отключение или "
            L"выход восстанавливает предыдущий режим. Требуется Windows 11 x64. В компактном меню Пуск "
            L"параметр «Отключить плавную прокрутку» отключает плавную прокрутку колёсиком мыши; оставьте "
            L"его неотмеченным для исходной прокрутки.\r\n\r\nВсегда показывать полосы прокрутки: Включено "
            L"по умолчанию. Нужные полосы прокрутки в компактном меню Пуск видны без наведения указателя. "
            L"Выключите, чтобы использовать настройку Windows. Применение изменения перезагружает меню "
            L"Пуск.\r\n\r\nВсегда предлагать открытие расположения файла: Добавляет в меню приложения "
            L"команду для открытия расположения его файла.\r\n\r\nЗначок Параметров: Включено по умолчанию. "
            L"Показывает исходную кнопку Параметров в левом столбце компактного меню Пуск. Открывает те же "
            L"параметры Windows, что и Win+I.\r\n\r\nПРОВОДНИК\r\nИммерсивные контекстные меню Windows 10 и "
            L"скрытие заголовков и значков окон папок — отдельные параметры в настройках. Оба сохраняются; "
            L"скрытие по умолчанию выключено.\r\n\r\nСкрывать файлы и папки, имена которых начинаются с "
            L"точки: Имена, начинающиеся с точки (например .git), в списках помечаются как скрытые. Атрибуты "
            L"на диске не меняются. Выбор сохраняется и изначально включен. После переключения обновите "
            L"папку; показ скрытых файлов по-прежнему открывает эти элементы.\r\n\r\nОБЩИЕ\r\nВыберите язык "
            L"в настройках; выбор сохраняется для следующего запуска. Изначально используется язык "
            L"интерфейса Windows или американский английский. Встроенная справка работает без "
            L"интернета.\r\n\r\nЗапускать вместе с Windows: Автоматически запускает Pilox после входа в "
            L"Windows.\r\n\r\nСОХРАНЯТЬ НАСТРОЙКИ В ФОРМАТЕ "
            L"XML\r\n%AppData%\\FortSoft\\Pilox\\settings.xml\r\n\r\nЭкспорт сохраняет копию настроек в "
            L"выбранном файле XML. Импорт загружает и сохраняет настройки из файла XML.\r\n\r\nСПРАВКА\r\nF1 "
            L"— Справка.\r\n\r\nВ Справке и О программе Ctrl+F открывает поиск, F3 и Shift+F3 находят "
            L"следующее и предыдущее совпадение, а Ctrl+P открывает печать. Windows 11 использует новый "
            L"системный диалог печати. Закрытие этих форм не закрывает Pilox.\r\n\r\nСОВМЕСТИМОСТЬ\r\nPilox "
            L"предназначен для Windows 8, Windows Server 2012 и более новых систем. Некоторым функциям нужна "
            L"Windows 11 x64. Неприменимые к текущей системе параметры отображаются серыми и недоступны."
        },
    }),
};

/// Builds the enum-indexed translation catalog at compile time.
constexpr std::array<LocalizedLanguage, LANG_COUNT> localizedLanguages =
    DefineLocalization(languageDefinitions);

/// Returns the compile-time checked translation for a valid language and named text key.
const wchar_t* GetLocalizedText(AppLanguage language, TextId id) {
    return localizedLanguages[language].texts[id];
}

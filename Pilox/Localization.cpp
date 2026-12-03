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
 * Last modified for version 1.1.0.0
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
            L"nabídku.\r\n\r\nNastavení · Nápověda · O programu · Konec\r\n\r\nNASTAVENÍ\r\nUložit:\r\nUloží "
            L"a použije nastavení a zavře okno.\r\n\r\nZrušit:\r\nZahodí změny, které ještě nebyly "
            L"použity.\r\n\r\nPoužít:\r\nUloží a použije nastavení a ponechá okno otevřené.\r\n\r\nSelhání "
            L"aktivace nemaže uložené volby.\r\n\r\nZvolená karta a stav oken se ukládají do vybraného "
            L"úložiště. Kolečko nad přetečenými záhlavími karet posouvá záhlaví bez změny vybrané "
            L"karty.\r\n\r\nOKNA\r\nAlt+Tab ve stylu Windows 10:\r\nSamostatný přepínač Alt+Tab ve stylu "
            L"Windows 10. Vypnutí obnoví předchozí přepínač.\r\n\r\nOstré rohy oken:\r\nZmění zaoblené rohy "
            L"oken na ostré.\r\n\r\nVZHLED OKEN\r\n1. Systémový\r\n2. Záhlaví bez motivu\r\n3. Záhlaví "
            L"Windows Basic\r\n4. Záhlaví Windows Standard\r\n5. Záhlaví Windows Classic\r\n\r\n„Systémový“ "
            L"obnoví systémový rám. „Záhlaví Windows Basic“, „Záhlaví Windows Standard“ a „Záhlaví Windows "
            L"Classic“ mění pouze záhlaví a rám, nikoli vnitřní ovládací prvky.\r\n\r\nZáhlaví bez "
            L"motivu:\r\nMění pouze záhlaví a rám okna. Vnitřní ovládací prvky zůstávají beze "
            L"změny.\r\n\r\nOkna složek Průzkumníka zůstávají vynechaná.\r\n\r\nHLAVNÍ PANEL\r\nKompaktní "
            L"hlavní panel:\r\nZmenší hlavní panel Windows 11. Vypnutí nebo ukončení obnoví původní "
            L"rozložení.\r\n\r\nPoužít retro ovladač hlasitosti:\r\nZaškrtnuto: původní ovladač hlasitosti "
            L"Windows 7. Nezaškrtnuto: ovladač Windows 10. Vyžaduje kompaktní hlavní panel.\r\n\r\nAnimovat "
            L"šipku skrytých ikon:\r\nVypnutí ponechá šipku skrytých ikon bez animace.\r\n\r\nPři prvním "
            L"použití může být nutné stáhnout potřebné soubory z internetu. Po ručním spuštění se při "
            L"stahování zobrazí průběh a odhad zbývajícího času. Při automatickém spuštění s Windows se okno "
            L"nezobrazuje.\r\n\r\nNABÍDKA START\r\nKompaktní nabídka Start:\r\nZobrazí původní nabídku "
            L"Windows 10 nezávisle na hlavním panelu. Vypnutí nebo Konec obnoví předchozí režim. Vyžaduje "
            L"Windows 11 x64.\r\n\r\nVypnout plynulé posouvání:\r\nV kompaktní nabídce Start volba „Vypnout "
            L"plynulé posouvání“ vypíná plynulé rolování kolečkem; nezaškrtnutá zachová původní "
            L"rolování.\r\n\r\nVždy zobrazovat posuvníky:\r\nVýchozí stav je zapnuto. V kompaktní nabídce "
            L"Start zůstávají potřebné posuvníky viditelné bez najíždění myší. Po vypnutí se řídí nastavením "
            L"Windows. Použití této změny znovu načte nabídku Start.\r\n\r\nVždy nabízet otevření umístění "
            L"souboru:\r\nPřidá do nabídky aplikace příkaz pro otevření umístění jejího souboru.\r\n\r\nIkona"
            L" Nastavení:\r\nVe výchozím stavu zapnuto. Zobrazuje původní tlačítko Nastavení v levém sloupci "
            L"kompaktní nabídky Start. Otevře stejné systémové Nastavení jako "
            L"Win+I.\r\n\r\nPRŮZKUMNÍK\r\nPohlcující kontextové menu Windows 10:\r\nPoužije pro soubory a "
            L"složky kontextové nabídky ve stylu Windows 10.\r\n\r\nSkrýt soubory a složky začínající "
            L"tečkou:\r\nNázvy začínající tečkou (např. .git) se ve výpisech hlásí jako skryté. Atributy na "
            L"disku se nemění. Volba se ukládá a je zpočátku zapnutá. Po přepnutí obnovte pohled složky; "
            L"zobrazení skrytých souborů je dál zpřístupní.\r\n\r\nSkrýt titulek a ikonu "
            L"Průzkumníka:\r\nSkryje titulek a ikonu v záhlaví oken složek "
            L"Průzkumníka.\r\n\r\nOBECNÉ\r\nJazyk aplikace:\r\nJazyk vyberete v Nastavení; volba se ukládá "
            L"pro příští spuštění. Poprvé se použije jazyk rozhraní Windows, případně americká angličtina. "
            L"Nápověda je součástí programu a funguje bez připojení k internetu.\r\n\r\nNastavení ukládat do "
            L"XML:\r\nPři zapnuté volbě se nastavení a polohy oken ukládají do "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Při vypnuté volbě se ukládají do registru "
            L"Windows.\r\n\r\nSpouštět s Windows:\r\nSpustí Pilox automaticky po přihlášení do Windows. Po "
            L"přesunutí programu do jiné složky je třeba automatické spouštění znovu "
            L"zapnout.\r\n\r\nUpozornit na neuložené změny:\r\nPři zavírání nastavení s neuloženými změnami "
            L"se zobrazí dotaz, zda změny uložit. Upozornění je ve výchozím stavu zapnuté a lze ho vypnout na"
            L" kartě Obecné.\r\n\r\nImportovat XML… / Exportovat XML…:\r\nExport nejprve uloží a použije "
            L"aktuální volby a poté uloží jejich kopii do zvoleného souboru XML. Import nahradí uložené volby"
            L" nastavením ze souboru XML a ihned je použije.\r\n\r\nNÁPOVĚDA\r\nF1 — Nápověda.\r\n\r\nV "
            L"nápovědě a O programu otevře Ctrl+F hledání, F3 a Shift+F3 hledají další a předchozí shodu a "
            L"Ctrl+P otevře tisk. Zavření těchto formulářů neukončí Pilox.\r\n\r\nHledá v textu právě "
            L"otevřené nápovědy nebo okna O programu. Lze rozlišovat velikost písmen, hledat celá slova, "
            L"omezit shodu na začátek či konec řádku, použít regulární výraz a hledat zpětně.\r\n\r\nHledání "
            L"si během aktuálního spuštění pamatuje až 30 výrazů včetně voleb "
            L"hledání.\r\n\r\nKOMPATIBILITA\r\nPilox je určen pro Windows 8, Windows Server 2012 a novější. "
            L"Některé funkce vyžadují Windows 11 x64. Volby nepoužitelné v daném systému jsou zašedlé a "
            L"neaktivní."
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
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave:\r\nSaves and applies the "
            L"settings and closes the window.\r\n\r\nCancel:\r\nDiscards changes that have not been "
            L"applied.\r\n\r\nApply:\r\nSaves and applies the settings and keeps the window "
            L"open.\r\n\r\nActivation failures do not discard saved choices.\r\n\r\nThe selected tab and "
            L"window state are saved in the chosen storage. The wheel over overflowing tab headers scrolls "
            L"the headers without changing the selected tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the style of "
            L"Windows 10:\r\nIndependent Alt+Tab in the style of Windows 10. Disabling restores the previous "
            L"switcher.\r\n\r\nSharp window corners:\r\nChanges rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars:\r\nChanges only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar:\r\nMakes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume "
            L"control:\r\nChecked: the original Windows 7 volume control. Unchecked: the Windows 10 control. "
            L"Requires the compact taskbar.\r\n\r\nAnimate the hidden icons arrow:\r\nDisabling this leaves "
            L"the hidden icons arrow stationary.\r\n\r\nRequired files may need to be downloaded from the "
            L"internet on first use. A manual launch shows download progress and the estimated time "
            L"remaining. The window stays hidden when Pilox starts automatically with Windows.\r\n\r\nSTART "
            L"MENU\r\nCompact Start menu:\r\nDisplays the original Windows 10 Start menu independently of the"
            L" taskbar. Disabling it or exiting restores the previous mode. Requires Windows 11 "
            L"x64.\r\n\r\nDisable smooth scrolling:\r\nIn Compact Start, “Disable smooth scrolling” disables "
            L"smooth scrolling with the mouse wheel; leave it unchecked to keep the original scrolling "
            L"behavior.\r\n\r\nAlways show scrollbars:\r\nEnabled by default. Scrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file location:\r\nAdds a "
            L"command to an application’s menu to open its file location.\r\n\r\nSettings icon:\r\nEnabled by"
            L" default. Shows the native Settings button in the left rail of Compact Start. It opens the same"
            L" Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context menus:\r\nUses "
            L"Windows 10-style context menus for files and folders.\r\n\r\nHide files and folders starting "
            L"with a dot:\r\nNames starting with a dot (such as .git) are reported as hidden in directory "
            L"listings. Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh "
            L"the folder after toggling; showing hidden files still reveals these items.\r\n\r\nHide Explorer"
            L" title and icon:\r\nHides the title and icon in the title bars of Explorer folder "
            L"windows.\r\n\r\nGENERAL\r\nApplication language:\r\nChoose a language in Settings; your "
            L"selection is saved for the next launch. The initial language follows the Windows interface, "
            L"falling back to US English. Help is embedded in the application and works offline.\r\n\r\nSave "
            L"settings to XML:\r\nWhen enabled, settings and window positions are saved to "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Otherwise, they are saved in the Windows "
            L"registry.\r\n\r\nStart with Windows:\r\nStarts Pilox automatically when you sign in to Windows."
            L" After moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about "
            L"unsaved changes:\r\nClosing Settings with unsaved changes asks whether to save them. This "
            L"warning is enabled by default and can be turned off on the General tab.\r\n\r\nImport XML… / "
            L"Export XML…:\r\nExport first saves and applies the current choices, then saves a copy to the "
            L"selected XML file. Import replaces the saved choices with settings from an XML file and applies"
            L" them immediately.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 "
            L"and Shift+F3 find the next and previous match, and Ctrl+P opens printing. Closing these forms "
            L"leaves Pilox running.\r\n\r\nSearches the text in the current Help or About window. You can "
            L"match case or whole words, limit matches to the beginning or end of a line, use a regular "
            L"expression, and search backward.\r\n\r\nFind remembers up to 30 expressions and their search "
            L"options for the current session.\r\n\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, "
            L"Windows Server 2012 and later. Some features require Windows 11 x64. Options that do not apply "
            L"to the current system are grayed out and unavailable."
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
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave:\r\nSaves and applies the "
            L"settings and closes the window.\r\n\r\nCancel:\r\nDiscards changes that have not been "
            L"applied.\r\n\r\nApply:\r\nSaves and applies the settings and keeps the window "
            L"open.\r\n\r\nActivation failures do not discard saved choices.\r\n\r\nThe selected tab and "
            L"window state are saved in the chosen storage. The wheel over overflowing tab headers scrolls "
            L"the headers without changing the selected tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the style of "
            L"Windows 10:\r\nIndependent Alt+Tab in the style of Windows 10. Disabling restores the previous "
            L"switcher.\r\n\r\nSharp window corners:\r\nChanges rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars:\r\nChanges only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar:\r\nMakes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume "
            L"control:\r\nChecked: the original Windows 7 volume control. Unchecked: the Windows 10 control. "
            L"Requires the compact taskbar.\r\n\r\nAnimate the hidden icons arrow:\r\nDisabling this leaves "
            L"the hidden icons arrow stationary.\r\n\r\nRequired files may need to be downloaded from the "
            L"internet on first use. A manual launch shows download progress and the estimated time "
            L"remaining. The window stays hidden when Pilox starts automatically with Windows.\r\n\r\nSTART "
            L"MENU\r\nCompact Start menu:\r\nDisplays the original Windows 10 Start menu independently of the"
            L" taskbar. Disabling it or exiting restores the previous mode. Requires Windows 11 "
            L"x64.\r\n\r\nDisable smooth scrolling:\r\nIn Compact Start, “Disable smooth scrolling” disables "
            L"smooth scrolling with the mouse wheel; leave it unchecked to keep the original scrolling "
            L"behavior.\r\n\r\nAlways show scrollbars:\r\nEnabled by default. Scrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file location:\r\nAdds a "
            L"command to an application’s menu to open its file location.\r\n\r\nSettings icon:\r\nEnabled by"
            L" default. Shows the native Settings button in the left rail of Compact Start. It opens the same"
            L" Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context menus:\r\nUses "
            L"Windows 10-style context menus for files and folders.\r\n\r\nHide files and folders starting "
            L"with a dot:\r\nNames starting with a dot (such as .git) are reported as hidden in directory "
            L"listings. Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh "
            L"the folder after toggling; showing hidden files still reveals these items.\r\n\r\nHide Explorer"
            L" title and icon:\r\nHides the title and icon in the title bars of Explorer folder "
            L"windows.\r\n\r\nGENERAL\r\nApplication language:\r\nChoose a language in Settings; your "
            L"selection is saved for the next launch. The initial language follows the Windows interface, "
            L"falling back to US English. Help is embedded in the application and works offline.\r\n\r\nSave "
            L"settings to XML:\r\nWhen enabled, settings and window positions are saved to "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Otherwise, they are saved in the Windows "
            L"registry.\r\n\r\nStart with Windows:\r\nStarts Pilox automatically when you sign in to Windows."
            L" After moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about "
            L"unsaved changes:\r\nClosing Settings with unsaved changes asks whether to save them. This "
            L"warning is enabled by default and can be turned off on the General tab.\r\n\r\nImport XML… / "
            L"Export XML…:\r\nExport first saves and applies the current choices, then saves a copy to the "
            L"selected XML file. Import replaces the saved choices with settings from an XML file and applies"
            L" them immediately.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 "
            L"and Shift+F3 find the next and previous match, and Ctrl+P opens printing. Closing these forms "
            L"leaves Pilox running.\r\n\r\nSearches the text in the current Help or About window. You can "
            L"match case or whole words, limit matches to the beginning or end of a line, use a regular "
            L"expression, and search backward.\r\n\r\nFind remembers up to 30 expressions and their search "
            L"options for the current session.\r\n\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, "
            L"Windows Server 2012 and later. Some features require Windows 11 x64. Options that do not apply "
            L"to the current system are greyed out and unavailable."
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
            L"menu.\r\n\r\nSettings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave:\r\nSaves and applies the "
            L"settings and closes the window.\r\n\r\nCancel:\r\nDiscards changes that have not been "
            L"applied.\r\n\r\nApply:\r\nSaves and applies the settings and keeps the window "
            L"open.\r\n\r\nActivation failures do not discard saved choices.\r\n\r\nThe selected tab and "
            L"window state are saved in the chosen storage. The wheel over overflowing tab headers scrolls "
            L"the headers without changing the selected tab.\r\n\r\nWINDOWS\r\nAlt+Tab in the style of "
            L"Windows 10:\r\nIndependent Alt+Tab in the style of Windows 10. Disabling restores the previous "
            L"switcher.\r\n\r\nSharp window corners:\r\nChanges rounded window corners to sharp "
            L"corners.\r\n\r\nWINDOW APPEARANCE\r\n1. System default\r\n2. Unthemed title bars\r\n3. Windows "
            L"Basic title bars\r\n4. Windows Standard title bars\r\n5. Windows Classic title "
            L"bars\r\n\r\nSystem default restores the system frame. Windows Basic title bars, Windows "
            L"Standard title bars, and Windows Classic title bars change only title bars and frames, leaving "
            L"client controls unchanged.\r\n\r\nUnthemed title bars:\r\nChanges only title bars and window "
            L"frames. Client controls remain unchanged.\r\n\r\nExplorer folder windows remain "
            L"excluded.\r\n\r\nTASKBAR\r\nCompact taskbar:\r\nMakes the Windows 11 taskbar more compact. "
            L"Disabling or exiting restores the original layout.\r\n\r\nUse the old-school volume "
            L"control:\r\nChecked: the original Windows 7 volume control. Unchecked: the Windows 10 control. "
            L"Requires the compact taskbar.\r\n\r\nAnimate the hidden icons arrow:\r\nDisabling this leaves "
            L"the hidden icons arrow stationary.\r\n\r\nRequired files may need to be downloaded from the "
            L"internet on first use. A manual launch shows download progress and the estimated time "
            L"remaining. The window stays hidden when Pilox starts automatically with Windows.\r\n\r\nSTART "
            L"MENU\r\nCompact Start menu:\r\nDisplays the original Windows 10 Start menu independently of the"
            L" taskbar. Disabling it or exiting restores the previous mode. Requires Windows 11 "
            L"x64.\r\n\r\nDisable smooth scrolling:\r\nIn Compact Start, “Disable smooth scrolling” disables "
            L"smooth scrolling with the mouse wheel; leave it unchecked to keep the original scrolling "
            L"behavior.\r\n\r\nAlways show scrollbars:\r\nEnabled by default. Scrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting. Applying this change reloads Start.\r\n\r\nAlways offer Open file location:\r\nAdds a "
            L"command to an application’s menu to open its file location.\r\n\r\nSettings icon:\r\nEnabled by"
            L" default. Shows the native Settings button in the left rail of Compact Start. It opens the same"
            L" Windows Settings as Win+I.\r\n\r\nEXPLORER\r\nWindows 10 immersive context menus:\r\nUses "
            L"Windows 10-style context menus for files and folders.\r\n\r\nHide files and folders starting "
            L"with a dot:\r\nNames starting with a dot (such as .git) are reported as hidden in directory "
            L"listings. Attributes on disk are unchanged. The choice is saved and initially enabled. Refresh "
            L"the folder after toggling; showing hidden files still reveals these items.\r\n\r\nHide Explorer"
            L" title and icon:\r\nHides the title and icon in the title bars of Explorer folder "
            L"windows.\r\n\r\nGENERAL\r\nApplication language:\r\nChoose a language in Settings; your "
            L"selection is saved for the next launch. The initial language follows the Windows interface, "
            L"falling back to US English. Help is embedded in the application and works offline.\r\n\r\nSave "
            L"settings to XML:\r\nWhen enabled, settings and window positions are saved to "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Otherwise, they are saved in the Windows "
            L"registry.\r\n\r\nStart with Windows:\r\nStarts Pilox automatically when you sign in to Windows."
            L" After moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about "
            L"unsaved changes:\r\nClosing Settings with unsaved changes asks whether to save them. This "
            L"warning is enabled by default and can be turned off on the General tab.\r\n\r\nImport XML… / "
            L"Export XML…:\r\nExport first saves and applies the current choices, then saves a copy to the "
            L"selected XML file. Import replaces the saved choices with settings from an XML file and applies"
            L" them immediately.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help and About, Ctrl+F opens Find, F3 "
            L"and Shift+F3 find the next and previous match, and Ctrl+P opens printing. Closing these forms "
            L"leaves Pilox running.\r\n\r\nSearches the text in the current Help or About window. You can "
            L"match case or whole words, limit matches to the beginning or end of a line, use a regular "
            L"expression, and search backward.\r\n\r\nFind remembers up to 30 expressions and their search "
            L"options for the current session.\r\n\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, "
            L"Windows Server 2012 and later. Some features require Windows 11 x64. Options that do not apply "
            L"to the current system are greyed out and unavailable."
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
            L"Menü.\r\n\r\nEinstellungen · Hilfe · Info · "
            L"Beenden\r\n\r\nEINSTELLUNGEN\r\nSpeichern:\r\nSpeichert und übernimmt die Einstellungen und "
            L"schließt das Fenster.\r\n\r\nAbbrechen:\r\nVerwirft noch nicht angewendete "
            L"Änderungen.\r\n\r\nÜbernehmen:\r\nSpeichert und übernimmt die Einstellungen und lässt das "
            L"Fenster geöffnet.\r\n\r\nAktivierungsfehler löschen keine gespeicherte Auswahl.\r\n\r\nDie "
            L"gewählte Registerkarte und der Fensterzustand werden im gewählten Speicher gespeichert. Das "
            L"Mausrad über überlaufenden Registerköpfen verschiebt die Köpfe, ohne die gewählte Registerkarte"
            L" zu ändern.\r\n\r\nFENSTER\r\nAlt+Tab im Stil von Windows 10:\r\nUnabhängiger "
            L"Alt+Tab-Fensterwechsler mit Vorschauen. Ausschalten stellt den vorherigen Fensterwechsler "
            L"wieder her.\r\n\r\nEckige Fenster:\r\nErsetzt abgerundete Fensterecken durch "
            L"eckige.\r\n\r\nFENSTERDARSTELLUNG\r\n1. Systemstandard\r\n2. Titelleisten ohne Design\r\n3. "
            L"Windows-Basic-Titelleisten\r\n4. Windows Standard-Titelleisten\r\n5. Windows "
            L"Classic-Titelleisten\r\n\r\n„Systemstandard“ stellt den Systemrahmen wieder her. "
            L"„Windows-Basic-Titelleisten“, „Windows Standard-Titelleisten“ und „Windows "
            L"Classic-Titelleisten“ ändern nur Titelleisten und Rahmen, nicht die Steuerelemente im "
            L"Fenster.\r\n\r\nTitelleisten ohne Design:\r\nÄndert nur Titelleisten und Fensterrahmen. Die "
            L"Steuerelemente im Fenster bleiben unverändert.\r\n\r\nExplorer-Ordnerfenster bleiben "
            L"ausgenommen.\r\n\r\nTASKLEISTE\r\nKompakte Taskleiste:\r\nMacht die Taskleiste von Windows 11 "
            L"kompakter. Ausschalten oder Beenden stellt das ursprüngliche Layout wieder "
            L"her.\r\n\r\nRetro-Lautstärkeregelung verwenden:\r\nAktiviert: ursprünglicher Lautstärkeregler "
            L"von Windows 7. Deaktiviert: Regler von Windows 10. Erfordert die kompakte "
            L"Taskleiste.\r\n\r\nPfeil für ausgeblendete Symbole animieren:\r\nOhne diese Option bleibt der "
            L"Pfeil für ausgeblendete Symbole unbewegt.\r\n\r\nBei der ersten Verwendung müssen "
            L"gegebenenfalls benötigte Dateien aus dem Internet heruntergeladen werden. Nach einem manuellen "
            L"Start werden Downloadfortschritt und geschätzte Restzeit angezeigt. Beim automatischen Start "
            L"mit Windows bleibt das Fenster verborgen.\r\n\r\nSTARTMENÜ\r\nKompaktes Startmenü:\r\nZeigt das"
            L" ursprüngliche Startmenü von Windows 10 unabhängig von der Taskleiste an. Beim Ausschalten oder"
            L" Beenden wird der vorherige Modus wiederhergestellt. Erfordert Windows 11 x64.\r\n\r\nFlüssiges"
            L" Scrollen deaktivieren:\r\nIm kompakten Startmenü schaltet „Flüssiges Scrollen deaktivieren“ "
            L"das flüssige Scrollen mit dem Mausrad aus; ohne Häkchen bleibt das ursprüngliche "
            L"Scrollverhalten erhalten.\r\n\r\nBildlaufleisten immer anzeigen:\r\nStandardmäßig "
            L"eingeschaltet. In der kompakten Startansicht bleiben benötigte Bildlaufleisten ohne "
            L"Mausbewegung sichtbar. Ausgeschaltet gilt die Windows-Einstellung. Beim Anwenden dieser "
            L"Änderung wird Start neu geladen.\r\n\r\nDateispeicherort öffnen immer anbieten:\r\nFügt dem "
            L"Anwendungsmenü einen Befehl zum Öffnen des Dateispeicherorts "
            L"hinzu.\r\n\r\nEinstellungssymbol:\r\nStandardmäßig eingeschaltet. Zeigt die ursprüngliche "
            L"Schaltfläche Einstellungen in der linken Leiste des kompakten Startmenüs. Sie öffnet dieselben "
            L"Windows-Einstellungen wie Win+I.\r\n\r\nEXPLORER\r\nImmersive "
            L"Windows-10-Kontextmenüs:\r\nVerwendet Kontextmenüs im Stil von Windows 10 für Dateien und "
            L"Ordner.\r\n\r\nDateien und Ordner mit führendem Punkt ausblenden:\r\nNamen mit führendem Punkt "
            L"(z. B. .git) werden in Verzeichnislisten als versteckt gemeldet. Attribute auf dem Datenträger "
            L"bleiben unverändert. Die Auswahl wird gespeichert und ist anfangs aktiviert. Aktualisieren Sie "
            L"danach den Ordner; die Anzeige versteckter Dateien macht die Einträge wieder "
            L"sichtbar.\r\n\r\nExplorer-Titel und -Symbol ausblenden:\r\nBlendet Titel und Symbol in den "
            L"Titelleisten der Explorer-Ordnerfenster aus.\r\n\r\nALLGEMEIN\r\nAnwendungssprache:\r\nWählen "
            L"Sie die Sprache in den Einstellungen; die Auswahl wird für den nächsten Start gespeichert. "
            L"Anfangs gilt die Sprache der Windows-Oberfläche, ersatzweise US-Englisch. Die eingebettete "
            L"Hilfe funktioniert ohne Internetverbindung.\r\n\r\nEinstellungen in XML speichern:\r\nBei "
            L"aktivierter Option werden Einstellungen und Fensterpositionen in "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml gespeichert. Andernfalls werden sie in der "
            L"Windows-Registrierung gespeichert.\r\n\r\nMit Windows starten:\r\nStartet Pilox automatisch bei"
            L" der Anmeldung bei Windows. Aktivieren Sie den automatischen Start erneut, wenn Sie das "
            L"Programm in einen anderen Ordner verschieben.\r\n\r\nVor ungespeicherten Änderungen "
            L"warnen:\r\nBeim Schließen der Einstellungen mit ungespeicherten Änderungen wird gefragt, ob sie"
            L" gespeichert werden sollen. Die Warnung ist standardmäßig aktiviert und kann auf der "
            L"Registerkarte Allgemein deaktiviert werden.\r\n\r\nXML importieren… / XML exportieren…:\r\nDer "
            L"Export speichert und übernimmt zunächst die aktuelle Auswahl und sichert dann eine Kopie in der"
            L" gewählten XML-Datei. Der Import ersetzt die gespeicherte Auswahl durch Einstellungen aus einer"
            L" XML-Datei und übernimmt sie sofort.\r\n\r\nHILFE\r\nF1 — Hilfe.\r\n\r\nIn Hilfe und Info "
            L"öffnet Strg+F die Suche, F3 und Umschalt+F3 suchen den nächsten und vorherigen Treffer, Strg+P "
            L"öffnet den Druckdialog. Beim Schließen dieser Fenster läuft Pilox weiter.\r\n\r\nDurchsucht den"
            L" Text im aktuellen Hilfe- oder Infofenster. Sie können Groß-/Kleinschreibung oder ganze Wörter "
            L"beachten, Treffer auf Zeilenanfang oder -ende beschränken, reguläre Ausdrücke verwenden und "
            L"rückwärts suchen.\r\n\r\nDie Suche merkt sich für die aktuelle Sitzung bis zu 30 Suchausdrücke "
            L"und deren Suchoptionen.\r\n\r\nKOMPATIBILITÄT\r\nPilox ist für Windows 8, Windows Server 2012 "
            L"und neuer vorgesehen. Einige Funktionen erfordern Windows 11 x64. Auf dem jeweiligen System "
            L"nicht anwendbare Optionen sind ausgegraut und nicht verfügbar."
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
            L"le menu.\r\n\r\nParamètres · Aide · À propos · Quitter\r\n\r\nPARAMÈTRES\r\nEnregistrer "
            L":\r\nEnregistre et applique les paramètres, puis ferme la fenêtre.\r\n\r\nAnnuler "
            L":\r\nAbandonne les modifications qui n’ont pas encore été appliquées.\r\n\r\nAppliquer "
            L":\r\nEnregistre et applique les paramètres sans fermer la fenêtre.\r\n\r\nUn échec d’activation"
            L" n’efface pas les choix enregistrés.\r\n\r\nL’onglet sélectionné et l’état des fenêtres sont "
            L"enregistrés dans le stockage choisi. La molette sur les en-têtes d’onglets qui débordent les "
            L"fait défiler sans changer l’onglet sélectionné.\r\n\r\nFENÊTRES\r\nAlt+Tab dans le style de "
            L"Windows 10 :\r\nSélecteur Alt+Tab indépendant avec aperçus des fenêtres. La désactivation "
            L"rétablit le sélecteur précédent.\r\n\r\nCoins de fenêtre carrés :\r\nRemplace les coins "
            L"arrondis des fenêtres par des coins carrés.\r\n\r\nAPPARENCE DES FENÊTRES\r\n1. Système\r\n2. "
            L"Barres de titre sans thème\r\n3. Barres de titre Windows Basic\r\n4. Barres de titre Windows "
            L"Standard\r\n5. Barres de titre Windows Classic\r\n\r\n« Système » rétablit le cadre du système."
            L" « Barres de titre Windows Basic », « Barres de titre Windows Standard » et « Barres de titre "
            L"Windows Classic » modifient uniquement les barres de titre et les cadres, sans modifier les "
            L"contrôles internes.\r\n\r\nBarres de titre sans thème :\r\nModifie uniquement les barres de "
            L"titre et les cadres des fenêtres. Les contrôles internes restent inchangés.\r\n\r\nLes fenêtres"
            L" de dossiers de l’Explorateur restent exclues.\r\n\r\nBARRE DES TÂCHES\r\nBarre des tâches "
            L"compacte :\r\nRend la barre des tâches de Windows 11 plus compacte. La désactivation ou la "
            L"fermeture rétablit la disposition initiale.\r\n\r\nUtiliser le réglage de volume rétro "
            L":\r\nCoché : contrôle du volume d’origine de Windows 7. Décoché : contrôle de Windows 10. "
            L"Nécessite la barre des tâches compacte.\r\n\r\nAnimer la flèche des icônes masquées :\r\nLa "
            L"désactivation laisse immobile la flèche des icônes masquées.\r\n\r\nLors de la première "
            L"utilisation, des fichiers nécessaires peuvent devoir être téléchargés depuis Internet. Après un"
            L" lancement manuel, la progression et le temps restant estimé sont affichés. La fenêtre reste "
            L"masquée au démarrage automatique avec Windows.\r\n\r\nMENU DÉMARRER\r\nMenu Démarrer compact "
            L":\r\nAffiche le menu Démarrer original de Windows 10 indépendamment de la barre des tâches. La "
            L"désactivation ou la fermeture restaure le mode précédent. Nécessite Windows 11 "
            L"x64.\r\n\r\nDésactiver le défilement fluide :\r\nDans le menu Démarrer compact, « Désactiver le"
            L" défilement fluide » désactive le défilement fluide à la molette ; laissez cette case décochée "
            L"pour conserver le défilement d’origine.\r\n\r\nToujours afficher les barres de défilement "
            L":\r\nActivé par défaut. Dans le menu Démarrer compact, les barres de défilement nécessaires "
            L"restent visibles sans survol. Désactivez cette option pour suivre le réglage de Windows. Son "
            L"application recharge Démarrer.\r\n\r\nToujours proposer l’ouverture de l’emplacement du fichier"
            L" :\r\nAjoute au menu d’une application une commande permettant d’ouvrir l’emplacement de son "
            L"fichier.\r\n\r\nIcône Paramètres :\r\nActivé par défaut. Affiche le bouton Paramètres d’origine"
            L" dans la colonne gauche du menu Démarrer compact. Il ouvre les mêmes paramètres Windows que "
            L"Win+I.\r\n\r\nEXPLORATEUR\r\nMenus contextuels immersifs de Windows 10 :\r\nUtilise des menus "
            L"contextuels de style Windows 10 pour les fichiers et les dossiers.\r\n\r\nMasquer les fichiers "
            L"et dossiers commençant par un point :\r\nLes noms commençant par un point (comme .git) sont "
            L"signalés comme masqués dans les listes. Les attributs sur le disque restent inchangés. Le choix"
            L" est enregistré et activé initialement. Actualisez le dossier après modification ; afficher les"
            L" fichiers masqués révèle toujours ces éléments.\r\n\r\nMasquer le titre et l’icône de "
            L"l’Explorateur :\r\nMasque le titre et l’icône dans les barres de titre des fenêtres de dossiers"
            L" de l’Explorateur.\r\n\r\nGÉNÉRAL\r\nLangue de l’application :\r\nChoisissez la langue dans les"
            L" paramètres ; votre choix sera conservé. La langue initiale suit l’interface Windows, avec "
            L"l’anglais américain en secours. L’aide intégrée fonctionne hors connexion.\r\n\r\nEnregistrer "
            L"les paramètres au format XML :\r\nSi cette option est activée, les paramètres et la position "
            L"des fenêtres sont enregistrés dans %AppData%\\FortSoft\\Pilox\\settings.xml. Sinon, ils sont "
            L"enregistrés dans le registre Windows.\r\n\r\nDémarrer avec Windows :\r\nLance Pilox "
            L"automatiquement à l’ouverture de session Windows. Après avoir déplacé le programme dans un "
            L"autre dossier, réactivez le démarrage automatique.\r\n\r\nAvertir en cas de modifications non "
            L"enregistrées :\r\nLa fermeture des paramètres avec des modifications non enregistrées demande "
            L"de les enregistrer. Cet avertissement est activé par défaut et peut être désactivé dans "
            L"l’onglet Général.\r\n\r\nImporter XML… / Exporter XML… :\r\nL’exportation enregistre et "
            L"applique d’abord les choix actuels, puis en sauvegarde une copie dans le fichier XML choisi. "
            L"L’importation remplace les choix enregistrés par les paramètres d’un fichier XML et les "
            L"applique immédiatement.\r\n\r\nAIDE\r\nF1 — Aide.\r\n\r\nDans Aide et À propos, Ctrl+F ouvre la"
            L" recherche, F3 et Maj+F3 recherchent les occurrences suivante et précédente, et Ctrl+P ouvre "
            L"l’impression. Fermer ces fenêtres laisse Pilox en cours d’exécution.\r\n\r\nRecherche dans le "
            L"texte de la fenêtre Aide ou À propos active. Vous pouvez respecter la casse, rechercher des "
            L"mots entiers, limiter les résultats au début ou à la fin d’une ligne, utiliser une expression "
            L"régulière et rechercher vers l’arrière.\r\n\r\nLa recherche mémorise jusqu’à 30 expressions et "
            L"leurs options pour la session en cours.\r\n\r\nCOMPATIBILITÉ\r\nPilox est conçu pour Windows 8,"
            L" Windows Server 2012 et les versions ultérieures. Certaines fonctions nécessitent Windows 11 "
            L"x64. Les options inapplicables au système sont grisées et indisponibles."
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
            L"Salir\r\n\r\nCONFIGURACIÓN\r\nGuardar:\r\nGuarda y aplica la configuración y cierra la "
            L"ventana.\r\n\r\nCancelar:\r\nDescarta los cambios que aún no se han "
            L"aplicado.\r\n\r\nAplicar:\r\nGuarda y aplica la configuración y mantiene la ventana "
            L"abierta.\r\n\r\nLos errores de activación no borran las opciones guardadas.\r\n\r\nLa pestaña "
            L"seleccionada y el estado de las ventanas se guardan en el almacenamiento elegido. La rueda "
            L"sobre los encabezados de pestañas desbordados los desplaza sin cambiar la pestaña "
            L"seleccionada.\r\n\r\nVENTANAS\r\nAlt+Tab al estilo de Windows 10:\r\nSelector Alt+Tab "
            L"independiente con vistas previas. Al desactivarlo se restaura el selector "
            L"anterior.\r\n\r\nEsquinas de ventana cuadradas:\r\nCambia las esquinas redondeadas de las "
            L"ventanas por esquinas cuadradas.\r\n\r\nAPARIENCIA DE LAS VENTANAS\r\n1. Sistema\r\n2. Barras "
            L"de título sin tema\r\n3. Títulos de Windows Basic\r\n4. Títulos de Windows Standard\r\n5. "
            L"Títulos de Windows Classic\r\n\r\n«Sistema» restaura el marco del sistema. «Títulos de Windows "
            L"Basic», «Títulos de Windows Standard» y «Títulos de Windows Classic» solo cambian las barras de"
            L" título y los marcos, sin modificar los controles internos.\r\n\r\nBarras de título sin "
            L"tema:\r\nCambia solo las barras de título y los marcos de las ventanas. Los controles internos "
            L"no cambian.\r\n\r\nLas ventanas de carpetas del Explorador siguen excluidas.\r\n\r\nBARRA DE "
            L"TAREAS\r\nBarra de tareas compacta:\r\nHace más compacta la barra de tareas de Windows 11. Al "
            L"desactivar o salir se restaura la distribución original.\r\n\r\nUsar el control de volumen "
            L"retro:\r\nMarcado: control de volumen original de Windows 7. Desmarcado: control de Windows 10."
            L" Requiere la barra de tareas compacta.\r\n\r\nAnimar la flecha de iconos ocultos:\r\nAl "
            L"desactivarla, la flecha de iconos ocultos permanece inmóvil.\r\n\r\nEn el primer uso puede ser "
            L"necesario descargar archivos de Internet. Tras un inicio manual se muestran el progreso y el "
            L"tiempo restante estimado. La ventana permanece oculta al iniciarse automáticamente con "
            L"Windows.\r\n\r\nMENÚ INICIO\r\nMenú Inicio compacto:\r\nMuestra el menú Inicio original de "
            L"Windows 10 independientemente de la barra de tareas. Al desactivarlo o salir se restaura el "
            L"modo anterior. Requiere Windows 11 x64.\r\n\r\nDesactivar el desplazamiento suave:\r\nEn el "
            L"menú Inicio compacto, «Desactivar el desplazamiento suave» desactiva el desplazamiento suave "
            L"con la rueda; deje la casilla sin marcar para conservar el desplazamiento "
            L"original.\r\n\r\nMostrar siempre las barras de desplazamiento:\r\nActivado de forma "
            L"predeterminada. En Inicio compacto, las barras necesarias permanecen visibles sin pasar el "
            L"puntero. Desactívelo para seguir el ajuste de Windows. Aplicar este cambio vuelve a cargar "
            L"Inicio.\r\n\r\nOfrecer siempre abrir la ubicación del archivo:\r\nAñade al menú de una "
            L"aplicación un comando para abrir la ubicación de su archivo.\r\n\r\nIcono de "
            L"Configuración:\r\nActivado de forma predeterminada. Muestra el botón original de Configuración "
            L"en la columna izquierda de Inicio compacto. Abre la misma Configuración de Windows que "
            L"Win+I.\r\n\r\nEXPLORADOR\r\nMenús contextuales inmersivos de Windows 10:\r\nUsa menús "
            L"contextuales al estilo de Windows 10 para archivos y carpetas.\r\n\r\nOcultar archivos y "
            L"carpetas que empiezan por un punto:\r\nLos nombres que empiezan por un punto (como .git) "
            L"aparecen como ocultos en los listados. Los atributos del disco no cambian. La opción se guarda "
            L"y está activada inicialmente. Actualice la carpeta tras cambiarla; mostrar archivos ocultos "
            L"permite ver estos elementos.\r\n\r\nOcultar título e icono del Explorador:\r\nOculta el título "
            L"y el icono en las barras de título de las ventanas de carpetas del "
            L"Explorador.\r\n\r\nGENERAL\r\nIdioma de la aplicación:\r\nSeleccione el idioma en "
            L"Configuración; se guardará para el próximo inicio. Inicialmente se usa el idioma de la interfaz"
            L" de Windows o, si no es compatible, el inglés de Estados Unidos. La ayuda integrada funciona "
            L"sin conexión.\r\n\r\nGuardar la configuración en XML:\r\nSi se activa esta opción, la "
            L"configuración y las posiciones de las ventanas se guardan en "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. De lo contrario, se guardan en el Registro de "
            L"Windows.\r\n\r\nIniciar con Windows:\r\nInicia Pilox automáticamente al iniciar sesión en "
            L"Windows. Tras mover el programa a otra carpeta, vuelva a activar el inicio "
            L"automático.\r\n\r\nAdvertir de cambios sin guardar:\r\nAl cerrar Configuración con cambios sin "
            L"guardar se pregunta si desea guardarlos. El aviso está activado de forma predeterminada y se "
            L"puede desactivar en la pestaña General.\r\n\r\nImportar XML… / Exportar XML…:\r\nLa exportación"
            L" primero guarda y aplica las opciones actuales y después guarda una copia en el archivo XML "
            L"elegido. La importación sustituye las opciones guardadas por la configuración de un archivo XML"
            L" y la aplica de inmediato.\r\n\r\nAYUDA\r\nF1 — Ayuda.\r\n\r\nEn Ayuda y Acerca de, Ctrl+F abre"
            L" la búsqueda, F3 y Mayús+F3 buscan la coincidencia siguiente y anterior, y Ctrl+P abre la "
            L"impresión. Cerrar estos formularios no cierra Pilox.\r\n\r\nBusca en el texto de la ventana "
            L"actual de Ayuda o Acerca de. Puede distinguir mayúsculas y minúsculas, buscar palabras "
            L"completas, limitar las coincidencias al principio o final de una línea, usar expresiones "
            L"regulares y buscar hacia atrás.\r\n\r\nLa búsqueda recuerda hasta 30 expresiones y sus opciones"
            L" durante la sesión actual.\r\n\r\nCOMPATIBILIDAD\r\nPilox está diseñado para Windows 8, Windows"
            L" Server 2012 y versiones posteriores. Algunas funciones requieren Windows 11 x64. Las opciones "
            L"no aplicables al sistema aparecen atenuadas y no están disponibles."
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
            L"Esci\r\n\r\nIMPOSTAZIONI\r\nSalva:\r\nSalva e applica le impostazioni e chiude la "
            L"finestra.\r\n\r\nAnnulla:\r\nAnnulla le modifiche non ancora "
            L"applicate.\r\n\r\nApplica:\r\nSalva e applica le impostazioni e lascia aperta la "
            L"finestra.\r\n\r\nGli errori di attivazione non eliminano le scelte salvate.\r\n\r\nLa scheda "
            L"selezionata e lo stato delle finestre vengono salvati nell’archivio scelto. La rotellina sulle "
            L"intestazioni delle schede che non rientrano le scorre senza cambiare la scheda "
            L"selezionata.\r\n\r\nFINESTRE\r\nAlt+Tab nello stile di Windows 10:\r\nSelettore Alt+Tab "
            L"indipendente con anteprime delle finestre. Disattivandolo si ripristina il selettore "
            L"precedente.\r\n\r\nAngoli delle finestre squadrati:\r\nSostituisce gli angoli arrotondati delle"
            L" finestre con angoli squadrati.\r\n\r\nASPETTO DELLE FINESTRE\r\n1. Sistema\r\n2. Barre del "
            L"titolo senza tema\r\n3. Titoli Windows Basic\r\n4. Titoli Windows Standard\r\n5. Titoli Windows"
            L" Classic\r\n\r\n«Sistema» ripristina la cornice di sistema. «Titoli Windows Basic», «Titoli "
            L"Windows Standard» e «Titoli Windows Classic» cambiano solo barre del titolo e cornici, senza "
            L"modificare i controlli interni.\r\n\r\nBarre del titolo senza tema:\r\nModifica solo le barre "
            L"del titolo e le cornici delle finestre. I controlli interni restano invariati.\r\n\r\nLe "
            L"finestre delle cartelle di Esplora file restano escluse.\r\n\r\nBARRA DELLE "
            L"APPLICAZIONI\r\nBarra delle applicazioni compatta:\r\nRende più compatta la barra delle "
            L"applicazioni di Windows 11. La disattivazione o la chiusura ripristina la disposizione "
            L"originale.\r\n\r\nUsa il controllo del volume retrò:\r\nSelezionato: controllo del volume "
            L"originale di Windows 7. Non selezionato: controllo di Windows 10. Richiede la barra delle "
            L"applicazioni compatta.\r\n\r\nAnima la freccia delle icone nascoste:\r\nDisattivando l’opzione,"
            L" la freccia delle icone nascoste rimane ferma.\r\n\r\nAl primo utilizzo potrebbe essere "
            L"necessario scaricare dei file da Internet. Dopo un avvio manuale vengono mostrati l’avanzamento"
            L" e il tempo rimanente stimato. La finestra resta nascosta all’avvio automatico con "
            L"Windows.\r\n\r\nMENU START\r\nMenu Start compatto:\r\nMostra il menu Start originale di Windows"
            L" 10 indipendentemente dalla barra delle applicazioni. Disattivandolo o uscendo si ripristina la"
            L" modalità precedente. Richiede Windows 11 x64.\r\n\r\nDisattiva lo scorrimento fluido:\r\nNel "
            L"menu Start compatto, «Disattiva lo scorrimento fluido» disattiva lo scorrimento fluido con la "
            L"rotellina; lascia la casella deselezionata per mantenere lo scorrimento "
            L"originale.\r\n\r\nMostra sempre le barre di scorrimento:\r\nAttivo per impostazione "
            L"predefinita. In Start compatto, le barre necessarie restano visibili senza passare il "
            L"puntatore. Disattivare per seguire l’impostazione di Windows. Applicando questa modifica, Start"
            L" viene ricaricato.\r\n\r\nOffri sempre l’apertura del percorso del file:\r\nAggiunge al menu di"
            L" un’applicazione un comando per aprire il percorso del relativo file.\r\n\r\nIcona "
            L"Impostazioni:\r\nAttiva per impostazione predefinita. Mostra il pulsante Impostazioni originale"
            L" nella colonna sinistra di Start compatto. Apre le stesse Impostazioni di Windows di "
            L"Win+I.\r\n\r\nESPLORA FILE\r\nMenu contestuali immersivi di Windows 10:\r\nUsa menu contestuali"
            L" in stile Windows 10 per file e cartelle.\r\n\r\nNascondi file e cartelle che iniziano con un "
            L"punto:\r\nI nomi che iniziano con un punto (come .git) risultano nascosti negli elenchi. Gli "
            L"attributi sul disco non cambiano. La scelta viene salvata ed è inizialmente attivata. "
            L"Aggiornare la cartella dopo la modifica; la visualizzazione dei file nascosti rivela questi "
            L"elementi.\r\n\r\nNascondi titolo e icona di Esplora file:\r\nNasconde il titolo e l’icona nelle"
            L" barre del titolo delle finestre delle cartelle di Esplora file.\r\n\r\nGENERALE\r\nLingua "
            L"applicazione:\r\nScegliere la lingua nelle impostazioni; la scelta viene salvata per il "
            L"prossimo avvio. La lingua iniziale segue l’interfaccia di Windows, altrimenti viene usato "
            L"l’inglese americano. La guida integrata funziona senza connessione.\r\n\r\nSalva le "
            L"impostazioni in XML:\r\nSe l’opzione è attiva, le impostazioni e le posizioni delle finestre "
            L"vengono salvate in %AppData%\\FortSoft\\Pilox\\settings.xml. Altrimenti vengono salvate nel "
            L"Registro di sistema di Windows.\r\n\r\nAvvia con Windows:\r\nAvvia Pilox automaticamente "
            L"all’accesso a Windows. Dopo aver spostato il programma in un’altra cartella, riattivare l’avvio"
            L" automatico.\r\n\r\nAvvisa in caso di modifiche non salvate:\r\nChiudendo le impostazioni con "
            L"modifiche non salvate viene chiesto se salvarle. L’avviso è attivo per impostazione predefinita"
            L" e può essere disattivato nella scheda Generale.\r\n\r\nImporta XML… / Esporta "
            L"XML…:\r\nL’esportazione salva e applica prima le scelte attuali, quindi ne salva una copia nel "
            L"file XML selezionato. L’importazione sostituisce le scelte salvate con le impostazioni di un "
            L"file XML e le applica immediatamente.\r\n\r\nGUIDA\r\nF1 — Guida.\r\n\r\nIn Guida e "
            L"Informazioni, Ctrl+F apre la ricerca, F3 e Maiusc+F3 cercano la corrispondenza successiva e "
            L"precedente, e Ctrl+P apre la stampa. Chiudere questi moduli lascia Pilox in "
            L"esecuzione.\r\n\r\nCerca nel testo della finestra Guida o Informazioni corrente. È possibile "
            L"distinguere maiuscole e minuscole, cercare parole intere, limitare le corrispondenze all’inizio"
            L" o alla fine di una riga, usare un’espressione regolare e cercare all’indietro.\r\n\r\nLa "
            L"ricerca memorizza fino a 30 espressioni e le relative opzioni per la sessione "
            L"corrente.\r\n\r\nCOMPATIBILITÀ\r\nPilox è destinato a Windows 8, Windows Server 2012 e versioni"
            L" successive. Alcune funzioni richiedono Windows 11 x64. Le opzioni non applicabili al sistema "
            L"sono disattivate e visualizzate in grigio."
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
            L"UTILIZAÇÃO\r\nO Pilox funciona na área de notificação. Clique com o botão direito no ícone para"
            L" abrir o menu.\r\n\r\nDefinições · Ajuda · Acerca de · "
            L"Sair\r\n\r\nDEFINIÇÕES\r\nGuardar:\r\nGuarda e aplica as definições e fecha a "
            L"janela.\r\n\r\nCancelar:\r\nDescarta as alterações que ainda não foram "
            L"aplicadas.\r\n\r\nAplicar:\r\nGuarda e aplica as definições e mantém a janela aberta.\r\n\r\nAs"
            L" falhas de ativação não apagam as opções guardadas.\r\n\r\nO separador selecionado e o estado "
            L"das janelas são guardados no armazenamento escolhido. A roda sobre os cabeçalhos dos "
            L"separadores que não cabem desloca-os sem mudar o separador "
            L"selecionado.\r\n\r\nJANELAS\r\nAlt+Tab ao estilo do Windows 10:\r\nAlternador Alt+Tab "
            L"independente com pré-visualizações de janelas. Desativar restaura o alternador "
            L"anterior.\r\n\r\nCantos das janelas quadrados:\r\nAltera os cantos arredondados das janelas "
            L"para cantos retos.\r\n\r\nASPETO DAS JANELAS\r\n1. Sistema\r\n2. Barras de título sem "
            L"tema\r\n3. Títulos Windows Basic\r\n4. Títulos Windows Standard\r\n5. Títulos Windows "
            L"Classic\r\n\r\n«Sistema» repõe a moldura do sistema. «Títulos Windows Basic», «Títulos Windows "
            L"Standard» e «Títulos Windows Classic» alteram apenas as barras de título e as molduras, sem "
            L"modificar os controlos internos.\r\n\r\nBarras de título sem tema:\r\nAltera apenas as barras "
            L"de título e as molduras das janelas. Os controlos internos permanecem inalterados.\r\n\r\nAs "
            L"janelas de pastas do Explorador continuam excluídas.\r\n\r\nBARRA DE TAREFAS\r\nBarra de "
            L"tarefas compacta:\r\nTorna a barra de tarefas do Windows 11 mais compacta. Desativar ou sair "
            L"repõe a disposição original.\r\n\r\nUsar o controlo de volume retro:\r\nSelecionado: controlo "
            L"de volume original do Windows 7. Não selecionado: controlo do Windows 10. Requer a barra de "
            L"tarefas compacta.\r\n\r\nAnimar a seta dos ícones ocultos:\r\nDesativar mantém imóvel a seta "
            L"dos ícones ocultos.\r\n\r\nNa primeira utilização poderá ser necessário descarregar ficheiros "
            L"da Internet. Após um início manual são apresentados o progresso e o tempo restante estimado. A "
            L"janela permanece oculta no início automático com o Windows.\r\n\r\nMENU INICIAR\r\nMenu Iniciar"
            L" compacto:\r\nMostra o menu Iniciar original do Windows 10 independentemente da barra de "
            L"tarefas. Desativar ou sair restaura o modo anterior. Requer Windows 11 x64.\r\n\r\nDesativar o "
            L"deslocamento suave:\r\nNo menu Iniciar compacto, «Desativar o deslocamento suave» desativa o "
            L"deslocamento suave com a roda do rato; deixe a caixa desmarcada para manter o deslocamento "
            L"original.\r\n\r\nMostrar sempre as barras de deslocamento:\r\nAtivado por predefinição. No "
            L"Iniciar compacto, as barras necessárias permanecem visíveis sem passar o ponteiro. Desative "
            L"para seguir a definição do Windows. Aplicar esta alteração recarrega o Iniciar.\r\n\r\nOferecer"
            L" sempre abrir a localização do ficheiro:\r\nAdiciona ao menu de uma aplicação um comando para "
            L"abrir a localização do respetivo ficheiro.\r\n\r\nÍcone Definições:\r\nAtivado por "
            L"predefinição. Mostra o botão Definições original na coluna esquerda do Iniciar compacto. Abre "
            L"as mesmas Definições do Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenus de contexto imersivos do "
            L"Windows 10:\r\nUsa menus de contexto ao estilo do Windows 10 para ficheiros e "
            L"pastas.\r\n\r\nOcultar ficheiros e pastas cujo nome começa por um ponto:\r\nOs nomes que "
            L"começam por um ponto (como .git) são indicados como ocultos nas listagens. Os atributos no "
            L"disco não mudam. A escolha é guardada e começa ativada. Atualize a pasta após mudar a opção; "
            L"mostrar ficheiros ocultos continua a revelar estes elementos.\r\n\r\nOcultar título e ícone do "
            L"Explorador:\r\nOculta o título e o ícone nas barras de título das janelas de pastas do "
            L"Explorador.\r\n\r\nGERAL\r\nIdioma da aplicação:\r\nEscolha o idioma nas definições; a seleção "
            L"será guardada. Inicialmente é usado o idioma da interface do Windows ou, se não for suportado, "
            L"o inglês dos Estados Unidos. A ajuda integrada funciona sem ligação à Internet.\r\n\r\nGuardar "
            L"as definições em XML:\r\nQuando esta opção está ativa, as definições e as posições das janelas "
            L"são guardadas em %AppData%\\FortSoft\\Pilox\\settings.xml. Caso contrário, são guardadas no "
            L"registo do Windows.\r\n\r\nIniciar com o Windows:\r\nInicia o Pilox automaticamente ao iniciar "
            L"sessão no Windows. Após mover o programa para outra pasta, volte a ativar o início "
            L"automático.\r\n\r\nAvisar sobre alterações não guardadas:\r\nAo fechar as definições com "
            L"alterações por guardar, é perguntado se pretende guardá-las. Este aviso está ativado por "
            L"predefinição e pode ser desativado no separador Geral.\r\n\r\nImportar XML… / Exportar "
            L"XML…:\r\nA exportação guarda e aplica primeiro as opções atuais e depois guarda uma cópia no "
            L"ficheiro XML escolhido. A importação substitui as opções guardadas pelas definições de um "
            L"ficheiro XML e aplica-as de imediato.\r\n\r\nAJUDA\r\nF1 — Ajuda.\r\n\r\nNa Ajuda e em Acerca "
            L"de, Ctrl+F abre a pesquisa, F3 e Shift+F3 procuram a correspondência seguinte e anterior, e "
            L"Ctrl+P abre a impressão. Fechar estes formulários mantém o Pilox em execução.\r\n\r\nPesquisa "
            L"no texto da janela atual de Ajuda ou Acerca de. Pode distinguir maiúsculas de minúsculas, "
            L"procurar palavras inteiras, limitar correspondências ao início ou fim de uma linha, usar "
            L"expressões regulares e pesquisar para trás.\r\n\r\nA pesquisa memoriza até 30 expressões e as "
            L"respetivas opções durante a sessão atual.\r\n\r\nCOMPATIBILIDADE\r\nO Pilox destina-se ao "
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
            L"UŻYCIE\r\nPilox działa w obszarze powiadomień. Kliknij jego ikonę prawym przyciskiem myszy, aby"
            L" otworzyć menu.\r\n\r\nUstawienia · Pomoc · O programie · "
            L"Zakończ\r\n\r\nUSTAWIENIA\r\nZapisz:\r\nZapisuje i stosuje ustawienia oraz zamyka "
            L"okno.\r\n\r\nAnuluj:\r\nOdrzuca zmiany, które nie zostały jeszcze "
            L"zastosowane.\r\n\r\nZastosuj:\r\nZapisuje i stosuje ustawienia oraz pozostawia okno "
            L"otwarte.\r\n\r\nBłędy aktywacji nie usuwają zapisanych ustawień.\r\n\r\nWybrana karta i stan "
            L"okien są zapisywane w wybranym miejscu przechowywania. Kółko myszy nad niemieszczącymi się "
            L"nagłówkami kart przewija je bez zmiany wybranej karty.\r\n\r\nOKNA\r\nAlt+Tab w stylu Windows "
            L"10:\r\nNiezależny przełącznik Alt+Tab z podglądem okien. Wyłączenie przywraca poprzedni "
            L"przełącznik.\r\n\r\nOstre narożniki okien:\r\nZmienia zaokrąglone narożniki okien na "
            L"ostre.\r\n\r\nWYGLĄD OKIEN\r\n1. Systemowy\r\n2. Paski tytułu bez motywu\r\n3. Paski tytułu "
            L"Windows Basic\r\n4. Paski tytułu Windows Standard\r\n5. Paski tytułu Windows "
            L"Classic\r\n\r\n„Systemowy” przywraca ramkę systemową. „Paski tytułu Windows Basic”, „Paski "
            L"tytułu Windows Standard” i „Paski tytułu Windows Classic” zmieniają tylko paski tytułu i ramki,"
            L" bez zmiany elementów wewnątrz okien.\r\n\r\nPaski tytułu bez motywu:\r\nZmienia tylko paski "
            L"tytułu i ramki okien. Wewnętrzne elementy sterujące pozostają bez zmian.\r\n\r\nOkna folderów "
            L"Eksploratora pozostają wykluczone.\r\n\r\nPASEK ZADAŃ\r\nKompaktowy pasek zadań:\r\nZmniejsza "
            L"pasek zadań systemu Windows 11. Wyłączenie lub zamknięcie przywraca pierwotny "
            L"układ.\r\n\r\nUżywaj regulatora głośności w stylu retro:\r\nZaznaczone: oryginalny regulator "
            L"głośności Windows 7. Niezaznaczone: regulator Windows 10. Wymaga kompaktowego paska "
            L"zadań.\r\n\r\nAnimuj strzałkę ukrytych ikon:\r\nWyłączenie pozostawia strzałkę ukrytych ikon "
            L"nieruchomą.\r\n\r\nPrzy pierwszym użyciu może być konieczne pobranie plików z Internetu. Po "
            L"ręcznym uruchomieniu wyświetlany jest postęp pobierania i szacowany pozostały czas. Przy "
            L"automatycznym uruchamianiu z systemem Windows okno pozostaje ukryte.\r\n\r\nMENU "
            L"START\r\nKompaktowe menu Start:\r\nWyświetla oryginalne menu Start systemu Windows 10 "
            L"niezależnie od paska zadań. Wyłączenie lub zakończenie przywraca poprzedni tryb. Wymaga Windows"
            L" 11 x64.\r\n\r\nWyłącz płynne przewijanie:\r\nW kompaktowym menu Start opcja „Wyłącz płynne "
            L"przewijanie” wyłącza płynne przewijanie kółkiem myszy; pozostaw ją niezaznaczoną, aby zachować "
            L"oryginalne przewijanie.\r\n\r\nZawsze pokazuj paski przewijania:\r\nDomyślnie włączone. W "
            L"kompaktowym menu Start potrzebne paski przewijania są widoczne bez najeżdżania wskaźnikiem. "
            L"Wyłącz tę opcję, aby używać ustawienia Windows. Zastosowanie zmiany ponownie ładuje "
            L"Start.\r\n\r\nZawsze oferuj otwarcie lokalizacji pliku:\r\nDodaje do menu aplikacji polecenie "
            L"otwierające lokalizację jej pliku.\r\n\r\nIkona Ustawienia:\r\nDomyślnie włączona. Pokazuje "
            L"oryginalny przycisk Ustawienia w lewej kolumnie kompaktowego menu Start. Otwiera te same "
            L"ustawienia Windows co Win+I.\r\n\r\nEKSPLORATOR\r\nImmersyjne menu kontekstowe Windows "
            L"10:\r\nUżywa menu kontekstowych w stylu Windows 10 dla plików i folderów.\r\n\r\nUkrywaj pliki "
            L"i foldery z nazwą zaczynającą się od kropki:\r\nNazwy zaczynające się od kropki (np. .git) są "
            L"zgłaszane na listach jako ukryte. Atrybuty na dysku nie zmieniają się. Wybór jest zapisywany i "
            L"początkowo włączony. Po przełączeniu odśwież folder; włączenie pokazywania ukrytych plików "
            L"nadal je ujawnia.\r\n\r\nUkryj tytuł i ikonę Eksploratora:\r\nUkrywa tytuł i ikonę na paskach "
            L"tytułu okien folderów Eksploratora.\r\n\r\nOGÓLNE\r\nJęzyk aplikacji:\r\nWybierz język w "
            L"ustawieniach; wybór zostanie zapisany na następne uruchomienie. Początkowo używany jest język "
            L"interfejsu Windows lub amerykański angielski. Wbudowana pomoc działa bez "
            L"Internetu.\r\n\r\nZapisuj ustawienia w formacie XML:\r\nPo włączeniu tej opcji ustawienia i "
            L"położenie okien są zapisywane w %AppData%\\FortSoft\\Pilox\\settings.xml. W przeciwnym razie są"
            L" zapisywane w rejestrze systemu Windows.\r\n\r\nUruchamiaj z systemem Windows:\r\nUruchamia "
            L"Pilox automatycznie po zalogowaniu do systemu Windows. Po przeniesieniu programu do innego "
            L"folderu ponownie włącz automatyczne uruchamianie.\r\n\r\nOstrzegaj o niezapisanych "
            L"zmianach:\r\nZamknięcie ustawień z niezapisanymi zmianami wyświetla pytanie o ich zapisanie. "
            L"Ostrzeżenie jest domyślnie włączone i można je wyłączyć na karcie Ogólne.\r\n\r\nImportuj XML… "
            L"/ Eksportuj XML…:\r\nEksport najpierw zapisuje i stosuje bieżące opcje, a następnie zapisuje "
            L"ich kopię w wybranym pliku XML. Import zastępuje zapisane opcje ustawieniami z pliku XML i od "
            L"razu je stosuje.\r\n\r\nPOMOC\r\nF1 — Pomoc.\r\n\r\nW Pomocy i oknie O programie Ctrl+F otwiera"
            L" wyszukiwanie, F3 i Shift+F3 szukają następnego i poprzedniego dopasowania, a Ctrl+P otwiera "
            L"drukowanie. Zamknięcie tych formularzy nie zamyka Piloxa.\r\n\r\nPrzeszukuje tekst w bieżącym "
            L"oknie Pomocy lub O programie. Można uwzględniać wielkość liter, szukać całych słów, ograniczać "
            L"dopasowania do początku lub końca wiersza, używać wyrażeń regularnych i szukać "
            L"wstecz.\r\n\r\nWyszukiwanie zapamiętuje do 30 wyrażeń i ich opcji w bieżącej "
            L"sesji.\r\n\r\nZGODNOŚĆ\r\nPilox jest przeznaczony dla systemów Windows 8, Windows Server 2012 i"
            L" nowszych. Niektóre funkcje wymagają Windows 11 x64. Opcje nieodpowiednie dla danego systemu są"
            L" wyszarzone i niedostępne."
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
            L"ponuku.\r\n\r\nNastavenia · Pomoc · O programe · Koniec\r\n\r\nNASTAVENIA\r\nUložiť:\r\nUloží a"
            L" použije nastavenia a zavrie okno.\r\n\r\nZrušiť:\r\nZahodí zmeny, ktoré ešte neboli "
            L"použité.\r\n\r\nPoužiť:\r\nUloží a použije nastavenia a ponechá okno otvorené.\r\n\r\nZlyhanie "
            L"aktivácie nemaže uložené voľby.\r\n\r\nZvolená karta a stav okien sa ukladajú do vybraného "
            L"úložiska. Koliesko nad pretekajúcimi záhlaviami kariet posúva záhlavia bez zmeny vybranej "
            L"karty.\r\n\r\nOKNÁ\r\nAlt+Tab v štýle Windows 10:\r\nSamostatný prepínač Alt+Tab v štýle "
            L"Windows 10. Vypnutie obnoví predchádzajúci prepínač.\r\n\r\nOstré rohy okien:\r\nZmení zaoblené"
            L" rohy okien na ostré.\r\n\r\nVZHĽAD OKIEN\r\n1. Systémový\r\n2. Záhlavia bez motívu\r\n3. "
            L"Záhlavia Windows Basic\r\n4. Záhlavia Windows Standard\r\n5. Záhlavia Windows "
            L"Classic\r\n\r\n„Systémový“ obnoví systémový rám. „Záhlavia Windows Basic“, „Záhlavia Windows "
            L"Standard“ a „Záhlavia Windows Classic“ menia iba záhlavia a rámy, nie vnútorné ovládacie "
            L"prvky.\r\n\r\nZáhlavia bez motívu:\r\nMení iba záhlavia a rámy okien. Vnútorné ovládacie prvky "
            L"zostávajú bez zmeny.\r\n\r\nOkná priečinkov Prieskumníka zostávajú vynechané.\r\n\r\nPANEL "
            L"ÚLOH\r\nKompaktný panel úloh:\r\nZmenší panel úloh Windows 11. Vypnutie alebo ukončenie obnoví "
            L"pôvodné rozloženie.\r\n\r\nPoužiť retro ovládač hlasitosti:\r\nZačiarknuté: pôvodný ovládač "
            L"hlasitosti Windows 7. Nezačiarknuté: ovládač Windows 10. Vyžaduje kompaktný panel "
            L"úloh.\r\n\r\nAnimovať šípku skrytých ikon:\r\nVypnutie ponechá šípku skrytých ikon bez "
            L"animácie.\r\n\r\nPri prvom použití môže byť potrebné stiahnuť súbory z internetu. Po ručnom "
            L"spustení sa pri sťahovaní zobrazí priebeh a odhad zostávajúceho času. Pri automatickom spustení"
            L" s Windows sa okno nezobrazuje.\r\n\r\nPONUKA ŠTART\r\nKompaktná ponuka Štart:\r\nZobrazí "
            L"pôvodnú ponuku Štart Windows 10 nezávisle od hlavného panela. Vypnutie alebo ukončenie obnoví "
            L"predchádzajúci režim. Vyžaduje Windows 11 x64.\r\n\r\nVypnúť plynulé posúvanie:\r\nV kompaktnej"
            L" ponuke Štart voľba „Vypnúť plynulé posúvanie“ vypína plynulé posúvanie kolieskom; nezaškrtnutá"
            L" zachová pôvodné posúvanie.\r\n\r\nVždy zobrazovať posúvače:\r\nPredvolene zapnuté. V "
            L"kompaktnej ponuke Štart zostávajú potrebné posúvače viditeľné bez prejdenia myšou. Po vypnutí "
            L"sa použije nastavenie Windows. Použitie tejto zmeny znovu načíta ponuku Štart.\r\n\r\nVždy "
            L"ponúkať otvorenie umiestnenia súboru:\r\nPridá do ponuky aplikácie príkaz na otvorenie "
            L"umiestnenia jej súboru.\r\n\r\nIkona Nastavenia:\r\nPredvolene zapnuté. Zobrazuje pôvodné "
            L"tlačidlo Nastavenia v ľavom stĺpci kompaktnej ponuky Štart. Otvorí rovnaké systémové Nastavenia"
            L" ako Win+I.\r\n\r\nPRIESKUMNÍK\r\nPohlcujúce kontextové ponuky Windows 10:\r\nPoužije pre "
            L"súbory a priečinky kontextové ponuky v štýle Windows 10.\r\n\r\nSkryť súbory a priečinky "
            L"začínajúce bodkou:\r\nNázvy začínajúce bodkou (napr. .git) sa vo výpisoch hlásia ako skryté. "
            L"Atribúty na disku sa nemenia. Voľba sa ukladá a je spočiatku zapnutá. Po prepnutí obnovte "
            L"priečinok; zobrazenie skrytých súborov ich naďalej sprístupní.\r\n\r\nSkryť titulok a ikonu "
            L"Prieskumníka:\r\nSkryje titulok a ikonu v záhlaví okien priečinkov "
            L"Prieskumníka.\r\n\r\nVŠEOBECNÉ\r\nJazyk aplikácie:\r\nJazyk vyberiete v Nastaveniach; voľba sa "
            L"uloží na ďalšie spustenie. Prvýkrát sa použije jazyk rozhrania Windows alebo americká "
            L"angličtina. Zabudovaný pomocník funguje bez internetu.\r\n\r\nNastavenia ukladať do XML:\r\nPri"
            L" zapnutej voľbe sa nastavenia a polohy okien ukladajú do "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Pri vypnutej voľbe sa ukladajú do registra "
            L"Windows.\r\n\r\nSpúšťať s Windows:\r\nSpustí Pilox automaticky po prihlásení do Windows. Po "
            L"presunutí programu do iného priečinka je potrebné automatické spúšťanie znova "
            L"zapnúť.\r\n\r\nUpozorniť na neuložené zmeny:\r\nPri zatváraní nastavení s neuloženými zmenami "
            L"sa zobrazí otázka, či sa majú uložiť. Upozornenie je predvolene zapnuté a možno ho vypnúť na "
            L"karte Všeobecné.\r\n\r\nImportovať XML… / Exportovať XML…:\r\nExport najprv uloží a použije "
            L"aktuálne voľby a potom uloží ich kópiu do vybraného súboru XML. Import nahradí uložené voľby "
            L"nastaveniami zo súboru XML a ihneď ich použije.\r\n\r\nPOMOC\r\nF1 — Pomoc.\r\n\r\nV Pomoci a O"
            L" programe otvorí Ctrl+F hľadanie, F3 a Shift+F3 hľadajú ďalšiu a predchádzajúcu zhodu a Ctrl+P "
            L"otvorí tlač. Zatvorenie týchto formulárov neukončí Pilox.\r\n\r\nHľadá v texte práve otvorenej "
            L"Pomoci alebo okna O programe. Možno rozlišovať veľkosť písmen, hľadať celé slová, obmedziť "
            L"zhodu na začiatok či koniec riadka, použiť regulárny výraz a hľadať spätne.\r\n\r\nVyhľadávanie"
            L" si počas aktuálneho spustenia pamätá najviac 30 výrazov vrátane volieb "
            L"vyhľadávania.\r\n\r\nKOMPATIBILITA\r\nPilox je určený pre Windows 8, Windows Server 2012 a "
            L"novšie. Niektoré funkcie vyžadujú Windows 11 x64. Voľby nepoužiteľné v danom systéme sú sivé a "
            L"neaktívne."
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
            L"menuen.\r\n\r\nIndstillinger · Hjælp · Om · Afslut\r\n\r\nINDSTILLINGER\r\nGem:\r\nGemmer og "
            L"anvender indstillingerne og lukker vinduet.\r\n\r\nAnnuller:\r\nKasserer ændringer, der endnu "
            L"ikke er anvendt.\r\n\r\nAnvend:\r\nGemmer og anvender indstillingerne og holder vinduet "
            L"åbent.\r\n\r\nAktiveringsfejl sletter ikke gemte valg.\r\n\r\nDen valgte fane og vinduernes "
            L"tilstand gemmes i det valgte lager. Musehjulet over faneoverskrifter, der ikke kan være der, "
            L"ruller overskrifterne uden at ændre den valgte fane.\r\n\r\nVINDUER\r\nAlt+Tab i Windows "
            L"10-stil:\r\nUafhængig Alt+Tab-vinduesskifter med miniaturevisninger. Deaktivering gendanner den"
            L" tidligere vinduesskifter.\r\n\r\nFirkantede vindueshjørner:\r\nÆndrer afrundede vindueshjørner"
            L" til firkantede.\r\n\r\nVINDUERS UDSEENDE\r\n1. Systemstandard\r\n2. Titellinjer uden "
            L"tema\r\n3. Windows Basic-titellinjer\r\n4. Windows Standard-titellinjer\r\n5. Windows "
            L"Classic-titellinjer\r\n\r\nSystemstandard gendanner systemets ramme. Windows Basic-titellinjer,"
            L" Windows Standard-titellinjer og Windows Classic-titellinjer ændrer kun titellinjer og rammer, "
            L"ikke kontrolelementerne inde i vinduerne.\r\n\r\nTitellinjer uden tema:\r\nÆndrer kun "
            L"titellinjer og vinduesrammer. Kontrolelementerne i vinduerne forbliver "
            L"uændrede.\r\n\r\nStifinders mappevinduer er fortsat undtaget.\r\n\r\nPROCESLINJE\r\nKompakt "
            L"proceslinje:\r\nGør proceslinjen i Windows 11 mere kompakt. Deaktivering eller afslutning "
            L"gendanner det oprindelige layout.\r\n\r\nBrug lydstyrkekontrollen i retrostil:\r\nMarkeret: den"
            L" oprindelige lydstyrkekontrol fra Windows 7. Ikke markeret: kontrollen fra Windows 10. Kræver "
            L"den kompakte proceslinje.\r\n\r\nAnimér pilen for skjulte ikoner:\r\nDeaktivering holder pilen "
            L"til skjulte ikoner stille.\r\n\r\nVed første brug kan det være nødvendigt at hente filer fra "
            L"internettet. Efter en manuel start vises hentningens forløb og den anslåede resterende tid. "
            L"Vinduet er skjult ved automatisk start med Windows.\r\n\r\nMENUEN START\r\nKompakt "
            L"startmenu:\r\nViser den oprindelige startmenu fra Windows 10 uafhængigt af proceslinjen. "
            L"Deaktivering eller afslutning gendanner den tidligere tilstand. Kræver Windows 11 "
            L"x64.\r\n\r\nDeaktiver jævn rulning:\r\nI den kompakte startmenu slår “Deaktiver jævn rulning” "
            L"jævn rulning med musehjulet fra; lad feltet være umarkeret for at bevare den oprindelige "
            L"rulning.\r\n\r\nVis altid rullepaneler:\r\nSom standard slået til. I den kompakte Start-menu er"
            L" nødvendige rullepaneler synlige uden at holde markøren over dem. Slå fra for at følge "
            L"Windows-indstillingen. Anvendelse af ændringen genindlæser Start.\r\n\r\nTilbyd altid at åbne "
            L"filplaceringen:\r\nFøjer en kommando til en apps menu, som åbner placeringen af dens "
            L"fil.\r\n\r\nIkonet Indstillinger:\r\nSom standard slået til. Viser den oprindelige knap "
            L"Indstillinger i venstre kolonne i den kompakte Start-menu. Den åbner de samme "
            L"Windows-indstillinger som Win+I.\r\n\r\nSTIFINDER\r\nFordybende genvejsmenuer fra Windows "
            L"10:\r\nBruger genvejsmenuer i Windows 10-stil til filer og mapper.\r\n\r\nSkjul filer og "
            L"mapper, der begynder med et punktum:\r\nNavne, der begynder med et punktum (f.eks. .git), "
            L"angives som skjulte i mappelister. Attributter på disken ændres ikke. Valget gemmes og er "
            L"aktiveret fra start. Opdater mappen efter ændringen; visning af skjulte filer viser stadig "
            L"disse elementer.\r\n\r\nSkjul Stifinders titel og ikon:\r\nSkjuler titel og ikon i "
            L"titellinjerne på Stifinders mappevinduer.\r\n\r\nGENERELT\r\nProgramsprog:\r\nVælg sproget i "
            L"indstillingerne; valget gemmes til næste start. Første gang bruges Windows-grænsefladens sprog "
            L"eller amerikansk engelsk. Den indbyggede hjælp fungerer uden internet.\r\n\r\nGem indstillinger"
            L" i XML:\r\nNår indstillingen er slået til, gemmes indstillinger og vinduesplaceringer i "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Ellers gemmes de i "
            L"Windows-registreringsdatabasen.\r\n\r\nStart med Windows:\r\nStarter Pilox automatisk, når du "
            L"logger på Windows. Aktivér automatisk start igen, hvis du flytter programmet til en anden "
            L"mappe.\r\n\r\nAdvar om ændringer, der ikke er gemt:\r\nNår indstillinger lukkes med ugemte "
            L"ændringer, spørges der, om de skal gemmes. Advarslen er som standard slået til og kan slås fra "
            L"på fanen Generelt.\r\n\r\nImporter XML… / Eksporter XML…:\r\nEksport gemmer og anvender først "
            L"de aktuelle valg og gemmer derefter en kopi i den valgte XML-fil. Import erstatter de gemte "
            L"valg med indstillinger fra en XML-fil og anvender dem med det samme.\r\n\r\nHJÆLP\r\nF1 — "
            L"Hjælp.\r\n\r\nI Hjælp og Om åbner Ctrl+F søgning, F3 og Skift+F3 finder næste og forrige "
            L"forekomst, og Ctrl+P åbner udskrivning. Lukning af disse formularer afslutter ikke "
            L"Pilox.\r\n\r\nSøger i teksten i det aktuelle Hjælp- eller Om-vindue. Du kan skelne mellem store"
            L" og små bogstaver, søge efter hele ord, begrænse fund til starten eller slutningen af en linje,"
            L" bruge regulære udtryk og søge baglæns.\r\n\r\nSøgningen husker op til 30 udtryk og deres "
            L"søgeindstillinger i den aktuelle session.\r\n\r\nKOMPATIBILITET\r\nPilox er beregnet til "
            L"Windows 8, Windows Server 2012 og nyere. Nogle funktioner kræver Windows 11 x64. Indstillinger,"
            L" der ikke kan bruges på systemet, er nedtonede og utilgængelige."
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
            L"painikkeella.\r\n\r\nAsetukset · Ohje · Tietoja · "
            L"Lopeta\r\n\r\nASETUKSET\r\nTallenna:\r\nTallentaa ja ottaa asetukset käyttöön sekä sulkee "
            L"ikkunan.\r\n\r\nPeruuta:\r\nHylkää muutokset, joita ei ole vielä otettu "
            L"käyttöön.\r\n\r\nKäytä:\r\nTallentaa ja ottaa asetukset käyttöön sekä jättää ikkunan "
            L"auki.\r\n\r\nKäyttöönoton virheet eivät poista tallennettuja valintoja.\r\n\r\nValittu "
            L"välilehti ja ikkunoiden tila tallennetaan valittuun tallennuspaikkaan. Hiiren rulla vierittää "
            L"tilan ylittäviä välilehtien otsakkeita muuttamatta valittua "
            L"välilehteä.\r\n\r\nIKKUNAT\r\nAlt+Tab Windows 10 -tyyliin:\r\nErillinen Alt+Tab-ikkunanvaihtaja"
            L" esikatselukuvilla. Poistaminen käytöstä palauttaa edellisen "
            L"ikkunanvaihtajan.\r\n\r\nSuorakulmaiset ikkunankulmat:\r\nMuuttaa pyöristetyt ikkunankulmat "
            L"suorakulmaisiksi.\r\n\r\nIKKUNOIDEN ULKOASU\r\n1. Järjestelmä\r\n2. Otsikkopalkit ilman "
            L"teemaa\r\n3. Windows Basic -otsikot\r\n4. Windows Standard -otsikot\r\n5. Windows Classic "
            L"-otsikot\r\n\r\nJärjestelmä palauttaa järjestelmän kehyksen. Windows Basic -otsikot, Windows "
            L"Standard -otsikot ja Windows Classic -otsikot muuttavat vain otsikkopalkkeja ja kehyksiä, eivät"
            L" ikkunoiden sisäisiä ohjausobjekteja.\r\n\r\nOtsikkopalkit ilman teemaa:\r\nMuuttaa vain "
            L"otsikkopalkkeja ja ikkunoiden kehyksiä. Ikkunoiden sisäiset ohjaimet pysyvät "
            L"ennallaan.\r\n\r\nResurssienhallinnan kansioikkunat ohitetaan "
            L"edelleen.\r\n\r\nTEHTÄVÄPALKKI\r\nTiivis tehtäväpalkki:\r\nTekee Windows 11:n tehtäväpalkista "
            L"pienemmän. Poistaminen käytöstä tai sulkeminen palauttaa alkuperäisen asettelun.\r\n\r\nKäytä "
            L"retrotyylistä äänenvoimakkuuden säädintä:\r\nValittu: alkuperäinen Windows 7:n "
            L"äänenvoimakkuussäädin. Ei valittu: Windows 10:n säädin. Edellyttää tiivistä "
            L"tehtäväpalkkia.\r\n\r\nAnimoi piilotettujen kuvakkeiden nuoli:\r\nKun asetus on pois käytöstä, "
            L"piilotettujen kuvakkeiden nuoli pysyy paikallaan.\r\n\r\nEnsimmäisellä käyttökerralla "
            L"tarvittavia tiedostoja on ehkä ladattava internetistä. Manuaalisen käynnistyksen jälkeen "
            L"näytetään latauksen edistyminen ja arvioitu jäljellä oleva aika. Ikkuna ei näy automaattisessa "
            L"käynnistyksessä Windowsin kanssa.\r\n\r\nKÄYNNISTÄ-VALIKKO\r\nKompakti "
            L"Käynnistä-valikko:\r\nNäyttää alkuperäisen Windows 10:n Käynnistä-valikon tehtäväpalkista "
            L"riippumatta. Poistaminen käytöstä tai lopettaminen palauttaa aiemman tilan. Vaatii Windows 11 "
            L"x64:n.\r\n\r\nPoista pehmeä vieritys käytöstä:\r\nKompaktissa Käynnistä-valikossa ”Poista "
            L"pehmeä vieritys käytöstä” poistaa hiiren rullan pehmeän vierityksen; jätä valinta pois käytöstä"
            L" säilyttääksesi alkuperäisen vierityksen.\r\n\r\nNäytä vierityspalkit aina:\r\nOletuksena "
            L"käytössä. Tiiviissä Käynnistä-valikossa tarvittavat vierityspalkit näkyvät ilman hiiren "
            L"osoitusta. Poista käytöstä, jos haluat noudattaa Windowsin asetusta. Muutoksen käyttäminen "
            L"lataa Käynnistä-valikon uudelleen.\r\n\r\nTarjoa aina tiedoston sijainnin avaaminen:\r\nLisää "
            L"sovelluksen valikkoon komennon, joka avaa sen tiedoston "
            L"sijainnin.\r\n\r\nAsetukset-kuvake:\r\nOletuksena käytössä. Näyttää alkuperäisen "
            L"Asetukset-painikkeen tiiviin Käynnistä-valikon vasemmassa sarakkeessa. Se avaa samat Windowsin "
            L"asetukset kuin Win+I.\r\n\r\nRESURSSIENHALLINTA\r\nWindows 10:n immersiiviset "
            L"pikavalikot:\r\nKäyttää Windows 10 -tyylisiä pikavalikoita tiedostoille ja "
            L"kansioille.\r\n\r\nPiilota pisteellä alkavat tiedostot ja kansiot:\r\nPisteellä alkavat nimet "
            L"(kuten .git) ilmoitetaan hakemistoluetteloissa piilotetuiksi. Levyn määritteet eivät muutu. "
            L"Valinta tallennetaan ja on aluksi käytössä. Päivitä kansio vaihdon jälkeen; piilotettujen "
            L"tiedostojen näyttäminen näyttää nämäkin kohteet.\r\n\r\nPiilota Resurssienhallinnan nimi ja "
            L"kuvake:\r\nPiilottaa otsikon ja kuvakkeen Resurssienhallinnan kansioikkunoiden "
            L"otsikkopalkeista.\r\n\r\nYLEISET\r\nSovelluksen kieli:\r\nValitse kieli asetuksista; valinta "
            L"tallennetaan seuraavaa käynnistystä varten. Aluksi käytetään Windowsin käyttöliittymän kieltä "
            L"tai amerikanenglantia. Sisäinen ohje toimii ilman verkkoyhteyttä.\r\n\r\nTallenna asetukset "
            L"XML-muodossa:\r\nKun asetus on käytössä, asetukset ja ikkunoiden sijainnit tallennetaan "
            L"tiedostoon %AppData%\\FortSoft\\Pilox\\settings.xml. Muussa tapauksessa ne tallennetaan "
            L"Windowsin rekisteriin.\r\n\r\nKäynnistä Windowsin mukana:\r\nKäynnistää Piloxin "
            L"automaattisesti, kun kirjaudut Windowsiin. Jos siirrät ohjelman toiseen kansioon, ota "
            L"automaattinen käynnistys uudelleen käyttöön.\r\n\r\nVaroita tallentamattomista "
            L"muutoksista:\r\nAsetusten sulkeminen tallentamattomien muutosten jälkeen kysyy, tallennetaanko "
            L"muutokset. Varoitus on oletuksena käytössä, ja sen voi poistaa käytöstä "
            L"Yleiset-välilehdellä.\r\n\r\nTuo XML… / Vie XML…:\r\nVienti tallentaa ja ottaa ensin nykyiset "
            L"valinnat käyttöön ja tallentaa sitten niiden kopion valittuun XML-tiedostoon. Tuonti korvaa "
            L"tallennetut valinnat XML-tiedoston asetuksilla ja ottaa ne heti käyttöön.\r\n\r\nOHJE\r\nF1 — "
            L"Ohje.\r\n\r\nOhje- ja Tietoja-ikkunoissa Ctrl+F avaa haun, F3 ja Vaihto+F3 etsivät seuraavan ja"
            L" edellisen osuman ja Ctrl+P avaa tulostuksen. Näiden ikkunoiden sulkeminen ei sulje "
            L"Piloxia.\r\n\r\nHakee tekstiä nykyisestä Ohje- tai Tietoja-ikkunasta. Voit erottaa kirjainkoon,"
            L" hakea kokonaisia sanoja, rajata osumat rivin alkuun tai loppuun, käyttää säännöllisiä "
            L"lausekkeita ja hakea taaksepäin.\r\n\r\nHaku muistaa enintään 30 lauseketta ja niiden "
            L"hakuasetukset nykyisen istunnon ajan.\r\n\r\nYHTEENSOPIVUUS\r\nPilox on tarkoitettu Windows "
            L"8:lle, Windows Server 2012:lle ja uudemmille. Jotkin toiminnot vaativat Windows 11 x64:n. "
            L"Järjestelmään soveltumattomat asetukset näkyvät harmaina eivätkä ole käytettävissä."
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
            L"valmyndina.\r\n\r\nStillingar · Hjálp · Um · Loka\r\n\r\nSTILLINGAR\r\nVista:\r\nVistar og "
            L"virkjar stillingarnar og lokar glugganum.\r\n\r\nHætta við:\r\nHendir breytingum sem hafa ekki "
            L"verið virkjaðar.\r\n\r\nNota:\r\nVistar og virkjar stillingarnar og heldur glugganum "
            L"opnum.\r\n\r\nVilla við virkjun eyðir ekki vistuðu vali.\r\n\r\nValinn flipi og staða glugga "
            L"eru vistuð í valinni geymslu. Músarhjólið yfir flipahausum sem komast ekki fyrir flettir "
            L"hausunum án þess að skipta um valinn flipa.\r\n\r\nGLUGGAR\r\nAlt+Tab í stíl Windows "
            L"10:\r\nSjálfstæður Alt+Tab-gluggaskiptir með forskoðun glugga. Afvirkjun endurheimtir fyrri "
            L"gluggaskipti.\r\n\r\nRétt horn á gluggum:\r\nBreytir ávölum gluggahornum í rétt "
            L"horn.\r\n\r\nÚTLIT GLUGGA\r\n1. Kerfissjálfgefið\r\n2. Titilstikur án þema\r\n3. Windows Basic "
            L"titilstikur\r\n4. Windows Standard titilstikur\r\n5. Windows Classic "
            L"titilstikur\r\n\r\nKerfissjálfgefið endurheimtir kerfisrammann. Windows Basic titilstikur, "
            L"Windows Standard titilstikur og Windows Classic titilstikur breyta aðeins titilstikum og "
            L"römmum, ekki stýringum inni í gluggum.\r\n\r\nTitilstikur án þema:\r\nBreytir aðeins "
            L"titilstikum og gluggarömmum. Stýringar innan glugganna haldast óbreyttar.\r\n\r\nMöppugluggar "
            L"File Explorer eru áfram undanskildir.\r\n\r\nVERKSTIKA\r\nÞétt verkstika:\r\nGerir verkstiku "
            L"Windows 11 þéttari. Slökkt er á breytingunum við afvirkjun eða lokun.\r\n\r\nNota "
            L"hljóðstyrkstýringu í retróstíl:\r\nValið: upprunaleg hljóðstyrksstýring Windows 7. Óvalið: "
            L"stýring Windows 10. Krefst þéttrar verkstiku.\r\n\r\nHreyfa ör falinna tákna:\r\nÞegar slökkt "
            L"er á valkostinum helst örin fyrir falin tákn kyrr.\r\n\r\nVið fyrstu notkun gæti þurft að sækja"
            L" skrár af internetinu. Eftir handvirka ræsingu birtist framvinda niðurhals og áætlaður tími sem"
            L" eftir er. Glugginn er falinn þegar forritið ræsist sjálfkrafa með "
            L"Windows.\r\n\r\nUPPHAFSVALMYND\r\nÞétt upphafsvalmynd:\r\nSýnir upprunalega upphafsvalmynd "
            L"Windows 10 óháð verkstikunni. Þegar slökkt er á henni eða forritinu lokað er fyrri stilling "
            L"endurheimt. Krefst Windows 11 x64.\r\n\r\nSlökkva á mjúkri skrunun:\r\nÍ þéttu "
            L"upphafsvalmyndinni slekkur „Slökkva á mjúkri skrunun“ á mjúkri skrunun með músarhjólinu; hafðu "
            L"reitinn ómerktan til að halda upprunalegri skrunun.\r\n\r\nSýna alltaf "
            L"skrunstikur:\r\nSjálfgefið virkt. Nauðsynlegar skrunstikur í þéttri Start-valmynd sjást án þess"
            L" að færa músina yfir þær. Slökktu til að fylgja stillingu Windows. Breytingin endurhleður Start"
            L" þegar hún er virkjuð.\r\n\r\nBjóða alltaf að opna staðsetningu skráar:\r\nBætir skipun í "
            L"valmynd forrits til að opna staðsetningu skrár þess.\r\n\r\nStillingatákn:\r\nSjálfgefið virkt."
            L" Sýnir upprunalega stillingahnappinn í vinstri dálki þéttu Start-valmyndarinnar. Hann opnar "
            L"sömu Windows-stillingar og Win+I.\r\n\r\nSKRÁASAFN\r\nYfirgripsmiklar samhengisvalmyndir "
            L"Windows 10:\r\nNotar samhengisvalmyndir í Windows 10-stíl fyrir skrár og möppur.\r\n\r\nFela "
            L"skrár og möppur sem byrja á punkti:\r\nNöfn sem byrja á punkti (eins og .git) eru merkt falin í"
            L" skráalista. Eiginleikum á diski er ekki breytt. Valið er vistað og er virkt í upphafi. "
            L"Endurnýjaðu möppuna eftir breytingu; birting falinna skráa sýnir þessi atriði "
            L"áfram.\r\n\r\nFela titil og tákn í File Explorer:\r\nFelur titil og tákn á titilstikum "
            L"möppuglugga Skráarkönnuðar.\r\n\r\nALMENNT\r\nTungumál forrits:\r\nVeldu tungumál í stillingum;"
            L" valið vistast fyrir næstu ræsingu. Fyrst er notað tungumál Windows-viðmótsins eða bandarísk "
            L"enska. Innbyggð hjálp virkar án nettengingar.\r\n\r\nVista stillingar á XML-sniði:\r\nÞegar "
            L"þessi valkostur er virkur eru stillingar og staðsetningar glugga vistaðar í "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Annars eru þær vistaðar í "
            L"Windows-skrásetningunni.\r\n\r\nRæsa með Windows:\r\nRæsir Pilox sjálfkrafa þegar þú skráir þig"
            L" inn í Windows. Virkjaðu sjálfvirka ræsingu aftur ef þú færir forritið í aðra "
            L"möppu.\r\n\r\nVara við óvistuðum breytingum:\r\nÞegar stillingum er lokað með óvistaðar "
            L"breytingar er spurt hvort eigi að vista þær. Viðvörunin er sjálfgefið virk og hægt er að "
            L"slökkva á henni á flipanum Almennt.\r\n\r\nFlytja inn XML… / Flytja út XML…:\r\nÚtflutningur "
            L"vistar og virkjar fyrst núverandi val og vistar síðan afrit í valda XML-skrá. Innflutningur "
            L"skiptir vistuðum valkostum út fyrir stillingar úr XML-skrá og virkjar þær "
            L"strax.\r\n\r\nHJÁLP\r\nF1 — Hjálp.\r\n\r\nÍ Hjálp og Um opnar Ctrl+F leit, F3 og Shift+F3 finna"
            L" næstu og fyrri samsvörun og Ctrl+P opnar prentun. Pilox heldur áfram að keyra þegar þessum "
            L"gluggum er lokað.\r\n\r\nLeitar í texta núverandi Hjálpar- eða Um-glugga. Hægt er að greina á "
            L"milli há- og lágstafa, leita að heilum orðum, takmarka samsvörun við upphaf eða enda línu, nota"
            L" reglulegar segðir og leita afturábak.\r\n\r\nLeit geymir allt að 30 leitarskilyrði og "
            L"tilheyrandi leitarvalkosti á meðan núverandi lota stendur yfir.\r\n\r\nSAMHÆFNI\r\nPilox er "
            L"ætlað fyrir Windows 8, Windows Server 2012 og nýrri útgáfur. Sumar aðgerðir krefjast Windows 11"
            L" x64. Valkostir sem eiga ekki við um kerfið eru gráir og óvirkir."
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
            L"menyen.\r\n\r\nInnstillinger · Hjelp · Om · Avslutt\r\n\r\nINNSTILLINGER\r\nLagre:\r\nLagrer og"
            L" tar i bruk innstillingene og lukker vinduet.\r\n\r\nAvbryt:\r\nForkaster endringer som ikke er"
            L" tatt i bruk.\r\n\r\nBruk:\r\nLagrer og tar i bruk innstillingene og holder vinduet "
            L"åpent.\r\n\r\nAktiveringsfeil sletter ikke lagrede valg.\r\n\r\nDen valgte fanen og vinduenes "
            L"tilstand lagres i det valgte lageret. Musehjulet over faneoverskrifter som ikke får plass, "
            L"ruller overskriftene uten å endre den valgte fanen.\r\n\r\nVINDUER\r\nAlt+Tab i Windows "
            L"10-stil:\r\nUavhengig Alt+Tab-vindusbytter med forhåndsvisninger. Deaktivering gjenoppretter "
            L"den tidligere vindusbytteren.\r\n\r\nFirkantede vindushjørner:\r\nEndrer avrundede "
            L"vindushjørner til firkantede.\r\n\r\nVINDUSUTSEENDE\r\n1. Systemstandard\r\n2. Tittellinjer "
            L"uten tema\r\n3. Windows Basic-tittellinjer\r\n4. Windows Standard-tittellinjer\r\n5. Windows "
            L"Classic-tittellinjer\r\n\r\nSystemstandard gjenoppretter systemrammen. Windows "
            L"Basic-tittellinjer, Windows Standard-tittellinjer og Windows Classic-tittellinjer endrer bare "
            L"tittellinjer og rammer, ikke kontrollene inne i vinduene.\r\n\r\nTittellinjer uten "
            L"tema:\r\nEndrer bare tittellinjer og vindusrammer. Kontrollelementene i vinduene forblir "
            L"uendret.\r\n\r\nMappevinduene i Filutforsker er fortsatt "
            L"unntatt.\r\n\r\nOPPGAVELINJE\r\nKompakt oppgavelinje:\r\nGjør oppgavelinjen i Windows 11 mer "
            L"kompakt. Deaktivering eller avslutning gjenoppretter det opprinnelige oppsettet.\r\n\r\nBruk "
            L"volumkontrollen i retrostil:\r\nAvkrysset: den opprinnelige volumkontrollen fra Windows 7. Ikke"
            L" avkrysset: kontrollen fra Windows 10. Krever den kompakte oppgavelinjen.\r\n\r\nAnimer pilen "
            L"for skjulte ikoner:\r\nDeaktivering holder pilen for skjulte ikoner i ro.\r\n\r\nVed første "
            L"bruk kan det være nødvendig å laste ned filer fra internett. Etter en manuell start vises "
            L"fremdriften og anslått gjenværende tid. Vinduet er skjult ved automatisk oppstart med "
            L"Windows.\r\n\r\nSTART-MENY\r\nKompakt Start-meny:\r\nViser den opprinnelige Start-menyen fra "
            L"Windows 10 uavhengig av oppgavelinjen. Deaktivering eller avslutning gjenoppretter forrige "
            L"modus. Krever Windows 11 x64.\r\n\r\nDeaktiver jevn rulling:\r\nI den kompakte Start-menyen "
            L"slår «Deaktiver jevn rulling» av jevn rulling med musehjulet; la boksen være umerket for å "
            L"beholde den opprinnelige rullingen.\r\n\r\nVis alltid rullefelt:\r\nSlått på som standard. "
            L"Nødvendige rullefelt i kompakt Start forblir synlige uten at pekeren holdes over dem. Slå av "
            L"for å følge Windows-innstillingen. Når endringen tas i bruk, lastes Start inn på "
            L"nytt.\r\n\r\nTilby alltid å åpne filplasseringen:\r\nLegger til en kommando i appens meny som "
            L"åpner plasseringen til filen.\r\n\r\nInnstillinger-ikon:\r\nSlått på som standard. Viser den "
            L"opprinnelige Innstillinger-knappen i venstre kolonne i kompakt Start. Den åpner de samme "
            L"Windows-innstillingene som Win+I.\r\n\r\nFILUTFORSKER\r\nEngasjerende hurtigmenyer fra Windows "
            L"10:\r\nBruker hurtigmenyer i Windows 10-stil for filer og mapper.\r\n\r\nSkjul filer og mapper "
            L"som begynner med punktum:\r\nNavn som begynner med punktum (som .git), rapporteres som skjulte "
            L"i mappelister. Attributtene på disken endres ikke. Valget lagres og er aktivert i "
            L"utgangspunktet. Oppdater mappen etter endringen; visning av skjulte filer viser fortsatt disse "
            L"elementene.\r\n\r\nSkjul tittel og ikon i Filutforsker:\r\nSkjuler tittel og ikon i "
            L"tittellinjene til Filutforskers mappevinduer.\r\n\r\nGENERELT\r\nProgramspråk:\r\nVelg språk i "
            L"innstillingene; valget lagres til neste oppstart. Første gang brukes språket i "
            L"Windows-grensesnittet eller amerikansk engelsk. Den innebygde hjelpen fungerer uten "
            L"nettforbindelse.\r\n\r\nLagre innstillinger i XML:\r\nNår dette valget er aktivert, lagres "
            L"innstillinger og vindusplasseringer i %AppData%\\FortSoft\\Pilox\\settings.xml. Ellers lagres "
            L"de i Windows-registeret.\r\n\r\nStart med Windows:\r\nStarter Pilox automatisk når du logger på"
            L" Windows. Aktiver automatisk oppstart på nytt hvis du flytter programmet til en annen "
            L"mappe.\r\n\r\nAdvar om ulagrede endringer:\r\nNår innstillinger lukkes med ulagrede endringer, "
            L"blir du spurt om å lagre dem. Advarselen er aktivert som standard og kan slås av på fanen "
            L"Generelt.\r\n\r\nImporter XML… / Eksporter XML…:\r\nEksport lagrer og tar først i bruk "
            L"gjeldende valg, og lagrer deretter en kopi i den valgte XML-filen. Import erstatter de lagrede "
            L"valgene med innstillinger fra en XML-fil og tar dem i bruk med en gang.\r\n\r\nHJELP\r\nF1 — "
            L"Hjelp.\r\n\r\nI Hjelp og Om åpner Ctrl+F søk, F3 og Skift+F3 finner neste og forrige treff, og "
            L"Ctrl+P åpner utskrift. Pilox fortsetter å kjøre når disse skjemaene lukkes.\r\n\r\nSøker i "
            L"teksten i det gjeldende Hjelp- eller Om-vinduet. Du kan skille mellom store og små bokstaver, "
            L"søke etter hele ord, begrense treff til begynnelsen eller slutten av en linje, bruke regulære "
            L"uttrykk og søke bakover.\r\n\r\nSøk husker opptil 30 uttrykk og tilhørende søkevalg i den "
            L"gjeldende økten.\r\n\r\nKOMPATIBILITET\r\nPilox er beregnet på Windows 8, Windows Server 2012 "
            L"og nyere. Noen funksjoner krever Windows 11 x64. Alternativer som ikke gjelder for systemet, er"
            L" nedtonet og utilgjengelige."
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
            L"menyn.\r\n\r\nInställningar · Hjälp · Om · Avsluta\r\n\r\nINSTÄLLNINGAR\r\nSpara:\r\nSparar och"
            L" verkställer inställningarna och stänger fönstret.\r\n\r\nAvbryt:\r\nIgnorerar ändringar som "
            L"ännu inte har verkställts.\r\n\r\nVerkställ:\r\nSparar och verkställer inställningarna och "
            L"håller fönstret öppet.\r\n\r\nAktiveringsfel tar inte bort sparade val.\r\n\r\nDen valda fliken"
            L" och fönstrens tillstånd sparas i den valda lagringen. Mushjulet över flikrubriker som inte får"
            L" plats rullar rubrikerna utan att ändra den valda fliken.\r\n\r\nFÖNSTER\r\nAlt+Tab i Windows "
            L"10-stil:\r\nOberoende Alt+Tab-fönsterväxlare med förhandsvisningar. Inaktivering återställer "
            L"den tidigare fönsterväxlaren.\r\n\r\nFyrkantiga fönsterhörn:\r\nÄndrar rundade fönsterhörn till"
            L" fyrkantiga.\r\n\r\nFÖNSTERUTSEENDE\r\n1. Systemstandard\r\n2. Namnlister utan tema\r\n3. "
            L"Windows Basic-namnlister\r\n4. Windows Standard-namnlister\r\n5. Windows "
            L"Classic-namnlister\r\n\r\nSystemstandard återställer systemramen. Windows Basic-namnlister, "
            L"Windows Standard-namnlister och Windows Classic-namnlister ändrar bara namnlister och ramar, "
            L"inte kontrollerna inne i fönstren.\r\n\r\nNamnlister utan tema:\r\nÄndrar bara namnlister och "
            L"fönsterramar. Kontrollerna i fönstren förblir oförändrade.\r\n\r\nUtforskarens mappfönster är "
            L"fortsatt undantagna.\r\n\r\nAKTIVITETSFÄLT\r\nKompakt aktivitetsfält:\r\nGör aktivitetsfältet i"
            L" Windows 11 mer kompakt. Inaktivering eller avslut återställer den ursprungliga "
            L"layouten.\r\n\r\nAnvänd volymkontrollen i retrostil:\r\nMarkerat: den ursprungliga "
            L"volymkontrollen i Windows 7. Avmarkerat: kontrollen i Windows 10. Kräver det kompakta "
            L"aktivitetsfältet.\r\n\r\nAnimera pilen för dolda ikoner:\r\nOm alternativet stängs av förblir "
            L"pilen för dolda ikoner stilla.\r\n\r\nVid första användningen kan filer behöva hämtas från "
            L"internet. Efter en manuell start visas förloppet och den uppskattade återstående tiden. "
            L"Fönstret är dolt vid automatisk start med Windows.\r\n\r\nSTART-MENYN\r\nKompakt "
            L"Start-meny:\r\nVisar den ursprungliga Start-menyn från Windows 10 oberoende av "
            L"aktivitetsfältet. Avaktivering eller avslutning återställer föregående läge. Kräver Windows 11 "
            L"x64.\r\n\r\nInaktivera mjuk rullning:\r\nI den kompakta Start-menyn stänger ”Inaktivera mjuk "
            L"rullning” av mjuk rullning med mushjulet; lämna rutan omarkerad för att behålla den "
            L"ursprungliga rullningen.\r\n\r\nVisa alltid rullningslister:\r\nAktiverat som standard. I "
            L"kompakt Start förblir nödvändiga rullningslister synliga utan att muspekaren hålls över dem. "
            L"Stäng av för att följa Windows-inställningen. När ändringen tillämpas läses Start in på "
            L"nytt.\r\n\r\nErbjud alltid att öppna filsökvägen:\r\nLägger till ett kommando i appens meny som"
            L" öppnar filens plats.\r\n\r\nIkonen Inställningar:\r\nAktiverat som standard. Visar den "
            L"ursprungliga knappen Inställningar i vänsterspalten i kompakt Start. Den öppnar samma "
            L"Windows-inställningar som Win+I.\r\n\r\nUTFORSKAREN\r\nWindows 10:s immersiva "
            L"snabbmenyer:\r\nAnvänder snabbmenyer i Windows 10-stil för filer och mappar.\r\n\r\nDölj filer "
            L"och mappar som börjar med en punkt:\r\nNamn som börjar med en punkt (som .git) rapporteras som "
            L"dolda i mapplistor. Attributen på disken ändras inte. Valet sparas och är aktiverat från "
            L"början. Uppdatera mappen efter ändringen; visning av dolda filer visar fortfarande dessa "
            L"objekt.\r\n\r\nDölj Utforskarens titel och ikon:\r\nDöljer titel och ikon i namnlisterna på "
            L"Utforskarens mappfönster.\r\n\r\nALLMÄNT\r\nProgramspråk:\r\nVälj språk i inställningarna; "
            L"valet sparas till nästa start. Första gången används Windows-gränssnittets språk eller "
            L"amerikansk engelska. Den inbyggda hjälpen fungerar utan internetanslutning.\r\n\r\nSpara "
            L"inställningar i XML:\r\nNär alternativet är aktiverat sparas inställningar och "
            L"fönsterpositioner i %AppData%\\FortSoft\\Pilox\\settings.xml. Annars sparas de i "
            L"Windows-registret.\r\n\r\nStarta med Windows:\r\nStartar Pilox automatiskt när du loggar in i "
            L"Windows. Aktivera automatisk start igen om du flyttar programmet till en annan "
            L"mapp.\r\n\r\nVarna för osparade ändringar:\r\nNär inställningarna stängs med osparade ändringar"
            L" visas en fråga om de ska sparas. Varningen är aktiverad som standard och kan stängas av på "
            L"fliken Allmänt.\r\n\r\nImportera XML… / Exportera XML…:\r\nExport sparar och verkställer först "
            L"de aktuella valen och sparar sedan en kopia i den valda XML-filen. Import ersätter de sparade "
            L"valen med inställningar från en XML-fil och verkställer dem direkt.\r\n\r\nHJÄLP\r\nF1 — "
            L"Hjälp.\r\n\r\nI Hjälp och Om öppnar Ctrl+F sökning, F3 och Skift+F3 hittar nästa och föregående"
            L" träff och Ctrl+P öppnar utskrift. Pilox fortsätter att köras när dessa formulär "
            L"stängs.\r\n\r\nSöker i texten i det aktuella Hjälp- eller Om-fönstret. Du kan skilja mellan "
            L"stora och små bokstäver, söka efter hela ord, begränsa träffar till början eller slutet av en "
            L"rad, använda reguljära uttryck och söka bakåt.\r\n\r\nSökningen kommer ihåg upp till 30 uttryck"
            L" och deras sökalternativ under den aktuella sessionen.\r\n\r\nKOMPATIBILITET\r\nPilox är avsett"
            L" för Windows 8, Windows Server 2012 och senare. Vissa funktioner kräver Windows 11 x64. "
            L"Alternativ som inte gäller för systemet är nedtonade och otillgängliga."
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
            L"tıklayın.\r\n\r\nAyarlar · Yardım · Hakkında · Çıkış\r\n\r\nAYARLAR\r\nKaydet:\r\nAyarları "
            L"kaydeder, uygular ve pencereyi kapatır.\r\n\r\nİptal:\r\nHenüz uygulanmamış değişiklikleri "
            L"iptal eder.\r\n\r\nUygula:\r\nAyarları kaydeder, uygular ve pencereyi açık "
            L"tutar.\r\n\r\nEtkinleştirme hataları kaydedilmiş seçimleri silmez.\r\n\r\nSeçilen sekme ve "
            L"pencere durumu, seçilen depolama konumuna kaydedilir. Taşan sekme başlıkları üzerindeki fare "
            L"tekerleği, seçili sekmeyi değiştirmeden başlıkları kaydırır.\r\n\r\nPENCERELER\r\nWindows 10 "
            L"tarzında Alt+Tab:\r\nPencere önizlemeleri sunan bağımsız Alt+Tab değiştiricisi. Kapatıldığında "
            L"önceki değiştirici geri yüklenir.\r\n\r\nKare pencere köşeleri:\r\nYuvarlatılmış pencere "
            L"köşelerini keskin köşelere dönüştürür.\r\n\r\nPENCERE GÖRÜNÜMÜ\r\n1. Sistem\r\n2. Temasız "
            L"başlık çubukları\r\n3. Windows Basic başlıkları\r\n4. Windows Standard başlıkları\r\n5. Windows"
            L" Classic başlıkları\r\n\r\nSistem, sistem çerçevesini geri yükler. Windows Basic başlıkları, "
            L"Windows Standard başlıkları ve Windows Classic başlıkları yalnızca başlık çubuklarını ve "
            L"çerçeveleri değiştirir; pencerelerin içindeki denetimleri değiştirmez.\r\n\r\nTemasız başlık "
            L"çubukları:\r\nYalnızca başlık çubuklarını ve pencere çerçevelerini değiştirir. İç denetimler "
            L"değişmez.\r\n\r\nDosya Gezgini klasör pencereleri hariç tutulmaya devam eder.\r\n\r\nGÖREV "
            L"ÇUBUĞU\r\nKompakt görev çubuğu:\r\nWindows 11 görev çubuğunu daha kompakt hâle getirir. Kapatma"
            L" veya çıkış özgün düzeni geri yükler.\r\n\r\nRetro ses düzeyi denetimini kullan:\r\nİşaretli: "
            L"özgün Windows 7 ses denetimi. İşaretsiz: Windows 10 denetimi. Kompakt görev çubuğu "
            L"gerektirir.\r\n\r\nGizli simgeler okunu canlandır:\r\nKapatıldığında gizli simgeler oku sabit "
            L"kalır.\r\n\r\nİlk kullanımda gerekli dosyaların internetten indirilmesi gerekebilir. Elle "
            L"başlatıldığında indirme ilerlemesi ve tahmini kalan süre gösterilir. Windows ile otomatik "
            L"başlatıldığında pencere gizli kalır.\r\n\r\nBAŞLAT MENÜSÜ\r\nKompakt Başlat menüsü:\r\nGörev "
            L"çubuğundan bağımsız olarak özgün Windows 10 Başlat menüsünü gösterir. Devre dışı bırakmak veya "
            L"çıkmak önceki modu geri yükler. Windows 11 x64 gerektirir.\r\n\r\nYumuşak kaydırmayı devre dışı"
            L" bırak:\r\nKompakt Başlat menüsünde “Yumuşak kaydırmayı devre dışı bırak” fare tekerleğiyle "
            L"yumuşak kaydırmayı kapatır; özgün kaydırmayı korumak için kutuyu işaretsiz "
            L"bırakın.\r\n\r\nKaydırma çubuklarını her zaman göster:\r\nVarsayılan olarak açıktır. Kompakt "
            L"Başlat’ta gerekli kaydırma çubukları, imleç üzerine getirilmeden görünür kalır. Windows ayarını"
            L" izlemek için kapatın. Bu değişikliği uygulamak Başlat’ı yeniden yükler.\r\n\r\nDosya konumunu "
            L"açmayı her zaman sun:\r\nUygulamanın menüsüne dosya konumunu açan bir komut "
            L"ekler.\r\n\r\nAyarlar simgesi:\r\nVarsayılan olarak açıktır. Kompakt Başlat’ın sol sütununda "
            L"özgün Ayarlar düğmesini gösterir. Win+I ile aynı Windows Ayarlarını açar.\r\n\r\nDOSYA "
            L"GEZGİNİ\r\nWindows 10 sürükleyici bağlam menüleri:\r\nDosya ve klasörler için Windows 10 tarzı "
            L"bağlam menülerini kullanır.\r\n\r\nNoktayla başlayan dosya ve klasörleri gizle:\r\nNoktayla "
            L"başlayan adlar (.git gibi) dizin listelerinde gizli olarak bildirilir. Diskteki öznitelikler "
            L"değişmez. Seçim kaydedilir ve başlangıçta açıktır. Değişiklikten sonra klasörü yenileyin; gizli"
            L" dosyaları gösterme seçeneği bu öğeleri yine gösterir.\r\n\r\nDosya Gezgini başlığını ve "
            L"simgesini gizle:\r\nDosya Gezgini klasör pencerelerinin başlık çubuklarındaki başlığı ve "
            L"simgeyi gizler.\r\n\r\nGENEL\r\nUygulama dili:\r\nAyarlardan dili seçin; seçiminiz sonraki "
            L"başlatma için kaydedilir. Başlangıçta Windows arayüzünün dili, desteklenmiyorsa ABD İngilizcesi"
            L" kullanılır. Yerleşik yardım çevrimdışı çalışır.\r\n\r\nAyarları XML biçiminde kaydet:\r\nBu "
            L"seçenek etkinleştirildiğinde ayarlar ve pencere konumları "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml dosyasına kaydedilir. Aksi halde Windows kayıt "
            L"defterine kaydedilir.\r\n\r\nWindows ile başlat:\r\nWindows oturumu açıldığında Pilox’u "
            L"otomatik olarak başlatır. Programı başka bir klasöre taşıdıktan sonra otomatik başlatmayı "
            L"yeniden etkinleştirin.\r\n\r\nKaydedilmemiş değişiklikler için uyar:\r\nKaydedilmemiş "
            L"değişikliklerle ayarlar kapatılırken değişikliklerin kaydedilip kaydedilmeyeceği sorulur. Bu "
            L"uyarı varsayılan olarak açıktır ve Genel sekmesinden kapatılabilir.\r\n\r\nXML içe aktar… / XML"
            L" dışa aktar…:\r\nDışa aktarma önce geçerli seçimleri kaydedip uygular, ardından seçilen XML "
            L"dosyasına bir kopyasını kaydeder. İçe aktarma, kaydedilmiş seçimleri XML dosyasındaki ayarlarla"
            L" değiştirir ve hemen uygular.\r\n\r\nYARDIM\r\nF1 — Yardım.\r\n\r\nYardım ve Hakkında "
            L"pencerelerinde Ctrl+F aramayı açar, F3 ve Shift+F3 sonraki ve önceki eşleşmeyi bulur, Ctrl+P "
            L"yazdırmayı açar. Bu pencereleri kapatmak Pilox’u kapatmaz.\r\n\r\nGeçerli Yardım veya Hakkında "
            L"penceresindeki metni arar. Büyük/küçük harfe duyarlı arama, tam sözcük arama, satır başı veya "
            L"sonuyla sınırlama, düzenli ifade kullanımı ve geriye doğru arama seçenekleri "
            L"vardır.\r\n\r\nArama, geçerli oturum boyunca en fazla 30 ifadeyi ve bunların arama "
            L"seçeneklerini hatırlar.\r\n\r\nUYUMLULUK\r\nPilox, Windows 8, Windows Server 2012 ve sonrası "
            L"için tasarlanmıştır. Bazı özellikler Windows 11 x64 gerektirir. Sisteme uygulanamayan "
            L"seçenekler gri ve devre dışı gösterilir."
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
            L"ikoonil.\r\n\r\nSätted · Spikker · Teave · Välju\r\n\r\nSÄTTED\r\nSalvesta:\r\nSalvestab ja "
            L"rakendab sätted ning sulgeb akna.\r\n\r\nLoobu:\r\nLoobub muudatustest, mida pole veel "
            L"rakendatud.\r\n\r\nRakenda:\r\nSalvestab ja rakendab sätted ning jätab akna "
            L"avatuks.\r\n\r\nRakendamisvead ei kustuta salvestatud valikuid.\r\n\r\nValitud vahekaart ja "
            L"akende olek salvestatakse valitud salvestuskohta. Hiireratas üleulatuvate vahekaardipäiste "
            L"kohal kerib päiseid valitud vahekaarti muutmata.\r\n\r\nAKNAD\r\nAlt+Tab Windows 10 "
            L"stiilis:\r\nSõltumatu Alt+Tab-aknavahetaja akende eelvaadetega. Väljalülitamine taastab eelmise"
            L" aknavahetaja.\r\n\r\nKandilised aknanurgad:\r\nMuudab ümarad aknanurgad "
            L"kandiliseks.\r\n\r\nAKENDE KUJUNDUS\r\n1. Süsteemne\r\n2. Kujunduseta tiitliribad\r\n3. Windows"
            L" Basicu tiitliribad\r\n4. Windows Standard tiitliribad\r\n5. Windows Classic "
            L"tiitliribad\r\n\r\nSüsteemne taastab süsteemi aknaraami. Windows Basicu tiitliribad, Windows "
            L"Standard tiitliribad ja Windows Classic tiitliribad muudavad ainult tiitliribasid ja raame, "
            L"mitte akende sisemisi juhtelemente.\r\n\r\nKujunduseta tiitliribad:\r\nMuudab ainult "
            L"tiitliribasid ja aknaraame. Akende sisemised juhtelemendid jäävad muutmata.\r\n\r\nFile "
            L"Exploreri kaustaaknad jäävad välja.\r\n\r\nTEGUMIRIBA\r\nKompaktne tegumiriba:\r\nMuudab "
            L"Windows 11 tegumiriba kompaktsemaks. Keelamine või väljumine taastab algse "
            L"paigutuse.\r\n\r\nKasuta retrostiilis helitugevuse regulaatorit:\r\nMärgitud: Windows 7 algne "
            L"helitugevuse juhtimine. Märkimata: Windows 10 juhtimine. Vajab kompaktset "
            L"tegumiriba.\r\n\r\nAnimeeri peidetud ikoonide noolt:\r\nKeelamisel jääb peidetud ikoonide nool "
            L"liikumatuks.\r\n\r\nEsimesel kasutamisel võib olla vaja faile internetist alla laadida. Käsitsi"
            L" käivitamisel kuvatakse allalaadimise edenemine ja hinnanguline järelejäänud aeg. Windowsiga "
            L"automaatsel käivitamisel jääb aken peidetuks.\r\n\r\nMENÜÜ START\r\nKompaktne "
            L"Start-menüü:\r\nKuvab Windows 10 algse Start-menüü tegumiribast sõltumatult. Väljalülitamine "
            L"või väljumine taastab eelmise režiimi. Vajalik on Windows 11 x64.\r\n\r\nKeela sujuv "
            L"kerimine:\r\nKompaktses Start-menüüs lülitab „Keela sujuv kerimine“ sujuva hiirerattaga "
            L"kerimise välja; algse kerimise säilitamiseks jätke ruut märkimata.\r\n\r\nKuva kerimisribad "
            L"alati:\r\nVaikimisi sisse lülitatud. Kompaktses Start-menüüs jäävad vajalikud kerimisribad "
            L"nähtavaks ka ilma hiirega osutamata. Lülita välja, et järgida Windowsi sätet. Muudatuse "
            L"rakendamine laadib Start-menüü uuesti.\r\n\r\nPaku alati faili asukoha avamist:\r\nLisab "
            L"rakenduse menüüsse käsu selle faili asukoha avamiseks.\r\n\r\nSätete ikoon:\r\nVaikimisi sisse "
            L"lülitatud. Kuvab kompaktse Start-menüü vasakus veerus algse sätete nupu. See avab samad "
            L"Windowsi sätted nagu Win+I.\r\n\r\nFAILIHALDUR\r\nWindows 10 kaasahaaravad "
            L"kontekstimenüüd:\r\nKasutab failide ja kaustade jaoks Windows 10 stiilis "
            L"kontekstimenüüsid.\r\n\r\nPeida punktiga algavad failid ja kaustad:\r\nPunktiga algavad nimed "
            L"(nt .git) kuvatakse kaustaloendis peidetuna. Kettal olevaid atribuute ei muudeta. Valik "
            L"salvestatakse ja on alguses sisse lülitatud. Pärast muutmist värskendage kausta; peidetud "
            L"failide kuvamine näitab ka neid üksusi.\r\n\r\nPeida Exploreri pealkiri ja ikoon:\r\nPeidab "
            L"tiitli ja ikooni File Exploreri kaustaakende tiitliribadel.\r\n\r\nÜLDINE\r\nRakenduse "
            L"keel:\r\nValige keel sätetest; valik salvestatakse järgmiseks käivituseks. Algul kasutatakse "
            L"Windowsi kasutajaliidese keelt või USA inglise keelt. Sisseehitatud abi töötab "
            L"võrguühenduseta.\r\n\r\nSalvesta sätted XML-vormingus:\r\nKui see valik on sisse lülitatud, "
            L"salvestatakse sätted ja akende asukohad faili %AppData%\\FortSoft\\Pilox\\settings.xml. Muidu "
            L"salvestatakse need Windowsi registrisse.\r\n\r\nKäivita koos Windowsiga:\r\nKäivitab Piloxi "
            L"automaatselt Windowsi sisselogimisel. Kui teisaldate programmi teise kausta, lubage automaatne "
            L"käivitamine uuesti.\r\n\r\nHoiata salvestamata muudatuste eest:\r\nSalvestamata muudatustega "
            L"sätete sulgemisel küsitakse, kas muudatused salvestada. Hoiatus on vaikimisi sisse lülitatud ja"
            L" selle saab vahekaardil Üldine välja lülitada.\r\n\r\nImpordi XML… / Ekspordi XML…:\r\nEksport "
            L"salvestab ja rakendab kõigepealt praegused valikud ning salvestab seejärel koopia valitud "
            L"XML-faili. Import asendab salvestatud valikud XML-faili sätetega ja rakendab need "
            L"kohe.\r\n\r\nSPIKKER\r\nF1 — Spikker.\r\n\r\nSpikris ja teabeaknas avab Ctrl+F otsingu, F3 ja "
            L"Shift+F3 leiavad järgmise ja eelmise vaste ning Ctrl+P avab printimise. Nende akende sulgemine "
            L"ei sulge Piloxit.\r\n\r\nOtsib teksti praeguses spikri- või teabeaknas. Saate eristada "
            L"suurtähti, otsida terveid sõnu, piirata vasteid rea alguse või lõpuga, kasutada "
            L"regulaaravaldisi ja otsida tagasisuunas.\r\n\r\nOtsing jätab praeguse seansi jooksul meelde "
            L"kuni 30 avaldist ja nende otsinguvalikud.\r\n\r\nÜHILDUVUS\r\nPilox on mõeldud Windows 8, "
            L"Windows Server 2012 ja uuemate jaoks. Mõni funktsioon nõuab Windows 11 x64. Süsteemile "
            L"sobimatud valikud on hallid ja keelatud."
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
            L"oscailt.\r\n\r\nSocruithe · Cabhair · Maidir leis · "
            L"Scoir\r\n\r\nSOCRUITHE\r\nSábháil:\r\nSábhálann agus cuireann sé na socruithe i bhfeidhm, agus "
            L"dúnann sé an fhuinneog.\r\n\r\nCealaigh:\r\nCuireann sé athruithe nár cuireadh i bhfeidhm fós "
            L"ar ceal.\r\n\r\nCuir i bhfeidhm:\r\nSábhálann agus cuireann sé na socruithe i bhfeidhm, agus "
            L"coinníonn sé an fhuinneog ar oscailt.\r\n\r\nNí scriosann teipeanna gníomhachtaithe roghanna "
            L"sábháilte.\r\n\r\nSábháiltear an cluaisín roghnaithe agus staid na bhfuinneog sa stóras "
            L"roghnaithe. Scrollálann roth na luiche thar cheanntásca cluaisíní nach bhfuil spás dóibh gan an"
            L" cluaisín roghnaithe a athrú.\r\n\r\nFUINNEOGA\r\nAlt+Tab i stíl Windows 10:\r\nMalartóir "
            L"fuinneog Alt+Tab neamhspleách le réamhamhairc. Athchóirítear an seanmhalartóir nuair a "
            L"dhíchumasaítear é.\r\n\r\nCúinní cearnacha fuinneog:\r\nAthraíonn sé coirnéil chruinne fuinneog"
            L" go coirnéil chearnacha.\r\n\r\nCUMA NA BHFUINNEOG\r\n1. Réamhshocrú córais\r\n2. Barraí teidil"
            L" gan téama\r\n3. Teidil Windows Basic\r\n4. Teidil Windows Standard\r\n5. Teidil Windows "
            L"Classic\r\n\r\nAthchóiríonn Réamhshocrú córais fráma an chórais. Ní athraíonn Teidil Windows "
            L"Basic, Teidil Windows Standard agus Teidil Windows Classic ach barraí teidil agus frámaí, gan "
            L"na rialtáin laistigh de na fuinneoga a athrú.\r\n\r\nBarraí teidil gan téama:\r\nNí athraíonn "
            L"sé ach barraí teidil agus frámaí fuinneog. Fanann na rialtáin laistigh de na fuinneoga gan "
            L"athrú.\r\n\r\nFanann fuinneoga fillteán File Explorer eisiata.\r\n\r\nTASCBHARRA\r\nTascbharra "
            L"dlúth:\r\nDéanann sé tascbharra Windows 11 níos dlúithe. Athchóirítear an leagan amach bunaidh "
            L"nuair a dhíchumasaítear é nó nuair a scoirtear.\r\n\r\nÚsáid an rialtán fuaime i stíl "
            L"retró:\r\nTiceáilte: bunrialtán airde fuaime Windows 7. Gan tic: rialtán Windows 10. Teastaíonn"
            L" an tascbharra dlúth.\r\n\r\nBeoigh saighead na ndeilbhíní folaithe:\r\nFágann díchumasú an "
            L"tsaighead deilbhíní folaithe ina stad.\r\n\r\nAr an gcéad úsáid, d’fhéadfadh go mbeadh gá "
            L"comhaid a íoslódáil ón idirlíon. Tar éis tosú de láimh, taispeántar dul chun cinn agus an t-am "
            L"measta atá fágtha. Fanann an fhuinneog i bhfolach nuair a thosaíonn Pilox go huathoibríoch le "
            L"Windows.\r\n\r\nROGHCHLÁR TOSAIGH\r\nRoghchlár Tosaigh dlúth:\r\nTaispeánann sé roghchlár "
            L"Tosaigh bunaidh Windows 10 go neamhspleách ar an tascbharra. Athchóirítear an modh roimhe nuair"
            L" a dhíchumasaítear é nó nuair a scoirtear. Teastaíonn Windows 11 x64.\r\n\r\nDíchumasaigh "
            L"scrollú mín:\r\nSa roghchlár Tosaigh dlúth, múchann “Díchumasaigh scrollú mín” scrollú mín le "
            L"roth na luiche; fág an bosca gan tic chun an bunscrollú a choinneáil.\r\n\r\nTaispeáin barraí "
            L"scrollaithe i gcónaí:\r\nCumasaithe de réir réamhshocraithe. Fanann barraí scrollaithe "
            L"riachtanacha le feiceáil i Start dlúth gan an pointeoir a chur os a gcionn. Díchumasaigh é chun"
            L" socrú Windows a leanúint. Athlódálann cur i bhfeidhm an athraithe seo Start.\r\n\r\nTairg "
            L"suíomh an chomhaid a oscailt i gcónaí:\r\nCuireann sé ordú le roghchlár feidhmchláir chun "
            L"suíomh a chomhaid a oscailt.\r\n\r\nDeilbhín Socruithe:\r\nCumasaithe de réir réamhshocraithe. "
            L"Taispeánann sé an cnaipe Socruithe bunaidh sa cholún ar chlé de Start dlúth. Osclaíonn sé na "
            L"Socruithe Windows céanna le Win+I.\r\n\r\nTAISCÉALAÍ\r\nRoghchláir chomhthéacs tumthacha "
            L"Windows 10:\r\nÚsáideann sé roghchláir chomhthéacs i stíl Windows 10 do chomhaid agus "
            L"fillteáin.\r\n\r\nFolaigh comhaid agus fillteáin a thosaíonn le ponc:\r\nTuairiscítear "
            L"ainmneacha a thosaíonn le ponc (mar .git) mar ainmneacha folaithe i liostaí eolaire. Ní "
            L"athraítear tréithe ar an diosca. Sábháiltear an rogha agus bíonn sí casta air ar dtús. "
            L"Athnuaigh an fillteán ina dhiaidh; taispeánfar iad fós má thaispeántar comhaid "
            L"fholaithe.\r\n\r\nFolaigh teideal agus deilbhín Explorer:\r\nFolaíonn sé an teideal agus an "
            L"deilbhín i mbarraí teidil fhuinneoga fillteán an Taiscéalaí.\r\n\r\nGINEARÁLTA\r\nTeanga an "
            L"fheidhmchláir:\r\nRoghnaigh an teanga sna socruithe; sábhálfar í don chéad tosú eile. Úsáidtear"
            L" teanga chomhéadan Windows ar dtús, nó Béarla SAM mura dtacaítear léi. Oibríonn an chabhair "
            L"ionsuite as líne.\r\n\r\nSábháil socruithe in XML:\r\nNuair atá an rogha seo cumasaithe, "
            L"sábháiltear na socruithe agus suíomhanna na bhfuinneog in "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Seachas sin, sábháiltear iad i gclárlann "
            L"Windows.\r\n\r\nTosaigh le Windows:\r\nTosaíonn sé Pilox go huathoibríoch nuair a shíníonn tú "
            L"isteach i Windows. Má bhogann tú an clár go fillteán eile, cumasaigh an tosú uathoibríoch "
            L"arís.\r\n\r\nTabhair rabhadh faoi athruithe gan sábháil:\r\nNuair a dhúntar Socruithe le "
            L"hathruithe gan sábháil, fiafraítear an bhfuil siad le sábháil. Tá an rabhadh seo cumasaithe de "
            L"réir réamhshocraithe agus is féidir é a mhúchadh ar an gcluaisín Ginearálta.\r\n\r\nIompórtáil "
            L"XML… / Easpórtáil XML…:\r\nSábhálann easpórtáil na roghanna reatha agus cuireann sí i bhfeidhm "
            L"iad ar dtús, ansin sábhálann sí cóip sa chomhad XML roghnaithe. Cuireann iompórtáil socruithe ó"
            L" chomhad XML in ionad na roghanna sábháilte agus cuireann sí i bhfeidhm iad "
            L"láithreach.\r\n\r\nCABHAIR\r\nF1 — Cabhair.\r\n\r\nIn Cabhair agus Maidir leis, osclaíonn "
            L"Ctrl+F an cuardach, aimsíonn F3 agus Shift+F3 an chéad mheaitseáil eile agus an mheaitseáil "
            L"roimhe, agus osclaíonn Ctrl+P priontáil. Leanann Pilox ag rith nuair a dhúntar na foirmeacha "
            L"seo.\r\n\r\nCuardaíonn sé téacs san fhuinneog reatha Cabhair nó Maidir leis. Is féidir cás "
            L"litreacha nó focail iomlána a mheaitseáil, torthaí a theorannú do thús nó deireadh líne, slonn "
            L"rialta a úsáid agus cuardach siar.\r\n\r\nCuimhníonn an cuardach ar suas le 30 slonn agus a "
            L"roghanna cuardaigh don seisiún reatha.\r\n\r\nCOMHOIRIÚNACHT\r\nTá Pilox dírithe ar Windows 8, "
            L"Windows Server 2012 agus leaganacha níos nuaí. Teastaíonn Windows 11 x64 ó roinnt gnéithe. "
            L"Bíonn roghanna nach mbaineann leis an gcóras liath agus díchumasaithe."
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
            L"Išeiti\r\n\r\nPARAMETRAI\r\nĮrašyti:\r\nIšsaugo ir pritaiko nuostatas bei užveria "
            L"langą.\r\n\r\nAtšaukti:\r\nAtmeta dar nepritaikytus pakeitimus.\r\n\r\nTaikyti:\r\nIšsaugo ir "
            L"pritaiko nuostatas bei palieka langą atvertą.\r\n\r\nPritaikymo klaidos neištrina išsaugotų "
            L"pasirinkimų.\r\n\r\nPasirinktas skirtukas ir langų būsena įrašomi pasirinktoje saugykloje. "
            L"Pelės ratukas virš netelpančių skirtukų antraščių jas slenka nekeisdamas pasirinkto "
            L"skirtuko.\r\n\r\nLANGAI\r\nWindows 10 stiliaus Alt+Tab:\r\nNepriklausomas Alt+Tab langų "
            L"perjungiklis su peržiūromis. Išjungus atkuriamas ankstesnis perjungiklis.\r\n\r\nStatūs langų "
            L"kampai:\r\nPakeičia užapvalintus langų kampus stačiais.\r\n\r\nLANGŲ IŠVAIZDA\r\n1. "
            L"Sistemos\r\n2. Antraštės be temos\r\n3. Windows Basic antraštės\r\n4. Windows Standard "
            L"antraštės\r\n5. Windows Classic antraštės\r\n\r\n„Sistemos“ atkuria sistemos rėmelį. „Windows "
            L"Basic antraštės“, „Windows Standard antraštės“ ir „Windows Classic antraštės“ keičia tik "
            L"pavadinimų juostas ir rėmelius, bet ne langų vidinius valdiklius.\r\n\r\nAntraštės be "
            L"temos:\r\nKeičia tik antraščių juostas ir langų rėmelius. Vidiniai valdikliai lieka "
            L"nepakeisti.\r\n\r\nFailų naršyklės aplankų langai lieka neįtraukti.\r\n\r\nUŽDUOČIŲ "
            L"JUOSTA\r\nKompaktiška užduočių juosta:\r\nPadaro „Windows 11“ užduočių juostą kompaktiškesnę. "
            L"Išjungus ar užvėrus atkuriamas pradinis išdėstymas.\r\n\r\nNaudoti retro stiliaus garsumo "
            L"valdiklį:\r\nPažymėta: originalus Windows 7 garsumo valdiklis. Nepažymėta: Windows 10 "
            L"valdiklis. Reikalinga kompaktiška užduočių juosta.\r\n\r\nAnimuoti paslėptų piktogramų "
            L"rodyklę:\r\nIšjungus paslėptų piktogramų rodyklė lieka nejudanti.\r\n\r\nPirmą kartą naudojant "
            L"gali prireikti atsisiųsti failų iš interneto. Paleidus rankiniu būdu rodoma atsisiuntimo eiga "
            L"ir numatomas likęs laikas. Automatiškai paleidžiant kartu su Windows langas "
            L"nerodomas.\r\n\r\nPRADŽIOS MENIU\r\nKompaktiškas meniu Pradėti:\r\nRodo originalų Windows 10 "
            L"meniu Pradėti nepriklausomai nuo užduočių juostos. Išjungus arba uždarius atkuriamas ankstesnis"
            L" režimas. Reikia Windows 11 x64.\r\n\r\nIšjungti sklandų slinkimą:\r\nKompaktiškame meniu "
            L"Pradėti parinktis „Išjungti sklandų slinkimą“ išjungia sklandų slinkimą pelės ratuku; palikite "
            L"ją nepažymėtą, kad išsaugotumėte pradinį slinkimą.\r\n\r\nVisada rodyti slinkties "
            L"juostas:\r\nĮjungta pagal numatytąją nuostatą. Kompaktiškame pradžios meniu reikalingos "
            L"slinkties juostos matomos neužvedus žymiklio. Išjunkite, kad būtų taikoma Windows nuostata. "
            L"Pritaikius pakeitimą pradžios meniu įkeliamas iš naujo.\r\n\r\nVisada siūlyti atverti failo "
            L"vietą:\r\nĮ programos meniu įtraukia komandą jos failo vietai atverti.\r\n\r\nParametrų "
            L"piktograma:\r\nĮjungta pagal numatytąją nuostatą. Rodo originalų parametrų mygtuką kompaktiško "
            L"pradžios meniu kairiajame stulpelyje. Jis atveria tuos pačius Windows parametrus kaip "
            L"Win+I.\r\n\r\nFAILŲ NARŠYKLĖ\r\nĮtraukieji Windows 10 kontekstiniai meniu:\r\nFailams ir "
            L"aplankams naudoja Windows 10 stiliaus kontekstinius meniu.\r\n\r\nSlėpti tašku prasidedančius "
            L"failus ir aplankus:\r\nTašku prasidedantys vardai (pvz., .git) katalogų sąrašuose pateikiami "
            L"kaip paslėpti. Atributai diske nekeičiami. Pasirinkimas išsaugomas ir iš pradžių yra įjungtas. "
            L"Pakeitę atnaujinkite aplanką; įjungus paslėptų failų rodymą šie elementai vėl "
            L"matomi.\r\n\r\nSlėpti naršyklės pavadinimą ir piktogramą:\r\nPaslepia pavadinimą ir piktogramą "
            L"Failų naršyklės aplankų langų pavadinimų juostose.\r\n\r\nBENDROSIOS\r\nProgramos "
            L"kalba:\r\nKalbą pasirinkite nuostatose; pasirinkimas išsaugomas kitam paleidimui. Iš pradžių "
            L"naudojama Windows sąsajos kalba arba JAV anglų kalba. Įtaisytasis žinynas veikia be "
            L"interneto.\r\n\r\nĮrašyti parametrus XML formatu:\r\nĮjungus šią parinktį, parametrai ir langų "
            L"padėtys įrašomi į %AppData%\\FortSoft\\Pilox\\settings.xml. Kitu atveju jie įrašomi į „Windows“"
            L" registrą.\r\n\r\nPaleisti kartu su Windows:\r\nAutomatiškai paleidžia „Pilox“ prisijungus prie"
            L" „Windows“. Perkėlę programą į kitą aplanką, vėl įjunkite automatinį paleidimą.\r\n\r\nĮspėti "
            L"apie neįrašytus pakeitimus:\r\nUždarant nuostatas su neįrašytais pakeitimais klausiama, ar juos"
            L" įrašyti. Šis įspėjimas įjungtas pagal numatytuosius nustatymus ir gali būti išjungtas skirtuke"
            L" Bendrosios.\r\n\r\nImportuoti XML… / Eksportuoti XML…:\r\nEksportuojant pirmiausia išsaugomos "
            L"ir pritaikomos dabartinės parinktys, tada jų kopija įrašoma į pasirinktą XML failą. "
            L"Importuojant išsaugotos parinktys pakeičiamos XML failo nuostatomis ir iškart "
            L"pritaikomos.\r\n\r\nŽINYNAS\r\nF1 — Žinynas.\r\n\r\nŽinyno ir informacijos apie programą "
            L"languose Ctrl+F atveria paiešką, F3 ir Shift+F3 randa kitą ir ankstesnę atitiktį, o Ctrl+P "
            L"atveria spausdinimą. Uždarius šiuos langus, Pilox veikia toliau.\r\n\r\nIeško teksto "
            L"dabartiniame Žinyno arba informacijos apie programą lange. Galima skirti didžiąsias ir mažąsias"
            L" raides, ieškoti ištisų žodžių, apriboti atitiktis eilutės pradžia ar pabaiga, naudoti "
            L"reguliariąsias išraiškas ir ieškoti atgal.\r\n\r\nPaieška dabartinio seanso metu įsimena iki 30"
            L" išraiškų ir jų paieškos parinkčių.\r\n\r\nSUDERINAMUMAS\r\n„Pilox“ skirtas „Windows 8“, "
            L"„Windows Server 2012“ ir naujesnėms versijoms. Kai kurioms funkcijoms reikia „Windows 11 x64“. "
            L"Sistemai netinkamos parinktys yra papilkintos ir nepasiekiamos."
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
            L"Iziet\r\n\r\nIESTATĪJUMI\r\nSaglabāt:\r\nSaglabā un lieto iestatījumus un aizver "
            L"logu.\r\n\r\nAtcelt:\r\nAtmet vēl nelietotās izmaiņas.\r\n\r\nLietot:\r\nSaglabā un lieto "
            L"iestatījumus un atstāj logu atvērtu.\r\n\r\nLietošanas kļūdas neizdzēš saglabātās "
            L"izvēles.\r\n\r\nAtlasītā cilne un logu stāvoklis tiek saglabāti izvēlētajā krātuvē. Peles "
            L"ritenītis virs cilņu virsrakstiem, kas neietilpst, tos ritina, nemainot atlasīto "
            L"cilni.\r\n\r\nLOGI\r\nAlt+Tab Windows 10 stilā:\r\nNeatkarīgs Alt+Tab logu pārslēdzējs ar "
            L"priekšskatījumiem. Izslēgšana atjauno iepriekšējo pārslēdzēju.\r\n\r\nTaisni logu "
            L"stūri:\r\nMaina noapaļotus logu stūrus uz taisniem.\r\n\r\nLOGU IZSKATS\r\n1. Sistēmas\r\n2. "
            L"Virsrakstjoslas bez dizaina\r\n3. Windows Basic virsraksti\r\n4. Windows Standard "
            L"virsraksti\r\n5. Windows Classic virsraksti\r\n\r\n„Sistēmas“ atjauno sistēmas rāmi. „Windows "
            L"Basic virsraksti“, „Windows Standard virsraksti“ un „Windows Classic virsraksti“ maina tikai "
            L"virsrakstjoslas un rāmjus, nevis logu iekšējās vadīklas.\r\n\r\nVirsrakstjoslas bez "
            L"dizaina:\r\nMaina tikai virsrakstjoslas un logu rāmjus. Iekšējās vadīklas paliek "
            L"nemainītas.\r\n\r\nFailu pārlūka mapju logi paliek izslēgti.\r\n\r\nUZDEVUMJOSLA\r\nKompakta "
            L"uzdevumjosla:\r\nPadara Windows 11 uzdevumjoslu kompaktāku. Izslēgšana vai aizvēršana atjauno "
            L"sākotnējo izkārtojumu.\r\n\r\nLietot retro stila skaļuma vadību:\r\nAtzīmēts: sākotnējā Windows"
            L" 7 skaļuma vadīkla. Nav atzīmēts: Windows 10 vadīkla. Nepieciešama kompaktā "
            L"uzdevumjosla.\r\n\r\nAnimēt slēpto ikonu bultiņu:\r\nIzslēdzot šo opciju, paslēpto ikonu "
            L"bultiņa paliek nekustīga.\r\n\r\nPirmajā lietošanas reizē var būt nepieciešams lejupielādēt "
            L"failus no interneta. Pēc manuālas palaišanas tiek rādīts lejupielādes norises progress un "
            L"paredzamais atlikušais laiks. Automātiski palaižot kopā ar Windows, logs netiek "
            L"rādīts.\r\n\r\nSĀKUMA IZVĒLNE\r\nKompakta sākuma izvēlne:\r\nParāda sākotnējo Windows 10 sākuma"
            L" izvēlni neatkarīgi no uzdevumjoslas. Izslēdzot vai aizverot tiek atjaunots iepriekšējais "
            L"režīms. Nepieciešama Windows 11 x64.\r\n\r\nAtspējot vienmērīgu ritināšanu:\r\nKompaktajā "
            L"sākuma izvēlnē “Atspējot vienmērīgu ritināšanu” izslēdz vienmērīgu ritināšanu ar peles "
            L"ritenīti; atstājiet izvēles rūtiņu neatzīmētu, lai saglabātu sākotnējo "
            L"ritināšanu.\r\n\r\nVienmēr rādīt ritjoslas:\r\nPēc noklusējuma ieslēgts. Kompaktajā Sākuma "
            L"izvēlnē nepieciešamās ritjoslas paliek redzamas bez peles kursora novietošanas virs tām. "
            L"Izslēdziet, lai izmantotu Windows iestatījumu. Izmaiņu lietošana atkārtoti ielādē Sākuma "
            L"izvēlni.\r\n\r\nVienmēr piedāvāt atvērt faila atrašanās vietu:\r\nPievieno lietotnes izvēlnei "
            L"komandu tās faila atrašanās vietas atvēršanai.\r\n\r\nIestatījumu ikona:\r\nPēc noklusējuma "
            L"ieslēgta. Rāda sākotnējo iestatījumu pogu kompaktās Sākuma izvēlnes kreisajā kolonnā. Tā atver "
            L"tos pašus Windows iestatījumus kā Win+I.\r\n\r\nFAILU PĀRLŪKS\r\nIeskaujošās Windows 10 "
            L"kontekstizvēlnes:\r\nFailiem un mapēm izmanto Windows 10 stila kontekstizvēlnes.\r\n\r\nSlēpt "
            L"failus un mapes, kuru nosaukums sākas ar punktu:\r\nNosaukumi, kas sākas ar punktu (piemēram, "
            L".git), sarakstos tiek norādīti kā slēpti. Atribūti diskā nemainās. Izvēle tiek saglabāta un "
            L"sākotnēji ir ieslēgta. Pēc maiņas atsvaidziniet mapi; slēpto failu rādīšana joprojām atklāj šos"
            L" vienumus.\r\n\r\nPaslēpt Explorer virsrakstu un ikonu:\r\nPaslēpj virsrakstu un ikonu Failu "
            L"pārlūka mapju logu virsrakstjoslās.\r\n\r\nVISPĀRĪGI\r\nProgrammas valoda:\r\nIzvēlieties "
            L"valodu iestatījumos; tā tiks saglabāta nākamajai palaišanai. Sākumā tiek izmantota Windows "
            L"saskarnes valoda vai ASV angļu valoda. Iebūvētā palīdzība darbojas bez "
            L"interneta.\r\n\r\nSaglabāt iestatījumus XML formātā:\r\nJa šī opcija ir ieslēgta, iestatījumi "
            L"un logu novietojumi tiek saglabāti failā %AppData%\\FortSoft\\Pilox\\settings.xml. Pretējā "
            L"gadījumā tie tiek saglabāti Windows reģistrā.\r\n\r\nPalaist kopā ar Windows:\r\nAutomātiski "
            L"palaiž Pilox, piesakoties Windows. Pēc programmas pārvietošanas uz citu mapi atkal ieslēdziet "
            L"automātisko palaišanu.\r\n\r\nBrīdināt par nesaglabātām izmaiņām:\r\nAizverot iestatījumus ar "
            L"nesaglabātām izmaiņām, tiek jautāts, vai tās saglabāt. Šis brīdinājums pēc noklusējuma ir "
            L"ieslēgts, un to var izslēgt cilnē Vispārīgi.\r\n\r\nImportēt XML… / Eksportēt "
            L"XML…:\r\nEksportēšana vispirms saglabā un lieto pašreizējās izvēles, pēc tam saglabā to kopiju "
            L"izvēlētajā XML failā. Importēšana aizstāj saglabātās izvēles ar XML faila iestatījumiem un "
            L"nekavējoties tos lieto.\r\n\r\nPALĪDZĪBA\r\nF1 — Palīdzība.\r\n\r\nPalīdzības un programmas "
            L"informācijas logos Ctrl+F atver meklēšanu, F3 un Shift+F3 atrod nākamo un iepriekšējo "
            L"atbilstību, bet Ctrl+P atver drukāšanu. Šo logu aizvēršana neaizver Pilox.\r\n\r\nMeklē tekstu "
            L"pašreizējā Palīdzības vai programmas informācijas logā. Var ņemt vērā reģistru, meklēt veselus "
            L"vārdus, ierobežot atbilstības ar rindas sākumu vai beigām, izmantot regulāras izteiksmes un "
            L"meklēt atpakaļ.\r\n\r\nMeklēšana pašreizējās sesijas laikā atceras līdz 30 izteiksmēm un to "
            L"meklēšanas opcijām.\r\n\r\nSADERĪBA\r\nPilox ir paredzēts Windows 8, Windows Server 2012 un "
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
            L"az ikonjára.\r\n\r\nBeállítások · Súgó · Névjegy · "
            L"Kilépés\r\n\r\nBEÁLLÍTÁSOK\r\nMentés:\r\nMenti és alkalmazza a beállításokat, majd bezárja az "
            L"ablakot.\r\n\r\nMégse:\r\nElveti a még nem alkalmazott módosításokat.\r\n\r\nAlkalmaz:\r\nMenti"
            L" és alkalmazza a beállításokat, és nyitva hagyja az ablakot.\r\n\r\nAz alkalmazási hibák nem "
            L"törlik a mentett beállításokat.\r\n\r\nA kiválasztott lap és az ablakok állapota a kiválasztott"
            L" tárolóba kerül. Az egérgörgő a nem látható lapfüleket görgeti a kiválasztott lap "
            L"megváltoztatása nélkül.\r\n\r\nABLAKOK\r\nAlt+Tab a Windows 10 stílusában:\r\nÖnálló Alt+Tab "
            L"ablakváltó ablakelőnézetekkel. Kikapcsoláskor visszaállítja az előző "
            L"ablakváltót.\r\n\r\nSzögletes ablaksarkok:\r\nA lekerekített ablaksarkokat szögletesre "
            L"változtatja.\r\n\r\nABLAKOK MEGJELENÉSE\r\n1. Rendszer szerinti\r\n2. Téma nélküli "
            L"címsorok\r\n3. Windows Basic-címsorok\r\n4. Windows Standard-címsorok\r\n5. Windows "
            L"Classic-címsorok\r\n\r\nA „Rendszer szerinti” visszaállítja a rendszer ablakkeretét. A Windows "
            L"Basic-, Windows Standard- és Windows Classic-címsorok csak a címsorokat és a kereteket "
            L"módosítják, az ablakok belső vezérlőelemeit nem.\r\n\r\nTéma nélküli címsorok:\r\nCsak a "
            L"címsorokat és az ablakkereteket módosítja. Az ablakok belső vezérlőelemei változatlanok "
            L"maradnak.\r\n\r\nA Fájlkezelő mappaablakai továbbra is kimaradnak.\r\n\r\nTÁLCA\r\nKompakt "
            L"tálca:\r\nKompaktabbá teszi a Windows 11 tálcáját. Kikapcsoláskor vagy kilépéskor visszaáll az "
            L"eredeti elrendezés.\r\n\r\nA retró hangerőszabályzó használata:\r\nBejelölve: az eredeti "
            L"Windows 7-es hangerőszabályzó. Nincs bejelölve: a Windows 10-es szabályzó. Kompakt tálcát "
            L"igényel.\r\n\r\nRejtett ikonok nyilának animálása:\r\nKikapcsolva a rejtett ikonok nyila "
            L"mozdulatlan marad.\r\n\r\nElső használatkor szükség lehet fájlok letöltésére az internetről. "
            L"Kézi indítás után megjelenik a letöltés állapota és a becsült hátralévő idő. A Windowszal "
            L"történő automatikus indításkor az ablak rejtve marad.\r\n\r\nSTART MENÜ\r\nKompakt Start "
            L"menü:\r\nA Windows 10 eredeti Start menüjét jeleníti meg a tálcától függetlenül. Kikapcsoláskor"
            L" vagy kilépéskor visszaáll az előző mód. Windows 11 x64 szükséges.\r\n\r\nFinom görgetés "
            L"kikapcsolása:\r\nA kompakt Start menüben a „Finom görgetés kikapcsolása” letiltja az egérgörgő "
            L"finom görgetését; az eredeti görgetéshez hagyja üresen a jelölőnégyzetet.\r\n\r\nGörgetősávok "
            L"állandó megjelenítése:\r\nAlapértelmezés szerint bekapcsolva. A kompakt Start szükséges "
            L"görgetősávjai rámutatás nélkül is láthatók. Kikapcsolva a Windows beállítása érvényes. A "
            L"módosítás alkalmazása újratölti a Start menüt.\r\n\r\nMindig legyen elérhető a fájl helyének "
            L"megnyitása:\r\nA fájl helyének megnyitására szolgáló parancsot ad az alkalmazás "
            L"menüjéhez.\r\n\r\nGépház ikon:\r\nAlapértelmezés szerint bekapcsolva. Megjeleníti az eredeti "
            L"Gépház gombot a kompakt Start menü bal oldali oszlopában. Ugyanazt a Windows Gépházat nyitja "
            L"meg, mint a Win+I.\r\n\r\nFÁJLKEZELŐ\r\nA Windows 10 immerzív helyi menüi:\r\nA fájlokhoz és "
            L"mappákhoz Windows 10 stílusú helyi menüket használ.\r\n\r\nPonttal kezdődő fájlok és mappák "
            L"elrejtése:\r\nA ponttal kezdődő nevek (például .git) rejtettként jelennek meg a "
            L"könyvtárlistákban. A lemezen tárolt attribútumok nem változnak. A választás mentésre kerül, és "
            L"kezdetben be van kapcsolva. Váltás után frissítse a mappát; a rejtett fájlok megjelenítése "
            L"ezeket az elemeket is láthatóvá teszi.\r\n\r\nIntéző címének és ikonjának elrejtése:\r\nElrejti"
            L" a címet és az ikont a Fájlkezelő mappaablakainak címsorában.\r\n\r\nÁLTALÁNOS\r\nAlkalmazás "
            L"nyelve:\r\nVálasszon nyelvet a beállításokban; a választás a következő indításra is megmarad. "
            L"Kezdetben a Windows felületének nyelve vagy az amerikai angol használatos. A beépített súgó "
            L"internet nélkül is működik.\r\n\r\nBeállítások mentése XML-formátumban:\r\nHa ez a beállítás "
            L"engedélyezett, a beállítások és az ablakpozíciók a következő fájlba kerülnek: "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Ellenkező esetben a Windows beállításjegyzékébe "
            L"kerülnek.\r\n\r\nIndítás a Windowszal:\r\nA Windowsba való bejelentkezéskor automatikusan "
            L"elindítja a Piloxot. Ha másik mappába helyezi át a programot, kapcsolja be újra az automatikus "
            L"indítást.\r\n\r\nFigyelmeztetés a nem mentett módosításokra:\r\nA beállítások mentetlen "
            L"módosításokkal történő bezárásakor a program rákérdez a mentésre. A figyelmeztetés "
            L"alapértelmezés szerint be van kapcsolva, és az Általános lapon kikapcsolható.\r\n\r\nXML "
            L"importálása… / XML exportálása…:\r\nAz exportálás először menti és alkalmazza az aktuális "
            L"beállításokat, majd másolatot ment a kiválasztott XML-fájlba. Az importálás a mentett "
            L"beállításokat az XML-fájlban lévőkre cseréli, és azonnal alkalmazza őket.\r\n\r\nSÚGÓ\r\nF1 — "
            L"Súgó.\r\n\r\nA Súgó és a Névjegy ablakban a Ctrl+F megnyitja a keresést, az F3 és a Shift+F3 a "
            L"következő és előző találatra lép, a Ctrl+P pedig megnyitja a nyomtatást. Ezeknek az ablakoknak "
            L"a bezárása nem állítja le a Piloxot.\r\n\r\nAz aktuális Súgó vagy Névjegy ablak szövegében "
            L"keres. Megkülönböztethetők a kis- és nagybetűk, kereshetők teljes szavak, a találatok a sor "
            L"elejére vagy végére korlátozhatók, használhatók reguláris kifejezések, és visszafelé is lehet "
            L"keresni.\r\n\r\nA keresés az aktuális munkamenetben legfeljebb 30 kifejezést és azok keresési "
            L"beállításait jegyzi meg.\r\n\r\nKOMPATIBILITÁS\r\nA Pilox Windows 8, Windows Server 2012 és "
            L"újabb rendszerekhez készült. Egyes funkciókhoz Windows 11 x64 szükséges. Az adott rendszeren "
            L"nem használható beállítások szürkék és nem érhetők el."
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
            L"il-menu.\r\n\r\nIssettjar · Għajnuna · Dwar · Oħroġ\r\n\r\nISSETTJAR\r\nIssejvja:\r\nIsalva u "
            L"japplika s-settings u jagħlaq it-tieqa.\r\n\r\nIkkanċella:\r\nJarmi l-bidliet li għadhom ma "
            L"ġewx applikati.\r\n\r\nApplika:\r\nIsalva u japplika s-settings u jżomm it-tieqa "
            L"miftuħa.\r\n\r\nŻbalji fl-attivazzjoni ma jħassrux l-għażliet salvati.\r\n\r\nIt-tab magħżula u"
            L" l-istat tat-twieqi jiġu ssejvjati fil-ħażna magħżula. Ir-rota tal-maws fuq l-intestaturi "
            L"tat-tabs li ma jidħlux tiskrolljahom mingħajr ma tbiddel it-tab "
            L"magħżula.\r\n\r\nTWIEQI\r\nAlt+Tab fl-istil ta’ Windows 10:\r\nSwiċċer tat-twieqi Alt+Tab "
            L"indipendenti bi previżjonijiet. Id-diżattivazzjoni tirrestawra s-swiċċer "
            L"preċedenti.\r\n\r\nKantunieri kwadri tat-twieqi:\r\nJibdel il-kantunieri ttondjati tat-twieqi "
            L"f’kantunieri kwadri.\r\n\r\nDEHRA TAT-TWIEQI\r\n1. Tas-sistema\r\n2. Vireg tat-titlu mingħajr "
            L"tema\r\n3. Titli Windows Basic\r\n4. Titli Windows Standard\r\n5. Titli Windows "
            L"Classic\r\n\r\nTas-sistema jirrestawra l-qafas tas-sistema. Titli Windows Basic, Titli Windows "
            L"Standard u Titli Windows Classic jibdlu biss l-istrixxi tat-titlu u l-oqfsa, mhux il-kontrolli "
            L"ġewwa t-twieqi.\r\n\r\nVireg tat-titlu mingħajr tema:\r\nJibdel biss l-istrixxi tat-titlu u "
            L"l-gwarniċi tat-twieqi. Il-kontrolli interni jibqgħu l-istess.\r\n\r\nIt-twieqi tal-folders ta’ "
            L"File Explorer jibqgħu esklużi.\r\n\r\nSTRIXXA TAL-KOMPITI\r\nTaskbar kompatta:\r\nJagħmel "
            L"it-taskbar ta’ Windows 11 aktar kompatta. Id-diżattivazzjoni jew il-ħruġ jirrestawra t-tqassim "
            L"oriġinali.\r\n\r\nUża l-kontroll tal-volum retro:\r\nImmarkat: il-kontroll oriġinali tal-volum "
            L"ta’ Windows 7. Mhux immarkat: il-kontroll ta’ Windows 10. Jeħtieġ l-istrixxa tal-kompiti "
            L"kompatta.\r\n\r\nAnima l-vleġġa tal-ikoni moħbija:\r\nMeta tkun mitfija, il-vleġġa tal-ikoni "
            L"moħbija tibqa’ wieqfa.\r\n\r\nMal-ewwel użu jista’ jkun meħtieġ li jitniżżlu fajls "
            L"mill-internet. Wara bidu manwali jintwerew il-progress tat-tniżżil u l-ħin stmat li fadal. "
            L"It-tieqa tibqa’ moħbija meta Pilox jibda awtomatikament mal-Windows.\r\n\r\nMENU START\r\nMenu "
            L"Start kompatt:\r\nJuri l-menu Start oriġinali ta’ Windows 10 indipendentement mit-taskbar. Meta"
            L" jiġi diżattivat jew jingħalaq il-programm, jerġa’ lura l-mod preċedenti. Jeħtieġ Windows 11 "
            L"x64.\r\n\r\nIddiżattiva l-iskrolljar bla xkiel:\r\nFil-menu Start kompatt, “Iddiżattiva "
            L"l-iskrolljar bla xkiel” jitfi l-iskrolljar bla xkiel bir-rota tal-maws; ħalli l-kaxxa mhux "
            L"immarkata biex iżżomm l-iskrolljar oriġinali.\r\n\r\nDejjem uri l-vireg "
            L"tal-iskrolljar:\r\nAttivat b’mod awtomatiku. Il-vireg meħtieġa jibqgħu jidhru fi Start kompatt "
            L"mingħajr ma tpoġġi l-pointer fuqhom. Itfih biex issegwi l-issettjar tal-Windows. "
            L"L-applikazzjoni tal-bidla terġa’ ttella’ Start.\r\n\r\nDejjem offri li tiftaħ il-post "
            L"tal-fajl:\r\nIżid kmand fil-menu ta’ applikazzjoni biex tiftaħ il-post tal-fajl "
            L"tagħha.\r\n\r\nIkona tal-Issettjar:\r\nAttivata b’mod awtomatiku. Turi l-buttuna oriġinali "
            L"tal-issettjar fil-kolonna tax-xellug ta’ Start kompatt. Tiftaħ l-istess issettjar tal-Windows "
            L"bħal Win+I.\r\n\r\nESPLORATUR\r\nMenus tal-kuntest immersivi ta’ Windows 10:\r\nJuża menus "
            L"tal-kuntest fl-istil ta’ Windows 10 għall-fajls u l-folders.\r\n\r\nAħbi fajls u folders li "
            L"jibdew b’punt:\r\nIsmijiet li jibdew b’punt (bħal .git) jiġu rrappurtati bħala moħbija "
            L"fil-listi. L-attributi fuq id-diska ma jinbidlux. L-għażla tiġi ssejvjata u fil-bidu tkun "
            L"mixgħula. Aġġorna l-folder wara l-bidla; il-wiri ta’ fajls moħbija xorta juri dawn "
            L"l-oġġetti.\r\n\r\nAħbi t-titlu u l-ikona ta’ Explorer:\r\nJaħbi t-titlu u l-ikona fl-istrixxi "
            L"tat-titlu tat-twieqi tal-folders tal-Explorer.\r\n\r\nĠENERALI\r\nLingwa "
            L"tal-applikazzjoni:\r\nAgħżel il-lingwa mis-settings; l-għażla tiġi ssejvjata għall-bidu li "
            L"jmiss. Għall-ewwel tintuża l-lingwa tal-interface tal-Windows, jew l-Ingliż Amerikan. "
            L"L-għajnuna integrata taħdem mingħajr internet.\r\n\r\nIssejvja s-settings f’XML:\r\nMeta din "
            L"l-għażla tkun attivata, is-settings u l-pożizzjonijiet tat-twieqi jiġu ssejvjati "
            L"f’%AppData%\\FortSoft\\Pilox\\settings.xml. Inkella jiġu ssejvjati fir-reġistru ta’ "
            L"Windows.\r\n\r\nIbda mal-Windows:\r\nJibda Pilox awtomatikament meta tidħol f’Windows. Wara li "
            L"tmexxi l-programm għal folder ieħor, erġa’ attiva l-bidu awtomatiku.\r\n\r\nAvża dwar bidliet "
            L"mhux issejvjati:\r\nMeta tagħlaq is-settings b’bidliet mhux issejvjati, tintalab tissejvjahom. "
            L"Din it-twissija hija attivata b’mod awtomatiku u tista’ titfiha mit-tab "
            L"Ġenerali.\r\n\r\nImporta XML… / Esporta XML…:\r\nL-esportazzjoni l-ewwel issalva u tapplika "
            L"l-għażliet attwali, imbagħad issalva kopja fil-fajl XML magħżul. L-importazzjoni tissostitwixxi"
            L" l-għażliet issejvjati bis-settings minn fajl XML u tapplikahom minnufih.\r\n\r\nGĦAJNUNA\r\nF1"
            L" — Għajnuna.\r\n\r\nFl-Għajnuna u Dwar, Ctrl+F jiftaħ it-tiftix, F3 u Shift+F3 isibu l-qbil li "
            L"jmiss u ta’ qabel, u Ctrl+P jiftaħ l-istampar. Meta tagħlaq dawn il-formoli, Pilox jibqa’ "
            L"jaħdem.\r\n\r\nIfittex fit-test tat-tieqa attwali Għajnuna jew Dwar. Tista’ tqis id-differenza "
            L"bejn ittri kbar u żgħar, tfittex kliem sħiħ, tillimita l-qbil għall-bidu jew it-tmiem ta’ "
            L"linja, tuża espressjonijiet regolari u tfittex lura.\r\n\r\nIt-tfittxija tiftakar sa 30 "
            L"espressjoni u l-għażliet tagħhom għas-sessjoni attwali.\r\n\r\nKOMPATIBBILTÀ\r\nPilox huwa "
            L"maħsub għal Windows 8, Windows Server 2012 u verżjonijiet aktar ġodda. Xi funzjonijiet jeħtieġu"
            L" Windows 11 x64. Għażliet li ma japplikawx għas-sistema jidhru bil-griż u ma jkunux "
            L"disponibbli."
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
            L"menu te openen.\r\n\r\nInstellingen · Help · Info · "
            L"Afsluiten\r\n\r\nINSTELLINGEN\r\nOpslaan:\r\nSlaat de instellingen op, past ze toe en sluit het"
            L" venster.\r\n\r\nAnnuleren:\r\nVerwerpt wijzigingen die nog niet zijn "
            L"toegepast.\r\n\r\nToepassen:\r\nSlaat de instellingen op, past ze toe en houdt het venster "
            L"open.\r\n\r\nFouten bij het toepassen verwijderen geen opgeslagen keuzes.\r\n\r\nHet "
            L"geselecteerde tabblad en de vensterstatus worden in de gekozen opslag bewaard. Het muiswiel "
            L"boven tabbladkoppen die niet passen, verschuift de koppen zonder het geselecteerde tabblad te "
            L"wijzigen.\r\n\r\nVENSTERS\r\nAlt+Tab in Windows 10-stijl:\r\nOnafhankelijke "
            L"Alt+Tab-vensterwisselaar met voorbeelden. Uitschakelen herstelt de vorige "
            L"vensterwisselaar.\r\n\r\nRechte vensterhoeken:\r\nVervangt afgeronde vensterhoeken door rechte "
            L"hoeken.\r\n\r\nVENSTERWEERGAVE\r\n1. Systeemstandaard\r\n2. Titelbalken zonder thema\r\n3. "
            L"Windows Basic-titelbalken\r\n4. Windows Standard-titelbalken\r\n5. Windows "
            L"Classic-titelbalken\r\n\r\nSysteemstandaard herstelt het systeemkader. Windows "
            L"Basic-titelbalken, Windows Standard-titelbalken en Windows Classic-titelbalken wijzigen alleen "
            L"titelbalken en kaders, niet de besturingselementen in de vensters.\r\n\r\nTitelbalken zonder "
            L"thema:\r\nWijzigt alleen titelbalken en vensterranden. De besturingselementen in de vensters "
            L"blijven ongewijzigd.\r\n\r\nMapvensters van Verkenner blijven "
            L"uitgesloten.\r\n\r\nTAAKBALK\r\nCompacte taakbalk:\r\nMaakt de taakbalk van Windows 11 "
            L"compacter. Uitschakelen of afsluiten herstelt de oorspronkelijke indeling.\r\n\r\nDe "
            L"volumeregeling in retrostijl gebruiken:\r\nAangevinkt: de oorspronkelijke volumeregeling van "
            L"Windows 7. Niet aangevinkt: de regeling van Windows 10. Vereist de compacte "
            L"taakbalk.\r\n\r\nPijl voor verborgen pictogrammen animeren:\r\nBij uitschakeling blijft het "
            L"pijltje voor verborgen pictogrammen stilstaan.\r\n\r\nBij het eerste gebruik moeten mogelijk "
            L"bestanden van internet worden gedownload. Na handmatig starten worden de voortgang en de "
            L"geschatte resterende tijd getoond. Het venster blijft verborgen bij automatisch starten met "
            L"Windows.\r\n\r\nSTARTMENU\r\nCompact startmenu:\r\nToont het oorspronkelijke startmenu van "
            L"Windows 10 onafhankelijk van de taakbalk. Uitschakelen of afsluiten herstelt de vorige modus. "
            L"Vereist Windows 11 x64.\r\n\r\nVloeiend scrollen uitschakelen:\r\nIn het compacte startmenu "
            L"schakelt “Vloeiend scrollen uitschakelen” vloeiend scrollen met het muiswiel uit; laat het "
            L"vakje uitgevinkt voor het oorspronkelijke scrollgedrag.\r\n\r\nSchuifbalken altijd "
            L"weergeven:\r\nStandaard ingeschakeld. Benodigde schuifbalken blijven in Compact Start zichtbaar"
            L" zonder de aanwijzer erboven te houden. Schakel uit om de Windows-instelling te volgen. Deze "
            L"wijziging toepassen laadt Start opnieuw.\r\n\r\nAltijd aanbieden om de bestandslocatie te "
            L"openen:\r\nVoegt een opdracht aan het menu van een app toe om de bestandslocatie te "
            L"openen.\r\n\r\nPictogram Instellingen:\r\nStandaard ingeschakeld. Toont de oorspronkelijke knop"
            L" Instellingen in de linkerkolom van Compact Start. De knop opent dezelfde Windows-instellingen "
            L"als Win+I.\r\n\r\nVERKENNER\r\nImmersieve contextmenu’s van Windows 10:\r\nGebruikt "
            L"contextmenu’s in Windows 10-stijl voor bestanden en mappen.\r\n\r\nBestanden en mappen die met "
            L"een punt beginnen verbergen:\r\nNamen die met een punt beginnen (zoals .git) worden in "
            L"mappenlijsten als verborgen gemeld. Kenmerken op schijf blijven ongewijzigd. De keuze wordt "
            L"opgeslagen en is aanvankelijk ingeschakeld. Vernieuw de map na het wijzigen; verborgen "
            L"bestanden weergeven maakt deze items nog steeds zichtbaar.\r\n\r\nTitel en pictogram van "
            L"Verkenner verbergen:\r\nVerbergt de titel en het pictogram in de titelbalken van mapvensters "
            L"van Verkenner.\r\n\r\nALGEMEEN\r\nTaal van toepassing:\r\nKies de taal in de instellingen; de "
            L"keuze wordt voor de volgende start opgeslagen. Aanvankelijk wordt de taal van de "
            L"Windows-interface gebruikt, met Amerikaans Engels als alternatief. De ingebouwde help werkt "
            L"offline.\r\n\r\nInstellingen opslaan in XML:\r\nAls deze optie is ingeschakeld, worden "
            L"instellingen en vensterposities opgeslagen in %AppData%\\FortSoft\\Pilox\\settings.xml. Anders "
            L"worden ze opgeslagen in het Windows-register.\r\n\r\nStarten met Windows:\r\nStart Pilox "
            L"automatisch wanneer u zich aanmeldt bij Windows. Schakel automatisch starten opnieuw in nadat u"
            L" het programma naar een andere map hebt verplaatst.\r\n\r\nWaarschuwen voor niet-opgeslagen "
            L"wijzigingen:\r\nBij het sluiten van Instellingen met niet-opgeslagen wijzigingen wordt gevraagd"
            L" of u deze wilt opslaan. Deze waarschuwing is standaard ingeschakeld en kan worden uitgezet op "
            L"het tabblad Algemeen.\r\n\r\nXML importeren… / XML exporteren…:\r\nExport slaat eerst de "
            L"huidige keuzes op en past ze toe, en slaat daarna een kopie op in het gekozen XML-bestand. "
            L"Import vervangt de opgeslagen keuzes door instellingen uit een XML-bestand en past ze direct "
            L"toe.\r\n\r\nHELP\r\nF1 — Help.\r\n\r\nIn Help en Over opent Ctrl+F de zoekfunctie, zoeken F3 en"
            L" Shift+F3 de volgende en vorige overeenkomst en opent Ctrl+P het afdrukken. Na het sluiten van "
            L"deze formulieren blijft Pilox actief.\r\n\r\nDoorzoekt de tekst in het huidige Help- of "
            L"Over-venster. U kunt hoofdletters onderscheiden, hele woorden zoeken, overeenkomsten tot het "
            L"begin of einde van een regel beperken, reguliere expressies gebruiken en achteruit "
            L"zoeken.\r\n\r\nZoeken onthoudt maximaal 30 expressies en hun zoekopties voor de huidige "
            L"sessie.\r\n\r\nCOMPATIBILITEIT\r\nPilox is bedoeld voor Windows 8, Windows Server 2012 en "
            L"nieuwer. Sommige functies vereisen Windows 11 x64. Opties die niet van toepassing zijn op het "
            L"systeem, zijn grijs en niet beschikbaar."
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
            L"UTILIZARE\r\nPilox rulează în zona de notificare. Faceți clic dreapta pe pictograma sa pentru a"
            L" deschide meniul.\r\n\r\nSetări · Ajutor · Despre · "
            L"Ieșire\r\n\r\nSETĂRI\r\nSalvare:\r\nSalvează și aplică setările și închide "
            L"fereastra.\r\n\r\nAnulare:\r\nRenunță la modificările care nu au fost încă aplicate.\r\n\r\nSe "
            L"aplică:\r\nSalvează și aplică setările și păstrează fereastra deschisă.\r\n\r\nErorile de "
            L"activare nu șterg opțiunile salvate.\r\n\r\nFila selectată și starea ferestrelor sunt salvate "
            L"în spațiul de stocare ales. Rotița deasupra antetelor de file care nu încap le derulează fără a"
            L" schimba fila selectată.\r\n\r\nFERESTRE\r\nAlt+Tab în stilul Windows 10:\r\nComutator Alt+Tab "
            L"independent cu previzualizări ale ferestrelor. Dezactivarea restabilește comutatorul "
            L"anterior.\r\n\r\nColțuri drepte ale ferestrelor:\r\nÎnlocuiește colțurile rotunjite ale "
            L"ferestrelor cu colțuri drepte.\r\n\r\nASPECTUL FERESTRELOR\r\n1. Sistem\r\n2. Bare de titlu "
            L"fără temă\r\n3. Titluri Windows Basic\r\n4. Titluri Windows Standard\r\n5. Titluri Windows "
            L"Classic\r\n\r\nSistem restabilește cadrul sistemului. Titluri Windows Basic, Titluri Windows "
            L"Standard și Titluri Windows Classic modifică numai barele de titlu și cadrele, fără a modifica "
            L"elementele de control din interiorul ferestrelor.\r\n\r\nBare de titlu fără temă:\r\nModifică "
            L"doar barele de titlu și cadrele ferestrelor. Controalele interioare rămân "
            L"neschimbate.\r\n\r\nFerestrele de foldere Explorer rămân excluse.\r\n\r\nBARĂ DE "
            L"ACTIVITĂȚI\r\nBară de activități compactă:\r\nFace bara de activități din Windows 11 mai "
            L"compactă. Dezactivarea sau închiderea restabilește aspectul inițial.\r\n\r\nFolosește controlul"
            L" retro al volumului:\r\nBifat: controlul de volum original din Windows 7. Debifat: controlul "
            L"din Windows 10. Necesită bara de activități compactă.\r\n\r\nAnimează săgeata pictogramelor "
            L"ascunse:\r\nDezactivarea lasă nemișcată săgeata pictogramelor ascunse.\r\n\r\nLa prima "
            L"utilizare poate fi necesară descărcarea unor fișiere de pe internet. După o pornire manuală se "
            L"afișează progresul și timpul rămas estimat. Fereastra rămâne ascunsă la pornirea automată odată"
            L" cu Windows.\r\n\r\nMENIU START\r\nMeniu Start compact:\r\nAfișează meniul Start original din "
            L"Windows 10 independent de bara de activități. Dezactivarea sau închiderea restabilește modul "
            L"anterior. Necesită Windows 11 x64.\r\n\r\nDezactivează derularea lină:\r\nÎn meniul Start "
            L"compact, „Dezactivează derularea lină” oprește derularea lină cu rotița mouse-ului; lăsați "
            L"caseta debifată pentru a păstra derularea inițială.\r\n\r\nAfișează întotdeauna barele de "
            L"defilare:\r\nActivat implicit. În Start compact, barele necesare rămân vizibile fără a trece "
            L"indicatorul peste ele. Dezactivați pentru a urma setarea Windows. Aplicarea modificării "
            L"reîncarcă Start.\r\n\r\nOferă întotdeauna deschiderea locației fișierului:\r\nAdaugă în meniul "
            L"unei aplicații o comandă pentru a deschide locația fișierului său.\r\n\r\nPictograma "
            L"Setări:\r\nActivată implicit. Afișează butonul Setări original în coloana din stânga a meniului"
            L" Start compact. Deschide aceleași Setări Windows ca Win+I.\r\n\r\nEXPLORATOR\r\nMeniuri "
            L"contextuale imersive din Windows 10:\r\nFolosește meniuri contextuale în stil Windows 10 pentru"
            L" fișiere și foldere.\r\n\r\nAscunde fișierele și folderele care încep cu punct:\r\nNumele care "
            L"încep cu punct (precum .git) sunt raportate ca ascunse în listele de directoare. Atributele de "
            L"pe disc nu se schimbă. Alegerea se salvează și este inițial activată. Reîmprospătați folderul "
            L"după schimbare; afișarea fișierelor ascunse dezvăluie în continuare aceste "
            L"elemente.\r\n\r\nAscunde titlul și pictograma Explorer:\r\nAscunde titlul și pictograma din "
            L"barele de titlu ale ferestrelor de foldere din Explorer.\r\n\r\nGENERAL\r\nLimba "
            L"aplicației:\r\nAlegeți limba din setări; selecția este salvată pentru următoarea pornire. "
            L"Inițial se folosește limba interfeței Windows sau engleza americană. Ajutorul integrat "
            L"funcționează fără internet.\r\n\r\nSalvează setările în XML:\r\nCând această opțiune este "
            L"activată, setările și pozițiile ferestrelor sunt salvate în "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. În caz contrar, sunt salvate în registrul "
            L"Windows.\r\n\r\nPornire odată cu Windows:\r\nPornește Pilox automat la conectarea în Windows. "
            L"După mutarea programului în alt folder, activați din nou pornirea automată.\r\n\r\nAvertizează "
            L"despre modificările nesalvate:\r\nLa închiderea setărilor cu modificări nesalvate se solicită "
            L"salvarea acestora. Avertismentul este activat implicit și poate fi dezactivat în fila "
            L"General.\r\n\r\nImport XML… / Export XML…:\r\nExportul salvează și aplică mai întâi opțiunile "
            L"curente, apoi salvează o copie în fișierul XML ales. Importul înlocuiește opțiunile salvate cu "
            L"setările dintr-un fișier XML și le aplică imediat.\r\n\r\nAJUTOR\r\nF1 — Ajutor.\r\n\r\nÎn "
            L"Ajutor și Despre, Ctrl+F deschide căutarea, F3 și Shift+F3 găsesc potrivirea următoare și "
            L"anterioară, iar Ctrl+P deschide imprimarea. Închiderea acestor formulare nu închide "
            L"Pilox.\r\n\r\nCaută în textul ferestrei curente Ajutor sau Despre. Puteți distinge majusculele "
            L"de minuscule, căuta cuvinte întregi, limita potrivirile la începutul sau sfârșitul liniei, "
            L"folosi expresii regulate și căuta înapoi.\r\n\r\nCăutarea reține până la 30 de expresii și "
            L"opțiunile lor de căutare pentru sesiunea curentă.\r\n\r\nCOMPATIBILITATE\r\nPilox este destinat"
            L" sistemelor Windows 8, Windows Server 2012 și versiunilor ulterioare. Unele funcții necesită "
            L"Windows 11 x64. Opțiunile neaplicabile sistemului sunt estompate și indisponibile."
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
            L"ΧΡΗΣΗ\r\nΤο Pilox εκτελείται στην περιοχή ειδοποιήσεων. Κάντε δεξί κλικ στο εικονίδιό του για "
            L"να ανοίξετε το μενού.\r\n\r\nΡυθμίσεις · Βοήθεια · Πληροφορίες · "
            L"Έξοδος\r\n\r\nΡΥΘΜΙΣΕΙΣ\r\nΑποθήκευση:\r\nΑποθηκεύει και εφαρμόζει τις ρυθμίσεις και κλείνει το"
            L" παράθυρο.\r\n\r\nΆκυρο:\r\nΑπορρίπτει τις αλλαγές που δεν έχουν ακόμη "
            L"εφαρμοστεί.\r\n\r\nΕφαρμογή:\r\nΑποθηκεύει και εφαρμόζει τις ρυθμίσεις και διατηρεί το παράθυρο"
            L" ανοιχτό.\r\n\r\nΤα σφάλματα ενεργοποίησης δεν διαγράφουν τις αποθηκευμένες ρυθμίσεις.\r\n\r\nΗ"
            L" επιλεγμένη καρτέλα και η κατάσταση των παραθύρων αποθηκεύονται στον επιλεγμένο χώρο. Ο τροχός "
            L"πάνω από κεφαλίδες καρτελών που δεν χωρούν τις μετακινεί χωρίς να αλλάζει την επιλεγμένη "
            L"καρτέλα.\r\n\r\nΠΑΡΑΘΥΡΑ\r\nAlt+Tab στο στυλ των Windows 10:\r\nΑνεξάρτητη εναλλαγή Alt+Tab με "
            L"προεπισκοπήσεις παραθύρων. Η απενεργοποίηση επαναφέρει την προηγούμενη "
            L"εναλλαγή.\r\n\r\nΤετράγωνες γωνίες παραθύρων:\r\nΑλλάζει τις στρογγυλεμένες γωνίες των "
            L"παραθύρων σε τετράγωνες.\r\n\r\nΕΜΦΑΝΙΣΗ ΠΑΡΑΘΥΡΩΝ\r\n1. Συστήματος\r\n2. Γραμμές τίτλου χωρίς "
            L"θέμα\r\n3. Τίτλοι Windows Basic\r\n4. Τίτλοι Windows Standard\r\n5. Τίτλοι Windows "
            L"Classic\r\n\r\nΗ επιλογή «Συστήματος» επαναφέρει το πλαίσιο του συστήματος. Οι επιλογές «Τίτλοι"
            L" Windows Basic», «Τίτλοι Windows Standard» και «Τίτλοι Windows Classic» αλλάζουν μόνο τις "
            L"γραμμές τίτλου και τα πλαίσια, όχι τα εσωτερικά στοιχεία ελέγχου.\r\n\r\nΓραμμές τίτλου χωρίς "
            L"θέμα:\r\nΑλλάζει μόνο τις γραμμές τίτλου και τα πλαίσια των παραθύρων. Τα εσωτερικά στοιχεία "
            L"ελέγχου παραμένουν αμετάβλητα.\r\n\r\nΟι φάκελοι της Εξερεύνησης αρχείων παραμένουν "
            L"εκτός.\r\n\r\nΓΡΑΜΜΗ ΕΡΓΑΣΙΩΝ\r\nΣυμπαγής γραμμή εργασιών:\r\nΚάνει τη γραμμή εργασιών των "
            L"Windows 11 πιο συμπαγή. Η απενεργοποίηση ή έξοδος επαναφέρει την αρχική διάταξη.\r\n\r\nΧρήση "
            L"του ρετρό ελέγχου έντασης:\r\nΕπιλεγμένο: ο αρχικός έλεγχος έντασης των Windows 7. Μη "
            L"επιλεγμένο: ο έλεγχος των Windows 10. Απαιτεί τη συμπαγή γραμμή εργασιών.\r\n\r\nΚίνηση του "
            L"βέλους κρυφών εικονιδίων:\r\nΗ απενεργοποίηση αφήνει ακίνητο το βέλος των κρυφών "
            L"εικονιδίων.\r\n\r\nΚατά την πρώτη χρήση μπορεί να χρειαστεί λήψη αρχείων από το διαδίκτυο. Μετά"
            L" από χειροκίνητη εκκίνηση εμφανίζονται η πρόοδος λήψης και ο εκτιμώμενος χρόνος που απομένει. "
            L"Το παράθυρο παραμένει κρυφό κατά την αυτόματη εκκίνηση με τα Windows.\r\n\r\nΜΕΝΟΥ "
            L"ΕΝΑΡΞΗ\r\nΣυμπαγές μενού Έναρξη:\r\nΕμφανίζει το αρχικό μενού Έναρξη των Windows 10 ανεξάρτητα "
            L"από τη γραμμή εργασιών. Η απενεργοποίηση ή η έξοδος επαναφέρει την προηγούμενη λειτουργία. "
            L"Απαιτούνται Windows 11 x64.\r\n\r\nΑπενεργοποίηση ομαλής κύλισης:\r\nΣτο συμπαγές μενού Έναρξη,"
            L" η επιλογή «Απενεργοποίηση ομαλής κύλισης» απενεργοποιεί την ομαλή κύλιση με τη ροδέλα· αφήστε "
            L"την ανενεργή για την αρχική συμπεριφορά κύλισης.\r\n\r\nΝα εμφανίζονται πάντα οι γραμμές "
            L"κύλισης:\r\nΕνεργό από προεπιλογή. Οι απαραίτητες γραμμές κύλισης στη συμπαγή Έναρξη παραμένουν"
            L" ορατές χωρίς κατάδειξη. Απενεργοποιήστε το για να ακολουθείται η ρύθμιση των Windows. Η "
            L"εφαρμογή της αλλαγής επαναφορτώνει την Έναρξη.\r\n\r\nΝα προσφέρεται πάντα άνοιγμα της θέσης "
            L"αρχείου:\r\nΠροσθέτει στο μενού μιας εφαρμογής εντολή για το άνοιγμα της θέσης του αρχείου "
            L"της.\r\n\r\nΕικονίδιο Ρυθμίσεων:\r\nΕνεργό από προεπιλογή. Εμφανίζει το αρχικό κουμπί Ρυθμίσεων"
            L" στην αριστερή στήλη της συμπαγούς Έναρξης. Ανοίγει τις ίδιες Ρυθμίσεις των Windows με το "
            L"Win+I.\r\n\r\nΕΞΕΡΕΥΝΗΣΗ\r\nΚαθηλωτικά μενού περιβάλλοντος των Windows 10:\r\nΧρησιμοποιεί "
            L"μενού περιβάλλοντος σε στυλ Windows 10 για αρχεία και φακέλους.\r\n\r\nΑπόκρυψη αρχείων και "
            L"φακέλων που αρχίζουν με τελεία:\r\nΤα ονόματα που αρχίζουν με τελεία (όπως .git) αναφέρονται ως"
            L" κρυφά στις λίστες καταλόγων. Τα χαρακτηριστικά στον δίσκο δεν αλλάζουν. Η επιλογή αποθηκεύεται"
            L" και αρχικά είναι ενεργή. Ανανεώστε τον φάκελο μετά την αλλαγή· η εμφάνιση κρυφών αρχείων "
            L"αποκαλύπτει και αυτά τα στοιχεία.\r\n\r\nΑπόκρυψη τίτλου και εικονιδίου "
            L"Εξερεύνησης:\r\nΑποκρύπτει τον τίτλο και το εικονίδιο στις γραμμές τίτλου των παραθύρων φακέλων"
            L" της Εξερεύνησης.\r\n\r\nΓΕΝΙΚΑ\r\nΓλώσσα εφαρμογής:\r\nΕπιλέξτε γλώσσα από τις ρυθμίσεις· η "
            L"επιλογή αποθηκεύεται για την επόμενη εκκίνηση. Αρχικά χρησιμοποιείται η γλώσσα των Windows ή τα"
            L" αγγλικά ΗΠΑ. Η ενσωματωμένη βοήθεια λειτουργεί χωρίς σύνδεση.\r\n\r\nΑποθήκευση ρυθμίσεων σε "
            L"XML:\r\nΌταν η επιλογή είναι ενεργή, οι ρυθμίσεις και οι θέσεις των παραθύρων αποθηκεύονται στο"
            L" %AppData%\\FortSoft\\Pilox\\settings.xml. Διαφορετικά, αποθηκεύονται στο μητρώο των "
            L"Windows.\r\n\r\nΕκκίνηση με τα Windows:\r\nΞεκινά αυτόματα το Pilox όταν συνδέεστε στα Windows."
            L" Αν μετακινήσετε το πρόγραμμα σε άλλον φάκελο, ενεργοποιήστε ξανά την αυτόματη "
            L"εκκίνηση.\r\n\r\nΠροειδοποίηση για μη αποθηκευμένες αλλαγές:\r\nΤο κλείσιμο των ρυθμίσεων με μη"
            L" αποθηκευμένες αλλαγές ζητά την αποθήκευσή τους. Η προειδοποίηση είναι ενεργή από προεπιλογή "
            L"και μπορεί να απενεργοποιηθεί στην καρτέλα Γενικά.\r\n\r\nΕισαγωγή XML… / Εξαγωγή XML…:\r\nΗ "
            L"εξαγωγή αποθηκεύει και εφαρμόζει πρώτα τις τρέχουσες επιλογές και έπειτα αποθηκεύει ένα "
            L"αντίγραφο στο επιλεγμένο αρχείο XML. Η εισαγωγή αντικαθιστά τις αποθηκευμένες επιλογές με "
            L"ρυθμίσεις από αρχείο XML και τις εφαρμόζει αμέσως.\r\n\r\nΒΟΗΘΕΙΑ\r\nF1 — Βοήθεια.\r\n\r\nΣτη "
            L"Βοήθεια και τις Πληροφορίες, το Ctrl+F ανοίγει την αναζήτηση, τα F3 και Shift+F3 βρίσκουν την "
            L"επόμενη και την προηγούμενη αντιστοιχία και το Ctrl+P ανοίγει την εκτύπωση. Το κλείσιμο αυτών "
            L"των παραθύρων δεν τερματίζει το Pilox.\r\n\r\nΑναζητά στο κείμενο του τρέχοντος παραθύρου "
            L"Βοήθειας ή Πληροφοριών. Μπορείτε να κάνετε διάκριση πεζών-κεφαλαίων, να αναζητήσετε ολόκληρες "
            L"λέξεις, να περιορίσετε τις αντιστοιχίες στην αρχή ή το τέλος γραμμής, να χρησιμοποιήσετε "
            L"κανονικές εκφράσεις και να αναζητήσετε προς τα πίσω.\r\n\r\nΗ αναζήτηση θυμάται έως 30 "
            L"εκφράσεις και τις επιλογές τους για την τρέχουσα περίοδο λειτουργίας.\r\n\r\nΣΥΜΒΑΤΟΤΗΤΑ\r\nΤο "
            L"Pilox προορίζεται για Windows 8, Windows Server 2012 και νεότερα. Ορισμένες λειτουργίες "
            L"απαιτούν Windows 11 x64. Οι επιλογές που δεν ισχύουν για το σύστημα εμφανίζονται γκρι και δεν "
            L"είναι διαθέσιμες."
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
            L"meni.\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\nSačuvaj:\r\nČuva i "
            L"primjenjuje postavke i zatvara prozor.\r\n\r\nOtkaži:\r\nOdbacuje promjene koje još nisu "
            L"primijenjene.\r\n\r\nPrimijeni:\r\nČuva i primjenjuje postavke i ostavlja prozor "
            L"otvorenim.\r\n\r\nGreške pri aktiviranju ne brišu spremljeni odabir.\r\n\r\nOdabrana kartica i "
            L"stanje prozora čuvaju se u odabranom spremištu. Točkić miša iznad zaglavlja kartica koja ne "
            L"stanu pomjera zaglavlja bez promjene odabrane kartice.\r\n\r\nPROZORI\r\nAlt+Tab u stilu "
            L"Windowsa 10:\r\nNezavisni Alt+Tab prebacivač s pregledima prozora. Isključivanje vraća "
            L"prethodni prebacivač.\r\n\r\nOštri uglovi prozora:\r\nMijenja zaobljene uglove prozora u "
            L"oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne trake bez teme\r\n3. Zaglavlja "
            L"Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja Windows "
            L"Classic\r\n\r\n„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, „Zaglavlja Windows"
            L" Standard“ i „Zaglavlja Windows Classic“ mijenjaju samo naslovne trake i okvire, a ne "
            L"unutrašnje kontrole prozora.\r\n\r\nNaslovne trake bez teme:\r\nMijenja samo naslovne trake i "
            L"okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.\r\n\r\nProzori mapa Explorera ostaju"
            L" izuzeti.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka:\r\nSmanjuje traku zadataka u "
            L"Windowsu 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi retro kontrolu "
            L"jačine zvuka:\r\nOznačeno: izvorna kontrola glasnoće iz Windowsa 7. Neoznačeno: kontrola iz "
            L"Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\nAnimiraj strelicu skrivenih "
            L"ikona:\r\nIsključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nPri prvoj upotrebi"
            L" možda će biti potrebno preuzeti datoteke s interneta. Nakon ručnog pokretanja prikazuju se "
            L"napredak preuzimanja i procijenjeno preostalo vrijeme. Prozor ostaje skriven pri automatskom "
            L"pokretanju uz Windows.\r\n\r\nMENI START\r\nKompaktni meni Start:\r\nPrikazuje izvorni meni "
            L"Start sistema Windows 10 nezavisno od trake zadataka. Isključivanje ili izlazak vraća prethodni"
            L" režim. Zahtijeva Windows 11 x64.\r\n\r\nIsključi glatko pomicanje:\r\nU kompaktnom meniju "
            L"Start opcija „Isključi glatko pomicanje“ isključuje glatko pomicanje kotačićem miša; ostavite "
            L"je neoznačenu za izvorno pomicanje.\r\n\r\nUvijek prikazuj klizače:\r\nPočetno uključeno. "
            L"Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za "
            L"korištenje postavke Windowsa. Primjena promjene ponovo učitava Start.\r\n\r\nUvijek ponudi "
            L"otvaranje lokacije datoteke:\r\nDodaje u meni aplikacije naredbu za otvaranje lokacije njene "
            L"datoteke.\r\n\r\nIkona postavki:\r\nPočetno uključeno. Prikazuje izvorno dugme postavki u "
            L"lijevoj koloni kompaktnog Starta. Otvara iste postavke Windowsa kao "
            L"Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa 10:\r\nKoristi kontekstne "
            L"menije u stilu Windowsa 10 za datoteke i fascikle.\r\n\r\nSakrij datoteke i mape čiji naziv "
            L"počinje tačkom:\r\nNazivi koji počinju tačkom (npr. .git) prijavljuju se kao skriveni u listama"
            L" direktorija. Atributi na disku ostaju nepromijenjeni. Izbor se čuva i početno je uključen. "
            L"Nakon promjene osvježite mapu; prikaz skrivenih datoteka i dalje otkriva ove "
            L"stavke.\r\n\r\nSakrij naslov i ikonu Explorera:\r\nSkriva naslov i ikonu u naslovnim trakama "
            L"prozora fascikli Explorera.\r\n\r\nOPĆENITO\r\nJezik programa:\r\nOdaberite jezik u postavkama;"
            L" izbor se čuva za sljedeće pokretanje. Prvi put koristi se jezik Windows interfejsa ili "
            L"američki engleski. Ugrađena pomoć radi bez interneta.\r\n\r\nČuvaj postavke u XML "
            L"formatu:\r\nKada je ova opcija uključena, postavke i položaji prozora čuvaju se u "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. U suprotnom se čuvaju u registru "
            L"Windowsa.\r\n\r\nPokreni uz Windows:\r\nAutomatski pokreće Pilox nakon prijave u Windows. Nakon"
            L" premještanja programa u drugu fasciklu ponovo uključite automatsko pokretanje.\r\n\r\nUpozori "
            L"na nesačuvane promjene:\r\nPri zatvaranju postavki s nesačuvanim promjenama postavlja se "
            L"pitanje o čuvanju. Ovo upozorenje je podrazumijevano uključeno i može se isključiti na kartici "
            L"Općenito.\r\n\r\nUvezi XML… / Izvezi XML…:\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a "
            L"zatim čuva njihovu kopiju u odabranu XML datoteku. Uvoz zamjenjuje sačuvane opcije postavkama "
            L"iz XML datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nF1 — Pomoć.\r\n\r\nU Pomoći i O "
            L"programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno podudaranje, a "
            L"Ctrl+P otvara štampanje. Zatvaranje ovih obrazaca ne zatvara Pilox.\r\n\r\nPretražuje tekst u "
            L"trenutnom prozoru Pomoć ili O programu. Možete razlikovati velika i mala slova, tražiti cijele "
            L"riječi, ograničiti podudaranje na početak ili kraj reda, koristiti regularne izraze i "
            L"pretraživati unazad.\r\n\r\nPretraga pamti do 30 izraza i njihove opcije tokom trenutne "
            L"sesije.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, Windows Server 2012 i "
            L"novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije koje nisu primjenjive na sistem su "
            L"sive i nedostupne."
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
            L"izbornik.\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\nSpremi:\r\nSprema i "
            L"primjenjuje postavke i zatvara prozor.\r\n\r\nOdustani:\r\nOdbacuje promjene koje još nisu "
            L"primijenjene.\r\n\r\nPrimijeni:\r\nSprema i primjenjuje postavke i ostavlja prozor "
            L"otvorenim.\r\n\r\nPogreške pri aktiviranju ne brišu spremljeni odabir.\r\n\r\nOdabrana kartica "
            L"i stanje prozora spremaju se u odabrano spremište. Kotačić miša iznad zaglavlja kartica koja ne"
            L" stanu pomiče zaglavlja bez promjene odabrane kartice.\r\n\r\nPROZORI\r\nAlt+Tab u stilu "
            L"Windowsa 10:\r\nNeovisni Alt+Tab prebacivač s pretpregledima prozora. Isključivanje vraća "
            L"prethodni prebacivač.\r\n\r\nOštri kutovi prozora:\r\nMijenja zaobljene kutove prozora u "
            L"oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne trake bez teme\r\n3. Zaglavlja "
            L"Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja Windows "
            L"Classic\r\n\r\n„Sistemski” vraća okvir sustava. „Zaglavlja Windows Basic”, „Zaglavlja Windows "
            L"Standard” i „Zaglavlja Windows Classic” mijenjaju samo naslovne trake i okvire, a ne unutarnje "
            L"kontrole prozora.\r\n\r\nNaslovne trake bez teme:\r\nMijenja samo naslovne trake i okvire "
            L"prozora. Unutarnje kontrole ostaju nepromijenjene.\r\n\r\nProzori mapa Explorera ostaju "
            L"izuzeti.\r\n\r\nPROGRAMSKA TRAKA\r\nKompaktna programska traka:\r\nSmanjuje programsku traku u "
            L"sustavu Windows 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi retro "
            L"kontrolu glasnoće:\r\nOznačeno: izvorna kontrola glasnoće iz sustava Windows 7. Neoznačeno: "
            L"kontrola iz sustava Windows 10. Zahtijeva kompaktnu programsku traku.\r\n\r\nAnimiraj strelicu "
            L"skrivenih ikona:\r\nIsključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nPri "
            L"prvoj upotrebi možda će biti potrebno preuzeti datoteke s interneta. Nakon ručnog pokretanja "
            L"prikazuju se napredak preuzimanja i procijenjeno preostalo vrijeme. Prozor ostaje skriven pri "
            L"automatskom pokretanju sa sustavom Windows.\r\n\r\nIZBORNIK START\r\nKompaktni izbornik "
            L"Start:\r\nPrikazuje izvorni izbornik Start sustava Windows 10 neovisno o programskoj traci. "
            L"Isključivanje ili izlazak vraća prethodni način rada. Zahtijeva Windows 11 x64.\r\n\r\nIsključi"
            L" glatko pomicanje:\r\nU kompaktnom izborniku Start opcija „Isključi glatko pomicanje” "
            L"isključuje glatko pomicanje kotačićem miša; ostavite je neoznačenu za izvorno "
            L"pomicanje.\r\n\r\nUvijek prikazuj klizače:\r\nZadano uključeno. Potrebni klizači u kompaktnom "
            L"Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za primjenu postavke sustava "
            L"Windows. Primjena promjene ponovno učitava Start.\r\n\r\nUvijek ponudi otvaranje mjesta "
            L"datoteke:\r\nDodaje u izbornik aplikacije naredbu za otvaranje mjesta njezine "
            L"datoteke.\r\n\r\nIkona Postavki:\r\nZadano uključeno. Prikazuje izvorni gumb Postavki u lijevom"
            L" stupcu kompaktnog Starta. Otvara iste postavke sustava Windows kao "
            L"Win+I.\r\n\r\nEXPLORER\r\nUranjajući kontekstni izbornici sustava Windows 10:\r\nKoristi "
            L"kontekstne izbornike u stilu Windowsa 10 za datoteke i mape.\r\n\r\nSakrij datoteke i mape čiji"
            L" naziv počinje točkom:\r\nNazivi koji počinju točkom (npr. .git) prijavljuju se kao skriveni u "
            L"popisima direktorija. Atributi na disku ostaju nepromijenjeni. Odabir se sprema i početno je "
            L"uključen. Nakon promjene osvježite mapu; prikaz skrivenih datoteka i dalje otkriva te "
            L"stavke.\r\n\r\nSakrij naslov i ikonu Explorera:\r\nSkriva naslov i ikonu u naslovnim trakama "
            L"prozora mapa Explorera.\r\n\r\nOPĆENITO\r\nJezik programa:\r\nOdaberite jezik u postavkama; "
            L"odabir se sprema za sljedeće pokretanje. Prvi se put koristi jezik sučelja Windowsa ili "
            L"američki engleski. Ugrađena pomoć radi bez interneta.\r\n\r\nSpremaj postavke u XML "
            L"formatu:\r\nKada je ova mogućnost uključena, postavke i položaji prozora spremaju se u "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. U suprotnom se spremaju u registar sustava "
            L"Windows.\r\n\r\nPokreni sa sustavom Windows:\r\nAutomatski pokreće Pilox nakon prijave u "
            L"Windows. Nakon premještanja programa u drugu mapu ponovno uključite automatsko "
            L"pokretanje.\r\n\r\nUpozori na nespremljene promjene:\r\nPri zatvaranju postavki s nespremljenim"
            L" promjenama postavlja se pitanje o spremanju. Ovo je upozorenje uključeno prema zadanim "
            L"postavkama i može se isključiti na kartici Općenito.\r\n\r\nUvezi XML… / Izvezi XML…:\r\nIzvoz "
            L"prvo sprema i primjenjuje trenutačne mogućnosti, a zatim sprema njihovu kopiju u odabranu XML "
            L"datoteku. Uvoz zamjenjuje spremljene mogućnosti postavkama iz XML datoteke i odmah ih "
            L"primjenjuje.\r\n\r\nPOMOĆ\r\nF1 — Pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara "
            L"pretraživanje, F3 i Shift+F3 pronalaze sljedeće i prethodno podudaranje, a Ctrl+P otvara ispis."
            L" Zatvaranje ovih obrazaca ne zatvara Pilox.\r\n\r\nPretražuje tekst u trenutačnom prozoru Pomoć"
            L" ili O programu. Možete razlikovati velika i mala slova, tražiti cijele riječi, ograničiti "
            L"podudaranje na početak ili kraj retka, koristiti regularne izraze i pretraživati "
            L"unatrag.\r\n\r\nPretraživanje pamti do 30 izraza i njihove mogućnosti tijekom trenutačne "
            L"sesije.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, Windows Server 2012 i "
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
            L"meni.\r\n\r\nNastavitve · Pomoč · O programu · Izhod\r\n\r\nNASTAVITVE\r\nShrani:\r\nShrani in "
            L"uveljavi nastavitve ter zapre okno.\r\n\r\nPrekliči:\r\nZavrže spremembe, ki še niso bile "
            L"uporabljene.\r\n\r\nUporabi:\r\nShrani in uveljavi nastavitve ter pusti okno "
            L"odprto.\r\n\r\nNapake pri uveljavljanju ne izbrišejo shranjenih izbir.\r\n\r\nIzbrani zavihek "
            L"in stanje oken se shranita v izbrano shrambo. Miškino kolesce nad glavami zavihkov, ki ne gredo"
            L" v prostor, premika glave brez spremembe izbranega zavihka.\r\n\r\nOKNA\r\nAlt+Tab v slogu "
            L"sistema Windows 10:\r\nSamostojen preklopnik Alt+Tab s predogledi oken. Izklop obnovi prejšnji "
            L"preklopnik.\r\n\r\nOstri vogali oken:\r\nSpremeni zaobljene vogale oken v ostre.\r\n\r\nVIDEZ "
            L"OKEN\r\n1. Sistemski\r\n2. Naslovne vrstice brez teme\r\n3. Glave Windows Basic\r\n4. Glave "
            L"Windows Standard\r\n5. Glave Windows Classic\r\n\r\nMožnost »Sistemski« obnovi sistemski okvir."
            L" Možnosti »Glave Windows Basic«, »Glave Windows Standard« in »Glave Windows Classic« spremenijo"
            L" samo naslovne vrstice in okvirje, ne pa notranjih kontrolnikov oken.\r\n\r\nNaslovne vrstice "
            L"brez teme:\r\nSpreminja samo naslovne vrstice in okvire oken. Notranji kontrolniki ostanejo "
            L"nespremenjeni.\r\n\r\nOkna map Raziskovalca ostanejo izključena.\r\n\r\nOPRAVILNA "
            L"VRSTICA\r\nKompaktna opravilna vrstica:\r\nZmanjša opravilno vrstico sistema Windows 11. Izklop"
            L" ali izhod obnovi prvotno postavitev.\r\n\r\nUporabi retro nadzor glasnosti:\r\nOznačeno: "
            L"izvirni nadzor glasnosti iz sistema Windows 7. Neoznačeno: nadzor iz sistema Windows 10. "
            L"Zahteva strnjeno opravilno vrstico.\r\n\r\nAnimiraj puščico skritih ikon:\r\nČe možnost "
            L"izklopite, ostane puščica skritih ikon nepremična.\r\n\r\nOb prvi uporabi bo morda treba "
            L"prenesti datoteke iz interneta. Po ročnem zagonu se prikažeta napredek prenosa in ocenjeni "
            L"preostali čas. Pri samodejnem zagonu s sistemom Windows ostane okno skrito.\r\n\r\nMENI "
            L"START\r\nStrnjen meni Start:\r\nPrikaže izvirni meni Start sistema Windows 10 neodvisno od "
            L"opravilne vrstice. Izklop ali izhod obnovi prejšnji način. Zahteva Windows 11 "
            L"x64.\r\n\r\nOnemogoči gladko pomikanje:\r\nV strnjenem meniju Start možnost »Onemogoči gladko "
            L"pomikanje« izklopi gladko pomikanje s kolescem miške; pustite jo neoznačeno za izvirno "
            L"pomikanje.\r\n\r\nVedno pokaži drsne trakove:\r\nPrivzeto vklopljeno. Potrebni drsni trakovi v "
            L"strnjenem meniju Start ostanejo vidni brez kazalca miške nad njimi. Izklopite za uporabo "
            L"nastavitve sistema Windows. Uveljavitev spremembe znova naloži Start.\r\n\r\nVedno ponudi "
            L"odpiranje mesta datoteke:\r\nV meni aplikacije doda ukaz za odpiranje mesta njene "
            L"datoteke.\r\n\r\nIkona Nastavitev:\r\nPrivzeto vklopljeno. Prikaže izvirni gumb Nastavitev v "
            L"levem stolpcu strnjenega menija Start. Odpre iste nastavitve sistema Windows kot "
            L"Win+I.\r\n\r\nRAZISKOVALEC\r\nPotopni priročni meniji sistema Windows 10:\r\nZa datoteke in "
            L"mape uporablja priročne menije v slogu sistema Windows 10.\r\n\r\nSkrij datoteke in mape, "
            L"katerih ime se začne s piko:\r\nImena, ki se začnejo s piko (npr. .git), so na seznamih map "
            L"označena kot skrita. Atributi na disku ostanejo nespremenjeni. Izbira se shrani in je sprva "
            L"vklopljena. Po spremembi osvežite mapo; prikaz skritih datotek še vedno razkrije te "
            L"elemente.\r\n\r\nSkrij naslov in ikono Raziskovalca:\r\nSkrije naslov in ikono v naslovnih "
            L"vrsticah oken map Raziskovalca.\r\n\r\nSPLOŠNO\r\nJezik programa:\r\nJezik izberite v "
            L"nastavitvah; izbira se shrani za naslednji zagon. Sprva se uporabi jezik vmesnika Windows ali "
            L"ameriška angleščina. Vgrajena pomoč deluje brez interneta.\r\n\r\nShranjuj nastavitve v obliki "
            L"XML:\r\nKo je ta možnost vključena, se nastavitve in položaji oken shranijo v "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Sicer se shranijo v register sistema "
            L"Windows.\r\n\r\nZaženi s sistemom Windows:\r\nSamodejno zažene Pilox ob prijavi v Windows. Po "
            L"premiku programa v drugo mapo znova vključite samodejni zagon.\r\n\r\nOpozori na neshranjene "
            L"spremembe:\r\nOb zapiranju nastavitev z neshranjenimi spremembami se pojavi vprašanje o "
            L"shranjevanju. Opozorilo je privzeto vklopljeno in ga je mogoče izklopiti na zavihku "
            L"Splošno.\r\n\r\nUvozi XML… / Izvozi XML…:\r\nIzvoz najprej shrani in uveljavi trenutne izbire, "
            L"nato shrani njihovo kopijo v izbrano datoteko XML. Uvoz zamenja shranjene izbire z nastavitvami"
            L" iz datoteke XML in jih takoj uveljavi.\r\n\r\nPOMOČ\r\nF1 — Pomoč.\r\n\r\nV Pomoči in O "
            L"programu Ctrl+F odpre iskanje, F3 in Shift+F3 poiščeta naslednje in prejšnje ujemanje, Ctrl+P "
            L"pa odpre tiskanje. Zapiranje teh obrazcev ne zapre Piloxa.\r\n\r\nIšče po besedilu trenutnega "
            L"okna Pomoč ali O programu. Lahko razlikujete velike in male črke, iščete cele besede, omejite "
            L"ujemanje na začetek ali konec vrstice, uporabite regularne izraze in iščete "
            L"nazaj.\r\n\r\nIskanje si v trenutni seji zapomni do 30 izrazov in njihove možnosti "
            L"iskanja.\r\n\r\nZDRUŽLJIVOST\r\nPilox je namenjen sistemom Windows 8, Windows Server 2012 in "
            L"novejšim. Nekatere funkcije zahtevajo Windows 11 x64. Možnosti, ki ne veljajo za sistem, so "
            L"sive in niso na voljo."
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
            L"meni.\r\n\r\nPodešavanja · Pomoć · O programu · Izlaz\r\n\r\nPODEŠAVANJA\r\nSačuvaj:\r\nČuva i "
            L"primjenjuje podešavanja i zatvara prozor.\r\n\r\nOtkaži:\r\nOdbacuje izmjene koje još nijesu "
            L"primijenjene.\r\n\r\nPrimijeni:\r\nČuva i primjenjuje podešavanja i ostavlja prozor "
            L"otvorenim.\r\n\r\nGreške pri aktiviranju ne brišu sačuvani izbor.\r\n\r\nIzabrana kartica i "
            L"stanje prozora čuvaju se u izabranom skladištu. Točkić miša iznad zaglavlja kartica koja ne "
            L"stanu pomjera zaglavlja bez promjene izabrane kartice.\r\n\r\nPROZORI\r\nAlt+Tab u stilu "
            L"Windowsa 10:\r\nNezavisni Alt+Tab prebacivač s pregledima prozora. Isključivanje vraća "
            L"prethodni prebacivač.\r\n\r\nOštri uglovi prozora:\r\nMijenja zaobljene uglove prozora u "
            L"oštre.\r\n\r\nIZGLED PROZORA\r\n1. Sistemski\r\n2. Naslovne trake bez teme\r\n3. Zaglavlja "
            L"Windows Basic\r\n4. Zaglavlja Windows Standard\r\n5. Zaglavlja Windows "
            L"Classic\r\n\r\n„Sistemski“ vraća sistemski okvir. „Zaglavlja Windows Basic“, „Zaglavlja Windows"
            L" Standard“ i „Zaglavlja Windows Classic“ mijenjaju samo naslovne trake i okvire, a ne "
            L"unutrašnje kontrole prozora.\r\n\r\nNaslovne trake bez teme:\r\nMijenja samo naslovne trake i "
            L"okvire prozora. Unutrašnje kontrole ostaju nepromijenjene.\r\n\r\nProzori fascikli Explorera "
            L"ostaju izuzeti.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka:\r\nSmanjuje traku zadataka u"
            L" Windowsu 11. Isključivanje ili izlazak vraća izvorni raspored.\r\n\r\nKoristi retro kontrolu "
            L"jačine zvuka:\r\nOznačeno: izvorna kontrola jačine zvuka iz Windowsa 7. Neoznačeno: kontrola iz"
            L" Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\nAnimiraj strelicu skrivenih "
            L"ikona:\r\nIsključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nPri prvoj upotrebi"
            L" možda će biti potrebno preuzeti datoteke s interneta. Nakon ručnog pokretanja prikazuju se "
            L"napredak preuzimanja i procijenjeno preostalo vrijeme. Prozor ostaje skriven pri automatskom "
            L"pokretanju uz Windows.\r\n\r\nMENI START\r\nKompaktni meni Start:\r\nPrikazuje izvorni meni "
            L"Start sistema Windows 10 nezavisno od trake zadataka. Isključivanje ili izlazak vraća prethodni"
            L" režim. Zahtijeva Windows 11 x64.\r\n\r\nIsključi glatko pomjeranje:\r\nU kompaktnom meniju "
            L"Start opcija „Isključi glatko pomjeranje“ isključuje glatko pomjeranje točkićem miša; ostavite "
            L"je neoznačenu za izvorno pomjeranje.\r\n\r\nUvijek prikazuj klizače:\r\nPodrazumijevano "
            L"uključeno. Potrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. "
            L"Isključite za korišćenje podešavanja Windowsa. Primjena promjene ponovo učitava "
            L"Start.\r\n\r\nUvijek ponudi otvaranje lokacije datoteke:\r\nDodaje u meni aplikacije naredbu za"
            L" otvaranje lokacije njene datoteke.\r\n\r\nIkona podešavanja:\r\nPodrazumijevano uključeno. "
            L"Prikazuje izvorno dugme podešavanja u lijevoj koloni kompaktnog Starta. Otvara ista podešavanja"
            L" Windowsa kao Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa 10:\r\nKoristi "
            L"kontekstne menije u stilu Windowsa 10 za datoteke i fascikle.\r\n\r\nSakrij datoteke i fascikle"
            L" čiji naziv počinje tačkom:\r\nNazivi koji počinju tačkom (npr. .git) prijavljuju se kao "
            L"skriveni u listama direktorijuma. Atributi na disku ostaju nepromijenjeni. Izbor se čuva i "
            L"početno je uključen. Nakon promjene osvježite fasciklu; prikaz skrivenih datoteka i dalje "
            L"otkriva ove stavke.\r\n\r\nSakrij naslov i ikonu Explorera:\r\nSkriva naslov i ikonu u "
            L"naslovnim trakama prozora fascikli Explorera.\r\n\r\nOPŠTE\r\nJezik programa:\r\nIzaberite "
            L"jezik u podešavanjima; izbor se čuva za sljedeće pokretanje. Prvi put koristi se jezik Windows "
            L"interfejsa ili američki engleski. Ugrađena pomoć radi bez interneta.\r\n\r\nČuvaj podešavanja u"
            L" XML formatu:\r\nKada je ova opcija uključena, podešavanja i položaji prozora čuvaju se u "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. U suprotnom se čuvaju u registru "
            L"Windowsa.\r\n\r\nPokreni uz Windows:\r\nAutomatski pokreće Pilox nakon prijave u Windows. Nakon"
            L" premještanja programa u drugu fasciklu ponovo uključite automatsko pokretanje.\r\n\r\nUpozori "
            L"na nesačuvane izmjene:\r\nPri zatvaranju podešavanja s nesačuvanim promjenama postavlja se "
            L"pitanje o čuvanju. Ovo upozorenje je podrazumijevano uključeno i može se isključiti na kartici "
            L"Opšte.\r\n\r\nUvezi XML… / Izvezi XML…:\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a "
            L"zatim čuva njihovu kopiju u izabranu XML datoteku. Uvoz zamjenjuje sačuvane opcije "
            L"podešavanjima iz XML datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nF1 — Pomoć.\r\n\r\nU "
            L"Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno "
            L"poklapanje, a Ctrl+P otvara štampanje. Zatvaranje ovih obrazaca ne zatvara "
            L"Pilox.\r\n\r\nPretražuje tekst u trenutnom prozoru Pomoć ili O programu. Možete razlikovati "
            L"velika i mala slova, tražiti cijele riječi, ograničiti podudaranje na početak ili kraj reda, "
            L"koristiti regularne izraze i pretraživati unazad.\r\n\r\nPretraga pamti do 30 izraza i njihove "
            L"opcije tokom trenutne sesije.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, "
            L"Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije koje nijesu "
            L"primjenjive na sistem su sive i nedostupne."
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
            L"Выйсці\r\n\r\nНАЛАДЫ\r\nЗахаваць:\r\nЗахоўвае і ўжывае налады і закрывае "
            L"акно.\r\n\r\nСкасаваць:\r\nАдхіляе змены, якія яшчэ не былі ўжытыя.\r\n\r\nУжыць:\r\nЗахоўвае і"
            L" ўжывае налады і пакідае акно адкрытым.\r\n\r\nПамылкі актывацыі не выдаляюць захаваны "
            L"выбар.\r\n\r\nВыбраная ўкладка і стан вокнаў захоўваюцца ў выбраным сховішчы. Кола мышы над "
            L"загалоўкамі ўкладак, якія не змяшчаюцца, пракручвае іх без змены выбранай "
            L"укладкі.\r\n\r\nВОКНЫ\r\nAlt+Tab у стылі Windows 10:\r\nНезалежны пераключальнік Alt+Tab з "
            L"папярэднім праглядам вокнаў. Выключэнне аднаўляе папярэдні пераключальнік.\r\n\r\nВострыя вуглы"
            L" вокнаў:\r\nЗамяняе закругленыя вуглы вокнаў на прамыя.\r\n\r\nВЫГЛЯД ВОКНАЎ\r\n1. "
            L"Сістэмны\r\n2. Загалоўкі без тэмы\r\n3. Загалоўкі Windows Basic\r\n4. Загалоўкі Windows "
            L"Standard\r\n5. Загалоўкі Windows Classic\r\n\r\n«Сістэмны» аднаўляе сістэмную рамку. «Загалоўкі"
            L" Windows Basic», «Загалоўкі Windows Standard» і «Загалоўкі Windows Classic» змяняюць толькі "
            L"загалоўкі і рамкі, але не ўнутраныя элементы кіравання вокнаў.\r\n\r\nЗагалоўкі без "
            L"тэмы:\r\nЗмяняе толькі загалоўкі і рамкі вокнаў. Унутраныя элементы кіравання застаюцца "
            L"нязменнымі.\r\n\r\nВокны папак Правадыра застаюцца выключанымі.\r\n\r\nПАНЭЛЬ "
            L"ЗАДАЧ\r\nКампактная панэль задач:\r\nРобіць панэль задач Windows 11 больш кампактнай. "
            L"Адключэнне або выхад аднаўляе зыходнае размяшчэнне.\r\n\r\nВыкарыстоўваць рэгулятар гучнасці ў "
            L"стылі рэтра:\r\nПазначана: зыходны рэгулятар гучнасці Windows 7. Не пазначана: рэгулятар "
            L"Windows 10. Патрабуе кампактнай панэлі задач.\r\n\r\nАнімаваць стрэлку схаваных значкоў:\r\nПры"
            L" адключэнні стрэлка схаваных значкоў застаецца нерухомай.\r\n\r\nПры першым выкарыстанні можа "
            L"спатрэбіцца спампаваць файлы з інтэрнэту. Пасля ручнога запуску паказваюцца ход спампоўвання і "
            L"прыблізны час, які застаўся. Пры аўтаматычным запуску разам з Windows акно не "
            L"паказваецца.\r\n\r\nМЕНЮ «ПУСК»\r\nКампактнае меню Пуск:\r\nПаказвае арыгінальнае меню Пуск "
            L"Windows 10 незалежна ад панэлі задач. Выключэнне або выхад аднаўляе папярэдні рэжым. "
            L"Патрабуецца Windows 11 x64.\r\n\r\nАдключыць плаўную пракрутку:\r\nУ кампактным меню Пуск "
            L"параметр «Адключыць плаўную пракрутку» адключае плаўную пракрутку колам мышы; пакіньце яго "
            L"непазначаным для зыходнай пракруткі.\r\n\r\nЗаўсёды паказваць палосы пракруткі:\r\nСпачатку "
            L"ўключана. Патрэбныя палосы пракруткі ў кампактным меню Пуск бачныя без навядзення ўказальніка. "
            L"Выключыце, каб выкарыстоўваць наладу Windows. Ужыванне змены перазагружае меню "
            L"Пуск.\r\n\r\nЗаўсёды прапаноўваць адкрыццё месца файла:\r\nДадае ў меню праграмы каманду "
            L"адкрыцця размяшчэння яе файла.\r\n\r\nЗначок Параметраў:\r\nСпачатку ўключана. Паказвае "
            L"зыходную кнопку Параметраў у левым слупку кампактнага меню Пуск. Яна адкрывае тыя ж параметры "
            L"Windows, што і Win+I.\r\n\r\nПРАВАДЫР\r\nІмерсіўныя кантэкстныя меню Windows "
            L"10:\r\nВыкарыстоўвае кантэкстныя меню ў стылі Windows 10 для файлаў і папак.\r\n\r\nХаваць "
            L"файлы і папкі, назвы якіх пачынаюцца з кропкі:\r\nНазвы, якія пачынаюцца з кропкі (напрыклад "
            L".git), у спісах пазначаюцца як схаваныя. Атрыбуты на дыску не змяняюцца. Выбар захоўваецца і "
            L"спачатку ўключаны. Пасля пераключэння абнавіце папку; паказ схаваных файлаў па-ранейшаму "
            L"адкрывае гэтыя элементы.\r\n\r\nСхаваць загаловак і значок Правадыра:\r\nХавае загаловак і "
            L"значок у радках загалоўкаў вокнаў папак Правадыра.\r\n\r\nАГУЛЬНЫЯ\r\nМова "
            L"праграмы:\r\nВыберыце мову ў наладах; выбар захоўваецца для наступнага запуску. Спачатку "
            L"выкарыстоўваецца мова інтэрфейсу Windows або амерыканская англійская. Убудаваная даведка працуе"
            L" без інтэрнэту.\r\n\r\nЗахоўваць налады ў фармаце XML:\r\nКалі гэты параметр уключаны, налады і"
            L" становішча вокнаў захоўваюцца ў %AppData%\\FortSoft\\Pilox\\settings.xml. Інакш яны "
            L"захоўваюцца ў рэестры Windows.\r\n\r\nЗапускаць разам з Windows:\r\nАўтаматычна запускае Pilox "
            L"пасля ўваходу ў Windows. Пасля пераносу праграмы ў іншую папку зноў уключыце аўтаматычны "
            L"запуск.\r\n\r\nПапярэджваць пра незахаваныя змены:\r\nПры закрыцці налад з незахаванымі зменамі"
            L" прапануецца захаваць іх. Папярэджанне ўключана па змаўчанні; яго можна выключыць на ўкладцы "
            L"Агульныя.\r\n\r\nІмпартаваць XML… / Экспартаваць XML…:\r\nЭкспарт спачатку захоўвае і ўжывае "
            L"бягучыя параметры, а потым захоўвае іх копію ў выбраны файл XML. Імпарт замяняе захаваныя "
            L"параметры наладамі з файла XML і адразу іх ужывае.\r\n\r\nДАВЕДКА\r\nF1 — Даведка.\r\n\r\nУ "
            L"Даведцы і Пра праграму Ctrl+F адкрывае пошук, F3 і Shift+F3 знаходзяць наступнае і папярэдняе "
            L"супадзенне, а Ctrl+P адкрывае друк. Закрыццё гэтых форм не закрывае Pilox.\r\n\r\nШукае ў "
            L"тэксце бягучага акна Даведкі або Пра праграму. Можна ўлічваць рэгістр літар, шукаць цэлыя "
            L"словы, абмяжоўваць супадзенні пачаткам або канцом радка, выкарыстоўваць рэгулярныя выразы і "
            L"шукаць назад.\r\n\r\nПошук запамінае да 30 выразаў і іх параметраў на працягу бягучага "
            L"сеанса.\r\n\r\nСУМЯШЧАЛЬНАСЦЬ\r\nPilox прызначаны для Windows 8, Windows Server 2012 і навейшых"
            L" сістэм. Некаторыя функцыі патрабуюць Windows 11 x64. Непрыдатныя для сістэмы параметры "
            L"паказваюцца шэрымі і недаступныя."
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
            L"Изход\r\n\r\nНАСТРОЙКИ\r\nЗапази:\r\nЗаписва и прилага настройките и затваря "
            L"прозореца.\r\n\r\nОтказ:\r\nОтхвърля промените, които още не са "
            L"приложени.\r\n\r\nПриложи:\r\nЗаписва и прилага настройките и оставя прозореца "
            L"отворен.\r\n\r\nГрешките при активиране не изтриват записания избор.\r\n\r\nИзбраният раздел и "
            L"състоянието на прозорците се запазват в избраното хранилище. Колелцето над заглавията на "
            L"разделите, които не се побират, ги превърта, без да сменя избрания "
            L"раздел.\r\n\r\nПРОЗОРЦИ\r\nAlt+Tab в стила на Windows 10:\r\nНезависим превключвател Alt+Tab с "
            L"визуализации на прозорци. Изключването възстановява предишния превключвател.\r\n\r\nПравоъгълни"
            L" ъгли на прозорците:\r\nЗаменя заоблените ъгли на прозорците с прави.\r\n\r\nОБЛИК НА "
            L"ПРОЗОРЦИТЕ\r\n1. Системен\r\n2. Заглавни ленти без тема\r\n3. Заглавия Windows Basic\r\n4. "
            L"Заглавия Windows Standard\r\n5. Заглавия Windows Classic\r\n\r\n„Системен“ възстановява "
            L"системната рамка. „Заглавия Windows Basic“, „Заглавия Windows Standard“ и „Заглавия Windows "
            L"Classic“ променят само заглавните ленти и рамките, без вътрешните контроли на "
            L"прозорците.\r\n\r\nЗаглавни ленти без тема:\r\nПроменя само заглавните ленти и рамките на "
            L"прозорците. Вътрешните контроли остават непроменени.\r\n\r\nПрозорците на папки в Explorer "
            L"остават изключени.\r\n\r\nЛЕНТА НА ЗАДАЧИТЕ\r\nКомпактна лента на задачите:\r\nПрави лентата на"
            L" задачите в Windows 11 по-компактна. Изключването или изходът възстановява първоначалното "
            L"оформление.\r\n\r\nИзползвай ретро регулатора на силата на звука:\r\nОтметнато: оригиналното "
            L"управление на силата на звука от Windows 7. Неотметнато: управлението от Windows 10. Изисква "
            L"компактната лента на задачите.\r\n\r\nАнимирай стрелката на скритите икони:\r\nИзключването "
            L"оставя стрелката на скритите икони неподвижна.\r\n\r\nПри първа употреба може да се наложи "
            L"изтегляне на файлове от интернет. След ръчно стартиране се показват напредъкът и "
            L"приблизителното оставащо време. Прозорецът остава скрит при автоматично стартиране с "
            L"Windows.\r\n\r\nМЕНЮ „СТАРТ“\r\nКомпактно меню Старт:\r\nПоказва оригиналното меню Старт на "
            L"Windows 10 независимо от лентата на задачите. Изключването или излизането възстановява "
            L"предишния режим. Изисква Windows 11 x64.\r\n\r\nИзключване на плавното превъртане:\r\nВ "
            L"компактното меню Старт „Изключване на плавното превъртане“ изключва плавното превъртане с "
            L"колелцето на мишката; оставете отметката изчистена за първоначалното превъртане.\r\n\r\nВинаги "
            L"показвай лентите за превъртане:\r\nВключено по подразбиране. Нужните ленти за превъртане в "
            L"компактното меню Старт остават видими без посочване с мишката. Изключете за използване на "
            L"настройката на Windows. Прилагането на промяната презарежда Старт.\r\n\r\nВинаги предлагай "
            L"отваряне на местоположението на файла:\r\nДобавя в менюто на приложение команда за отваряне на "
            L"местоположението на неговия файл.\r\n\r\nИкона Настройки:\r\nВключено по подразбиране. Показва "
            L"оригиналния бутон Настройки в лявата колона на компактното меню Старт. Отваря същите настройки "
            L"на Windows като Win+I.\r\n\r\nФАЙЛОВ МЕНИДЖЪР\r\nПоглъщащи контекстни менюта на Windows "
            L"10:\r\nИзползва контекстни менюта в стила на Windows 10 за файлове и папки.\r\n\r\nСкриване на "
            L"файлове и папки с имена, започващи с точка:\r\nИмената, започващи с точка (например .git), се "
            L"отчитат като скрити в списъците. Атрибутите на диска не се променят. Изборът се запазва и "
            L"първоначално е включен. След промяна обновете папката; показването на скрити файлове продължава"
            L" да разкрива тези елементи.\r\n\r\nСкриване на заглавието и иконата на Explorer:\r\nСкрива "
            L"заглавието и иконата в заглавните ленти на прозорците на папки в Explorer.\r\n\r\nОБЩИ\r\nЕзик "
            L"на програмата:\r\nИзберете език от настройките; изборът се запазва за следващото стартиране. "
            L"Първоначално се използва езикът на интерфейса на Windows или американски английски. Вградената "
            L"помощ работи без интернет.\r\n\r\nЗаписвай настройките във формат XML:\r\nКогато тази опция е "
            L"включена, настройките и позициите на прозорците се записват в "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. В противен случай се записват в системния регистър на"
            L" Windows.\r\n\r\nСтартирай с Windows:\r\nСтартира Pilox автоматично при влизане в Windows. След"
            L" преместване на програмата в друга папка включете отново автоматичното "
            L"стартиране.\r\n\r\nПредупреждавай за незаписани промени:\r\nПри затваряне на настройките с "
            L"незаписани промени се пита дали да бъдат записани. Предупреждението е включено по подразбиране "
            L"и може да се изключи в раздела Общи.\r\n\r\nИмпортирай XML… / Експортирай "
            L"XML…:\r\nЕкспортирането първо записва и прилага текущите опции, след което записва тяхно копие "
            L"в избрания XML файл. Импортирането заменя запазените опции с настройки от XML файл и ги прилага"
            L" веднага.\r\n\r\nПОМОЩ\r\nF1 — Помощ.\r\n\r\nВ Помощ и Относно Ctrl+F отваря търсенето, F3 и "
            L"Shift+F3 намират следващото и предишното съвпадение, а Ctrl+P отваря печатането. Затварянето на"
            L" тези формуляри не затваря Pilox.\r\n\r\nТърси в текста на текущия прозорец Помощ или Относно. "
            L"Може да различава главни и малки букви, да търси цели думи, да ограничава съвпаденията до "
            L"началото или края на реда, да използва регулярни изрази и да търси назад.\r\n\r\nТърсенето "
            L"запомня до 30 израза и техните опции за текущата сесия.\r\n\r\nСЪВМЕСТИМОСТ\r\nPilox е "
            L"предназначен за Windows 8, Windows Server 2012 и по-нови версии. Някои функции изискват Windows"
            L" 11 x64. Неприложимите за системата опции са сиви и недостъпни."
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
            L"менито.\r\n\r\nПоставки · Помош · За програмата · Излез\r\n\r\nПОСТАВКИ\r\nЗачувај:\r\nГи "
            L"зачувува и применува поставките и го затвора прозорецот.\r\n\r\nОткажи:\r\nГи отфрла промените "
            L"што сè уште не се применети.\r\n\r\nПримени:\r\nГи зачувува и применува поставките и го остава "
            L"прозорецот отворен.\r\n\r\nГрешките при активирање не го бришат зачуваниот "
            L"избор.\r\n\r\nИзбраното јазиче и состојбата на прозорците се зачувуваат во избраното складиште."
            L" Тркалцето над заглавијата на јазичињата што не се собираат ги лизга без да го менува избраното"
            L" јазиче.\r\n\r\nПРОЗОРЦИ\r\nAlt+Tab во стилот на Windows 10:\r\nНезависен префрлувач Alt+Tab со"
            L" прегледи на прозорци. Исклучувањето го враќа претходниот префрлувач.\r\n\r\nОстри агли на "
            L"прозорците:\r\nГи менува заоблените агли на прозорците во прави.\r\n\r\nИЗГЛЕД НА "
            L"ПРОЗОРЦИТЕ\r\n1. Системски\r\n2. Насловни ленти без тема\r\n3. Заглавија Windows Basic\r\n4. "
            L"Заглавија Windows Standard\r\n5. Заглавија Windows Classic\r\n\r\n„Системски“ ја враќа "
            L"системската рамка. „Заглавија Windows Basic“, „Заглавија Windows Standard“ и „Заглавија Windows"
            L" Classic“ ги менуваат само насловните ленти и рамките, а не внатрешните контроли на "
            L"прозорците.\r\n\r\nНасловни ленти без тема:\r\nГи менува само насловните ленти и рамките на "
            L"прозорците. Внатрешните контроли остануваат непроменети.\r\n\r\nПрозорците на папки во Explorer"
            L" остануваат исклучени.\r\n\r\nЛЕНТА СО ЗАДАЧИ\r\nКомпактна лента со задачи:\r\nЈа прави лентата"
            L" со задачи во Windows 11 покомпактна. Исклучувањето или излезот го враќа првобитниот "
            L"распоред.\r\n\r\nКористи ја ретро контролата за јачина на звук:\r\nОзначено: првичната контрола"
            L" за јачина на звукот од Windows 7. Неозначено: контролата од Windows 10. Ја бара компактната "
            L"лента со задачи.\r\n\r\nАнимирај ја стрелката за скриени икони:\r\nИсклучувањето ја остава "
            L"стрелката на скриените икони неподвижна.\r\n\r\nПри првата употреба може да биде потребно "
            L"преземање датотеки од интернет. По рачно стартување се прикажуваат напредокот и проценетото "
            L"преостанато време. Прозорецот останува скриен при автоматско стартување со Windows.\r\n\r\nМЕНИ"
            L" СТАРТ\r\nКомпактно мени Старт:\r\nГо прикажува изворното мени Старт на Windows 10 независно од"
            L" лентата со задачи. Исклучувањето или излезот го враќа претходниот режим. Потребен е Windows 11"
            L" x64.\r\n\r\nИсклучи мазно лизгање:\r\nВо компактното мени Старт, „Исклучи мазно лизгање“ го "
            L"исклучува мазното лизгање со тркалцето на глувчето; оставете го полето неозначено за изворното "
            L"лизгање.\r\n\r\nСекогаш прикажувај ленти за лизгање:\r\nСтандардно вклучено. Потребните ленти "
            L"за лизгање во компактното Старт-мени остануваат видливи без покажување со глувчето. Исклучете "
            L"за да се следи поставката на Windows. Примената на промената повторно го вчитува "
            L"Старт.\r\n\r\nСекогаш понуди отворање на локацијата на датотеката:\r\nДодава во менито на "
            L"апликацијата команда за отворање на локацијата на нејзината датотека.\r\n\r\nИкона "
            L"Поставки:\r\nСтандардно вклучено. Го прикажува изворното копче Поставки во левата колона на "
            L"компактното Старт-мени. Ги отвора истите поставки на Windows како "
            L"Win+I.\r\n\r\nИСТРАЖУВАЧ\r\nИмерзивни контекстни менија на Windows 10:\r\nКористи контекстни "
            L"менија во стилот на Windows 10 за датотеки и папки.\r\n\r\nСокриј датотеки и папки чии имиња "
            L"почнуваат со точка:\r\nИмињата што почнуваат со точка (на пример .git) се пријавуваат како "
            L"скриени во списоците. Атрибутите на дискот не се менуваат. Изборот се зачувува и првично е "
            L"вклучен. По промената освежете ја папката; приказот на скриени датотеки и понатаму ги открива "
            L"овие ставки.\r\n\r\nСкриј наслов и икона на Explorer:\r\nГи крие насловот и иконата во "
            L"насловните ленти на прозорците на папки во Explorer.\r\n\r\nОПШТО\r\nЈазик на "
            L"програмата:\r\nИзберете јазик од поставките; изборот се зачувува за следното стартување. "
            L"Првично се користи јазикот на интерфејсот на Windows или американски англиски. Вградената помош"
            L" работи без интернет.\r\n\r\nЗачувувај ги поставките во формат XML:\r\nКога оваа опција е "
            L"вклучена, поставките и положбите на прозорците се зачувуваат во "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml. Во спротивно се зачувуваат во регистарот на "
            L"Windows.\r\n\r\nСтартувај со Windows:\r\nАвтоматски го стартува Pilox по најавувањето во "
            L"Windows. По преместувањето на програмата во друга папка повторно вклучете го автоматското "
            L"стартување.\r\n\r\nПредупреди за незачувани промени:\r\nПри затворање на поставките со "
            L"незачувани промени се поставува прашање дали да се зачуваат. Предупредувањето е стандардно "
            L"вклучено и може да се исклучи во јазичето Општо.\r\n\r\nУвези XML… / Извези "
            L"XML…:\r\nИзвезувањето прво ги зачувува и применува тековните опции, а потоа зачувува нивна "
            L"копија во избраната XML-датотека. Увезувањето ги заменува зачуваните опции со поставки од "
            L"XML-датотека и веднаш ги применува.\r\n\r\nПОМОШ\r\nF1 — Помош.\r\n\r\nВо Помош и За програмата"
            L" Ctrl+F отвора пребарување, F3 и Shift+F3 го наоѓаат следното и претходното совпаѓање, а Ctrl+P"
            L" отвора печатење. Затворањето на овие формулари не го затвора Pilox.\r\n\r\nПребарува во "
            L"текстот на тековниот прозорец Помош или За програмата. Може да разликува големи и мали букви, "
            L"да бара цели зборови, да ги ограничи совпаѓањата на почетокот или крајот на редот, да користи "
            L"регуларни изрази и да пребарува наназад.\r\n\r\nПребарувањето памети до 30 изрази и нивните "
            L"опции во тековната сесија.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox е наменет за Windows 8, Windows "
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
            L"мени.\r\n\r\nПодешавања · Помоћ · О програму · Излаз\r\n\r\nПОДЕШАВАЊА\r\nСачувај:\r\nЧува и "
            L"примењује подешавања и затвара прозор.\r\n\r\nОткажи:\r\nОдбацује промене које још нису "
            L"примењене.\r\n\r\nПримени:\r\nЧува и примењује подешавања и оставља прозор "
            L"отвореним.\r\n\r\nГрешке при активирању не бришу сачувани избор.\r\n\r\nИзабрана картица и "
            L"стање прозора чувају се у изабраном складишту. Точкић миша изнад заглавља картица која не стају"
            L" помера заглавља без промене изабране картице.\r\n\r\nПРОЗОРИ\r\nAlt+Tab у стилу Windows-а "
            L"10:\r\nНезависни Alt+Tab пребацивач с прегледима прозора. Искључивање враћа претходни "
            L"пребацивач.\r\n\r\nОштри углови прозора:\r\nМења заобљене углове прозора у оштре.\r\n\r\nИЗГЛЕД"
            L" ПРОЗОРА\r\n1. Системски\r\n2. Насловне траке без теме\r\n3. Заглавља Windows Basic\r\n4. "
            L"Заглавља Windows Standard\r\n5. Заглавља Windows Classic\r\n\r\n„Системски“ враћа системски "
            L"оквир. „Заглавља Windows Basic“, „Заглавља Windows Standard“ и „Заглавља Windows Classic“ "
            L"мењају само насловне траке и оквире, а не унутрашње контроле прозора.\r\n\r\nНасловне траке без"
            L" теме:\r\nМења само насловне траке и оквире прозора. Унутрашње контроле остају "
            L"непромењене.\r\n\r\nПрозори фасцикли Explorera остају изузети.\r\n\r\nТРАКА "
            L"ЗАДАТАКА\r\nКомпактна трака задатака:\r\nСмањује траку задатака у Windows-у 11. Искључивање или"
            L" излазак враћа изворни распоред.\r\n\r\nКористи ретро контролу јачине звука:\r\nОзначено: "
            L"изворна контрола јачине звука из Windows-а 7. Неозначено: контрола из Windows-а 10. Захтева "
            L"компактну траку задатака.\r\n\r\nАнимирај стрелицу скривених икона:\r\nИскључивање оставља "
            L"стрелицу скривених икона непомичном.\r\n\r\nПри првој употреби можда ће бити потребно преузети "
            L"датотеке с интернета. Након ручног покретања приказују се напредак преузимања и процењено "
            L"преостало време. Прозор остаје скривен при аутоматском покретању уз Windows.\r\n\r\nМЕНИ "
            L"СТАРТ\r\nКомпактни мени Старт:\r\nПриказује изворни мени Старт система Windows 10 независно од "
            L"траке задатака. Искључивање или излазак враћа претходни режим. Захтева Windows 11 "
            L"x64.\r\n\r\nИскључи глатко померање:\r\nУ компактном менију Старт опција „Искључи глатко "
            L"померање“ искључује глатко померање точкићем миша; оставите је неозначену за изворно "
            L"померање.\r\n\r\nУвек приказуј траке за померање:\r\nПодразумевано укључено. Потребне траке за "
            L"померање у компактном Старту остају видљиве без преласка показивачем. Искључите за примену "
            L"поставке Windows-а. Примена промене поново учитава Старт.\r\n\r\nУвек понуди отварање локације "
            L"датотеке:\r\nДодаје у мени апликације наредбу за отварање локације њене датотеке.\r\n\r\nИкона "
            L"Подешавања:\r\nПодразумевано укључено. Приказује изворно дугме Подешавања у левој колони "
            L"компактног Старта. Отвара иста подешавања Windows-а као Win+I.\r\n\r\nИСТРАЖИВАЧ\r\nИмерзивни "
            L"контекстни менији Windows-а 10:\r\nКористи контекстне меније у стилу Windows-а 10 за датотеке и"
            L" фасцикле.\r\n\r\nСакриј датотеке и фасцикле чији назив почиње тачком:\r\nНазиви који почињу "
            L"тачком (нпр. .git) пријављују се као скривени у списковима директоријума. Атрибути на диску "
            L"остају непромењени. Избор се чува и почетно је укључен. Након промене освежите фасциклу; приказ"
            L" скривених датотека и даље открива ове ставке.\r\n\r\nСакриј наслов и икону "
            L"Explorera:\r\nСкрива наслов и икону у насловним тракама прозора фасцикли "
            L"Explorera.\r\n\r\nОПШТЕ\r\nЈезик програма:\r\nИзаберите језик у подешавањима; избор се чува за "
            L"следеће покретање. Први пут користи се језик Windows интерфејса или амерички енглески. Уграђена"
            L" помоћ ради без интернета.\r\n\r\nЧувај подешавања у XML формату:\r\nКада је ова опција "
            L"укључена, подешавања и положаји прозора чувају се у %AppData%\\FortSoft\\Pilox\\settings.xml. У"
            L" супротном се чувају у регистру Windows-а.\r\n\r\nПокрени уз Windows:\r\nАутоматски покреће "
            L"Pilox после пријаве у Windows. Након премештања програма у другу фасциклу поново укључите "
            L"аутоматско покретање.\r\n\r\nУпозори на несачуване измене:\r\nПри затварању подешавања са "
            L"несачуваним променама поставља се питање о чувању. Ово упозорење је подразумевано укључено и "
            L"може се искључити на картици Опште.\r\n\r\nУвези XML… / Извези XML…:\r\nИзвоз прво чува и "
            L"примењује тренутне опције, а затим чува њихову копију у изабрану XML датотеку. Увоз замењује "
            L"сачуване опције подешавањима из XML датотеке и одмах их примењује.\r\n\r\nПОМОЋ\r\nF1 — "
            L"Помоћ.\r\n\r\nУ Помоћи и О програму Ctrl+F отвара претрагу, F3 и Shift+F3 проналазе следеће и "
            L"претходно поклапање, а Ctrl+P отвара штампање. Затварање ових образаца не затвара "
            L"Pilox.\r\n\r\nПретражује текст у тренутном прозору Помоћ или О програму. Можете разликовати "
            L"велика и мала слова, тражити целе речи, ограничити подударање на почетак или крај реда, "
            L"користити регуларне изразе и претраживати уназад.\r\n\r\nПретрага памти до 30 израза и њихове "
            L"опције током тренутне сесије.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox је намењен за Windows 8, Windows "
            L"Server 2012 и новије. Неке функције захтевају Windows 11 x64. Опције које нису применљиве на "
            L"систем сиве су и недоступне."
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
            L"Вийти\r\n\r\nНАЛАШТУВАННЯ\r\nЗберегти:\r\nЗберігає й застосовує налаштування та закриває "
            L"вікно.\r\n\r\nСкасувати:\r\nВідкидає зміни, які ще не були "
            L"застосовані.\r\n\r\nЗастосувати:\r\nЗберігає й застосовує налаштування та залишає вікно "
            L"відкритим.\r\n\r\nПомилки активації не видаляють збережений вибір.\r\n\r\nВибрана вкладка та "
            L"стан вікон зберігаються у вибраному сховищі. Коліщатко над заголовками вкладок, які не "
            L"вміщуються, прокручує їх, не змінюючи вибраної вкладки.\r\n\r\nВІКНА\r\nAlt+Tab у стилі Windows"
            L" 10:\r\nНезалежний перемикач Alt+Tab із попереднім переглядом вікон. Вимкнення відновлює "
            L"попередній перемикач.\r\n\r\nПрямі кути вікон:\r\nЗамінює заокруглені кути вікон на "
            L"прямі.\r\n\r\nВИГЛЯД ВІКОН\r\n1. Системний\r\n2. Рядки заголовків без теми\r\n3. Заголовки "
            L"Windows Basic\r\n4. Заголовки Windows Standard\r\n5. Заголовки Windows "
            L"Classic\r\n\r\n«Системний» відновлює системну рамку. «Заголовки Windows Basic», «Заголовки "
            L"Windows Standard» і «Заголовки Windows Classic» змінюють лише заголовки й рамки, а не внутрішні"
            L" елементи керування вікнами.\r\n\r\nРядки заголовків без теми:\r\nЗмінює лише заголовки та "
            L"рамки вікон. Внутрішні елементи керування залишаються без змін.\r\n\r\nВікна папок Провідника "
            L"залишаються виключеними.\r\n\r\nПАНЕЛЬ ЗАВДАНЬ\r\nКомпактна панель завдань:\r\nРобить панель "
            L"завдань Windows 11 компактнішою. Вимкнення або вихід відновлює початкове "
            L"розташування.\r\n\r\nВикористовувати регулятор гучності в стилі ретро:\r\nПозначено: початковий"
            L" регулятор гучності Windows 7. Не позначено: регулятор Windows 10. Потребує компактної панелі "
            L"завдань.\r\n\r\nАнімувати стрілку прихованих піктограм:\r\nЯкщо вимкнути цю опцію, стрілка "
            L"прихованих піктограм залишається нерухомою.\r\n\r\nПід час першого використання може "
            L"знадобитися завантаження файлів з інтернету. Після ручного запуску показуються перебіг "
            L"завантаження та орієнтовний час, що залишився. При автоматичному запуску разом із Windows вікно"
            L" не показується.\r\n\r\nМЕНЮ «ПУСК»\r\nКомпактне меню Пуск:\r\nПоказує оригінальне меню Пуск "
            L"Windows 10 незалежно від панелі завдань. Вимкнення або вихід відновлює попередній режим. "
            L"Потрібна Windows 11 x64.\r\n\r\nВимкнути плавне прокручування:\r\nУ компактному меню Пуск "
            L"параметр «Вимкнути плавне прокручування» вимикає плавне прокручування коліщатком миші; залиште "
            L"його непозначеним для початкового прокручування.\r\n\r\nЗавжди показувати смуги "
            L"прокручування:\r\nТипово ввімкнено. Потрібні смуги прокручування в компактному меню Пуск "
            L"залишаються видимими без наведення вказівника. Вимкніть, щоб використовувати параметр Windows. "
            L"Застосування зміни перезавантажує меню Пуск.\r\n\r\nЗавжди пропонувати відкриття розташування "
            L"файлу:\r\nДодає до меню програми команду для відкриття розташування її файлу.\r\n\r\nПіктограма"
            L" Параметрів:\r\nТипово ввімкнено. Показує початкову кнопку Параметрів у лівому стовпці "
            L"компактного меню Пуск. Відкриває ті самі параметри Windows, що й "
            L"Win+I.\r\n\r\nПРОВІДНИК\r\nІмерсивні контекстні меню Windows 10:\r\nВикористовує контекстні "
            L"меню у стилі Windows 10 для файлів і папок.\r\n\r\nПриховувати файли й папки, назви яких "
            L"починаються з крапки:\r\nНазви, які починаються з крапки (наприклад .git), у списках "
            L"позначаються як приховані. Атрибути на диску не змінюються. Вибір зберігається і спочатку "
            L"ввімкнений. Після зміни оновіть папку; показ прихованих файлів і далі відкриває ці "
            L"елементи.\r\n\r\nПриховати заголовок і піктограму Провідника:\r\nПриховує заголовок і "
            L"піктограму в рядках заголовків вікон папок Провідника.\r\n\r\nЗАГАЛЬНІ\r\nМова "
            L"програми:\r\nВиберіть мову у налаштуваннях; вибір зберігається для наступного запуску. Спочатку"
            L" використовується мова інтерфейсу Windows або американська англійська. Вбудована довідка працює"
            L" без інтернету.\r\n\r\nЗберігати налаштування у форматі XML:\r\nЯкщо цей параметр увімкнено, "
            L"налаштування й положення вікон зберігаються у %AppData%\\FortSoft\\Pilox\\settings.xml. Інакше "
            L"вони зберігаються в реєстрі Windows.\r\n\r\nЗапускати разом із Windows:\r\nАвтоматично запускає"
            L" Pilox після входу до Windows. Після переміщення програми в іншу папку знову ввімкніть "
            L"автоматичний запуск.\r\n\r\nПопереджати про незбережені зміни:\r\nПід час закриття налаштувань "
            L"із незбереженими змінами пропонується зберегти їх. Попередження ввімкнено за замовчуванням; "
            L"його можна вимкнути на вкладці Загальні.\r\n\r\nІмпортувати XML… / Експортувати "
            L"XML…:\r\nЕкспорт спочатку зберігає й застосовує поточні параметри, а потім зберігає їхню копію "
            L"у вибраний файл XML. Імпорт замінює збережені параметри налаштуваннями з файлу XML й одразу їх "
            L"застосовує.\r\n\r\nДОВІДКА\r\nF1 — Довідка.\r\n\r\nУ Довідці та Про програму Ctrl+F відкриває "
            L"пошук, F3 і Shift+F3 знаходять наступний і попередній збіг, а Ctrl+P відкриває друк. Закриття "
            L"цих форм не закриває Pilox.\r\n\r\nШукає в тексті поточного вікна Довідки або Про програму. "
            L"Можна враховувати регістр літер, шукати цілі слова, обмежувати збіги початком чи кінцем рядка, "
            L"використовувати регулярні вирази та шукати назад.\r\n\r\nПошук запам’ятовує до 30 виразів і "
            L"їхніх параметрів протягом поточного сеансу.\r\n\r\nСУМІСНІСТЬ\r\nPilox призначено для Windows "
            L"8, Windows Server 2012 і новіших систем. Деякі функції потребують Windows 11 x64. Непридатні "
            L"для поточної системи параметри сірі та недоступні."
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
            L"Выход\r\n\r\nНАСТРОЙКИ\r\nСохранить:\r\nСохраняет и применяет настройки и закрывает "
            L"окно.\r\n\r\nОтмена:\r\nОтменяет ещё не применённые изменения.\r\n\r\nПрименить:\r\nСохраняет и"
            L" применяет настройки и оставляет окно открытым.\r\n\r\nОшибки активации не удаляют сохранённый "
            L"выбор.\r\n\r\nВыбранная вкладка и состояние окон сохраняются в выбранном хранилище. Колесо над "
            L"заголовками вкладок, которые не помещаются, прокручивает их, не меняя выбранную "
            L"вкладку.\r\n\r\nОКНА\r\nAlt+Tab в стиле Windows 10:\r\nНезависимый переключатель Alt+Tab с "
            L"предпросмотром окон. Выключение восстанавливает предыдущий переключатель.\r\n\r\nПрямые углы "
            L"окон:\r\nЗаменяет скруглённые углы окон прямыми.\r\n\r\nВИД ОКОН\r\n1. Системный\r\n2. "
            L"Заголовки без темы\r\n3. Заголовки Windows Basic\r\n4. Заголовки Windows Standard\r\n5. "
            L"Заголовки Windows Classic\r\n\r\n«Системный» восстанавливает системную рамку. «Заголовки "
            L"Windows Basic», «Заголовки Windows Standard» и «Заголовки Windows Classic» изменяют только "
            L"заголовки и рамки, но не внутренние элементы управления окнами.\r\n\r\nЗаголовки без "
            L"темы:\r\nМеняет только заголовки и рамки окон. Внутренние элементы управления остаются без "
            L"изменений.\r\n\r\nОкна папок Проводника остаются исключёнными.\r\n\r\nПАНЕЛЬ "
            L"ЗАДАЧ\r\nКомпактная панель задач:\r\nДелает панель задач Windows 11 компактнее. Отключение или "
            L"выход восстанавливает исходное расположение.\r\n\r\nИспользовать регулятор громкости в стиле "
            L"ретро:\r\nОтмечено: исходный регулятор громкости Windows 7. Не отмечено: регулятор Windows 10. "
            L"Требуется компактная панель задач.\r\n\r\nАнимировать стрелку скрытых значков:\r\nПри "
            L"отключении стрелка скрытых значков остаётся неподвижной.\r\n\r\nПри первом использовании может "
            L"потребоваться загрузка файлов из интернета. После ручного запуска показываются ход загрузки и "
            L"примерное оставшееся время. При автоматическом запуске вместе с Windows окно не "
            L"показывается.\r\n\r\nМЕНЮ «ПУСК»\r\nКомпактное меню Пуск:\r\nПоказывает исходное меню Пуск "
            L"Windows 10 независимо от панели задач. Отключение или выход восстанавливает предыдущий режим. "
            L"Требуется Windows 11 x64.\r\n\r\nОтключить плавную прокрутку:\r\nВ компактном меню Пуск "
            L"параметр «Отключить плавную прокрутку» отключает плавную прокрутку колёсиком мыши; оставьте его"
            L" неотмеченным для исходной прокрутки.\r\n\r\nВсегда показывать полосы прокрутки:\r\nВключено по"
            L" умолчанию. Нужные полосы прокрутки в компактном меню Пуск видны без наведения указателя. "
            L"Выключите, чтобы использовать настройку Windows. Применение изменения перезагружает меню "
            L"Пуск.\r\n\r\nВсегда предлагать открытие расположения файла:\r\nДобавляет в меню приложения "
            L"команду для открытия расположения его файла.\r\n\r\nЗначок Параметров:\r\nВключено по "
            L"умолчанию. Показывает исходную кнопку Параметров в левом столбце компактного меню Пуск. "
            L"Открывает те же параметры Windows, что и Win+I.\r\n\r\nПРОВОДНИК\r\nИммерсивные контекстные "
            L"меню Windows 10:\r\nИспользует контекстные меню в стиле Windows 10 для файлов и "
            L"папок.\r\n\r\nСкрывать файлы и папки, имена которых начинаются с точки:\r\nИмена, начинающиеся "
            L"с точки (например .git), в списках помечаются как скрытые. Атрибуты на диске не меняются. Выбор"
            L" сохраняется и изначально включен. После переключения обновите папку; показ скрытых файлов "
            L"по-прежнему открывает эти элементы.\r\n\r\nСкрыть заголовок и значок Проводника:\r\nСкрывает "
            L"заголовок и значок в строках заголовков окон папок Проводника.\r\n\r\nОБЩИЕ\r\nЯзык "
            L"программы:\r\nВыберите язык в настройках; выбор сохраняется для следующего запуска. Изначально "
            L"используется язык интерфейса Windows или американский английский. Встроенная справка работает "
            L"без интернета.\r\n\r\nСохранять настройки в формате XML:\r\nЕсли этот параметр включён, "
            L"настройки и положения окон сохраняются в %AppData%\\FortSoft\\Pilox\\settings.xml. В противном "
            L"случае они сохраняются в реестре Windows.\r\n\r\nЗапускать вместе с Windows:\r\nАвтоматически "
            L"запускает Pilox после входа в Windows. После переноса программы в другую папку снова включите "
            L"автоматический запуск.\r\n\r\nПредупреждать о несохранённых изменениях:\r\nПри закрытии "
            L"настроек с несохранёнными изменениями предлагается сохранить их. Предупреждение включено по "
            L"умолчанию; его можно отключить на вкладке Общие.\r\n\r\nИмпортировать XML… / Экспортировать "
            L"XML…:\r\nЭкспорт сначала сохраняет и применяет текущие параметры, а затем сохраняет их копию в "
            L"выбранный файл XML. Импорт заменяет сохранённые параметры настройками из файла XML и сразу их "
            L"применяет.\r\n\r\nСПРАВКА\r\nF1 — Справка.\r\n\r\nВ Справке и О программе Ctrl+F открывает "
            L"поиск, F3 и Shift+F3 находят следующее и предыдущее совпадение, а Ctrl+P открывает печать. "
            L"Закрытие этих форм не закрывает Pilox.\r\n\r\nИщет в тексте текущего окна Справки или О "
            L"программе. Можно учитывать регистр букв, искать целые слова, ограничивать совпадения началом "
            L"или концом строки, использовать регулярные выражения и искать назад.\r\n\r\nПоиск запоминает до"
            L" 30 выражений и их параметров в течение текущего сеанса.\r\n\r\nСОВМЕСТИМОСТЬ\r\nPilox "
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

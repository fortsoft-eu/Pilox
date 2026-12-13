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
 * Last modified for version 1.4.0.0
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Obsah webových stránek bez zaoblení a okrajů" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skrýt rušivé funkce a vyprázdnit úvodní stránku" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Nezavírat okno po zavření poslední karty" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofonu ve stylu Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaci se nepodařilo dokončit." },
        LocalizedText{ TXT_EXIT, L"Konec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Čeština" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"cs-CZ" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITÍ\r\nPilox běží v oznamovací oblasti. Pravým tlačítkem na jeho ikonu otevřete nabídku."
            L"\r\n\r\nNastavení · Nápověda · O programu · Konec\r\n\r\nNASTAVENÍ\r\nUložit\r\nUloží a použije"
            L" nastavení a zavře okno.\r\n\r\nZrušit\r\nZavře Nastavení. Pokud se zobrazí dotaz, můžete změny"
            L" uložit nebo zahodit.\r\n\r\nPoužít\r\nUloží a použije nastavení a ponechá okno otevřené.\r\n"
            L"\r\nKdyž se všechny karty nevejdou, posuňte jejich záhlaví kolečkem myši. Ctrl+Tab přepne na "
            L"další kartu; Ctrl+Shift+Tab přepne na předchozí kartu.\r\n\r\nOKNA\r\n"
            L"Alt+Tab ve stylu Windows 10\r\nAlt+Tab zobrazí náhledy oken při přepínání. Vypnutí obnoví "
            L"předchozí přepínač. Vyžaduje Windows 11 x64.\r\n\r\nOstré rohy oken\r\nZmění zaoblené rohy oken"
            L" na ostré.\r\n\r\nVzhled oken\r\n„Systémový“ obnoví systémový rám. Ostatní volby mění titulky a"
            L" rámy podporovaných oken. Okna složek Průzkumníka a konzolová okna si zachovají svůj vzhled."
            L"\r\n\r\nHLAVNÍ PANEL\r\nKompaktní hlavní panel\r\nZmenší hlavní panel Windows 11. Vypnutí nebo "
            L"ukončení obnoví původní rozložení. Vyžaduje Windows 11 x64.\r\n\r\nAnimovat šipku skrytých ikon"
            L"\r\nVypnutí ponechá šipku skrytých ikon bez animace.\r\n\r\nIkona mikrofonu ve stylu Windows 10"
            L"\r\nPři používání mikrofonu zobrazuje ikonu ve stylu Windows 10. Volba je ve výchozím stavu "
            L"zapnutá.\r\n\r\nPoužít retro ovladač hlasitosti\r\nZaškrtnuto: původní ovladač hlasitosti "
            L"Windows 7. Nezaškrtnuto: ovladač Windows 10. Vyžaduje kompaktní hlavní panel.\r\n\r\nPři prvním"
            L" použití může Pilox potřebovat připojení k "
            L"internetu.\r\n\r\nNABÍDKA START\r\nKompaktní nabídka Start\r\nZobrazí nabídku Start s "
            L"dlaždicemi ve stylu Windows 10. Funguje s oběma rozloženími hlavního panelu. Vypnutím volby "
            L"nebo ukončením Piloxu obnovíte původní nabídku Start. Vyžaduje Windows 11 x64.\r\n\r\nVypnout "
            L"plynulé posouvání\r\nKolečko myši posouvá nabídku po krocích, bez animace.\r\n\r\nVždy "
            L"zobrazovat posuvníky\r\nZobrazí posuvníky i bez najetí myší. Po vypnutí se použije nastavení "
            L"Windows.\r\n\r\nVždy nabízet otevření umístění souboru\r\nPřidá příkaz do nabídky po kliknutí "
            L"pravým tlačítkem na aplikaci, pokud Pilox dokáže najít její soubor nebo složku.\r\n\r\nIkona "
            L"Nastavení\r\nZobrazí tlačítko Nastavení Windows v levém sloupci nabídky Start. Otevírá stejné "
            L"nastavení jako Win+I.\r\n\r\nPRŮZKUMNÍK\r\nPohlcující kontextové menu Windows 10\r\nPoužije pro"
            L" soubory a složky kontextové nabídky ve stylu Windows 10. Vyžaduje Windows 11 x64.\r\n\r\nSkrýt"
            L" soubory a složky začínající tečkou\r\nSkryje v Průzkumníku položky s názvem začínajícím "
            L"tečkou, například .git. Po změně volby obnovte zobrazení složky. Položky uvidíte, když zapnete "
            L"zobrazení skrytých položek.\r\n\r\nSkrýt titulek a ikonu Průzkumníka\r\nSkryje titulek a ikonu "
            L"v záhlaví oken složek Průzkumníka.\r\n\r\nMICROSOFT EDGE\r\nTyto volby jsou ve výchozím stavu "
            L"zapnuté. Pilox za běhu udržuje vybrané nastavení prohlížeče.\r\n\r\nObsah webových stránek bez "
            L"zaoblení a okrajů\r\nOdstraní zaoblení webových stránek a vnitřní rámeček a upraví vzhled "
            L"karet a adresního řádku. Graficky náročné webové aplikace mohou být při této volbě "
            L"pomalejší.\r\n\r\nSkrýt rušivé funkce a vyprázdnit úvodní stránku\r\nNastaví prázdnou úvodní "
            L"stránku i nové karty. Skrývá Copilot, Rewards, nákupní doporučení a náhledy karet a potlačuje "
            L"propagační nabídky a automatické importy z jiných prohlížečů. Vypíná také běh na pozadí. Pro "
            L"prázdné nové karty Pilox zapíná vývojářský režim rozšíření. Ten zůstává zapnutý i po ukončení "
            L"Piloxu.\r\n\r\nNezavírat "
            L"okno po zavření "
            L"poslední karty\r\nPo zavření poslední webové karty ponechá běžné okno otevřené s novou kartou. "
            L"Vyžaduje Edge 159 nebo novější. Nevztahuje se na InPrivate ani okna hosta. Při zapnutých "
            L"prázdných nových kartách zůstane okno otevřené i po zavření náhradní karty. Osobní účet "
            L"Microsoft může bránit vynucení tohoto nastavení.\r\n\r\nPo změně "
            L"těchto voleb zavřete všechna okna Edge a prohlížeč znovu spusťte. Vypnutí volby nebo ukončení "
            L"Piloxu obnoví uložené nastavení prohlížeče.\r\n\r\n"
            L"OBECNÉ\r\nJazyk aplikace\r\nJazyk vyberete v "
            L"Nastavení. Změna se projeví hned po použití nastavení a zachová se při dalším spuštění. Poprvé "
            L"se použije jazyk rozhraní Windows, případně americká angličtina.\r\n\r\nNastavení ukládat do "
            L"XML\r\nUkládá nastavení Piloxu a polohy jeho oken do souboru XML.\r\n\r\nSpouštět s Windows\r\n"
            L"Spustí Pilox automaticky po přihlášení do Windows. Po přesunutí programu do jiné složky je "
            L"třeba automatické spouštění znovu zapnout.\r\n\r\nUpozornit na neuložené změny\r\nPři zavírání "
            L"nastavení s neuloženými změnami se zobrazí dotaz, zda změny uložit.\r\n\r\nImportovat XML… / "
            L"Exportovat XML…\r\nExport nejprve uloží a použije aktuální volby a poté uloží jejich kopii do "
            L"zvoleného souboru XML. Import nahradí uložené volby nastavením ze souboru XML a ihned je "
            L"použije.\r\n\r\nNÁPOVĚDA\r\nStisknutím F1 v Nastavení otevřete Nápovědu.\r\n\r\nV oknech "
            L"Nápověda a O programu otevře Ctrl+F hledání a Ctrl+P tisk. F3 najde další shodu, Shift+F3 "
            L"předchozí.\r\n\r\nText můžete vyhledávat v otevřeném okně Nápověda nebo O programu. Lze "
            L"rozlišovat velikost písmen, hledat celá slova, omezit shodu na začátek či konec řádku, použít "
            L"regulární výraz a hledat zpětně.\r\n\r\nKOMPATIBILITA\r\nPilox je určen pro Windows 8, Windows "
            L"Server 2012 a novější. Některé funkce vyžadují Windows 11 x64. Volby nepoužitelné v daném "
            L"systému jsou zašedlé a neaktivní."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Remove rounded corners and margins from web content" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Hide distractions and use a blank home page" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Keep the window open when the last tab closes" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10-style microphone icon" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (US)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-US" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Ctrl+Tab switches to "
            L"the next tab; Ctrl+Shift+Tab switches to the previous tab.\r\n\r\nWINDOWS\r\n"
            L"Alt+Tab in the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. "
            L"Disabling restores the previous switcher. Requires Windows 11 x64.\r\n\r\nSharp window corners"
            L"\r\nChanges rounded window corners to sharp corners.\r\n\r\nWindow appearance\r\nSystem default"
            L" restores the system frame. The other options change the title bars and frames of supported "
            L"windows. File Explorer folders and console windows keep their usual appearance.\r\n\r\nTASKBAR"
            L"\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. Disabling or exiting restores"
            L" the original layout. Requires Windows 11 x64.\r\n\r\nAnimate the hidden icons arrow\r\n"
            L"Disabling this leaves the hidden icons arrow stationary.\r\n\r\nWindows 10-style microphone "
            L"icon\r\nShows a Windows 10-style icon when the microphone is in use. This option is on by "
            L"default.\r\n\r\nUse the old-school volume control\r\nChecked: the original Windows 7 volume "
            L"control. Unchecked: the Windows 10 control. Requires the compact taskbar.\r\n\r\nPilox may need"
            L" an internet connection the first time you use the"
            L" compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start "
            L"menu with tiles. It works with either taskbar layout. Disabling it or exiting restores the "
            L"previous mode. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\nThe mouse wheel "
            L"scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nScrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting.\r\n\r\nAlways offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the native Settings "
            L"button in the left rail of Compact Start. It opens the same Windows Settings as Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10 immersive context menus\r\nUses Windows 10-style context menus for files"
            L" and folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\n"
            L"Hides items whose names start with a dot, such as .git, in File Explorer. Refresh the folder "
            L"after changing this setting. Turn on Show hidden items to see them.\r\n\r\nHide Explorer title "
            L"and icon\r\nHides the title and icon in the title bars of Explorer folder windows.\r\n\r\n"
            L"MICROSOFT EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings "
            L"applied while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves "
            L"rounded webpage corners and the inner frame, and adjusts tabs and the address bar. "
            L"Graphics-intensive web apps may run more slowly with this option.\r\n\r\nHide distractions and "
            L"use a blank home page\r\nUses blank startup pages and new tabs. Hides Copilot, Rewards, "
            L"shopping suggestions and tab previews, and suppresses promotional prompts and automatic "
            L"imports from other browsers. It also disables background running. Pilox enables extension "
            L"developer mode for blank new tabs. This mode remains enabled after Pilox exits.\r\n\r\nKeep "
            L"the window open when the last tab "
            L"closes\r\nClosing "
            L"the last webpage tab leaves a regular window open with a new tab. Requires Edge 159 or later. "
            L"This excludes InPrivate and guest windows. With blank new tabs enabled, closing the "
            L"replacement tab also keeps the window open. Personal Microsoft "
            L"accounts may prevent Edge from enforcing this setting.\r\n\r\nAfter changing these options, "
            L"close all Edge windows and reopen the browser. Disabling an option or exiting Pilox restores "
            L"the saved browser settings.\r\n\r\n"
            L"GENERAL\r\nApplication language\r\nChoose a language in Settings. It takes effect when you "
            L"apply your settings and is saved for future launches. The initial language follows the Windows "
            L"interface, falling back to US English.\r\n\r\nSave settings to XML\r\nSaves Pilox settings and "
            L"window positions to an XML file.\r\n\r\nStart with Windows\r\nStarts Pilox automatically when "
            L"you sign in to Windows. After moving the program to another folder, enable automatic startup "
            L"again.\r\n\r\nWarn about unsaved changes\r\nClosing Settings with unsaved changes asks whether "
            L"to save them.\r\n\r\nImport XML… / Export XML…\r\nExport first saves and applies the current "
            L"choices, then saves a copy to the selected XML file. Import replaces the saved choices with "
            L"settings from an XML file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to "
            L"open Help.\r\n\r\nIn Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for"
            L" the next match or Shift+F3 for the previous one.\r\n\r\nFind searches the text in the current "
            L"Help or About window. You can match case or whole words, limit matches to the beginning or end "
            L"of a line, use a regular expression, and search backward.\r\n\r\nCOMPATIBILITY\r\nPilox is "
            L"intended for Windows 8, Windows Server 2012 and later. Some features require Windows 11 x64. "
            L"Options that do not apply to the current system are grayed out and unavailable."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Remove rounded corners and margins from web content" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Hide distractions and use a blank home page" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Keep the window open when the last tab closes" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10-style microphone icon" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (UK)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-GB" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Ctrl+Tab switches to "
            L"the next tab; Ctrl+Shift+Tab switches to the previous tab.\r\n\r\nWINDOWS\r\n"
            L"Alt+Tab in the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. "
            L"Disabling restores the previous switcher. Requires Windows 11 x64.\r\n\r\nSharp window corners"
            L"\r\nChanges rounded window corners to sharp corners.\r\n\r\nWindow appearance\r\nSystem default"
            L" restores the system frame. The other options change the title bars and frames of supported "
            L"windows. File Explorer folders and console windows keep their usual appearance.\r\n\r\nTASKBAR"
            L"\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. Disabling or exiting restores"
            L" the original layout. Requires Windows 11 x64.\r\n\r\nAnimate the hidden icons arrow\r\n"
            L"Disabling this leaves the hidden icons arrow stationary.\r\n\r\nWindows 10-style microphone "
            L"icon\r\nShows a Windows 10-style icon when the microphone is in use. This option is on by "
            L"default.\r\n\r\nUse the old-school volume control\r\nChecked: the original Windows 7 volume "
            L"control. Unchecked: the Windows 10 control. Requires the compact taskbar.\r\n\r\nPilox may need"
            L" an internet connection the first time you use the"
            L" compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start "
            L"menu with tiles. It works with either taskbar layout. Disabling it or exiting restores the "
            L"previous mode. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\nThe mouse wheel "
            L"scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nScrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting.\r\n\r\nAlways offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the native Settings "
            L"button in the left rail of Compact Start. It opens the same Windows Settings as Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10 immersive context menus\r\nUses Windows 10-style context menus for files"
            L" and folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\n"
            L"Hides items whose names start with a dot, such as .git, in File Explorer. Refresh the folder "
            L"after changing this setting. Turn on Show hidden items to see them.\r\n\r\nHide Explorer title "
            L"and icon\r\nHides the title and icon in the title bars of Explorer folder windows.\r\n\r\n"
            L"MICROSOFT EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings "
            L"applied while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves "
            L"rounded webpage corners and the inner frame, and adjusts tabs and the address bar. "
            L"Graphics-intensive web apps may run more slowly with this option.\r\n\r\nHide distractions and "
            L"use a blank home page\r\nUses blank startup pages and new tabs. Hides Copilot, Rewards, "
            L"shopping suggestions and tab previews, and suppresses promotional prompts and automatic "
            L"imports from other browsers. It also disables background running. Pilox enables extension "
            L"developer mode for blank new tabs. This mode remains enabled after Pilox exits.\r\n\r\nKeep "
            L"the window open when the last tab "
            L"closes\r\nClosing "
            L"the last webpage tab leaves a regular window open with a new tab. Requires Edge 159 or later. "
            L"This excludes InPrivate and guest windows. With blank new tabs enabled, closing the "
            L"replacement tab also keeps the window open. Personal Microsoft "
            L"accounts may prevent Edge from enforcing this setting.\r\n\r\nAfter changing these options, "
            L"close all Edge windows and reopen the browser. Disabling an option or exiting Pilox restores "
            L"the saved browser settings.\r\n\r\n"
            L"GENERAL\r\nApplication language\r\nChoose a language in Settings. It takes effect when you "
            L"apply your settings and is saved for future launches. The initial language follows the Windows "
            L"interface, falling back to US English.\r\n\r\nSave settings to XML\r\nSaves Pilox settings and "
            L"window positions to an XML file.\r\n\r\nStart with Windows\r\nStarts Pilox automatically when "
            L"you sign in to Windows. After moving the program to another folder, enable automatic startup "
            L"again.\r\n\r\nWarn about unsaved changes\r\nClosing Settings with unsaved changes asks whether "
            L"to save them.\r\n\r\nImport XML… / Export XML…\r\nExport first saves and applies the current "
            L"choices, then saves a copy to the selected XML file. Import replaces the saved choices with "
            L"settings from an XML file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to "
            L"open Help.\r\n\r\nIn Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for"
            L" the next match or Shift+F3 for the previous one.\r\n\r\nFind searches the text in the current "
            L"Help or About window. You can match case or whole words, limit matches to the beginning or end "
            L"of a line, use a regular expression, and search backward.\r\n\r\nCOMPATIBILITY\r\nPilox is "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Remove rounded corners and margins from web content" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Hide distractions and use a blank home page" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Keep the window open when the last tab closes" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10-style microphone icon" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (Australia)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-AU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Ctrl+Tab switches to "
            L"the next tab; Ctrl+Shift+Tab switches to the previous tab.\r\n\r\nWINDOWS\r\n"
            L"Alt+Tab in the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. "
            L"Disabling restores the previous switcher. Requires Windows 11 x64.\r\n\r\nSharp window corners"
            L"\r\nChanges rounded window corners to sharp corners.\r\n\r\nWindow appearance\r\nSystem default"
            L" restores the system frame. The other options change the title bars and frames of supported "
            L"windows. File Explorer folders and console windows keep their usual appearance.\r\n\r\nTASKBAR"
            L"\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. Disabling or exiting restores"
            L" the original layout. Requires Windows 11 x64.\r\n\r\nAnimate the hidden icons arrow\r\n"
            L"Disabling this leaves the hidden icons arrow stationary.\r\n\r\nWindows 10-style microphone "
            L"icon\r\nShows a Windows 10-style icon when the microphone is in use. This option is on by "
            L"default.\r\n\r\nUse the old-school volume control\r\nChecked: the original Windows 7 volume "
            L"control. Unchecked: the Windows 10 control. Requires the compact taskbar.\r\n\r\nPilox may need"
            L" an internet connection the first time you use the"
            L" compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start "
            L"menu with tiles. It works with either taskbar layout. Disabling it or exiting restores the "
            L"previous mode. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\nThe mouse wheel "
            L"scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nScrollbars for scrollable "
            L"content stay visible in Compact Start without hovering. Turn this off to follow the Windows "
            L"setting.\r\n\r\nAlways offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the native Settings "
            L"button in the left rail of Compact Start. It opens the same Windows Settings as Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10 immersive context menus\r\nUses Windows 10-style context menus for files"
            L" and folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\n"
            L"Hides items whose names start with a dot, such as .git, in File Explorer. Refresh the folder "
            L"after changing this setting. Turn on Show hidden items to see them.\r\n\r\nHide Explorer title "
            L"and icon\r\nHides the title and icon in the title bars of Explorer folder windows.\r\n\r\n"
            L"MICROSOFT EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings "
            L"applied while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves "
            L"rounded webpage corners and the inner frame, and adjusts tabs and the address bar. "
            L"Graphics-intensive web apps may run more slowly with this option.\r\n\r\nHide distractions and "
            L"use a blank home page\r\nUses blank startup pages and new tabs. Hides Copilot, Rewards, "
            L"shopping suggestions and tab previews, and suppresses promotional prompts and automatic "
            L"imports from other browsers. It also disables background running. Pilox enables extension "
            L"developer mode for blank new tabs. This mode remains enabled after Pilox exits.\r\n\r\nKeep "
            L"the window open when the last tab "
            L"closes\r\nClosing "
            L"the last webpage tab leaves a regular window open with a new tab. Requires Edge 159 or later. "
            L"This excludes InPrivate and guest windows. With blank new tabs enabled, closing the "
            L"replacement tab also keeps the window open. Personal Microsoft "
            L"accounts may prevent Edge from enforcing this setting.\r\n\r\nAfter changing these options, "
            L"close all Edge windows and reopen the browser. Disabling an option or exiting Pilox restores "
            L"the saved browser settings.\r\n\r\n"
            L"GENERAL\r\nApplication language\r\nChoose a language in Settings. It takes effect when you "
            L"apply your settings and is saved for future launches. The initial language follows the Windows "
            L"interface, falling back to US English.\r\n\r\nSave settings to XML\r\nSaves Pilox settings and "
            L"window positions to an XML file.\r\n\r\nStart with Windows\r\nStarts Pilox automatically when "
            L"you sign in to Windows. After moving the program to another folder, enable automatic startup "
            L"again.\r\n\r\nWarn about unsaved changes\r\nClosing Settings with unsaved changes asks whether "
            L"to save them.\r\n\r\nImport XML… / Export XML…\r\nExport first saves and applies the current "
            L"choices, then saves a copy to the selected XML file. Import replaces the saved choices with "
            L"settings from an XML file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to "
            L"open Help.\r\n\r\nIn Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for"
            L" the next match or Shift+F3 for the previous one.\r\n\r\nFind searches the text in the current "
            L"Help or About window. You can match case or whole words, limit matches to the beginning or end "
            L"of a line, use a regular expression, and search backward.\r\n\r\nCOMPATIBILITY\r\nPilox is "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Webinhalte ohne abgerundete Ecken und Ränder" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ablenkungen ausblenden und leere Startseite verwenden" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Fenster beim Schließen des letzten Tabs offen lassen" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Mikrofonsymbol im Stil von Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Der Vorgang konnte nicht abgeschlossen werden." },
        LocalizedText{ TXT_EXIT, L"Beenden" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Deutsch" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"de-DE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"VERWENDUNG\r\nPilox läuft im Infobereich. Ein Rechtsklick auf das Symbol öffnet das Menü.\r\n"
            L"\r\nEinstellungen · Hilfe · Info · Beenden\r\n\r\nEINSTELLUNGEN\r\nSpeichern\r\nSpeichert und "
            L"übernimmt die Einstellungen und schließt das Fenster.\r\n\r\nAbbrechen\r\nSchließt die "
            L"Einstellungen. Bei einer Rückfrage können Sie die Änderungen speichern oder verwerfen.\r\n\r\n"
            L"Übernehmen\r\nSpeichert und übernimmt die Einstellungen und lässt das Fenster geöffnet.\r\n\r\n"
            L"Wenn nicht alle Registerkarten Platz haben, blättern Sie mit dem Mausrad durch die Reiter. "
            L"Strg+Tab wechselt zum nächsten Tab; Strg+Umschalt+Tab wechselt zum vorherigen Tab.\r\n"
            L"\r\nFENSTER\r\nAlt+Tab im Stil von Windows 10\r\nMit Alt+Tab wechseln Sie zwischen Fenstern mit"
            L" Vorschau. Ausschalten stellt den vorherigen Fensterwechsler wieder her. Erfordert Windows 11 "
            L"x64.\r\n\r\nEckige Fenster\r\nErsetzt abgerundete Fensterecken durch eckige.\r\n\r\n"
            L"Fensterdarstellung\r\n„Systemstandard“ stellt den Systemrahmen wieder her. Die übrigen Optionen"
            L" ändern Titelleisten und Rahmen unterstützter Fenster. Ordnerfenster im Explorer und "
            L"Konsolenfenster behalten ihr gewohntes Aussehen.\r\n\r\nTASKLEISTE\r\nKompakte Taskleiste\r\n"
            L"Macht die Taskleiste von Windows 11 kompakter. Ausschalten oder Beenden stellt das "
            L"ursprüngliche Layout wieder her. Erfordert Windows 11 x64.\r\n\r\nPfeil für ausgeblendete "
            L"Symbole animieren\r\nOhne diese Option bleibt der Pfeil für ausgeblendete Symbole unbewegt.\r\n"
            L"\r\nMikrofonsymbol im Stil von Windows 10\r\nZeigt bei Verwendung des Mikrofons ein Symbol im "
            L"Stil von Windows 10. Die Option ist standardmäßig aktiviert.\r\n\r\nRetro-Lautstärkeregelung "
            L"verwenden\r\nAktiviert: ursprünglicher Lautstärkeregler von Windows 7. Deaktiviert: Regler von "
            L"Windows 10. Erfordert die kompakte Taskleiste.\r\n\r\nBei der "
            L"ersten Verwendung müssen gegebenenfalls benötigte Dateien aus dem Internet heruntergeladen "
            L"werden.\r\n\r\nSTARTMENÜ\r\nKompaktes Startmenü\r\nZeigt ein Startmenü mit Kacheln im Stil von "
            L"Windows 10. Es funktioniert mit beiden Taskleistenlayouts. Beim Ausschalten oder Beenden wird "
            L"der vorherige Modus wiederhergestellt. Erfordert Windows 11 x64.\r\n\r\nFlüssiges Scrollen "
            L"deaktivieren\r\nDas Mausrad scrollt schrittweise ohne Animation.\r\n\r\nBildlaufleisten immer "
            L"anzeigen\r\nDie Bildlaufleisten bleiben sichtbar, auch wenn der Mauszeiger woanders steht. "
            L"Ausgeschaltet gilt die Windows-Einstellung.\r\n\r\nDateispeicherort öffnen immer anbieten\r\n"
            L"Fügt den Befehl zum Kontextmenü einer App hinzu, wenn Pilox ihre Datei oder ihren Ordner finden"
            L" kann.\r\n\r\nEinstellungssymbol\r\nZeigt die ursprüngliche Schaltfläche Einstellungen in der "
            L"linken Leiste des kompakten Startmenüs. Sie öffnet dieselben Windows-Einstellungen wie Win+I."
            L"\r\n\r\nEXPLORER\r\nImmersive Windows-10-Kontextmenüs\r\nVerwendet Kontextmenüs im Stil von "
            L"Windows 10 für Dateien und Ordner. Erfordert Windows 11 x64.\r\n\r\nDateien und Ordner mit "
            L"führendem Punkt ausblenden\r\nBlendet im Explorer Einträge aus, deren Namen mit einem Punkt "
            L"beginnen, etwa .git. Aktualisieren Sie den Ordner nach einer Änderung. Blenden Sie "
            L"ausgeblendete Elemente ein, um sie zu sehen.\r\n\r\nExplorer-Titel und -Symbol ausblenden\r\n"
            L"Blendet Titel und Symbol in den Titelleisten der Explorer-Ordnerfenster aus.\r\n\r\nMICROSOFT "
            L"EDGE\r\nDiese Optionen sind standardmäßig aktiviert. Pilox hält die gewählten "
            L"Browsereinstellungen während seiner Ausführung aufrecht.\r\n\r\nWebinhalte ohne abgerundete "
            L"Ecken und Ränder\r\nEntfernt abgerundete Ecken und den inneren Rahmen von Webseiten und passt "
            L"Tabs und Adressleiste an. Grafikintensive Webanwendungen können mit dieser Option langsamer "
            L"laufen.\r\n\r\nAblenkungen ausblenden und leere Startseite verwenden\r\nVerwendet leere "
            L"Startseiten und neue Tabs. Blendet Copilot, Rewards, Einkaufsempfehlungen und Tabvorschauen "
            L"aus und unterdrückt Werbehinweise und automatische Importe aus anderen Browsern. Auch die "
            L"Ausführung im Hintergrund wird deaktiviert. Für leere neue Tabs aktiviert Pilox den "
            L"Entwicklermodus für Erweiterungen. Dieser bleibt nach dem Beenden von Pilox aktiviert.\r\n\r\n"
            L"Fenster beim Schließen des letzten Tabs offen lassen\r\nNach dem Schließen des letzten "
            L"Webseiten-Tabs bleibt ein normales Fenster mit einem neuen Tab offen. Erfordert Edge 159 oder "
            L"neuer. Gilt nicht für InPrivate oder Gastfenster. Bei aktivierten leeren neuen Tabs bleibt das "
            L"Fenster auch beim Schließen des Ersatztabs offen. Persönliche Microsoft-Konten können die "
            L"Durchsetzung dieser Einstellung "
            L"verhindern.\r\n\r\nSchließen Sie nach Änderungen alle Edge-Fenster und starten Sie den Browser "
            L"erneut. Das Deaktivieren einer Option oder Beenden von Pilox stellt die gespeicherten "
            L"Browsereinstellungen wieder her.\r\n\r\nALLGEMEIN"
            L"\r\nAnwendungssprache\r\nWählen Sie die Sprache in den Einstellungen. Sie wird beim Anwenden "
            L"sofort übernommen und für spätere Starts gespeichert. Anfangs gilt die Sprache der "
            L"Windows-Oberfläche, ersatzweise US-Englisch.\r\n\r\nEinstellungen in XML speichern\r\nSpeichert"
            L" die Pilox-Einstellungen und Fensterpositionen in einer XML-Datei.\r\n\r\nMit Windows starten"
            L"\r\nStartet Pilox automatisch bei der Anmeldung bei Windows. Aktivieren Sie den automatischen "
            L"Start erneut, wenn Sie das Programm in einen anderen Ordner verschieben.\r\n\r\nVor "
            L"ungespeicherten Änderungen warnen\r\nBeim Schließen der Einstellungen mit ungespeicherten "
            L"Änderungen wird gefragt, ob sie gespeichert werden sollen.\r\n\r\nXML importieren… / XML "
            L"exportieren…\r\nDer Export speichert und übernimmt zunächst die aktuelle Auswahl und sichert "
            L"dann eine Kopie in der gewählten XML-Datei. Der Import ersetzt die gespeicherte Auswahl durch "
            L"Einstellungen aus einer XML-Datei und übernimmt sie sofort.\r\n\r\nHILFE\r\nDrücken Sie in den "
            L"Einstellungen F1, um die Hilfe zu öffnen.\r\n\r\nIn Hilfe und Info öffnet Strg+F die Suche, F3 "
            L"und Umschalt+F3 suchen den nächsten und vorherigen Treffer, Strg+P öffnet den Druckdialog. Beim"
            L" Schließen dieser Fenster läuft Pilox weiter.\r\n\r\nDurchsucht den Text im aktuellen Hilfe- "
            L"oder Infofenster. Sie können Groß-/Kleinschreibung oder ganze Wörter beachten, Treffer auf "
            L"Zeilenanfang oder -ende beschränken, reguläre Ausdrücke verwenden und rückwärts suchen.\r\n\r\n"
            L"KOMPATIBILITÄT\r\nPilox ist für Windows 8, Windows Server 2012 und neuer vorgesehen. Einige "
            L"Funktionen erfordern Windows 11 x64. Auf dem jeweiligen System nicht anwendbare Optionen sind "
            L"ausgegraut und nicht verfügbar."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Contenu web sans coins arrondis ni marges" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Masquer les distractions et utiliser une page d’accueil vide" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Garder la fenêtre ouverte après le dernier onglet" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Icône de microphone de style Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"L’opération n’a pas pu être terminée." },
        LocalizedText{ TXT_EXIT, L"Quitter" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Français" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"fr-FR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILISATION\r\nPilox s’exécute dans la zone de notification. Un clic droit sur son icône ouvre "
            L"le menu.\r\n\r\nParamètres · Aide · À propos · Quitter\r\n\r\nPARAMÈTRES\r\nEnregistrer\r\n"
            L"Enregistre et applique les paramètres, puis ferme la fenêtre.\r\n\r\nAnnuler\r\nFerme les "
            L"paramètres. Si une confirmation s’affiche, choisissez d’enregistrer ou d’abandonner les "
            L"modifications.\r\n\r\nAppliquer\r\nEnregistre et applique les paramètres sans fermer la "
            L"fenêtre.\r\n\r\nLa molette sur les en-têtes d’onglets qui débordent les fait défiler sans "
            L"changer l’onglet sélectionné. Ctrl+Tab passe à l’onglet suivant ; Ctrl+Maj+Tab passe à "
            L"l’onglet précédent.\r\n\r\nFENÊTRES\r\nAlt+Tab dans le style de Windows 10\r\nAlt+Tab"
            L" permet de passer d’une fenêtre à l’autre avec des aperçus. La désactivation rétablit le "
            L"sélecteur précédent. Nécessite Windows 11 x64.\r\n\r\nCoins de fenêtre carrés\r\nRemplace les "
            L"coins arrondis des fenêtres par des coins carrés.\r\n\r\nApparence des fenêtres\r\n« Système » "
            L"rétablit le cadre du système. Les autres options modifient les barres de titre et les cadres "
            L"des fenêtres prises en charge. Les fenêtres de dossiers de l’Explorateur et les consoles "
            L"gardent leur apparence habituelle.\r\n\r\nBARRE DES TÂCHES\r\nBarre des tâches compacte\r\nRend"
            L" la barre des tâches de Windows 11 plus compacte. La désactivation ou la fermeture rétablit la "
            L"disposition initiale. Nécessite Windows 11 x64.\r\n\r\nAnimer la flèche des icônes masquées\r\n"
            L"La désactivation laisse immobile la flèche des icônes masquées.\r\n\r\nIcône de microphone de "
            L"style Windows 10\r\nAffiche une icône de style Windows 10 lorsque le microphone est utilisé. "
            L"Cette option est activée par défaut.\r\n\r\nUtiliser le réglage de volume rétro\r\nCoché : "
            L"contrôle du volume d’origine de Windows 7. Décoché : contrôle de Windows 10. Nécessite la barre"
            L" des tâches compacte.\r\n\r\nLors de la première utilisation, des "
            L"fichiers nécessaires peuvent devoir être téléchargés depuis Internet.\r\n\r\nMENU DÉMARRER\r\n"
            L"Menu Démarrer compact\r\nAffiche un menu Démarrer à vignettes dans le style de Windows 10. Il "
            L"fonctionne avec les deux dispositions de la barre des tâches. La désactivation ou la fermeture "
            L"restaure le mode précédent. Nécessite Windows 11 x64.\r\n\r\nDésactiver le défilement fluide"
            L"\r\nLa molette fait défiler le menu par étapes, sans animation.\r\n\r\nToujours afficher les "
            L"barres de défilement\r\nDans le menu Démarrer compact, les barres de défilement nécessaires "
            L"restent visibles sans survol. Désactivez cette option pour suivre le réglage de Windows.\r\n"
            L"\r\nToujours proposer l’ouverture de l’emplacement du fichier\r\nAjoute la commande au menu "
            L"contextuel d’une application si Pilox peut trouver son fichier ou son dossier.\r\n\r\nIcône "
            L"Paramètres\r\nAffiche le bouton Paramètres d’origine dans la colonne gauche du menu Démarrer "
            L"compact. Il ouvre les mêmes paramètres Windows que Win+I.\r\n\r\nEXPLORATEUR\r\nMenus "
            L"contextuels immersifs de Windows 10\r\nUtilise des menus contextuels de style Windows 10 pour "
            L"les fichiers et les dossiers. Nécessite Windows 11 x64.\r\n\r\nMasquer les fichiers et dossiers"
            L" commençant par un point\r\nMasque dans l’Explorateur les éléments dont le nom commence par un "
            L"point, comme .git. Actualisez le dossier après avoir changé ce réglage. Affichez les éléments "
            L"masqués pour les retrouver.\r\n\r\nMasquer le titre et l’icône de l’Explorateur\r\nMasque le "
            L"titre et l’icône dans les barres de titre des fenêtres de dossiers de l’Explorateur.\r\n\r\n"
            L"MICROSOFT EDGE\r\nCes options sont activées par défaut. Pilox maintient les réglages choisis "
            L"du navigateur pendant son fonctionnement.\r\n\r\nContenu web sans coins arrondis ni marges\r\n"
            L"Supprime les coins arrondis et le cadre intérieur des pages web et ajuste les onglets et la "
            L"barre d’adresse. Les applications web graphiques exigeantes peuvent être plus lentes avec "
            L"cette option.\r\n\r\nMasquer les distractions et utiliser une page d’accueil vide\r\nUtilise "
            L"des pages de démarrage et de nouveaux onglets vides. Masque Copilot, Rewards, les conseils "
            L"d’achat et les aperçus d’onglets, et bloque les offres promotionnelles et les imports "
            L"automatiques depuis d’autres navigateurs. Il désactive aussi l’exécution en arrière-plan. "
            L"Pilox active le mode développeur des extensions pour les nouveaux onglets vides. Ce mode reste "
            L"activé après la fermeture de Pilox.\r\n\r\nGarder la "
            L"fenêtre ouverte après le dernier "
            L"onglet\r\nFermer le dernier onglet web laisse une fenêtre normale ouverte avec un nouvel "
            L"onglet. Nécessite Edge 159 ou ultérieur. Ne concerne pas InPrivate ni les fenêtres invitées. "
            L"Si les nouveaux onglets vides sont activés, fermer l’onglet de remplacement laisse aussi la "
            L"fenêtre ouverte. Un compte Microsoft personnel peut empêcher "
            L"l’application de ce réglage.\r\n\r\nAprès une modification, fermez toutes les fenêtres Edge et "
            L"relancez le navigateur. Désactiver une option ou quitter Pilox rétablit les réglages "
            L"enregistrés du navigateur.\r\n\r\n"
            L"GÉNÉRAL\r\nLangue de l’application\r\nChoisissez la langue dans les paramètres. Elle change dès"
            L" que vous appliquez les paramètres et le choix est conservé. La langue initiale suit "
            L"l’interface Windows, avec l’anglais américain en secours.\r\n\r\nEnregistrer les paramètres au "
            L"format XML\r\nEnregistre les paramètres de Pilox et la position de ses fenêtres dans un fichier"
            L" XML.\r\n\r\nDémarrer avec Windows\r\nLance Pilox automatiquement à l’ouverture de session "
            L"Windows. Après avoir déplacé le programme dans un autre dossier, réactivez le démarrage "
            L"automatique.\r\n\r\nAvertir en cas de modifications non enregistrées\r\nLa fermeture des "
            L"paramètres avec des modifications non enregistrées demande de les enregistrer.\r\n\r\nImporter "
            L"XML… / Exporter XML…\r\nL’exportation enregistre et applique d’abord les choix actuels, puis en"
            L" sauvegarde une copie dans le fichier XML choisi. L’importation remplace les choix enregistrés "
            L"par les paramètres d’un fichier XML et les applique immédiatement.\r\n\r\nAIDE\r\nDans les "
            L"paramètres, appuyez sur F1 pour ouvrir l’aide.\r\n\r\nDans Aide et À propos, Ctrl+F ouvre la "
            L"recherche, F3 et Maj+F3 recherchent les occurrences suivante et précédente, et Ctrl+P ouvre "
            L"l’impression. Fermer ces fenêtres laisse Pilox en cours d’exécution.\r\n\r\nRecherche dans le "
            L"texte de la fenêtre Aide ou À propos active. Vous pouvez respecter la casse, rechercher des "
            L"mots entiers, limiter les résultats au début ou à la fin d’une ligne, utiliser une expression "
            L"régulière et rechercher vers l’arrière.\r\n\r\nCOMPATIBILITÉ\r\nPilox est conçu pour Windows 8,"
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Contenido web sin esquinas redondeadas ni márgenes" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ocultar distracciones y usar una página de inicio vacía" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Mantener la ventana abierta al cerrar la última pestaña" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Icono del micrófono al estilo de Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"No se pudo completar la operación." },
        LocalizedText{ TXT_EXIT, L"Salir" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Español" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"es-ES" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox se ejecuta en el área de notificación. Haga clic con el botón derecho en su icono "
            L"para abrir el menú.\r\n\r\nConfiguración · Ayuda · Acerca de · Salir\r\n\r\nCONFIGURACIÓN\r\n"
            L"Guardar\r\nGuarda y aplica la configuración y cierra la ventana.\r\n\r\nCancelar\r\nCierra "
            L"Configuración. Si se solicita confirmación, elija si desea guardar los cambios pendientes.\r\n"
            L"\r\nAplicar\r\nGuarda y aplica la configuración y mantiene la ventana abierta.\r\n\r\nLa rueda "
            L"sobre los encabezados de pestañas desbordados los desplaza sin cambiar la pestaña "
            L"seleccionada. Ctrl+Tab cambia a la pestaña siguiente; Ctrl+Mayús+Tab cambia a la pestaña "
            L"anterior."
            L"\r\n\r\nVENTANAS\r\nAlt+Tab al estilo de Windows 10\r\nPulsa Alt+Tab para cambiar de ventana "
            L"con vistas previas. Al desactivarlo se restaura el selector anterior. Requiere Windows 11 x64."
            L"\r\n\r\nEsquinas de ventana cuadradas\r\nCambia las esquinas redondeadas de las ventanas por "
            L"esquinas cuadradas.\r\n\r\nApariencia de las ventanas\r\n«Sistema» restaura el marco del "
            L"sistema. Las demás opciones cambian las barras de título y los marcos de las ventanas "
            L"compatibles. Las ventanas de carpetas del Explorador y las consolas conservan su aspecto "
            L"habitual.\r\n\r\nBARRA DE TAREAS\r\nBarra de tareas compacta\r\nHace más compacta la barra de "
            L"tareas de Windows 11. Al desactivar o salir se restaura la distribución original. Requiere "
            L"Windows 11 x64.\r\n\r\nAnimar la flecha de iconos ocultos\r\nAl desactivarla, la flecha de "
            L"iconos ocultos permanece inmóvil.\r\n\r\nIcono del micrófono al estilo de Windows 10\r\nMuestra"
            L" un icono al estilo de Windows 10 cuando se usa el micrófono. La opción está activada de forma "
            L"predeterminada.\r\n\r\nUsar el control de volumen retro\r\nMarcado: control de volumen original"
            L" de Windows 7. Desmarcado: control de Windows 10. Requiere la barra de tareas compacta.\r\n\r\n"
            L"En el primer uso puede ser necesario descargar archivos de Internet.\r\n\r\n"
            L"MENÚ INICIO\r\nMenú Inicio compacto\r\nMuestra un menú Inicio con mosaicos al estilo de Windows"
            L" 10. Funciona con ambos diseños de la barra de tareas. Al desactivarlo o salir se restaura el "
            L"modo anterior. Requiere Windows 11 x64.\r\n\r\nDesactivar el desplazamiento suave\r\nLa rueda "
            L"del ratón desplaza el menú por pasos, sin animación.\r\n\r\nMostrar siempre las barras de "
            L"desplazamiento\r\nEn Inicio compacto, las barras necesarias permanecen visibles sin pasar el "
            L"puntero. Desactívelo para seguir el ajuste de Windows.\r\n\r\nOfrecer siempre abrir la "
            L"ubicación del archivo\r\nAñade el comando al menú contextual de una aplicación si Pilox puede "
            L"localizar su archivo o carpeta.\r\n\r\nIcono de Configuración\r\nMuestra el botón original de "
            L"Configuración en la columna izquierda de Inicio compacto. Abre la misma Configuración de "
            L"Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenús contextuales inmersivos de Windows 10\r\nUsa "
            L"menús contextuales al estilo de Windows 10 para archivos y carpetas. Requiere Windows 11 x64."
            L"\r\n\r\nOcultar archivos y carpetas que empiezan por un punto\r\nOculta en el Explorador los "
            L"elementos cuyo nombre empieza por un punto, como .git. Actualiza la carpeta después de cambiar "
            L"este ajuste. Activa la opción de mostrar elementos ocultos para verlos.\r\n\r\nOcultar título e"
            L" icono del Explorador\r\nOculta el título y el icono en las barras de título de las ventanas de"
            L" carpetas del Explorador.\r\n\r\nMICROSOFT EDGE\r\nEstas opciones están activadas de forma "
            L"predeterminada. Pilox mantiene los ajustes elegidos del navegador mientras está en "
            L"ejecución.\r\n\r\nContenido web sin esquinas redondeadas ni márgenes\r\nElimina las esquinas "
            L"redondeadas y el marco interior de las páginas web y ajusta las pestañas y la barra de "
            L"direcciones. Las aplicaciones web con gráficos exigentes pueden funcionar más despacio.\r\n\r\n"
            L"Ocultar distracciones y usar una página de inicio vacía\r\nUsa páginas de inicio y pestañas "
            L"nuevas vacías. Oculta Copilot, Rewards, las sugerencias de compra y las vistas previas de "
            L"pestañas, y suprime los avisos promocionales y las importaciones automáticas desde otros "
            L"navegadores. También desactiva la ejecución en segundo plano. Pilox activa el modo de "
            L"desarrollador de extensiones para las pestañas nuevas en blanco. Este modo sigue activo al "
            L"salir de Pilox.\r\n\r\nMantener la ventana abierta al cerrar "
            L"la última pestaña\r\nAl cerrar la "
            L"última pestaña web, la ventana normal permanece abierta con una pestaña nueva. Requiere Edge "
            L"159 o posterior. No se aplica a InPrivate ni a ventanas de invitado. Si se activan las "
            L"pestañas nuevas en blanco, cerrar la pestaña de reemplazo también mantiene la ventana abierta. "
            L"Las cuentas personales de Microsoft pueden impedir que se imponga este "
            L"ajuste.\r\n\r\nTras cambiar estas opciones, cierre todas las ventanas de Edge y vuelva a abrir "
            L"el navegador. Desactivar una opción o salir de Pilox restaura los ajustes guardados del "
            L"navegador.\r\n\r\nGENERAL\r\nIdioma de la aplicación\r\nSeleccione el idioma en "
            L"Configuración. El cambio surte efecto al aplicar los ajustes y se guarda para los próximos "
            L"inicios. Inicialmente se usa el idioma de la interfaz de Windows o, si no es compatible, el "
            L"inglés de Estados Unidos.\r\n\r\nGuardar la configuración en XML\r\nGuarda la configuración de "
            L"Pilox y la posición de sus ventanas en un archivo XML.\r\n\r\nIniciar con Windows\r\nInicia "
            L"Pilox automáticamente al iniciar sesión en Windows. Tras mover el programa a otra carpeta, "
            L"vuelva a activar el inicio automático.\r\n\r\nAdvertir de cambios sin guardar\r\nAl cerrar "
            L"Configuración con cambios sin guardar se pregunta si desea guardarlos.\r\n\r\nImportar XML… / "
            L"Exportar XML…\r\nLa exportación primero guarda y aplica las opciones actuales y después guarda "
            L"una copia en el archivo XML elegido. La importación sustituye las opciones guardadas por la "
            L"configuración de un archivo XML y la aplica de inmediato.\r\n\r\nAYUDA\r\nPulsa F1 en "
            L"Configuración para abrir la ayuda.\r\n\r\nEn Ayuda y Acerca de, Ctrl+F abre la búsqueda, F3 y "
            L"Mayús+F3 buscan la coincidencia siguiente y anterior, y Ctrl+P abre la impresión. Cerrar estos "
            L"formularios no cierra Pilox.\r\n\r\nBusca en el texto de la ventana actual de Ayuda o Acerca "
            L"de. Puede distinguir mayúsculas y minúsculas, buscar palabras completas, limitar las "
            L"coincidencias al principio o final de una línea, usar expresiones regulares y buscar hacia "
            L"atrás.\r\n\r\nCOMPATIBILIDAD\r\nPilox está diseñado para Windows 8, Windows Server 2012 y "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Contenuto web senza angoli arrotondati e margini" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Nascondi le distrazioni e usa una pagina iniziale vuota" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Mantieni la finestra aperta dopo l’ultima scheda" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Icona del microfono in stile Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Impossibile completare l’operazione." },
        LocalizedText{ TXT_EXIT, L"Esci" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Italiano" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"it-IT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox viene eseguito nell’area di notifica. Fare clic con il pulsante destro sulla sua "
            L"icona per aprire il menu.\r\n\r\nImpostazioni · Guida · Informazioni · Esci\r\n\r\nIMPOSTAZIONI"
            L"\r\nSalva\r\nSalva e applica le impostazioni e chiude la finestra.\r\n\r\nAnnulla\r\nChiude le "
            L"impostazioni. Se viene chiesta una conferma, scegliere se salvare le modifiche in sospeso.\r\n"
            L"\r\nApplica\r\nSalva e applica le impostazioni e lascia aperta la finestra.\r\n\r\nLa "
            L"rotellina sulle intestazioni delle schede che non rientrano le scorre senza cambiare la scheda "
            L"selezionata. Ctrl+Tab passa alla scheda successiva; Ctrl+Maiusc+Tab passa alla scheda "
            L"precedente.\r\n\r\nFINESTRE\r\nAlt+Tab nello stile di Windows 10\r\nPremi Alt+Tab per passare "
            L"da una finestra all’altra con le anteprime. Disattivandolo si ripristina il selettore "
            L"precedente. Richiede Windows 11 x64.\r\n\r\nAngoli delle finestre squadrati\r\nSostituisce gli "
            L"angoli arrotondati delle finestre con angoli squadrati.\r\n\r\nAspetto delle finestre\r\n"
            L"«Sistema» ripristina la cornice di sistema. Le altre opzioni modificano le barre del titolo e i"
            L" bordi delle finestre supportate. Le cartelle di Esplora file e le finestre della console "
            L"mantengono il loro aspetto abituale.\r\n\r\nBARRA DELLE APPLICAZIONI\r\nBarra delle "
            L"applicazioni compatta\r\nRende più compatta la barra delle applicazioni di Windows 11. La "
            L"disattivazione o la chiusura ripristina la disposizione originale. Richiede Windows 11 x64.\r\n"
            L"\r\nAnima la freccia delle icone nascoste\r\nDisattivando l’opzione, la freccia delle icone "
            L"nascoste rimane ferma.\r\n\r\nIcona del microfono in stile Windows 10\r\nMostra un’icona in "
            L"stile Windows 10 quando il microfono è in uso. L’opzione è attiva per impostazione predefinita."
            L"\r\n\r\nUsa il controllo del volume retrò\r\nSelezionato: controllo del volume originale di "
            L"Windows 7. Non selezionato: controllo di Windows 10. Richiede la barra delle applicazioni "
            L"compatta.\r\n\r\nAl primo utilizzo potrebbe essere necessario scaricare dei file "
            L"da Internet.\r\n\r\nMENU START\r\nMenu Start compatto\r\nMostra un menu Start con riquadri in "
            L"stile Windows 10. Funziona con entrambi i layout della barra delle applicazioni. Disattivandolo"
            L" o uscendo si ripristina la modalità precedente. Richiede Windows 11 x64.\r\n\r\nDisattiva lo "
            L"scorrimento fluido\r\nLa rotellina fa scorrere il menu a scatti, senza animazione.\r\n\r\n"
            L"Mostra sempre le barre di scorrimento\r\nIn Start compatto, le barre necessarie restano "
            L"visibili senza passare il puntatore. Disattivare per seguire l’impostazione di Windows.\r\n\r\n"
            L"Offri sempre l’apertura del percorso del file\r\nAggiunge il comando al menu contestuale di "
            L"un’app quando Pilox riesce a trovare il relativo file o cartella.\r\n\r\nIcona Impostazioni\r\n"
            L"Mostra il pulsante Impostazioni originale nella colonna sinistra di Start compatto. Apre le "
            L"stesse Impostazioni di Windows di Win+I.\r\n\r\nESPLORA FILE\r\nMenu contestuali immersivi di "
            L"Windows 10\r\nUsa menu contestuali in stile Windows 10 per file e cartelle. Richiede Windows 11"
            L" x64.\r\n\r\nNascondi file e cartelle che iniziano con un punto\r\nNasconde in Esplora file gli"
            L" elementi il cui nome inizia con un punto, come .git. Aggiorna la cartella dopo aver cambiato "
            L"questa impostazione. Per vederli, attiva la visualizzazione degli elementi nascosti.\r\n\r\n"
            L"Nascondi titolo e icona di Esplora file\r\nNasconde il titolo e l’icona nelle barre del titolo "
            L"delle finestre delle cartelle di Esplora file.\r\n\r\nMICROSOFT EDGE\r\nQueste opzioni sono "
            L"attive per impostazione predefinita. Pilox mantiene le impostazioni scelte del browser mentre "
            L"è in esecuzione.\r\n\r\nContenuto web senza angoli arrotondati e margini\r\nRimuove gli angoli "
            L"arrotondati e la cornice interna delle pagine web e modifica le schede e la barra degli "
            L"indirizzi. Le applicazioni web con grafica impegnativa possono risultare più lente.\r\n\r\n"
            L"Nascondi le distrazioni e usa una pagina iniziale vuota\r\nUsa pagine iniziali e nuove schede "
            L"vuote. Nasconde Copilot, Rewards, i suggerimenti per gli acquisti e le anteprime delle schede, "
            L"e limita gli avvisi promozionali e le importazioni automatiche da altri browser. Disattiva "
            L"anche l’esecuzione in background. Pilox attiva la modalità sviluppatore delle estensioni per "
            L"le nuove schede vuote. Questa modalità resta attiva dopo la chiusura di Pilox.\r\n\r\n"
            L"Mantieni la finestra aperta dopo l’ultima scheda\r\nChiudendo l’ultima scheda web, la finestra "
            L"normale resta aperta con una nuova scheda. Richiede Edge 159 o successivo. Non si applica a "
            L"InPrivate o alle finestre ospite. Con le nuove schede vuote attive, la finestra resta aperta "
            L"anche chiudendo la scheda sostitutiva. Gli account "
            L"Microsoft personali possono impedire l’applicazione di questa impostazione.\r\n\r\nDopo aver "
            L"modificato queste opzioni, chiudere tutte le finestre di Edge e riaprire il browser. "
            L"Disattivare un’opzione o uscire da Pilox ripristina le impostazioni salvate del "
            L"browser.\r\n\r\nGENERALE\r\nLingua applicazione\r\n"
            L"Scegliere la lingua nelle impostazioni. La modifica ha effetto quando si applicano le "
            L"impostazioni e viene salvata per gli avvii successivi. La lingua iniziale segue l’interfaccia "
            L"di Windows, altrimenti viene usato l’inglese americano.\r\n\r\nSalva le impostazioni in XML\r\n"
            L"Salva le impostazioni di Pilox e le posizioni delle finestre in un file XML.\r\n\r\nAvvia con "
            L"Windows\r\nAvvia Pilox automaticamente all’accesso a Windows. Dopo aver spostato il programma "
            L"in un’altra cartella, riattivare l’avvio automatico.\r\n\r\nAvvisa in caso di modifiche non "
            L"salvate\r\nChiudendo le impostazioni con modifiche non salvate viene chiesto se salvarle.\r\n"
            L"\r\nImporta XML… / Esporta XML…\r\nL’esportazione salva e applica prima le scelte attuali, "
            L"quindi ne salva una copia nel file XML selezionato. L’importazione sostituisce le scelte "
            L"salvate con le impostazioni di un file XML e le applica immediatamente.\r\n\r\nGUIDA\r\nPremi "
            L"F1 nelle impostazioni per aprire la guida.\r\n\r\nIn Guida e Informazioni, Ctrl+F apre la "
            L"ricerca, F3 e Maiusc+F3 cercano la corrispondenza successiva e precedente, e Ctrl+P apre la "
            L"stampa. Chiudere questi moduli lascia Pilox in esecuzione.\r\n\r\nCerca nel testo della "
            L"finestra Guida o Informazioni corrente. È possibile distinguere maiuscole e minuscole, cercare "
            L"parole intere, limitare le corrispondenze all’inizio o alla fine di una riga, usare "
            L"un’espressione regolare e cercare all’indietro.\r\n\r\nCOMPATIBILITÀ\r\nPilox è destinato a "
            L"Windows 8, Windows Server 2012 e versioni successive. Alcune funzioni richiedono Windows 11 "
            L"x64. Le opzioni non applicabili al sistema sono disattivate e visualizzate in grigio."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Conteúdo Web sem cantos arredondados nem margens" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ocultar distrações e usar uma página inicial vazia" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Manter a janela aberta ao fechar o último separador" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ícone do microfone ao estilo do Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Não foi possível concluir a operação." },
        LocalizedText{ TXT_EXIT, L"Sair" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Português" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"pt-PT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILIZAÇÃO\r\nO Pilox funciona na área de notificação. Clique com o botão direito no ícone para"
            L" abrir o menu.\r\n\r\nDefinições · Ajuda · Acerca de · Sair\r\n\r\nDEFINIÇÕES\r\nGuardar\r\n"
            L"Guarda e aplica as definições e fecha a janela.\r\n\r\nCancelar\r\nFecha as definições. Se for "
            L"pedida confirmação, escolha se pretende guardar as alterações pendentes.\r\n\r\nAplicar\r\n"
            L"Guarda e aplica as definições e mantém a janela aberta.\r\n\r\nA roda sobre os cabeçalhos dos "
            L"separadores que não cabem desloca-os sem mudar o separador selecionado. Ctrl+Tab muda para o "
            L"separador seguinte; Ctrl+Shift+Tab muda para o separador anterior.\r\n\r\nJANELAS\r\n"
            L"Alt+Tab ao estilo do Windows 10\r\nPrima Alt+Tab para alternar entre janelas com "
            L"pré-visualizações. Desativar restaura o alternador anterior. Requer Windows 11 x64.\r\n\r\n"
            L"Cantos das janelas quadrados\r\nAltera os cantos arredondados das janelas para cantos retos."
            L"\r\n\r\nAspeto das janelas\r\n«Sistema» repõe a moldura do sistema. As restantes opções alteram"
            L" as barras de título e as molduras das janelas compatíveis. As janelas de pastas do Explorador "
            L"de Ficheiros e as consolas mantêm o aspeto habitual.\r\n\r\nBARRA DE TAREFAS\r\nBarra de "
            L"tarefas compacta\r\nTorna a barra de tarefas do Windows 11 mais compacta. Desativar ou sair "
            L"repõe a disposição original. Requer Windows 11 x64.\r\n\r\nAnimar a seta dos ícones ocultos\r\n"
            L"Desativar mantém imóvel a seta dos ícones ocultos.\r\n\r\nÍcone do microfone ao estilo do "
            L"Windows 10\r\nMostra um ícone ao estilo do Windows 10 quando o microfone está a ser utilizado. "
            L"A opção está ativa por predefinição.\r\n\r\nUsar o controlo de volume retro\r\nSelecionado: "
            L"controlo de volume original do Windows 7. Não selecionado: controlo do Windows 10. Requer a "
            L"barra de tarefas compacta.\r\n\r\nNa primeira utilização poderá ser necessário "
            L"descarregar ficheiros da Internet.\r\n\r\nMENU INICIAR\r\nMenu Iniciar compacto\r\nMostra um "
            L"menu Iniciar com mosaicos ao estilo do Windows 10. Funciona com ambas as disposições da barra "
            L"de tarefas. Desativar ou sair restaura o modo anterior. Requer Windows 11 x64.\r\n\r\nDesativar"
            L" o deslocamento suave\r\nA roda do rato desloca o menu por passos, sem animação.\r\n\r\nMostrar"
            L" sempre as barras de deslocamento\r\nNo Iniciar compacto, as barras necessárias permanecem "
            L"visíveis sem passar o ponteiro. Desative para seguir a definição do Windows.\r\n\r\nOferecer "
            L"sempre abrir a localização do ficheiro\r\nAdiciona o comando ao menu de contexto da aplicação "
            L"quando o Pilox consegue encontrar o respetivo ficheiro ou pasta.\r\n\r\nÍcone Definições\r\n"
            L"Mostra o botão Definições original na coluna esquerda do Iniciar compacto. Abre as mesmas "
            L"Definições do Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenus de contexto imersivos do Windows 10"
            L"\r\nUsa menus de contexto ao estilo do Windows 10 para ficheiros e pastas. Requer Windows 11 "
            L"x64.\r\n\r\nOcultar ficheiros e pastas cujo nome começa por um ponto\r\nOculta no Explorador de"
            L" Ficheiros os itens cujo nome começa por um ponto, como .git. Atualize a pasta após alterar "
            L"esta opção. Para os ver, ative a apresentação de itens ocultos.\r\n\r\nOcultar título e ícone "
            L"do Explorador\r\nOculta o título e o ícone nas barras de título das janelas de pastas do "
            L"Explorador.\r\n\r\nMICROSOFT EDGE\r\nEstas opções estão ativadas por predefinição. O Pilox "
            L"mantém as definições escolhidas do navegador enquanto estiver em execução.\r\n\r\nConteúdo Web "
            L"sem cantos arredondados nem margens\r\nRemove os cantos arredondados e a moldura interior das "
            L"páginas Web e ajusta os separadores e a barra de endereços. As aplicações Web com gráficos "
            L"exigentes podem ficar mais lentas com esta opção.\r\n\r\nOcultar distrações e usar uma página "
            L"inicial vazia\r\nUtiliza páginas iniciais e novos separadores vazios. Oculta o Copilot, o "
            L"Rewards, as sugestões de compras e as pré-visualizações dos separadores, e suprime avisos "
            L"promocionais e importações automáticas de outros navegadores. Também desativa a execução em "
            L"segundo plano. O Pilox ativa o modo de programador de extensões para os novos separadores "
            L"vazios. Este modo mantém-se ativo após sair do Pilox.\r\n\r\nManter a janela aberta ao "
            L"fechar o último separador\r\nAo fechar o último separador Web, a janela normal mantém-se "
            L"aberta com um novo separador. Requer o Edge 159 ou posterior. Não se aplica ao InPrivate nem a "
            L"janelas de convidado. Com novos separadores vazios ativos, fechar o separador de substituição "
            L"também mantém a janela aberta. As contas Microsoft pessoais "
            L"podem impedir a imposição desta definição.\r\n\r\nApós alterar estas opções, feche todas as "
            L"janelas do Edge e volte a abrir o navegador. Desativar uma opção ou sair do Pilox restaura as "
            L"definições guardadas do navegador.\r\n\r\nGERAL\r\nIdioma da "
            L"aplicação\r\nEscolha o idioma nas definições. A alteração"
            L" tem efeito ao aplicar as definições e fica guardada para os próximos arranques. Inicialmente é"
            L" usado o idioma da interface do Windows ou, se não for suportado, o inglês dos Estados Unidos."
            L"\r\n\r\nGuardar as definições em XML\r\nGuarda as definições do Pilox e a posição das suas "
            L"janelas num ficheiro XML.\r\n\r\nIniciar com o Windows\r\nInicia o Pilox automaticamente ao "
            L"iniciar sessão no Windows. Após mover o programa para outra pasta, volte a ativar o início "
            L"automático.\r\n\r\nAvisar sobre alterações não guardadas\r\nAo fechar as definições com "
            L"alterações por guardar, é perguntado se pretende guardá-las.\r\n\r\nImportar XML… / Exportar "
            L"XML…\r\nA exportação guarda e aplica primeiro as opções atuais e depois guarda uma cópia no "
            L"ficheiro XML escolhido. A importação substitui as opções guardadas pelas definições de um "
            L"ficheiro XML e aplica-as de imediato.\r\n\r\nAJUDA\r\nNas Definições, prima F1 para abrir a "
            L"ajuda.\r\n\r\nNa Ajuda e em Acerca de, Ctrl+F abre a pesquisa, F3 e Shift+F3 procuram a "
            L"correspondência seguinte e anterior, e Ctrl+P abre a impressão. Fechar estes formulários mantém"
            L" o Pilox em execução.\r\n\r\nPesquisa no texto da janela atual de Ajuda ou Acerca de. Pode "
            L"distinguir maiúsculas de minúsculas, procurar palavras inteiras, limitar correspondências ao "
            L"início ou fim de uma linha, usar expressões regulares e pesquisar para trás.\r\n\r\n"
            L"COMPATIBILIDADE\r\nO Pilox destina-se ao Windows 8, Windows Server 2012 e versões posteriores. "
            L"Algumas funções exigem o Windows 11 x64. As opções não aplicáveis ao sistema estão esbatidas e "
            L"indisponíveis."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Treść stron bez zaokrąglonych rogów i marginesów" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ukryj rozpraszające funkcje i ustaw pustą stronę główną" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Nie zamykaj okna po zamknięciu ostatniej karty" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofonu w stylu Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Nie można ukończyć operacji." },
        LocalizedText{ TXT_EXIT, L"Zakończ" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Polski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"pl-PL" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UŻYCIE\r\nPilox działa w obszarze powiadomień. Kliknij jego ikonę prawym przyciskiem myszy, aby"
            L" otworzyć menu.\r\n\r\nUstawienia · Pomoc · O programie · Zakończ\r\n\r\nUSTAWIENIA\r\nZapisz"
            L"\r\nZapisuje i stosuje ustawienia oraz zamyka okno.\r\n\r\nAnuluj\r\nZamyka ustawienia. Jeśli "
            L"pojawi się pytanie, można zapisać albo odrzucić oczekujące zmiany.\r\n\r\nZastosuj\r\nZapisuje "
            L"i stosuje ustawienia oraz pozostawia okno otwarte.\r\n\r\nKółko myszy nad niemieszczącymi się "
            L"nagłówkami kart przewija je bez zmiany wybranej karty. Ctrl+Tab przełącza na następną kartę; "
            L"Ctrl+Shift+Tab przełącza na poprzednią kartę.\r\n\r\nOKNA\r\nAlt+Tab w stylu Windows "
            L"10\r\nNaciśnij Alt+Tab, aby przełączać okna z podglądem. Wyłączenie przywraca poprzedni "
            L"przełącznik. Wymaga Windows 11 x64.\r\n\r\nOstre narożniki okien\r\nZmienia zaokrąglone "
            L"narożniki okien na ostre.\r\n\r\nWygląd okien\r\n„Systemowy” przywraca ramkę systemową. "
            L"Pozostałe opcje zmieniają paski tytułu i obramowania obsługiwanych okien. Okna folderów "
            L"Eksploratora plików i okna konsoli zachowują swój zwykły wygląd.\r\n\r\nPASEK ZADAŃ\r\n"
            L"Kompaktowy pasek zadań\r\nZmniejsza pasek zadań systemu Windows 11. Wyłączenie lub zamknięcie "
            L"przywraca pierwotny układ. Wymaga Windows 11 x64.\r\n\r\nAnimuj strzałkę ukrytych ikon\r\n"
            L"Wyłączenie pozostawia strzałkę ukrytych ikon nieruchomą.\r\n\r\nIkona mikrofonu w stylu Windows"
            L" 10\r\nWyświetla ikonę w stylu Windows 10, gdy mikrofon jest używany. Opcja jest domyślnie "
            L"włączona.\r\n\r\nUżywaj regulatora głośności w stylu retro\r\nZaznaczone: oryginalny regulator "
            L"głośności Windows 7. Niezaznaczone: regulator Windows 10. Wymaga kompaktowego paska zadań.\r\n"
            L"\r\nPrzy pierwszym użyciu może być konieczne "
            L"pobranie plików z Internetu.\r\n\r\nMENU START\r\nKompaktowe menu Start\r\nWyświetla menu Start"
            L" z kafelkami w stylu Windows 10. Działa z oboma układami paska zadań. Wyłączenie lub "
            L"zakończenie przywraca poprzedni tryb. Wymaga Windows 11 x64.\r\n\r\nWyłącz płynne przewijanie"
            L"\r\nKółko myszy przewija menu skokowo, bez animacji.\r\n\r\nZawsze pokazuj paski przewijania"
            L"\r\nW kompaktowym menu Start potrzebne paski przewijania są widoczne bez najeżdżania "
            L"wskaźnikiem. Wyłącz tę opcję, aby używać ustawienia Windows.\r\n\r\nZawsze oferuj otwarcie "
            L"lokalizacji pliku\r\nDodaje polecenie do menu kontekstowego aplikacji, jeśli Pilox może znaleźć"
            L" jej plik lub folder.\r\n\r\nIkona Ustawienia\r\nPokazuje oryginalny przycisk Ustawienia w "
            L"lewej kolumnie kompaktowego menu Start. Otwiera te same ustawienia Windows co Win+I.\r\n\r\n"
            L"EKSPLORATOR\r\nImmersyjne menu kontekstowe Windows 10\r\nUżywa menu kontekstowych w stylu "
            L"Windows 10 dla plików i folderów. Wymaga Windows 11 x64.\r\n\r\nUkrywaj pliki i foldery z nazwą"
            L" zaczynającą się od kropki\r\nUkrywa w Eksploratorze plików elementy o nazwach zaczynających "
            L"się od kropki, na przykład .git. Po zmianie ustawienia odśwież folder. Aby zobaczyć te "
            L"elementy, włącz wyświetlanie elementów ukrytych.\r\n\r\nUkryj tytuł i ikonę Eksploratora\r\n"
            L"Ukrywa tytuł i ikonę na paskach tytułu okien folderów Eksploratora.\r\n\r\nMICROSOFT EDGE\r\n"
            L"Te opcje są domyślnie włączone. Pilox utrzymuje wybrane ustawienia przeglądarki podczas "
            L"działania.\r\n\r\nTreść stron bez zaokrąglonych rogów i marginesów\r\nUsuwa zaokrąglone "
            L"narożniki i wewnętrzną ramkę stron oraz zmienia wygląd kart i paska adresu. Wymagające "
            L"graficznie aplikacje internetowe mogą działać wolniej przy tej opcji.\r\n\r\nUkryj "
            L"rozpraszające funkcje i ustaw pustą stronę główną\r\nUstawia puste strony startowe i nowe "
            L"karty. Ukrywa Copilot, Rewards, sugestie zakupowe i podglądy kart oraz wyłącza komunikaty "
            L"promocyjne i automatyczny import z innych przeglądarek. Wyłącza też działanie w tle. Pilox "
            L"włącza tryb dewelopera rozszerzeń dla pustych nowych kart. Tryb ten pozostaje włączony po "
            L"zamknięciu Pilox.\r\n\r\n"
            L"Nie zamykaj okna po zamknięciu "
            L"ostatniej karty\r\nPo zamknięciu ostatniej karty ze stroną zwykłe okno pozostaje otwarte z "
            L"nową kartą. Wymaga Edge 159 lub nowszego. Nie dotyczy InPrivate ani okien gościa. Po włączeniu "
            L"pustych nowych kart okno pozostaje otwarte także po zamknięciu karty zastępczej. Osobiste "
            L"konta Microsoft mogą uniemożliwiać wymuszanie tego "
            L"ustawienia.\r\n\r\nPo zmianie tych opcji zamknij wszystkie okna Edge i uruchom przeglądarkę "
            L"ponownie. Wyłączenie opcji lub zamknięcie Pilox przywraca zapisane ustawienia "
            L"przeglądarki.\r\n\r\nOGÓLNE\r\nJęzyk "
            L"aplikacji\r\nWybierz język w ustawieniach. Zmiana obowiązuje od razu po zastosowaniu ustawień i"
            L" zostaje zapisana na kolejne uruchomienia. Początkowo używany jest język interfejsu Windows lub"
            L" amerykański angielski.\r\n\r\nZapisuj ustawienia w formacie XML\r\nZapisuje ustawienia Piloksa"
            L" i położenie jego okien w pliku XML.\r\n\r\nUruchamiaj z systemem Windows\r\nUruchamia Pilox "
            L"automatycznie po zalogowaniu do systemu Windows. Po przeniesieniu programu do innego folderu "
            L"ponownie włącz automatyczne uruchamianie.\r\n\r\nOstrzegaj o niezapisanych zmianach\r\n"
            L"Zamknięcie ustawień z niezapisanymi zmianami wyświetla pytanie o ich zapisanie.\r\n\r\nImportuj"
            L" XML… / Eksportuj XML…\r\nEksport najpierw zapisuje i stosuje bieżące opcje, a następnie "
            L"zapisuje ich kopię w wybranym pliku XML. Import zastępuje zapisane opcje ustawieniami z pliku "
            L"XML i od razu je stosuje.\r\n\r\nPOMOC\r\nNaciśnij F1 w Ustawieniach, aby otworzyć pomoc.\r\n"
            L"\r\nW Pomocy i oknie O programie Ctrl+F otwiera wyszukiwanie, F3 i Shift+F3 szukają następnego "
            L"i poprzedniego dopasowania, a Ctrl+P otwiera drukowanie. Zamknięcie tych formularzy nie zamyka "
            L"Piloxa.\r\n\r\nPrzeszukuje tekst w bieżącym oknie Pomocy lub O programie. Można uwzględniać "
            L"wielkość liter, szukać całych słów, ograniczać dopasowania do początku lub końca wiersza, "
            L"używać wyrażeń regularnych i szukać wstecz.\r\n\r\nZGODNOŚĆ\r\nPilox jest przeznaczony dla "
            L"systemów Windows 8, Windows Server 2012 i nowszych. Niektóre funkcje wymagają Windows 11 x64. "
            L"Opcje nieodpowiednie dla danego systemu są wyszarzone i niedostępne."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Obsah webových stránok bez zaoblenia a okrajov" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skryť rušivé funkcie a vyprázdniť úvodnú stránku" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Nezatvárať okno po zatvorení poslednej karty" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofónu v štýle Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operáciu sa nepodarilo dokončiť." },
        LocalizedText{ TXT_EXIT, L"Koniec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenčina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sk-SK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITIE\r\nPilox beží v oblasti oznámení. Kliknutím pravým tlačidlom na jeho ikonu otvoríte "
            L"ponuku.\r\n\r\nNastavenia · Pomoc · O programe · Koniec\r\n\r\nNASTAVENIA\r\nUložiť\r\nUloží a "
            L"použije nastavenia a zavrie okno.\r\n\r\nZrušiť\r\nZavrie Nastavenia. Ak sa zobrazí otázka, "
            L"zmeny môžete uložiť alebo zahodiť.\r\n\r\nPoužiť\r\nUloží a použije nastavenia a ponechá okno "
            L"otvorené.\r\n\r\nAk sa všetky karty nezmestia, posuňte ich záhlavia kolieskom myši. Ctrl+Tab "
            L"prepne na ďalšiu kartu; Ctrl+Shift+Tab prepne na predchádzajúcu kartu.\r\n\r\nOKNÁ"
            L"\r\nAlt+Tab v štýle Windows 10\r\nAlt+Tab zobrazí pri prepínaní náhľady okien. Vypnutie obnoví "
            L"predchádzajúci prepínač. Vyžaduje Windows 11 x64.\r\n\r\nOstré rohy okien\r\nZmení zaoblené "
            L"rohy okien na ostré.\r\n\r\nVzhľad okien\r\n„Systémový“ obnoví systémový rám. Ostatné voľby "
            L"menia titulky a rámy podporovaných okien. Okná priečinkov Prieskumníka a konzolové okná si "
            L"zachovajú svoj vzhľad.\r\n\r\nPANEL ÚLOH\r\nKompaktný panel úloh\r\nZmenší panel úloh Windows "
            L"11. Vypnutie alebo ukončenie obnoví pôvodné rozloženie. Vyžaduje Windows 11 x64.\r\n\r\n"
            L"Animovať šípku skrytých ikon\r\nVypnutie ponechá šípku skrytých ikon bez animácie.\r\n\r\nIkona"
            L" mikrofónu v štýle Windows 10\r\nPri používaní mikrofónu zobrazí ikonu v štýle Windows 10. "
            L"Voľba je predvolene zapnutá.\r\n\r\nPoužiť retro ovládač hlasitosti\r\nZačiarknuté: pôvodný "
            L"ovládač hlasitosti Windows 7. Nezačiarknuté: ovládač Windows 10. Vyžaduje kompaktný panel úloh."
            L"\r\n\r\nPri prvom použití môže byť potrebné "
            L"stiahnuť súbory z internetu.\r\n\r\nPONUKA ŠTART\r\nKompaktná ponuka Štart\r\nZobrazí ponuku "
            L"Štart s dlaždicami v štýle Windows 10. Funguje s oboma rozloženiami panela úloh. Vypnutie alebo"
            L" ukončenie obnoví predchádzajúci režim. Vyžaduje Windows 11 x64.\r\n\r\nVypnúť plynulé "
            L"posúvanie\r\nKoliesko myši posúva ponuku po krokoch bez animácie.\r\n\r\nVždy zobrazovať "
            L"posúvače\r\nV kompaktnej ponuke Štart zostávajú potrebné posúvače viditeľné bez prejdenia "
            L"myšou. Po vypnutí sa použije nastavenie Windows.\r\n\r\nVždy ponúkať otvorenie umiestnenia "
            L"súboru\r\nPridá príkaz do kontextovej ponuky aplikácie, ak Pilox dokáže nájsť jej súbor alebo "
            L"priečinok.\r\n\r\nIkona Nastavenia\r\nZobrazuje pôvodné tlačidlo Nastavenia v ľavom stĺpci "
            L"kompaktnej ponuky Štart. Otvorí rovnaké systémové Nastavenia ako Win+I.\r\n\r\nPRIESKUMNÍK\r\n"
            L"Pohlcujúce kontextové ponuky Windows 10\r\nPoužije pre súbory a priečinky kontextové ponuky v "
            L"štýle Windows 10. Vyžaduje Windows 11 x64.\r\n\r\nSkryť súbory a priečinky začínajúce bodkou"
            L"\r\nSkryje v Prieskumníkovi položky, ktorých názov sa začína bodkou, napríklad .git. Po zmene "
            L"nastavenia obnovte priečinok. Položky uvidíte po zapnutí zobrazenia skrytých položiek.\r\n\r\n"
            L"Skryť titulok a ikonu Prieskumníka\r\nSkryje titulok a ikonu v záhlaví okien priečinkov "
            L"Prieskumníka.\r\n\r\nMICROSOFT EDGE\r\nTieto voľby sú predvolene zapnuté. Pilox počas behu "
            L"udržiava vybrané nastavenia prehliadača.\r\n\r\nObsah webových stránok bez zaoblenia a "
            L"okrajov\r\nOdstráni zaoblenie webových stránok a vnútorný rámček a upraví vzhľad kariet a "
            L"panela s adresou. Graficky náročné webové aplikácie môžu byť pri tejto voľbe pomalšie.\r\n\r\n"
            L"Skryť rušivé funkcie a vyprázdniť úvodnú stránku\r\nNastaví prázdnu úvodnú stránku aj nové "
            L"karty. Skrýva Copilot, Rewards, nákupné odporúčania a náhľady kariet a potláča propagačné "
            L"ponuky a automatické importy z iných prehliadačov. Vypína aj beh na pozadí. Pre prázdne nové "
            L"karty Pilox zapína vývojársky režim rozšírení. Ten zostáva zapnutý aj po ukončení "
            L"Piloxu.\r\n\r\nNezatvárať okno "
            L"po zatvorení "
            L"poslednej karty\r\nPo zatvorení poslednej webovej karty ponechá bežné okno otvorené s novou "
            L"kartou. Vyžaduje Edge 159 alebo novší. Nevzťahuje sa na InPrivate ani okná hosťa. Pri "
            L"zapnutých prázdnych nových kartách zostane okno otvorené aj po zatvorení náhradnej karty. "
            L"Osobné konto Microsoft môže brániť vynúteniu tohto nastavenia.\r\n\r\n"
            L"Po zmene týchto volieb zatvorte všetky okná Edge a prehliadač znovu spustite. Vypnutie voľby "
            L"alebo ukončenie Piloxu obnoví uložené nastavenia prehliadača.\r\n\r\nVŠEOBECNÉ\r\nJazyk "
            L"aplikácie\r\nJazyk vyberiete v "
            L"Nastaveniach. Zmena sa "
            L"prejaví hneď po použití nastavení a zostane uložená aj pri ďalšom spustení. Prvýkrát sa použije"
            L" jazyk rozhrania Windows alebo americká angličtina.\r\n\r\nNastavenia ukladať do XML\r\nUkladá "
            L"nastavenia Piloxu a polohy jeho okien do súboru XML.\r\n\r\nSpúšťať s Windows\r\nSpustí Pilox "
            L"automaticky po prihlásení do Windows. Po presunutí programu do iného priečinka je potrebné "
            L"automatické spúšťanie znova zapnúť.\r\n\r\nUpozorniť na neuložené zmeny\r\nPri zatváraní "
            L"nastavení s neuloženými zmenami sa zobrazí otázka, či sa majú uložiť.\r\n\r\nImportovať XML… / "
            L"Exportovať XML…\r\nExport najprv uloží a použije aktuálne voľby a potom uloží ich kópiu do "
            L"vybraného súboru XML. Import nahradí uložené voľby nastaveniami zo súboru XML a ihneď ich "
            L"použije.\r\n\r\nPOMOC\r\nStlačením F1 v Nastaveniach otvoríte pomoc.\r\n\r\nV Pomoci a O "
            L"programe otvorí Ctrl+F hľadanie, F3 a Shift+F3 hľadajú ďalšiu a predchádzajúcu zhodu a Ctrl+P "
            L"otvorí tlač. Zatvorenie týchto formulárov neukončí Pilox.\r\n\r\nHľadá v texte práve otvorenej "
            L"Pomoci alebo okna O programe. Možno rozlišovať veľkosť písmen, hľadať celé slová, obmedziť "
            L"zhodu na začiatok či koniec riadka, použiť regulárny výraz a hľadať spätne.\r\n\r\n"
            L"KOMPATIBILITA\r\nPilox je určený pre Windows 8, Windows Server 2012 a novšie. Niektoré funkcie "
            L"vyžadujú Windows 11 x64. Voľby nepoužiteľné v danom systéme sú sivé a neaktívne."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Webindhold uden afrundede hjørner og margener" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skjul distraktioner, og brug en tom startside" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Behold vinduet åbent, når den sidste fane lukkes" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Mikrofonikon i Windows 10-stil" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Handlingen kunne ikke fuldføres." },
        LocalizedText{ TXT_EXIT, L"Afslut" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Dansk" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"da-DK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"BRUG\r\nPilox kører i meddelelsesområdet. Højreklik på ikonet for at åbne menuen.\r\n\r\n"
            L"Indstillinger · Hjælp · Om · Afslut\r\n\r\nINDSTILLINGER\r\nGem\r\nGemmer og anvender "
            L"indstillingerne og lukker vinduet.\r\n\r\nAnnuller\r\nLukker indstillingerne. Hvis du bliver "
            L"spurgt, kan du vælge, om ændringerne skal gemmes.\r\n\r\nAnvend\r\nGemmer og anvender "
            L"indstillingerne og holder vinduet åbent.\r\n\r\nMusehjulet over faneoverskrifter, der ikke kan "
            L"være der, ruller overskrifterne uden at ændre den valgte fane. Ctrl+Tab skifter til næste "
            L"fane; Ctrl+Skift+Tab skifter til forrige fane.\r\n\r\nVINDUER\r\nAlt+Tab i "
            L"Windows 10-stil\r\nTryk på Alt+Tab for at skifte mellem vinduer med forhåndsvisning. "
            L"Deaktivering gendanner den tidligere vinduesskifter. Kræver Windows 11 x64.\r\n\r\nFirkantede "
            L"vindueshjørner\r\nÆndrer afrundede vindueshjørner til firkantede.\r\n\r\nVinduers udseende\r\n"
            L"Systemstandard gendanner systemets ramme. De øvrige indstillinger ændrer titellinjer og rammer "
            L"i understøttede vinduer. Mappevinduer i Stifinder og konsolvinduer beholder deres sædvanlige "
            L"udseende.\r\n\r\nPROCESLINJE\r\nKompakt proceslinje\r\nGør proceslinjen i Windows 11 mere "
            L"kompakt. Deaktivering eller afslutning gendanner det oprindelige layout. Kræver Windows 11 x64."
            L"\r\n\r\nAnimér pilen for skjulte ikoner\r\nDeaktivering holder pilen til skjulte ikoner stille."
            L"\r\n\r\nMikrofonikon i Windows 10-stil\r\nViser et ikon i Windows 10-stil, når mikrofonen er i "
            L"brug. Indstillingen er slået til som standard.\r\n\r\nBrug lydstyrkekontrollen i retrostil\r\n"
            L"Markeret: den oprindelige lydstyrkekontrol fra Windows 7. Ikke markeret: kontrollen fra Windows"
            L" 10. Kræver den kompakte proceslinje.\r\n\r\n"
            L"Ved første brug kan det være nødvendigt at hente filer fra internettet.\r\n\r\nMENUEN START\r\n"
            L"Kompakt startmenu\r\nViser en Start-menu med felter i Windows 10-stil. Den fungerer med begge "
            L"proceslinjens layout. Deaktivering eller afslutning gendanner den tidligere tilstand. Kræver "
            L"Windows 11 x64.\r\n\r\nDeaktiver jævn rulning\r\nMusehjulet ruller menuen i trin uden "
            L"animation.\r\n\r\nVis altid rullepaneler\r\nI den kompakte Start-menu er nødvendige "
            L"rullepaneler synlige uden at holde markøren over dem. Slå fra for at følge "
            L"Windows-indstillingen.\r\n\r\nTilbyd altid at åbne filplaceringen\r\nFøjer kommandoen til "
            L"appens genvejsmenu, når Pilox kan finde dens fil eller mappe.\r\n\r\nIkonet Indstillinger\r\n"
            L"Viser den oprindelige knap Indstillinger i venstre kolonne i den kompakte Start-menu. Den åbner"
            L" de samme Windows-indstillinger som Win+I.\r\n\r\nSTIFINDER\r\nFordybende genvejsmenuer fra "
            L"Windows 10\r\nBruger genvejsmenuer i Windows 10-stil til filer og mapper. Kræver Windows 11 "
            L"x64.\r\n\r\nSkjul filer og mapper, der begynder med et punktum\r\nSkjuler elementer i "
            L"Stifinder, hvis navn begynder med punktum, f.eks. .git. Opdater mappen efter ændringen. Slå "
            L"visning af skjulte elementer til for at se dem.\r\n\r\nSkjul Stifinders titel og ikon\r\n"
            L"Skjuler titel og ikon i titellinjerne på Stifinders mappevinduer.\r\n\r\nMICROSOFT EDGE\r\n"
            L"Disse indstillinger er slået til som standard. Pilox fastholder de valgte "
            L"browserindstillinger, mens programmet kører.\r\n\r\nWebindhold uden afrundede hjørner og "
            L"margener\r\nFjerner afrundede hjørner og den indvendige ramme på websider og tilpasser faner "
            L"og adresselinjen. Grafiktunge webapps kan køre langsommere med denne indstilling.\r\n\r\nSkjul "
            L"distraktioner, og brug en tom startside\r\nBruger tomme startsider og nye faner. Skjuler "
            L"Copilot, Rewards, indkøbsforslag og forhåndsvisning af faner og undertrykker reklamebeskeder "
            L"og automatisk import fra andre browsere. Kørsel i baggrunden deaktiveres også. Pilox aktiverer "
            L"udviklertilstand for udvidelser til tomme nye faner. Tilstanden forbliver aktiveret, når Pilox "
            L"afsluttes.\r\n\r\nBehold vinduet "
            L"åbent, når den sidste fane "
            L"lukkes\r\nNår den sidste websidefane lukkes, forbliver et almindeligt vindue åbent med en ny "
            L"fane. Kræver Edge 159 eller nyere. Gælder ikke InPrivate eller gæstevinduer. Med tomme nye "
            L"faner slået til forbliver vinduet også åbent, når erstatningsfanen lukkes. Personlige "
            L"Microsoft-konti kan forhindre, at indstillingen "
            L"gennemtvinges.\r\n\r\nLuk alle Edge-vinduer, og åbn browseren igen efter ændringer. Hvis du "
            L"slår en indstilling fra eller afslutter Pilox, gendannes de gemte browserindstillinger.\r\n\r\n"
            L"GENERELT\r\n"
            L"Programsprog\r\nVælg sproget i indstillingerne. Det skifter, når du anvender indstillingerne, "
            L"og valget gemmes til senere brug. Første gang bruges Windows-grænsefladens sprog eller "
            L"amerikansk engelsk.\r\n\r\nGem indstillinger i XML\r\nGemmer Pilox-indstillinger og "
            L"vinduesplaceringer i en XML-fil.\r\n\r\nStart med Windows\r\nStarter Pilox automatisk, når du "
            L"logger på Windows. Aktivér automatisk start igen, hvis du flytter programmet til en anden "
            L"mappe.\r\n\r\nAdvar om ændringer, der ikke er gemt\r\nNår indstillinger lukkes med ugemte "
            L"ændringer, spørges der, om de skal gemmes.\r\n\r\nImporter XML… / Eksporter XML…\r\nEksport "
            L"gemmer og anvender først de aktuelle valg og gemmer derefter en kopi i den valgte XML-fil. "
            L"Import erstatter de gemte valg med indstillinger fra en XML-fil og anvender dem med det samme."
            L"\r\n\r\nHJÆLP\r\nTryk på F1 i Indstillinger for at åbne hjælpen.\r\n\r\nI Hjælp og Om åbner "
            L"Ctrl+F søgning, F3 og Skift+F3 finder næste og forrige forekomst, og Ctrl+P åbner udskrivning. "
            L"Lukning af disse formularer afslutter ikke Pilox.\r\n\r\nSøger i teksten i det aktuelle Hjælp- "
            L"eller Om-vindue. Du kan skelne mellem store og små bogstaver, søge efter hele ord, begrænse "
            L"fund til starten eller slutningen af en linje, bruge regulære udtryk og søge baglæns.\r\n\r\n"
            L"KOMPATIBILITET\r\nPilox er beregnet til Windows 8, Windows Server 2012 og nyere. Nogle "
            L"funktioner kræver Windows 11 x64. Indstillinger, der ikke kan bruges på systemet, er nedtonede "
            L"og utilgængelige."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Verkkosisältö ilman pyöristettyjä kulmia ja marginaaleja" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Piilota häiriötekijät ja käytä tyhjää aloitussivua" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Pidä ikkuna auki viimeisen välilehden sulkeutuessa" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10 -tyylinen mikrofonikuvake" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimintoa ei voitu suorittaa loppuun." },
        LocalizedText{ TXT_EXIT, L"Lopeta" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Suomi" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"fi-FI" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KÄYTTÖ\r\nPilox toimii ilmoitusalueella. Avaa valikko napsauttamalla kuvaketta hiiren oikealla "
            L"painikkeella.\r\n\r\nAsetukset · Ohje · Tietoja · Lopeta\r\n\r\nASETUKSET\r\nTallenna\r\n"
            L"Tallentaa ja ottaa asetukset käyttöön sekä sulkee ikkunan.\r\n\r\nPeruuta\r\nSulkee asetukset. "
            L"Jos ohjelma kysyy, voit tallentaa tai hylätä odottavat muutokset.\r\n\r\nKäytä\r\nTallentaa ja "
            L"ottaa asetukset käyttöön sekä jättää ikkunan auki.\r\n\r\nHiiren rulla vierittää tilan "
            L"ylittäviä välilehtien otsakkeita muuttamatta valittua välilehteä. Ctrl+Tab siirtyy seuraavaan "
            L"välilehteen; Ctrl+Vaihto+Tab siirtyy edelliseen välilehteen.\r\n\r\nIKKUNAT\r\nAlt+Tab "
            L"Windows 10 -tyyliin\r\nVaihda ikkunasta toiseen esikatselukuvien avulla painamalla Alt+Tab. "
            L"Poistaminen käytöstä palauttaa edellisen ikkunanvaihtajan. Vaatii Windows 11 x64:n.\r\n\r\n"
            L"Suorakulmaiset ikkunankulmat\r\nMuuttaa pyöristetyt ikkunankulmat suorakulmaisiksi.\r\n\r\n"
            L"Ikkunoiden ulkoasu\r\nJärjestelmä palauttaa järjestelmän kehyksen. Muut vaihtoehdot muuttavat "
            L"tuettujen ikkunoiden otsikkorivejä ja kehyksiä. Resurssienhallinnan kansioikkunat ja "
            L"konsoli-ikkunat säilyttävät tavallisen ulkoasunsa.\r\n\r\nTEHTÄVÄPALKKI\r\nTiivis tehtäväpalkki"
            L"\r\nTekee Windows 11:n tehtäväpalkista pienemmän. Poistaminen käytöstä tai sulkeminen palauttaa"
            L" alkuperäisen asettelun. Vaatii Windows 11 x64:n.\r\n\r\nAnimoi piilotettujen kuvakkeiden nuoli"
            L"\r\nKun asetus on pois käytöstä, piilotettujen kuvakkeiden nuoli pysyy paikallaan.\r\n\r\n"
            L"Windows 10 -tyylinen mikrofonikuvake\r\nNäyttää Windows 10 -tyylisen kuvakkeen, kun mikrofoni "
            L"on käytössä. Asetus on oletusarvoisesti käytössä.\r\n\r\nKäytä retrotyylistä äänenvoimakkuuden "
            L"säädintä\r\nValittu: alkuperäinen Windows 7:n äänenvoimakkuussäädin. Ei valittu: Windows 10:n "
            L"säädin. Edellyttää tiivistä tehtäväpalkkia.\r\n\r\n"
            L"Ensimmäisellä käyttökerralla tarvittavia tiedostoja on ehkä ladattava internetistä.\r\n\r\n"
            L"KÄYNNISTÄ-VALIKKO\r\nKompakti Käynnistä-valikko\r\nNäyttää Windows 10 -tyylisen "
            L"Käynnistä-valikon, jossa on ruutuja. Valikko toimii tehtäväpalkin kummankin asettelun kanssa. "
            L"Poistaminen käytöstä tai lopettaminen palauttaa aiemman tilan. Vaatii Windows 11 x64:n.\r\n\r\n"
            L"Poista pehmeä vieritys käytöstä\r\nHiiren rulla vierittää valikkoa askelittain ilman "
            L"animaatiota.\r\n\r\nNäytä vierityspalkit aina\r\nTiiviissä Käynnistä-valikossa tarvittavat "
            L"vierityspalkit näkyvät ilman hiiren osoitusta. Poista käytöstä, jos haluat noudattaa Windowsin "
            L"asetusta.\r\n\r\nTarjoa aina tiedoston sijainnin avaaminen\r\nLisää komennon sovelluksen "
            L"pikavalikkoon, kun Pilox löytää sen tiedoston tai kansion.\r\n\r\nAsetukset-kuvake\r\nNäyttää "
            L"alkuperäisen Asetukset-painikkeen tiiviin Käynnistä-valikon vasemmassa sarakkeessa. Se avaa "
            L"samat Windowsin asetukset kuin Win+I.\r\n\r\nRESURSSIENHALLINTA\r\nWindows 10:n immersiiviset "
            L"pikavalikot\r\nKäyttää Windows 10 -tyylisiä pikavalikoita tiedostoille ja kansioille. Vaatii "
            L"Windows 11 x64:n.\r\n\r\nPiilota pisteellä alkavat tiedostot ja kansiot\r\nPiilottaa "
            L"Resurssienhallinnassa kohteet, joiden nimi alkaa pisteellä, kuten .git. Päivitä kansio "
            L"asetuksen muuttamisen jälkeen. Ota piilotetut kohteet näkyviin, jos haluat nähdä ne.\r\n\r\n"
            L"Piilota Resurssienhallinnan nimi ja kuvake\r\nPiilottaa otsikon ja kuvakkeen "
            L"Resurssienhallinnan kansioikkunoiden otsikkopalkeista.\r\n\r\nMICROSOFT EDGE\r\nNämä valinnat "
            L"ovat oletusarvoisesti käytössä. Pilox ylläpitää valittuja selainasetuksia ollessaan "
            L"käynnissä.\r\n\r\nVerkkosisältö ilman pyöristettyjä kulmia ja marginaaleja\r\nPoistaa "
            L"verkkosivujen pyöristetyt kulmat ja sisäkehyksen sekä muuttaa välilehtien ja osoiterivin "
            L"ulkoasua. Grafiikaltaan vaativat verkkosovellukset voivat toimia hitaammin tämän valinnan "
            L"kanssa.\r\n\r\nPiilota häiriötekijät ja käytä tyhjää aloitussivua\r\nKäyttää tyhjiä "
            L"aloitussivuja ja uusia välilehtiä. Piilottaa Copilotin, Rewardsin, ostosehdotukset ja "
            L"välilehtien esikatselut sekä estää mainoskehotteita ja automaattisen tuonnin muista "
            L"selaimista. Se poistaa käytöstä myös taustalla suorittamisen. Pilox ottaa laajennusten "
            L"kehittäjätilan käyttöön tyhjiä uusia välilehtiä varten. Tila pysyy käytössä Piloxin sulkemisen "
            L"jälkeen.\r\n\r\nPidä ikkuna auki viimeisen välilehden "
            L"sulkeutuessa\r\nViimeisen "
            L"verkkosivuvälilehden sulkeminen jättää tavallisen ikkunan auki ja avaa uuden välilehden. "
            L"Vaatii Edgen version 159 tai uudemman. Ei koske InPrivatea eikä vierasikkunoita. Kun tyhjät "
            L"uudet välilehdet ovat käytössä, ikkuna pysyy auki myös korvaavan välilehden sulkemisen "
            L"jälkeen. Henkilökohtaiset Microsoft-tilit voivat estää asetuksen "
            L"pakottamisen.\r\n\r\nSulje muutosten jälkeen kaikki Edge-ikkunat ja avaa selain uudelleen. "
            L"Valinnan poistaminen käytöstä tai Piloxin sulkeminen palauttaa tallennetut "
            L"selainasetukset.\r\n\r\nYLEISET\r\nSovelluksen kieli\r\n"
            L"Valitse kieli asetuksista. Kieli vaihtuu, kun otat asetukset käyttöön, ja valinta tallennetaan "
            L"seuraavia käynnistyskertoja varten. Aluksi käytetään Windowsin käyttöliittymän kieltä tai "
            L"amerikanenglantia.\r\n\r\nTallenna asetukset XML-muodossa\r\nTallentaa Piloxin asetukset ja "
            L"ikkunoiden sijainnit XML-tiedostoon.\r\n\r\nKäynnistä Windowsin mukana\r\nKäynnistää Piloxin "
            L"automaattisesti, kun kirjaudut Windowsiin. Jos siirrät ohjelman toiseen kansioon, ota "
            L"automaattinen käynnistys uudelleen käyttöön.\r\n\r\nVaroita tallentamattomista muutoksista\r\n"
            L"Asetusten sulkeminen tallentamattomien muutosten jälkeen kysyy, tallennetaanko muutokset.\r\n"
            L"\r\nTuo XML… / Vie XML…\r\nVienti tallentaa ja ottaa ensin nykyiset valinnat käyttöön ja "
            L"tallentaa sitten niiden kopion valittuun XML-tiedostoon. Tuonti korvaa tallennetut valinnat "
            L"XML-tiedoston asetuksilla ja ottaa ne heti käyttöön.\r\n\r\nOHJE\r\nAvaa ohje painamalla "
            L"asetuksissa F1.\r\n\r\nOhje- ja Tietoja-ikkunoissa Ctrl+F avaa haun, F3 ja Vaihto+F3 etsivät "
            L"seuraavan ja edellisen osuman ja Ctrl+P avaa tulostuksen. Näiden ikkunoiden sulkeminen ei sulje"
            L" Piloxia.\r\n\r\nHakee tekstiä nykyisestä Ohje- tai Tietoja-ikkunasta. Voit erottaa "
            L"kirjainkoon, hakea kokonaisia sanoja, rajata osumat rivin alkuun tai loppuun, käyttää "
            L"säännöllisiä lausekkeita ja hakea taaksepäin.\r\n\r\nYHTEENSOPIVUUS\r\nPilox on tarkoitettu "
            L"Windows 8:lle, Windows Server 2012:lle ja uudemmille. Jotkin toiminnot vaativat Windows 11 "
            L"x64:n. Järjestelmään soveltumattomat asetukset näkyvät harmaina eivätkä ole käytettävissä."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Vefefni án ávalra horna og spássía" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Fela truflandi eiginleika og nota tóma upphafssíðu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Halda glugganum opnum þegar síðasta flipa er lokað" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Hljóðnematákn í stíl Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Ekki tókst að ljúka aðgerðinni." },
        LocalizedText{ TXT_EXIT, L"Loka" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Íslenska" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"is-IS" },
        LocalizedText{ TXT_HELP_TEXT,
            L"NOTKUN\r\nPilox keyrir á tilkynningasvæðinu. Hægrismelltu á táknið til að opna valmyndina.\r\n"
            L"\r\nStillingar · Hjálp · Um · Loka\r\n\r\nSTILLINGAR\r\nVista\r\nVistar og virkjar "
            L"stillingarnar og lokar glugganum.\r\n\r\nHætta við\r\nLokar stillingunum. Ef spurt er má velja "
            L"hvort vista eigi óvistaðar breytingar.\r\n\r\nNota\r\nVistar og virkjar stillingarnar og heldur"
            L" glugganum opnum.\r\n\r\nMúsarhjólið yfir flipahausum sem komast ekki fyrir flettir hausunum "
            L"án þess að skipta um valinn flipa. Ctrl+Tab fer á næsta flipa; Ctrl+Shift+Tab fer á fyrri "
            L"flipa.\r\n\r\nGLUGGAR\r\nAlt+Tab í stíl Windows 10\r\nÝttu á Alt+Tab "
            L"til að skipta milli glugga með forskoðun. Afvirkjun endurheimtir fyrri gluggaskipti. Krefst "
            L"Windows 11 x64.\r\n\r\nRétt horn á gluggum\r\nBreytir ávölum gluggahornum í rétt horn.\r\n\r\n"
            L"Útlit glugga\r\nKerfissjálfgefið endurheimtir kerfisrammann. Hinir valkostirnir breyta "
            L"titilstikum og römmum glugga sem eru studdir. Möppugluggar í Skráasafni og skipanalínugluggar "
            L"halda venjulegu útliti.\r\n\r\nVERKSTIKA\r\nÞétt verkstika\r\nGerir verkstiku Windows 11 "
            L"þéttari. Slökkt er á breytingunum við afvirkjun eða lokun. Krefst Windows 11 x64.\r\n\r\nHreyfa"
            L" ör falinna tákna\r\nÞegar slökkt er á valkostinum helst örin fyrir falin tákn kyrr.\r\n\r\n"
            L"Hljóðnematákn í stíl Windows 10\r\nSýnir tákn í stíl Windows 10 þegar hljóðneminn er í notkun. "
            L"Sjálfgefið er kveikt á valkostinum.\r\n\r\nNota hljóðstyrkstýringu í retróstíl\r\nValið: "
            L"upprunaleg hljóðstyrksstýring Windows 7. Óvalið: stýring Windows 10. Krefst þéttrar verkstiku."
            L"\r\n\r\nVið fyrstu notkun gæti þurft að sækja "
            L"skrár af internetinu.\r\n\r\nUPPHAFSVALMYND\r\nÞétt upphafsvalmynd\r\nSýnir upphafsvalmynd með "
            L"reitum í stíl Windows 10. Hún virkar með báðum útlitum verkstikunnar. Þegar slökkt er á henni "
            L"eða forritinu lokað er fyrri stilling endurheimt. Krefst Windows 11 x64.\r\n\r\nSlökkva á "
            L"mjúkri skrunun\r\nMúsarhjólið flettir valmyndinni í þrepum án hreyfingar.\r\n\r\nSýna alltaf "
            L"skrunstikur\r\nNauðsynlegar skrunstikur í þéttri Start-valmynd sjást án þess að færa músina "
            L"yfir þær. Slökktu til að fylgja stillingu Windows.\r\n\r\nBjóða alltaf að opna staðsetningu "
            L"skráar\r\nBætir skipuninni við hægrismellsvalmynd forrits þegar Pilox finnur skrá þess eða "
            L"möppu.\r\n\r\nStillingatákn\r\nSýnir upprunalega stillingahnappinn í vinstri dálki þéttu "
            L"Start-valmyndarinnar. Hann opnar sömu Windows-stillingar og Win+I.\r\n\r\nSKRÁASAFN\r\n"
            L"Yfirgripsmiklar samhengisvalmyndir Windows 10\r\nNotar samhengisvalmyndir í Windows 10-stíl "
            L"fyrir skrár og möppur. Krefst Windows 11 x64.\r\n\r\nFela skrár og möppur sem byrja á punkti"
            L"\r\nFelur atriði í Skráasafni sem bera heiti sem byrja á punkti, til dæmis .git. Endurnýjaðu "
            L"möppuna eftir breytingu. Kveiktu á birtingu falinna atriða til að sjá þau.\r\n\r\nFela titil og"
            L" tákn í File Explorer\r\nFelur titil og tákn á titilstikum möppuglugga Skráarkönnuðar.\r\n\r\n"
            L"MICROSOFT EDGE\r\nÞessir valkostir eru sjálfgefið virkir. Pilox viðheldur völdum stillingum "
            L"vafrans meðan það er í gangi.\r\n\r\nVefefni án ávalra horna og spássía\r\nFjarlægir ávöl horn "
            L"og innri ramma vefsíðna og breytir útliti flipa og veffangastikunnar. Vefforrit með krefjandi "
            L"grafík geta orðið hægari með þessum valkosti.\r\n\r\nFela truflandi eiginleika og nota tóma "
            L"upphafssíðu\r\nNotar auðar upphafssíður og nýja flipa. Felur Copilot, Rewards, "
            L"verslunartillögur og forskoðun flipa og kemur í veg fyrir auglýsingaboð og sjálfvirkan "
            L"innflutning úr öðrum vöfrum. Það slekkur einnig á keyrslu í bakgrunni. Pilox virkjar "
            L"þróunarham viðbóta fyrir auða nýja flipa. Hamurinn er áfram virkur eftir að Pilox er "
            L"lokað.\r\n\r\nHalda glugganum opnum þegar síðasta flipa er "
            L"lokað\r\n"
            L"Þegar síðasta vefsíðuflipa er lokað helst venjulegur gluggi opinn með nýjum flipa. Krefst Edge "
            L"159 eða nýrri útgáfu. Gildir ekki fyrir InPrivate eða gestaglugga. Með auðum nýjum flipum "
            L"helst glugginn einnig opinn þegar staðgengilsflipanum er lokað. Persónulegir "
            L"Microsoft-reikningar geta komið í veg fyrir að stillingunni sé "
            L"framfylgt.\r\n\r\nLokaðu öllum Edge-gluggum og opnaðu vafrann aftur eftir breytingar. Ef "
            L"slökkt er á valkosti eða Pilox er lokað eru vistaðar stillingar vafrans endurheimtar.\r\n\r\n"
            L"ALMENNT\r\nTungumál forrits\r\nVeldu tungumál í stillingum. Breytingin tekur gildi þegar "
            L"stillingunum er beitt og valið helst við næstu ræsingu. Fyrst er notað tungumál "
            L"Windows-viðmótsins eða bandarísk enska.\r\n\r\nVista stillingar á XML-sniði\r\nVistar "
            L"stillingar Pilox og staðsetningu glugga þess í XML-skrá.\r\n\r\nRæsa með Windows\r\nRæsir Pilox"
            L" sjálfkrafa þegar þú skráir þig inn í Windows. Virkjaðu sjálfvirka ræsingu aftur ef þú færir "
            L"forritið í aðra möppu.\r\n\r\nVara við óvistuðum breytingum\r\nÞegar stillingum er lokað með "
            L"óvistaðar breytingar er spurt hvort eigi að vista þær.\r\n\r\nFlytja inn XML… / Flytja út XML…"
            L"\r\nÚtflutningur vistar og virkjar fyrst núverandi val og vistar síðan afrit í valda XML-skrá. "
            L"Innflutningur skiptir vistuðum valkostum út fyrir stillingar úr XML-skrá og virkjar þær strax."
            L"\r\n\r\nHJÁLP\r\nÝttu á F1 í stillingum til að opna hjálpina.\r\n\r\nÍ Hjálp og Um opnar Ctrl+F"
            L" leit, F3 og Shift+F3 finna næstu og fyrri samsvörun og Ctrl+P opnar prentun. Pilox heldur "
            L"áfram að keyra þegar þessum gluggum er lokað.\r\n\r\nLeitar í texta núverandi Hjálpar- eða "
            L"Um-glugga. Hægt er að greina á milli há- og lágstafa, leita að heilum orðum, takmarka samsvörun"
            L" við upphaf eða enda línu, nota reglulegar segðir og leita afturábak.\r\n\r\nSAMHÆFNI\r\nPilox "
            L"er ætlað fyrir Windows 8, Windows Server 2012 og nýrri útgáfur. Sumar aðgerðir krefjast Windows"
            L" 11 x64. Valkostir sem eiga ekki við um kerfið eru gráir og óvirkir."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Nettinnhold uten avrundede hjørner og marger" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skjul distraksjoner og bruk en tom startside" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Behold vinduet åpent når den siste fanen lukkes" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Mikrofonikon i Windows 10-stil" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operasjonen kunne ikke fullføres." },
        LocalizedText{ TXT_EXIT, L"Avslutt" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Norsk (bokmål)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"nb-NO" },
        LocalizedText{ TXT_HELP_TEXT,
            L"BRUK\r\nPilox kjører i systemstatusfeltet. Høyreklikk på ikonet for å åpne menyen.\r\n\r\n"
            L"Innstillinger · Hjelp · Om · Avslutt\r\n\r\nINNSTILLINGER\r\nLagre\r\nLagrer og tar i bruk "
            L"innstillingene og lukker vinduet.\r\n\r\nAvbryt\r\nLukker innstillingene. Hvis du får spørsmål,"
            L" kan du velge om endringene skal lagres.\r\n\r\nBruk\r\nLagrer og tar i bruk innstillingene og "
            L"holder vinduet åpent.\r\n\r\nMusehjulet over faneoverskrifter som ikke får plass, ruller "
            L"overskriftene uten å endre den valgte fanen. Ctrl+Tab bytter til neste fane; Ctrl+Skift+Tab "
            L"bytter til forrige fane.\r\n\r\nVINDUER\r\nAlt+Tab i Windows 10-stil\r\n"
            L"Trykk Alt+Tab for å bytte mellom vinduer med forhåndsvisning. Deaktivering gjenoppretter den "
            L"tidligere vindusbytteren. Krever Windows 11 x64.\r\n\r\nFirkantede vindushjørner\r\nEndrer "
            L"avrundede vindushjørner til firkantede.\r\n\r\nVindusutseende\r\nSystemstandard gjenoppretter "
            L"systemrammen. De andre valgene endrer tittellinjer og rammer i vinduer som støttes. "
            L"Mappevinduer i Filutforsker og konsollvinduer beholder det vanlige utseendet.\r\n\r\n"
            L"OPPGAVELINJE\r\nKompakt oppgavelinje\r\nGjør oppgavelinjen i Windows 11 mer kompakt. "
            L"Deaktivering eller avslutning gjenoppretter det opprinnelige oppsettet. Krever Windows 11 x64."
            L"\r\n\r\nAnimer pilen for skjulte ikoner\r\nDeaktivering holder pilen for skjulte ikoner i ro."
            L"\r\n\r\nMikrofonikon i Windows 10-stil\r\nViser et ikon i Windows 10-stil når mikrofonen er i "
            L"bruk. Alternativet er slått på som standard.\r\n\r\nBruk volumkontrollen i retrostil\r\n"
            L"Avkrysset: den opprinnelige volumkontrollen fra Windows 7. Ikke avkrysset: kontrollen fra "
            L"Windows 10. Krever den kompakte oppgavelinjen.\r\n"
            L"\r\nVed første bruk kan det være nødvendig å laste ned filer fra internett.\r\n\r\nSTART-MENY"
            L"\r\nKompakt Start-meny\r\nViser en Start-meny med fliser i Windows 10-stil. Den fungerer med "
            L"begge oppsett for oppgavelinjen. Deaktivering eller avslutning gjenoppretter forrige modus. "
            L"Krever Windows 11 x64.\r\n\r\nDeaktiver jevn rulling\r\nMusehjulet ruller menyen trinnvis uten "
            L"animasjon.\r\n\r\nVis alltid rullefelt\r\nNødvendige rullefelt i kompakt Start forblir synlige "
            L"uten at pekeren holdes over dem. Slå av for å følge Windows-innstillingen.\r\n\r\nTilby alltid "
            L"å åpne filplasseringen\r\nLegger kommandoen til i hurtigmenyen til appen når Pilox finner filen"
            L" eller mappen.\r\n\r\nInnstillinger-ikon\r\nViser den opprinnelige Innstillinger-knappen i "
            L"venstre kolonne i kompakt Start. Den åpner de samme Windows-innstillingene som Win+I.\r\n\r\n"
            L"FILUTFORSKER\r\nEngasjerende hurtigmenyer fra Windows 10\r\nBruker hurtigmenyer i Windows "
            L"10-stil for filer og mapper. Krever Windows 11 x64.\r\n\r\nSkjul filer og mapper som begynner "
            L"med punktum\r\nSkjuler elementer i Filutforsker som har navn som begynner med punktum, for "
            L"eksempel .git. Oppdater mappen etter at du har endret innstillingen. Slå på visning av skjulte "
            L"elementer for å se dem.\r\n\r\nSkjul tittel og ikon i Filutforsker\r\nSkjuler tittel og ikon i "
            L"tittellinjene til Filutforskers mappevinduer.\r\n\r\nMICROSOFT EDGE\r\nDisse valgene er på som "
            L"standard. Pilox opprettholder de valgte nettleserinnstillingene mens programmet kjører.\r\n\r\n"
            L"Nettinnhold uten avrundede hjørner og marger\r\nFjerner avrundede hjørner og den indre rammen "
            L"på nettsider og justerer faner og adresselinjen. Grafikkrevende nettapper kan kjøre "
            L"langsommere med dette valget.\r\n\r\nSkjul distraksjoner og bruk en tom startside\r\nBruker "
            L"tomme startsider og nye faner. Skjuler Copilot, Rewards, handleforslag og forhåndsvisning av "
            L"faner og undertrykker reklamevarsler og automatisk import fra andre nettlesere. Kjøring i "
            L"bakgrunnen deaktiveres også. Pilox aktiverer utviklermodus for utvidelser for tomme nye faner. "
            L"Modusen forblir aktivert etter at Pilox avsluttes.\r\n\r\nBehold "
            L"vinduet åpent når den siste fanen lukkes\r\nNår den siste nettsidefanen lukkes, forblir et "
            L"vanlig vindu åpent med en ny fane. Krever Edge 159 eller nyere. Gjelder ikke InPrivate eller "
            L"gjestevinduer. Når tomme nye faner er aktivert, forblir vinduet også åpent når "
            L"erstatningsfanen lukkes. Personlige Microsoft-kontoer kan "
            L"hindre at innstillingen håndheves.\r\n\r\nLukk alle Edge-vinduer og åpne nettleseren på nytt "
            L"etter endringer. Hvis du slår av et valg eller avslutter Pilox, gjenopprettes de lagrede "
            L"nettleserinnstillingene.\r\n\r\nGENERELT\r\n"
            L"Programspråk\r\nVelg språk i "
            L"innstillingene. Språket endres når du tar innstillingene i bruk, og valget lagres for senere "
            L"oppstarter. Første gang brukes språket i Windows-grensesnittet eller amerikansk engelsk.\r\n"
            L"\r\nLagre innstillinger i XML\r\nLagrer Pilox-innstillinger og vindusplasseringer i en XML-fil."
            L"\r\n\r\nStart med Windows\r\nStarter Pilox automatisk når du logger på Windows. Aktiver "
            L"automatisk oppstart på nytt hvis du flytter programmet til en annen mappe.\r\n\r\nAdvar om "
            L"ulagrede endringer\r\nNår innstillinger lukkes med ulagrede endringer, blir du spurt om å lagre"
            L" dem.\r\n\r\nImporter XML… / Eksporter XML…\r\nEksport lagrer og tar først i bruk gjeldende "
            L"valg, og lagrer deretter en kopi i den valgte XML-filen. Import erstatter de lagrede valgene "
            L"med innstillinger fra en XML-fil og tar dem i bruk med en gang.\r\n\r\nHJELP\r\nTrykk F1 i "
            L"Innstillinger for å åpne hjelpen.\r\n\r\nI Hjelp og Om åpner Ctrl+F søk, F3 og Skift+F3 finner "
            L"neste og forrige treff, og Ctrl+P åpner utskrift. Pilox fortsetter å kjøre når disse skjemaene "
            L"lukkes.\r\n\r\nSøker i teksten i det gjeldende Hjelp- eller Om-vinduet. Du kan skille mellom "
            L"store og små bokstaver, søke etter hele ord, begrense treff til begynnelsen eller slutten av en"
            L" linje, bruke regulære uttrykk og søke bakover.\r\n\r\nKOMPATIBILITET\r\nPilox er beregnet på "
            L"Windows 8, Windows Server 2012 og nyere. Noen funksjoner krever Windows 11 x64. Alternativer "
            L"som ikke gjelder for systemet, er nedtonet og utilgjengelige."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Webbinnehåll utan rundade hörn och marginaler" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Dölj distraktioner och använd en tom startsida" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Behåll fönstret öppet när den sista fliken stängs" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Mikrofonikon i Windows 10-stil" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Åtgärden kunde inte slutföras." },
        LocalizedText{ TXT_EXIT, L"Avsluta" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Svenska" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sv-SE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ANVÄNDNING\r\nPilox körs i meddelandefältet. Högerklicka på ikonen för att öppna menyn.\r\n\r\n"
            L"Inställningar · Hjälp · Om · Avsluta\r\n\r\nINSTÄLLNINGAR\r\nSpara\r\nSparar och verkställer "
            L"inställningarna och stänger fönstret.\r\n\r\nAvbryt\r\nStänger inställningarna. Om en fråga "
            L"visas kan du välja om ändringarna ska sparas.\r\n\r\nVerkställ\r\nSparar och verkställer "
            L"inställningarna och håller fönstret öppet.\r\n\r\nMushjulet över flikrubriker som inte får "
            L"plats rullar rubrikerna utan att ändra den valda fliken. Ctrl+Tab växlar till nästa flik; "
            L"Ctrl+Skift+Tab växlar till föregående flik.\r\n\r\nFÖNSTER\r\nAlt+Tab i Windows "
            L"10-stil\r\nTryck på Alt+Tab för att växla mellan fönster med förhandsvisningar. Inaktivering "
            L"återställer den tidigare fönsterväxlaren. Kräver Windows 11 x64.\r\n\r\nFyrkantiga fönsterhörn"
            L"\r\nÄndrar rundade fönsterhörn till fyrkantiga.\r\n\r\nFönsterutseende\r\nSystemstandard "
            L"återställer systemramen. De övriga alternativen ändrar namnlister och ramar i fönster som "
            L"stöds. Mappfönster i Utforskaren och konsolfönster behåller sitt vanliga utseende.\r\n\r\n"
            L"AKTIVITETSFÄLT\r\nKompakt aktivitetsfält\r\nGör aktivitetsfältet i Windows 11 mer kompakt. "
            L"Inaktivering eller avslut återställer den ursprungliga layouten. Kräver Windows 11 x64.\r\n\r\n"
            L"Animera pilen för dolda ikoner\r\nOm alternativet stängs av förblir pilen för dolda ikoner "
            L"stilla.\r\n\r\nMikrofonikon i Windows 10-stil\r\nVisar en ikon i Windows 10-stil när mikrofonen"
            L" används. Alternativet är aktiverat som standard.\r\n\r\nAnvänd volymkontrollen i retrostil\r\n"
            L"Markerat: den ursprungliga volymkontrollen i Windows 7. Avmarkerat: kontrollen i Windows 10. "
            L"Kräver det kompakta aktivitetsfältet.\r\n\r\n"
            L"Vid första användningen kan filer behöva hämtas från internet.\r\n\r\nSTART-MENYN\r\nKompakt "
            L"Start-meny\r\nVisar en Start-meny med paneler i Windows 10-stil. Den fungerar med båda "
            L"layouterna för aktivitetsfältet. Avaktivering eller avslutning återställer föregående läge. "
            L"Kräver Windows 11 x64.\r\n\r\nInaktivera mjuk rullning\r\nMushjulet rullar menyn stegvis utan "
            L"animering.\r\n\r\nVisa alltid rullningslister\r\nI kompakt Start förblir nödvändiga "
            L"rullningslister synliga utan att muspekaren hålls över dem. Stäng av för att följa "
            L"Windows-inställningen.\r\n\r\nErbjud alltid att öppna filsökvägen\r\nLägger till kommandot i "
            L"appens snabbmeny när Pilox kan hitta filen eller mappen.\r\n\r\nIkonen Inställningar\r\nVisar "
            L"den ursprungliga knappen Inställningar i vänsterspalten i kompakt Start. Den öppnar samma "
            L"Windows-inställningar som Win+I.\r\n\r\nUTFORSKAREN\r\nWindows 10:s immersiva snabbmenyer\r\n"
            L"Använder snabbmenyer i Windows 10-stil för filer och mappar. Kräver Windows 11 x64.\r\n\r\nDölj"
            L" filer och mappar som börjar med en punkt\r\nDöljer objekt i Utforskaren vars namn börjar med "
            L"en punkt, till exempel .git. Uppdatera mappen när du har ändrat inställningen. Aktivera visning"
            L" av dolda objekt för att se dem.\r\n\r\nDölj Utforskarens titel och ikon\r\nDöljer titel och "
            L"ikon i namnlisterna på Utforskarens mappfönster.\r\n\r\nMICROSOFT EDGE\r\nDe här alternativen "
            L"är aktiverade som standard. Pilox upprätthåller de valda webbläsarinställningarna medan "
            L"programmet körs.\r\n\r\nWebbinnehåll utan rundade hörn och marginaler\r\nTar bort rundade hörn "
            L"och den inre ramen på webbsidor och justerar flikar och adressfältet. Grafikintensiva "
            L"webbappar kan köras långsammare med det här alternativet.\r\n\r\nDölj distraktioner och använd "
            L"en tom startsida\r\nAnvänder tomma startsidor och nya flikar. Döljer Copilot, Rewards, "
            L"shoppingförslag och förhandsvisningar av flikar och förhindrar reklammeddelanden och "
            L"automatisk import från andra webbläsare. Även körning i bakgrunden inaktiveras. Pilox "
            L"aktiverar utvecklarläge för tillägg för tomma nya flikar. Läget förblir aktiverat när Pilox "
            L"avslutas.\r\n\r\nBehåll fönstret öppet när den "
            L"sista fliken "
            L"stängs\r\nNär den sista webbsidesfliken stängs förblir ett vanligt fönster öppet med en ny "
            L"flik. Kräver Edge 159 eller senare. Gäller inte InPrivate eller gästfönster. Med tomma nya "
            L"flikar aktiverade förblir fönstret även öppet när ersättningsfliken stängs. Personliga "
            L"Microsoft-konton kan hindra att inställningen "
            L"tillämpas.\r\n\r\nStäng alla Edge-fönster och öppna webbläsaren igen efter ändringar. Om du "
            L"stänger av ett alternativ eller avslutar Pilox återställs de sparade "
            L"webbläsarinställningarna.\r\n\r\nALLMÄNT\r\nProgramspråk\r\nVälj språk i"
            L" inställningarna. Språket ändras när du verkställer inställningarna och valet sparas till "
            L"kommande starter. Första gången används Windows-gränssnittets språk eller amerikansk engelska."
            L"\r\n\r\nSpara inställningar i XML\r\nSparar Pilox inställningar och fönsterpositioner i en "
            L"XML-fil.\r\n\r\nStarta med Windows\r\nStartar Pilox automatiskt när du loggar in i Windows. "
            L"Aktivera automatisk start igen om du flyttar programmet till en annan mapp.\r\n\r\nVarna för "
            L"osparade ändringar\r\nNär inställningarna stängs med osparade ändringar visas en fråga om de "
            L"ska sparas.\r\n\r\nImportera XML… / Exportera XML…\r\nExport sparar och verkställer först de "
            L"aktuella valen och sparar sedan en kopia i den valda XML-filen. Import ersätter de sparade "
            L"valen med inställningar från en XML-fil och verkställer dem direkt.\r\n\r\nHJÄLP\r\nTryck på F1"
            L" i Inställningar för att öppna hjälpen.\r\n\r\nI Hjälp och Om öppnar Ctrl+F sökning, F3 och "
            L"Skift+F3 hittar nästa och föregående träff och Ctrl+P öppnar utskrift. Pilox fortsätter att "
            L"köras när dessa formulär stängs.\r\n\r\nSöker i texten i det aktuella Hjälp- eller Om-fönstret."
            L" Du kan skilja mellan stora och små bokstäver, söka efter hela ord, begränsa träffar till "
            L"början eller slutet av en rad, använda reguljära uttryck och söka bakåt.\r\n\r\nKOMPATIBILITET"
            L"\r\nPilox är avsett för Windows 8, Windows Server 2012 och senare. Vissa funktioner kräver "
            L"Windows 11 x64. Alternativ som inte gäller för systemet är nedtonade och otillgängliga."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE,
            L"Web içeriğinde yuvarlatılmış köşeleri ve kenar boşluklarını kaldır"
        },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Dikkat dağıtan özellikleri gizle ve boş giriş sayfası kullan" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Son sekme kapatıldığında pencereyi açık tut" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10 tarzı mikrofon simgesi" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"İşlem tamamlanamadı." },
        LocalizedText{ TXT_EXIT, L"Çıkış" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Türkçe" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"tr-TR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KULLANIM\r\nPilox bildirim alanında çalışır. Menüyü açmak için simgesine sağ tıklayın.\r\n\r\n"
            L"Ayarlar · Yardım · Hakkında · Çıkış\r\n\r\nAYARLAR\r\nKaydet\r\nAyarları kaydeder, uygular ve "
            L"pencereyi kapatır.\r\n\r\nİptal\r\nAyarları kapatır. Sorulduğunda bekleyen değişiklikleri "
            L"kaydetmeyi veya atmayı seçebilirsiniz.\r\n\r\nUygula\r\nAyarları kaydeder, uygular ve pencereyi"
            L" açık tutar.\r\n\r\nTaşan sekme başlıkları üzerindeki fare tekerleği, seçili sekmeyi "
            L"değiştirmeden başlıkları kaydırır. Ctrl+Tab sonraki sekmeye; Ctrl+Shift+Tab önceki sekmeye "
            L"geçer.\r\n\r\nPENCERELER\r\nWindows 10 tarzında Alt+Tab\r\n"
            L"Pencereler arasında önizlemelerle geçiş yapmak için Alt+Tab’a basın. Kapatıldığında önceki "
            L"değiştirici geri yüklenir. Windows 11 x64 gerektirir.\r\n\r\nKare pencere köşeleri\r\n"
            L"Yuvarlatılmış pencere köşelerini keskin köşelere dönüştürür.\r\n\r\nPencere görünümü\r\nSistem,"
            L" sistem çerçevesini geri yükler. Diğer seçenekler desteklenen pencerelerin başlık çubuklarını "
            L"ve çerçevelerini değiştirir. Dosya Gezgini klasör pencereleri ve konsol pencereleri normal "
            L"görünümlerini korur.\r\n\r\nGÖREV ÇUBUĞU\r\nKompakt görev çubuğu\r\nWindows 11 görev çubuğunu "
            L"daha kompakt hâle getirir. Kapatma veya çıkış özgün düzeni geri yükler. Windows 11 x64 "
            L"gerektirir.\r\n\r\nGizli simgeler okunu canlandır\r\nKapatıldığında gizli simgeler oku sabit "
            L"kalır.\r\n\r\nWindows 10 tarzı mikrofon simgesi\r\nMikrofon kullanıldığında Windows 10 tarzı "
            L"bir simge gösterir. Bu seçenek varsayılan olarak açıktır.\r\n\r\nRetro ses düzeyi denetimini "
            L"kullan\r\nİşaretli: özgün Windows 7 ses denetimi. İşaretsiz: Windows 10 denetimi. Kompakt görev"
            L" çubuğu gerektirir.\r\n\r\nİlk "
            L"kullanımda gerekli dosyaların internetten indirilmesi gerekebilir.\r\n\r\nBAŞLAT MENÜSÜ\r\n"
            L"Kompakt Başlat menüsü\r\nKutucuklu, Windows 10 tarzı bir Başlat menüsü gösterir. Her iki görev "
            L"çubuğu düzeniyle de çalışır. Devre dışı bırakmak veya çıkmak önceki modu geri yükler. Windows "
            L"11 x64 gerektirir.\r\n\r\nYumuşak kaydırmayı devre dışı bırak\r\nFare tekerleği menüyü "
            L"animasyonsuz olarak adım adım kaydırır.\r\n\r\nKaydırma çubuklarını her zaman göster\r\nKompakt"
            L" Başlat’ta gerekli kaydırma çubukları, imleç üzerine getirilmeden görünür kalır. Windows "
            L"ayarını izlemek için kapatın.\r\n\r\nDosya konumunu açmayı her zaman sun\r\nPilox uygulamanın "
            L"dosyasını veya klasörünü bulabildiğinde komutu sağ tıklama menüsüne ekler.\r\n\r\nAyarlar "
            L"simgesi\r\nKompakt Başlat’ın sol sütununda özgün Ayarlar düğmesini gösterir. Win+I ile aynı "
            L"Windows Ayarlarını açar.\r\n\r\nDOSYA GEZGİNİ\r\nWindows 10 sürükleyici bağlam menüleri\r\n"
            L"Dosya ve klasörler için Windows 10 tarzı bağlam menülerini kullanır. Windows 11 x64 gerektirir."
            L"\r\n\r\nNoktayla başlayan dosya ve klasörleri gizle\r\nDosya Gezgini’nde adı noktayla başlayan "
            L"öğeleri gizler, örneğin .git. Ayarı değiştirdikten sonra klasörü yenileyin. Bu öğeleri görmek "
            L"için gizli öğeleri göstermeyi etkinleştirin.\r\n\r\nDosya Gezgini başlığını ve simgesini gizle"
            L"\r\nDosya Gezgini klasör pencerelerinin başlık çubuklarındaki başlığı ve simgeyi gizler.\r\n"
            L"\r\nMICROSOFT EDGE\r\nBu seçenekler varsayılan olarak açıktır. Pilox çalışırken seçilen "
            L"tarayıcı ayarlarını korur.\r\n\r\nWeb içeriğinde yuvarlatılmış köşeleri ve kenar boşluklarını "
            L"kaldır\r\nWeb sayfalarının yuvarlatılmış köşelerini ve iç çerçevesini kaldırır, sekmeleri ve "
            L"adres çubuğunu düzenler. Yoğun grafik kullanan web uygulamaları bu seçenekle daha yavaş "
            L"çalışabilir.\r\n\r\nDikkat dağıtan özellikleri gizle ve boş giriş sayfası kullan\r\nBoş "
            L"başlangıç sayfaları ve yeni sekmeler kullanır. Copilot, Rewards, alışveriş önerileri ve sekme "
            L"önizlemelerini gizler; tanıtım istemlerini ve diğer tarayıcılardan otomatik içe aktarmayı "
            L"engeller. Arka planda çalışmayı da devre dışı bırakır. Pilox, boş yeni sekmeler için uzantı "
            L"geliştirici modunu etkinleştirir. Pilox kapatıldıktan sonra bu mod etkin kalır.\r\n\r\nSon "
            L"sekme kapatıldığında pencereyi açık tut\r\n"
            L"Son web sayfası sekmesi "
            L"kapatıldığında normal pencere yeni bir sekmeyle açık kalır. Edge 159 veya sonrası gerekir. "
            L"InPrivate veya konuk pencereleri için geçerli değildir. Boş yeni sekmeler etkinse yerine "
            L"açılan sekme kapatıldığında da pencere açık kalır. Kişisel Microsoft hesapları bu ayarın "
            L"zorlanmasını engelleyebilir.\r\n\r\nBu "
            L"seçenekleri değiştirdikten sonra tüm Edge pencerelerini kapatıp tarayıcıyı yeniden açın. Bir "
            L"seçeneği kapatmak veya Pilox'tan çıkmak, kaydedilen tarayıcı ayarlarını geri yükler.\r\n\r\n"
            L"GENEL\r\nUygulama dili\r\nDili ayarlardan seçin. Değişiklik, ayarları "
            L"uyguladığınızda hemen"
            L" geçerli olur ve sonraki açılışlar için kaydedilir. Başlangıçta Windows arayüzünün dili, "
            L"desteklenmiyorsa ABD İngilizcesi kullanılır.\r\n\r\nAyarları XML biçiminde kaydet\r\nPilox "
            L"ayarlarını ve pencere konumlarını bir XML dosyasına kaydeder.\r\n\r\nWindows ile başlat\r\n"
            L"Windows oturumu açıldığında Pilox’u otomatik olarak başlatır. Programı başka bir klasöre "
            L"taşıdıktan sonra otomatik başlatmayı yeniden etkinleştirin.\r\n\r\nKaydedilmemiş değişiklikler "
            L"için uyar\r\nKaydedilmemiş değişikliklerle ayarlar kapatılırken değişikliklerin kaydedilip "
            L"kaydedilmeyeceği sorulur.\r\n\r\nXML içe aktar… / XML dışa aktar…\r\nDışa aktarma önce geçerli "
            L"seçimleri kaydedip uygular, ardından seçilen XML dosyasına bir kopyasını kaydeder. İçe aktarma,"
            L" kaydedilmiş seçimleri XML dosyasındaki ayarlarla değiştirir ve hemen uygular.\r\n\r\nYARDIM"
            L"\r\nYardımı açmak için Ayarlar’da F1’e basın.\r\n\r\nYardım ve Hakkında pencerelerinde Ctrl+F "
            L"aramayı açar, F3 ve Shift+F3 sonraki ve önceki eşleşmeyi bulur, Ctrl+P yazdırmayı açar. Bu "
            L"pencereleri kapatmak Pilox’u kapatmaz.\r\n\r\nGeçerli Yardım veya Hakkında penceresindeki metni"
            L" arar. Büyük/küçük harfe duyarlı arama, tam sözcük arama, satır başı veya sonuyla sınırlama, "
            L"düzenli ifade kullanımı ve geriye doğru arama seçenekleri vardır.\r\n\r\nUYUMLULUK\r\nPilox, "
            L"Windows 8, Windows Server 2012 ve sonrası için tasarlanmıştır. Bazı özellikler Windows 11 x64 "
            L"gerektirir. Sisteme uygulanamayan seçenekler gri ve devre dışı gösterilir."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Veebisisu ilma ümarate nurkade ja veeristeta" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Peida segavad funktsioonid ja kasuta tühja avalehte" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Hoia aken viimase vahelehe sulgemisel avatuna" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10 stiilis mikrofoniikoon" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimingut ei õnnestunud lõpule viia." },
        LocalizedText{ TXT_EXIT, L"Välju" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Eesti" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"et-EE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KASUTAMINE\r\nPilox töötab teavitusalal. Menüü avamiseks paremklõpsake selle ikoonil.\r\n\r\n"
            L"Sätted · Spikker · Teave · Välju\r\n\r\nSÄTTED\r\nSalvesta\r\nSalvestab ja rakendab sätted ning"
            L" sulgeb akna.\r\n\r\nLoobu\r\nSulgeb sätted. Kui küsitakse kinnitust, saate valida, kas "
            L"muudatused salvestada.\r\n\r\nRakenda\r\nSalvestab ja rakendab sätted ning jätab akna avatuks."
            L"\r\n\r\nHiireratas üleulatuvate vahekaardipäiste kohal kerib päiseid valitud vahekaarti "
            L"muutmata. Ctrl+Tab viib järgmisele vahelehele; Ctrl+Shift+Tab viib eelmisele "
            L"vahelehele.\r\n\r\nAKNAD\r\nAlt+Tab Windows 10 stiilis\r\nVajutage Alt+Tab, et akende vahel "
            L"liikudes näha nende eelvaateid. Väljalülitamine taastab eelmise aknavahetaja. Vajalik on "
            L"Windows 11 x64.\r\n\r\nKandilised aknanurgad\r\nMuudab ümarad aknanurgad kandiliseks.\r\n\r\n"
            L"Akende kujundus\r\nSüsteemne taastab süsteemi aknaraami. Muud valikud muudavad toetatud akende "
            L"tiitliribasid ja raame. Failihalduri kaustaaknad ja konsooliaknad säilitavad tavapärase "
            L"välimuse.\r\n\r\nTEGUMIRIBA\r\nKompaktne tegumiriba\r\nMuudab Windows 11 tegumiriba "
            L"kompaktsemaks. Keelamine või väljumine taastab algse paigutuse. Vajalik on Windows 11 x64.\r\n"
            L"\r\nAnimeeri peidetud ikoonide noolt\r\nKeelamisel jääb peidetud ikoonide nool liikumatuks.\r\n"
            L"\r\nWindows 10 stiilis mikrofoniikoon\r\nKuvab Windows 10 stiilis ikooni, kui mikrofon on "
            L"kasutusel. Valik on vaikimisi sisse lülitatud.\r\n\r\nKasuta retrostiilis helitugevuse "
            L"regulaatorit\r\nMärgitud: Windows 7 algne helitugevuse juhtimine. Märkimata: Windows 10 "
            L"juhtimine. Vajab kompaktset tegumiriba.\r\n\r\nEsimesel "
            L"kasutamisel võib olla vaja faile internetist alla laadida.\r\n\r\nMENÜÜ START\r\nKompaktne "
            L"Start-menüü\r\nKuvab Windows 10 stiilis paanidega Start-menüü. See töötab tegumiriba mõlema "
            L"paigutusega. Väljalülitamine või väljumine taastab eelmise režiimi. Vajalik on Windows 11 x64."
            L"\r\n\r\nKeela sujuv kerimine\r\nHiireratas kerib menüüd sammhaaval ilma animatsioonita.\r\n\r\n"
            L"Kuva kerimisribad alati\r\nKompaktses Start-menüüs jäävad vajalikud kerimisribad nähtavaks ka "
            L"ilma hiirega osutamata. Lülita välja, et järgida Windowsi sätet.\r\n\r\nPaku alati faili "
            L"asukoha avamist\r\nLisab käsu rakenduse kontekstimenüüsse, kui Pilox leiab selle faili või "
            L"kausta.\r\n\r\nSätete ikoon\r\nKuvab kompaktse Start-menüü vasakus veerus algse sätete nupu. "
            L"See avab samad Windowsi sätted nagu Win+I.\r\n\r\nFAILIHALDUR\r\nWindows 10 kaasahaaravad "
            L"kontekstimenüüd\r\nKasutab failide ja kaustade jaoks Windows 10 stiilis kontekstimenüüsid. "
            L"Vajalik on Windows 11 x64.\r\n\r\nPeida punktiga algavad failid ja kaustad\r\nPeidab "
            L"failihalduris üksused, mille nimi algab punktiga, näiteks .git. Pärast sätte muutmist "
            L"värskendage kausta. Nende üksuste nägemiseks lülitage sisse peidetud üksuste kuvamine.\r\n\r\n"
            L"Peida Exploreri pealkiri ja ikoon\r\nPeidab tiitli ja ikooni File Exploreri kaustaakende "
            L"tiitliribadel.\r\n\r\nMICROSOFT EDGE\r\nNeed valikud on vaikimisi sisse lülitatud. Pilox hoiab "
            L"valitud brauseriseaded kehtivana kogu töötamise ajal.\r\n\r\nVeebisisu ilma ümarate nurkade ja "
            L"veeristeta\r\nEemaldab veebilehtede ümarad nurgad ja sisemise raami ning muudab vahelehtede ja "
            L"aadressiriba välimust. Graafikamahukad veebirakendused võivad selle valikuga aeglasemalt "
            L"töötada.\r\n\r\nPeida segavad funktsioonid ja kasuta tühja avalehte\r\nKasutab tühje avalehti "
            L"ja uusi vahelehti. Peidab Copiloti, Rewardsi, ostusoovitused ja vahelehtede eelvaated ning "
            L"tõkestab reklaamteated ja automaatse importimise teistest brauseritest. See keelab ka taustal "
            L"töötamise. Pilox lubab tühjade uute vahelehtede jaoks laienduste arendajarežiimi. See režiim "
            L"jääb lubatuks ka pärast Piloxi sulgemist.\r\n\r\nHoia aken "
            L"viimase vahelehe sulgemisel avatuna\r\nViimase veebilehe vahelehe sulgemisel jääb tavaline "
            L"aken uue vahelehega avatuks. Vajab Edge’i versiooni 159 või uuemat. Ei kehti InPrivate’i ega "
            L"külalisakende kohta. Kui tühjad uued vahelehed on lubatud, jääb aken avatuks ka "
            L"asendusvahelehe sulgemisel. Isiklikud Microsofti kontod võivad "
            L"selle sätte jõustamist takistada.\r\n\r\nPärast nende valikute muutmist sulgege kõik Edge’i "
            L"aknad ja avage brauser uuesti. Valiku väljalülitamine või Piloxi sulgemine taastab salvestatud "
            L"brauseriseaded.\r\n\r\nÜLDINE\r\n"
            L"Rakenduse keel\r\nValige keel sätetest. Keel muutub sätete "
            L"rakendamisel ja valik salvestatakse järgmisteks käivitusteks. Algul kasutatakse Windowsi "
            L"kasutajaliidese keelt või USA inglise keelt.\r\n\r\nSalvesta sätted XML-vormingus\r\nSalvestab "
            L"Piloxi sätted ja akende asukohad XML-faili.\r\n\r\nKäivita koos Windowsiga\r\nKäivitab Piloxi "
            L"automaatselt Windowsi sisselogimisel. Kui teisaldate programmi teise kausta, lubage automaatne "
            L"käivitamine uuesti.\r\n\r\nHoiata salvestamata muudatuste eest\r\nSalvestamata muudatustega "
            L"sätete sulgemisel küsitakse, kas muudatused salvestada.\r\n\r\nImpordi XML… / Ekspordi XML…\r\n"
            L"Eksport salvestab ja rakendab kõigepealt praegused valikud ning salvestab seejärel koopia "
            L"valitud XML-faili. Import asendab salvestatud valikud XML-faili sätetega ja rakendab need kohe."
            L"\r\n\r\nSPIKKER\r\nSpikri avamiseks vajutage sätetes F1.\r\n\r\nSpikris ja teabeaknas avab "
            L"Ctrl+F otsingu, F3 ja Shift+F3 leiavad järgmise ja eelmise vaste ning Ctrl+P avab printimise. "
            L"Nende akende sulgemine ei sulge Piloxit.\r\n\r\nOtsib teksti praeguses spikri- või teabeaknas. "
            L"Saate eristada suurtähti, otsida terveid sõnu, piirata vasteid rea alguse või lõpuga, kasutada "
            L"regulaaravaldisi ja otsida tagasisuunas.\r\n\r\nÜHILDUVUS\r\nPilox on mõeldud Windows 8, "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Ábhar gréasáin gan coirnéil chruinne ná imeall" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Folaigh seachráin agus úsáid leathanach baile bán" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Coinnigh an fhuinneog ar oscailt tar éis an chluaisín deiridh" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Deilbhín micreafóin i stíl Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Níorbh fhéidir an oibríocht a chríochnú." },
        LocalizedText{ TXT_EXIT, L"Scoir" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Gaeilge" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ga-IE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ÚSÁID\r\nRitheann Pilox sa limistéar fógraí. Deaschliceáil ar a dheilbhín chun an roghchlár a "
            L"oscailt.\r\n\r\nSocruithe · Cabhair · Maidir leis · Scoir\r\n\r\nSOCRUITHE\r\nSábháil\r\n"
            L"Sábhálann agus cuireann sé na socruithe i bhfeidhm, agus dúnann sé an fhuinneog.\r\n\r\n"
            L"Cealaigh\r\nDúnann sé na socruithe. Má iarrtar ort é, is féidir na hathruithe a shábháil nó a "
            L"chaitheamh i leataobh.\r\n\r\nCuir i bhfeidhm\r\nSábhálann agus cuireann sé na socruithe i "
            L"bhfeidhm, agus coinníonn sé an fhuinneog ar oscailt.\r\n\r\nScrollálann roth na luiche thar "
            L"cheanntásca cluaisíní nach bhfuil spás dóibh gan an cluaisín roghnaithe a athrú. Téann "
            L"Ctrl+Tab go dtí an chéad chluaisín eile; téann Ctrl+Shift+Tab go dtí an cluaisín "
            L"roimhe.\r\n\r\n"
            L"FUINNEOGA\r\nAlt+Tab i stíl Windows 10\r\nBrúigh Alt+Tab chun aistriú idir fuinneoga le "
            L"réamhamhairc. Athchóirítear an seanmhalartóir nuair a dhíchumasaítear é. Teastaíonn Windows 11 "
            L"x64.\r\n\r\nCúinní cearnacha fuinneog\r\nAthraíonn sé coirnéil chruinne fuinneog go coirnéil "
            L"chearnacha.\r\n\r\nCuma na bhfuinneog\r\nAthchóiríonn Réamhshocrú córais fráma an chórais. "
            L"Athraíonn na roghanna eile barraí teidil agus frámaí fuinneog a dtacaítear leo. Coinníonn "
            L"fuinneoga fillteán an Taiscéalaí agus fuinneoga an chonsóil a ngnáthchuma.\r\n\r\nTASCBHARRA"
            L"\r\nTascbharra dlúth\r\nDéanann sé tascbharra Windows 11 níos dlúithe. Athchóirítear an leagan "
            L"amach bunaidh nuair a dhíchumasaítear é nó nuair a scoirtear. Teastaíonn Windows 11 x64.\r\n"
            L"\r\nBeoigh saighead na ndeilbhíní folaithe\r\nFágann díchumasú an tsaighead deilbhíní folaithe "
            L"ina stad.\r\n\r\nDeilbhín micreafóin i stíl Windows 10\r\nTaispeánann sé deilbhín i stíl "
            L"Windows 10 nuair a bhíonn an micreafón in úsáid. Bíonn an rogha seo ar siúl de réir "
            L"réamhshocraithe.\r\n\r\nÚsáid an rialtán fuaime i stíl retró\r\nTiceáilte: bunrialtán airde "
            L"fuaime Windows 7. Gan tic: rialtán Windows 10. Teastaíonn an tascbharra dlúth.\r\n\r\nAr an "
            L"gcéad "
            L"úsáid, d’fhéadfadh go mbeadh gá comhaid a íoslódáil ón idirlíon.\r\n\r\nROGHCHLÁR TOSAIGH\r\n"
            L"Roghchlár Tosaigh dlúth\r\nTaispeánann sé roghchlár Tosaigh le tíleanna i stíl Windows 10. "
            L"Oibríonn sé leis an dá leagan amach den tascbharra. Athchóirítear an modh roimhe nuair a "
            L"dhíchumasaítear é nó nuair a scoirtear. Teastaíonn Windows 11 x64.\r\n\r\nDíchumasaigh scrollú "
            L"mín\r\nScrollaíonn roth na luiche an roghchlár céim ar chéim, gan bheochan.\r\n\r\nTaispeáin "
            L"barraí scrollaithe i gcónaí\r\nFanann barraí scrollaithe riachtanacha le feiceáil i Start dlúth"
            L" gan an pointeoir a chur os a gcionn. Díchumasaigh é chun socrú Windows a leanúint.\r\n\r\n"
            L"Tairg suíomh an chomhaid a oscailt i gcónaí\r\nCuireann sé an t-ordú le roghchlár deaschliceála"
            L" an aip más féidir le Pilox a comhad nó a fillteán a aimsiú.\r\n\r\nDeilbhín Socruithe\r\n"
            L"Taispeánann sé an cnaipe Socruithe bunaidh sa cholún ar chlé de Start dlúth. Osclaíonn sé na "
            L"Socruithe Windows céanna le Win+I.\r\n\r\nTAISCÉALAÍ\r\nRoghchláir chomhthéacs tumthacha "
            L"Windows 10\r\nÚsáideann sé roghchláir chomhthéacs i stíl Windows 10 do chomhaid agus fillteáin."
            L" Teastaíonn Windows 11 x64.\r\n\r\nFolaigh comhaid agus fillteáin a thosaíonn le ponc\r\n"
            L"Folaíonn sé míreanna sa Taiscéalaí a dtosaíonn a n-ainm le ponc, mar shampla .git. Athnuaigh an"
            L" fillteán tar éis an socrú a athrú. Cas air taispeáint na míreanna folaithe chun iad a "
            L"fheiceáil.\r\n\r\nFolaigh teideal agus deilbhín Explorer\r\nFolaíonn sé an teideal agus an "
            L"deilbhín i mbarraí teidil fhuinneoga fillteán an Taiscéalaí.\r\n\r\nMICROSOFT EDGE\r\nTá na "
            L"roghanna seo ar siúl de réir réamhshocraithe. Coinníonn Pilox na socruithe roghnaithe "
            L"brabhsálaí i bhfeidhm agus é ag rith.\r\n\r\nÁbhar gréasáin gan coirnéil chruinne ná imeall\r\n"
            L"Baineann sé cúinní cruinnithe agus an fráma istigh de leathanaigh ghréasáin agus athraíonn sé "
            L"na cluaisíní agus an barra seoltaí. D’fhéadfadh aipeanna gréasáin le grafaicí troma a bheith "
            L"níos moille.\r\n\r\nFolaigh seachráin agus úsáid leathanach baile bán\r\nÚsáideann sé "
            L"leathanaigh tosaigh agus cluaisíní nua bána. Folaíonn sé Copilot, Rewards, moltaí "
            L"siopadóireachta agus réamhamhairc cluaisíní, agus cuireann sé cosc ar theachtaireachtaí "
            L"fógraíochta agus ar iompórtáil uathoibríoch ó bhrabhsálaithe eile. Díchumasaíonn sé rith sa "
            L"chúlra freisin. Cumasaíonn Pilox mód forbróra na síntí le haghaidh cluaisíní nua folmha. "
            L"Fanann an mód seo cumasaithe tar éis Pilox a dhúnadh.\r\n\r\nCoinnigh an "
            L"fhuinneog ar oscailt tar éis an chluaisín deiridh\r\nMá dhúntar an cluaisín deiridh le "
            L"leathanach gréasáin, fanann gnáthfhuinneog ar oscailt le cluaisín nua. Teastaíonn Edge 159 nó "
            L"níos nuaí. Ní bhaineann sé le InPrivate ná le fuinneoga aoi. Má tá cluaisíní nua folmha "
            L"cumasaithe, fanann an fhuinneog ar oscailt freisin nuair a dhúntar an cluaisín ionaid. "
            L"D’fhéadfadh cuntais phearsanta Microsoft cosc a chur ar fhorfheidhmiú an "
            L"tsocraithe.\r\n\r\nTar éis na roghanna seo a athrú, dún gach fuinneog Edge agus oscail an "
            L"brabhsálaí arís. Má mhúchann tú rogha nó má scoireann tú de Pilox, athchóirítear na socruithe "
            L"brabhsálaí sábháilte.\r\n\r\nGINEARÁLTA\r\nTeanga an "
            L"fheidhmchláir\r\nRoghnaigh an teanga sna socruithe. Athraíonn sí nuair a chuireann tú na "
            L"socruithe i bhfeidhm agus coinnítear an rogha do thosuithe ina dhiaidh sin. Úsáidtear teanga "
            L"chomhéadan Windows ar dtús, nó Béarla SAM mura dtacaítear léi.\r\n\r\nSábháil socruithe in XML"
            L"\r\nSábhálann sé socruithe Pilox agus suíomhanna a chuid fuinneog i gcomhad XML.\r\n\r\nTosaigh"
            L" le Windows\r\nTosaíonn sé Pilox go huathoibríoch nuair a shíníonn tú isteach i Windows. Má "
            L"bhogann tú an clár go fillteán eile, cumasaigh an tosú uathoibríoch arís.\r\n\r\nTabhair "
            L"rabhadh faoi athruithe gan sábháil\r\nNuair a dhúntar Socruithe le hathruithe gan sábháil, "
            L"fiafraítear an bhfuil siad le sábháil.\r\n\r\nIompórtáil XML… / Easpórtáil XML…\r\nSábhálann "
            L"easpórtáil na roghanna reatha agus cuireann sí i bhfeidhm iad ar dtús, ansin sábhálann sí cóip "
            L"sa chomhad XML roghnaithe. Cuireann iompórtáil socruithe ó chomhad XML in ionad na roghanna "
            L"sábháilte agus cuireann sí i bhfeidhm iad láithreach.\r\n\r\nCABHAIR\r\nBrúigh F1 sna Socruithe"
            L" chun Cabhair a oscailt.\r\n\r\nIn Cabhair agus Maidir leis, osclaíonn Ctrl+F an cuardach, "
            L"aimsíonn F3 agus Shift+F3 an chéad mheaitseáil eile agus an mheaitseáil roimhe, agus osclaíonn "
            L"Ctrl+P priontáil. Leanann Pilox ag rith nuair a dhúntar na foirmeacha seo.\r\n\r\nCuardaíonn sé"
            L" téacs san fhuinneog reatha Cabhair nó Maidir leis. Is féidir cás litreacha nó focail iomlána a"
            L" mheaitseáil, torthaí a theorannú do thús nó deireadh líne, slonn rialta a úsáid agus cuardach "
            L"siar.\r\n\r\nCOMHOIRIÚNACHT\r\nTá Pilox dírithe ar Windows 8, Windows Server 2012 agus "
            L"leaganacha níos nuaí. Teastaíonn Windows 11 x64 ó roinnt gnéithe. Bíonn roghanna nach mbaineann"
            L" leis an gcóras liath agus díchumasaithe."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Žiniatinklio turinys be užapvalintų kampų ir paraščių" },
        LocalizedText{ TXT_EDGE_SIMPLIFY,
            L"Slėpti dėmesį blaškančias funkcijas ir naudoti tuščią pradžios puslapį"
        },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Uždarius paskutinę kortelę palikti langą atvertą" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"„Windows 10“ stiliaus mikrofono piktograma" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Nepavyko užbaigti operacijos." },
        LocalizedText{ TXT_EXIT, L"Išeiti" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Lietuvių" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"lt-LT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"NAUDOJIMAS\r\n„Pilox“ veikia pranešimų srityje. Meniu atversite dešiniuoju pelės mygtuku "
            L"spustelėję jo piktogramą.\r\n\r\nParametrai · Žinynas · Apie · Išeiti\r\n\r\nPARAMETRAI\r\n"
            L"Įrašyti\r\nIšsaugo ir pritaiko nuostatas bei užveria langą.\r\n\r\nAtšaukti\r\nUžveria "
            L"nuostatas. Jei rodoma užklausa, galite išsaugoti arba atmesti pakeitimus.\r\n\r\nTaikyti\r\n"
            L"Išsaugo ir pritaiko nuostatas bei palieka langą atvertą.\r\n\r\nPelės ratukas virš netelpančių "
            L"skirtukų antraščių jas slenka nekeisdamas pasirinkto skirtuko. Ctrl+Tab perjungia į kitą "
            L"kortelę; Ctrl+Shift+Tab perjungia į ankstesnę kortelę.\r\n\r\nLANGAI\r\nWindows 10 "
            L"stiliaus Alt+Tab\r\nPaspauskite Alt+Tab, kad perjungtumėte langus su peržiūromis. Išjungus "
            L"atkuriamas ankstesnis perjungiklis. Reikia Windows 11 x64.\r\n\r\nStatūs langų kampai\r\n"
            L"Pakeičia užapvalintus langų kampus stačiais.\r\n\r\nLangų išvaizda\r\n„Sistemos“ atkuria "
            L"sistemos rėmelį. Kitos parinktys keičia palaikomų langų pavadinimo juostas ir rėmelius. Failų "
            L"naršyklės aplankų langai ir konsolės langai išlaiko įprastą išvaizdą.\r\n\r\nUŽDUOČIŲ JUOSTA"
            L"\r\nKompaktiška užduočių juosta\r\nPadaro „Windows 11“ užduočių juostą kompaktiškesnę. Išjungus"
            L" ar užvėrus atkuriamas pradinis išdėstymas. Reikia Windows 11 x64.\r\n\r\nAnimuoti paslėptų "
            L"piktogramų rodyklę\r\nIšjungus paslėptų piktogramų rodyklė lieka nejudanti.\r\n\r\n„Windows 10“"
            L" stiliaus mikrofono piktograma\r\nKai mikrofonas naudojamas, rodoma „Windows 10“ stiliaus "
            L"piktograma. Parinktis įjungta pagal numatytuosius parametrus.\r\n\r\nNaudoti retro stiliaus "
            L"garsumo valdiklį\r\nPažymėta: originalus Windows 7 garsumo valdiklis. Nepažymėta: Windows 10 "
            L"valdiklis. Reikalinga kompaktiška užduočių juosta.\r\n\r\nPirmą kartą "
            L"naudojant gali prireikti atsisiųsti failų iš interneto.\r\n\r\nPRADŽIOS MENIU\r\nKompaktiškas "
            L"meniu Pradėti\r\nRodo „Windows 10“ stiliaus Pradžios meniu su plytelėmis. Jis veikia su abiem "
            L"užduočių juostos išdėstymais. Išjungus arba uždarius atkuriamas ankstesnis režimas. Reikia "
            L"Windows 11 x64.\r\n\r\nIšjungti sklandų slinkimą\r\nPelės ratukas slenka meniu žingsniais, be "
            L"animacijos.\r\n\r\nVisada rodyti slinkties juostas\r\nKompaktiškame pradžios meniu reikalingos "
            L"slinkties juostos matomos neužvedus žymiklio. Išjunkite, kad būtų taikoma Windows nuostata.\r\n"
            L"\r\nVisada siūlyti atverti failo vietą\r\nĮtraukia komandą į programos kontekstinį meniu, jei "
            L"„Pilox“ randa jos failą arba aplanką.\r\n\r\nParametrų piktograma\r\nRodo originalų parametrų "
            L"mygtuką kompaktiško pradžios meniu kairiajame stulpelyje. Jis atveria tuos pačius Windows "
            L"parametrus kaip Win+I.\r\n\r\nFAILŲ NARŠYKLĖ\r\nĮtraukieji Windows 10 kontekstiniai meniu\r\n"
            L"Failams ir aplankams naudoja Windows 10 stiliaus kontekstinius meniu. Reikia Windows 11 x64."
            L"\r\n\r\nSlėpti tašku prasidedančius failus ir aplankus\r\nFailų naršyklėje paslepia elementus, "
            L"kurių pavadinimas prasideda tašku, pavyzdžiui, .git. Pakeitę nuostatą atnaujinkite aplanko "
            L"rodinį. Norėdami matyti šiuos elementus, įjunkite paslėptų elementų rodymą.\r\n\r\nSlėpti "
            L"naršyklės pavadinimą ir piktogramą\r\nPaslepia pavadinimą ir piktogramą Failų naršyklės aplankų"
            L" langų pavadinimų juostose.\r\n\r\nMICROSOFT EDGE\r\nŠios parinktys įjungtos pagal "
            L"numatytuosius nustatymus. Kol Pilox veikia, jis palaiko pasirinktus naršyklės "
            L"nustatymus.\r\n\r\nŽiniatinklio turinys be užapvalintų kampų ir paraščių\r\nPašalina "
            L"užapvalintus tinklalapių kampus ir vidinį rėmelį, pakeičia kortelių ir adreso juostos "
            L"išvaizdą. Daug grafikos naudojančios žiniatinklio programos su šia parinktimi gali veikti "
            L"lėčiau.\r\n\r\nSlėpti dėmesį blaškančias funkcijas ir naudoti tuščią pradžios puslapį\r\n"
            L"Naudoja tuščius pradžios puslapius ir naujas korteles. Paslepia Copilot, Rewards, apsipirkimo "
            L"pasiūlymus ir kortelių peržiūras, slopina reklaminius pranešimus ir automatinį importavimą iš "
            L"kitų naršyklių. Taip pat išjungiamas veikimas fone. Pilox įjungia plėtinių kūrėjo režimą "
            L"tuščioms naujoms kortelėms. Šis režimas lieka įjungtas uždarius Pilox.\r\n\r\nUždarius "
            L"paskutinę kortelę palikti langą atvertą\r\n"
            L"Uždarius paskutinę "
            L"tinklalapio kortelę įprastas langas lieka atvertas su nauja kortele. Reikia Edge 159 ar "
            L"naujesnės versijos. Netaikoma InPrivate ar svečio langams. Įjungus tuščias naujas korteles, "
            L"langas lieka atvertas ir uždarius pakaitinę kortelę. Asmeninės Microsoft paskyros gali "
            L"neleisti priverstinai taikyti šio "
            L"nustatymo.\r\n\r\nPakeitę šias parinktis, uždarykite visus Edge langus ir vėl atidarykite "
            L"naršyklę. Išjungus parinktį arba uždarius Pilox, atkuriami išsaugoti naršyklės "
            L"nustatymai.\r\n\r\nBENDROSIOS\r\nProgramos kalba\r\nKalbą pasirinkite "
            L"nuostatose. Pritaikius nuostatas kalba iškart pasikeičia, o pasirinkimas išsaugomas kitiems "
            L"paleidimams. Iš pradžių naudojama Windows sąsajos kalba arba JAV anglų kalba.\r\n\r\nĮrašyti "
            L"parametrus XML formatu\r\nĮrašo „Pilox“ parametrus ir langų padėtis į XML failą.\r\n\r\n"
            L"Paleisti kartu su Windows\r\nAutomatiškai paleidžia „Pilox“ prisijungus prie „Windows“. Perkėlę"
            L" programą į kitą aplanką, vėl įjunkite automatinį paleidimą.\r\n\r\nĮspėti apie neįrašytus "
            L"pakeitimus\r\nUždarant nuostatas su neįrašytais pakeitimais klausiama, ar juos įrašyti.\r\n\r\n"
            L"Importuoti XML… / Eksportuoti XML…\r\nEksportuojant pirmiausia išsaugomos ir pritaikomos "
            L"dabartinės parinktys, tada jų kopija įrašoma į pasirinktą XML failą. Importuojant išsaugotos "
            L"parinktys pakeičiamos XML failo nuostatomis ir iškart pritaikomos.\r\n\r\nŽINYNAS\r\nParametrų "
            L"lange paspauskite F1, kad atvertumėte žinyną.\r\n\r\nŽinyno ir informacijos apie programą "
            L"languose Ctrl+F atveria paiešką, F3 ir Shift+F3 randa kitą ir ankstesnę atitiktį, o Ctrl+P "
            L"atveria spausdinimą. Uždarius šiuos langus, Pilox veikia toliau.\r\n\r\nIeško teksto "
            L"dabartiniame Žinyno arba informacijos apie programą lange. Galima skirti didžiąsias ir mažąsias"
            L" raides, ieškoti ištisų žodžių, apriboti atitiktis eilutės pradžia ar pabaiga, naudoti "
            L"reguliariąsias išraiškas ir ieškoti atgal.\r\n\r\nSUDERINAMUMAS\r\n„Pilox“ skirtas „Windows 8“,"
            L" „Windows Server 2012“ ir naujesnėms versijoms. Kai kurioms funkcijoms reikia „Windows 11 x64“."
            L" Sistemai netinkamos parinktys yra papilkintos ir nepasiekiamos."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Tīmekļa saturs bez noapaļotiem stūriem un apmalēm" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Paslēpt traucējošās iespējas un izmantot tukšu sākumlapu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Neaizvērt logu, aizverot pēdējo cilni" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10 stila mikrofona ikona" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Darbību neizdevās pabeigt." },
        LocalizedText{ TXT_EXIT, L"Iziet" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Latviešu" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"lv-LV" },
        LocalizedText{ TXT_HELP_TEXT,
            L"LIETOŠANA\r\nPilox darbojas paziņojumu apgabalā. Lai atvērtu izvēlni, ar peles labo pogu "
            L"noklikšķiniet uz tā ikonas.\r\n\r\nIestatījumi · Palīdzība · Par programmu · Iziet\r\n\r\n"
            L"IESTATĪJUMI\r\nSaglabāt\r\nSaglabā un lieto iestatījumus un aizver logu.\r\n\r\nAtcelt\r\n"
            L"Aizver iestatījumus. Ja tiek parādīts jautājums, varat izvēlēties, vai saglabāt izmaiņas.\r\n"
            L"\r\nLietot\r\nSaglabā un lieto iestatījumus un atstāj logu atvērtu.\r\n\r\nPeles ritenītis "
            L"virs cilņu virsrakstiem, kas neietilpst, tos ritina, nemainot atlasīto cilni. Ctrl+Tab "
            L"pārslēdz uz nākamo cilni; Ctrl+Shift+Tab pārslēdz uz iepriekšējo cilni.\r\n\r\nLOGI\r\n"
            L"Alt+Tab Windows 10 stilā\r\nNospiediet Alt+Tab, lai pārslēgtos starp logiem ar "
            L"priekšskatījumiem. Izslēgšana atjauno iepriekšējo pārslēdzēju. Nepieciešama Windows 11 x64.\r\n"
            L"\r\nTaisni logu stūri\r\nMaina noapaļotus logu stūrus uz taisniem.\r\n\r\nLogu izskats\r\n"
            L"„Sistēmas“ atjauno sistēmas rāmi. Pārējās opcijas maina atbalstīto logu virsrakstjoslas un "
            L"rāmjus. Failu pārlūka mapju logi un konsoles logi saglabā ierasto izskatu.\r\n\r\nUZDEVUMJOSLA"
            L"\r\nKompakta uzdevumjosla\r\nPadara Windows 11 uzdevumjoslu kompaktāku. Izslēgšana vai "
            L"aizvēršana atjauno sākotnējo izkārtojumu. Nepieciešama Windows 11 x64.\r\n\r\nAnimēt slēpto "
            L"ikonu bultiņu\r\nIzslēdzot šo opciju, paslēpto ikonu bultiņa paliek nekustīga.\r\n\r\nWindows "
            L"10 stila mikrofona ikona\r\nRāda Windows 10 stila ikonu, kad mikrofons tiek lietots. Šī opcija "
            L"ir ieslēgta pēc noklusējuma.\r\n\r\nLietot retro stila skaļuma vadību\r\nAtzīmēts: sākotnējā "
            L"Windows 7 skaļuma vadīkla. Nav atzīmēts: Windows 10 vadīkla. Nepieciešama kompaktā "
            L"uzdevumjosla.\r\n\r\nPirmajā lietošanas reizē var būt "
            L"nepieciešams lejupielādēt failus no interneta.\r\n\r\nSĀKUMA IZVĒLNE\r\nKompakta sākuma izvēlne"
            L"\r\nRāda Windows 10 stila Sākuma izvēlni ar elementu mozaīku. Tā darbojas ar abiem "
            L"uzdevumjoslas izkārtojumiem. Izslēdzot vai aizverot tiek atjaunots iepriekšējais režīms. "
            L"Nepieciešama Windows 11 x64.\r\n\r\nAtspējot vienmērīgu ritināšanu\r\nPeles ritenītis ritina "
            L"izvēlni pa soļiem bez animācijas.\r\n\r\nVienmēr rādīt ritjoslas\r\nKompaktajā Sākuma izvēlnē "
            L"nepieciešamās ritjoslas paliek redzamas bez peles kursora novietošanas virs tām. Izslēdziet, "
            L"lai izmantotu Windows iestatījumu.\r\n\r\nVienmēr piedāvāt atvērt faila atrašanās vietu\r\n"
            L"Pievieno komandu programmas kontekstizvēlnei, ja Pilox var atrast tās failu vai mapi.\r\n\r\n"
            L"Iestatījumu ikona\r\nRāda sākotnējo iestatījumu pogu kompaktās Sākuma izvēlnes kreisajā "
            L"kolonnā. Tā atver tos pašus Windows iestatījumus kā Win+I.\r\n\r\nFAILU PĀRLŪKS\r\nIeskaujošās "
            L"Windows 10 kontekstizvēlnes\r\nFailiem un mapēm izmanto Windows 10 stila kontekstizvēlnes. "
            L"Nepieciešama Windows 11 x64.\r\n\r\nSlēpt failus un mapes, kuru nosaukums sākas ar punktu\r\n"
            L"Paslēpj Failu pārlūkā vienumus, kuru nosaukums sākas ar punktu, piemēram, .git. Pēc iestatījuma"
            L" maiņas atsvaidziniet mapi. Lai šos vienumus redzētu, ieslēdziet paslēpto vienumu rādīšanu.\r\n"
            L"\r\nPaslēpt Explorer virsrakstu un ikonu\r\nPaslēpj virsrakstu un ikonu Failu pārlūka mapju "
            L"logu virsrakstjoslās.\r\n\r\nMICROSOFT EDGE\r\nŠīs opcijas pēc noklusējuma ir ieslēgtas. Pilox "
            L"darbības laikā uztur izvēlētos pārlūka iestatījumus.\r\n\r\nTīmekļa saturs bez noapaļotiem "
            L"stūriem un apmalēm\r\nNoņem tīmekļa lapu noapaļotos stūrus un iekšējo rāmi un pielāgo cilnes "
            L"un adreses joslu. Grafiski prasīgas tīmekļa lietotnes ar šo opciju var darboties lēnāk.\r\n\r\n"
            L"Paslēpt traucējošās iespējas un izmantot tukšu sākumlapu\r\nIzmanto tukšas sākumlapas un "
            L"jaunas cilnes. Paslēpj Copilot, Rewards, iepirkšanās ieteikumus un ciļņu priekšskatījumus, kā "
            L"arī novērš reklāmas paziņojumus un automātisku importēšanu no citiem pārlūkiem. Tiek izslēgta "
            L"arī darbība fonā. Pilox ieslēdz paplašinājumu izstrādātāja režīmu tukšām jaunajām cilnēm. Šis "
            L"režīms paliek ieslēgts pēc Pilox aizvēršanas.\r\n\r\n"
            L"Neaizvērt logu, aizverot pēdējo cilni\r\nAizverot pēdējo tīmekļa lapas cilni, parastais logs "
            L"paliek atvērts ar jaunu cilni. Nepieciešams Edge 159 vai jaunāks. Neattiecas uz InPrivate vai "
            L"viesa logiem. Ja ir ieslēgtas tukšas jaunās cilnes, logs paliek atvērts arī pēc aizstājošās "
            L"cilnes aizvēršanas. Personiskie Microsoft konti var liegt "
            L"šī iestatījuma piespiedu piemērošanu.\r\n\r\nPēc šo opciju maiņas aizveriet visus Edge logus "
            L"un atveriet pārlūku vēlreiz. Izslēdzot opciju vai aizverot Pilox, tiek atjaunoti saglabātie "
            L"pārlūka iestatījumi.\r\n\r\n"
            L"VISPĀRĪGI\r\nProgrammas valoda\r\nIzvēlieties valodu iestatījumos."
            L" Valoda mainās, tiklīdz lietojat iestatījumus, un izvēle tiek saglabāta nākamajām palaišanas "
            L"reizēm. Sākumā tiek izmantota Windows saskarnes valoda vai ASV angļu valoda.\r\n\r\nSaglabāt "
            L"iestatījumus XML formātā\r\nSaglabā Pilox iestatījumus un logu novietojumu XML failā.\r\n\r\n"
            L"Palaist kopā ar Windows\r\nAutomātiski palaiž Pilox, piesakoties Windows. Pēc programmas "
            L"pārvietošanas uz citu mapi atkal ieslēdziet automātisko palaišanu.\r\n\r\nBrīdināt par "
            L"nesaglabātām izmaiņām\r\nAizverot iestatījumus ar nesaglabātām izmaiņām, tiek jautāts, vai tās "
            L"saglabāt.\r\n\r\nImportēt XML… / Eksportēt XML…\r\nEksportēšana vispirms saglabā un lieto "
            L"pašreizējās izvēles, pēc tam saglabā to kopiju izvēlētajā XML failā. Importēšana aizstāj "
            L"saglabātās izvēles ar XML faila iestatījumiem un nekavējoties tos lieto.\r\n\r\nPALĪDZĪBA\r\n"
            L"Iestatījumu logā nospiediet F1, lai atvērtu palīdzību.\r\n\r\nPalīdzības un programmas "
            L"informācijas logos Ctrl+F atver meklēšanu, F3 un Shift+F3 atrod nākamo un iepriekšējo "
            L"atbilstību, bet Ctrl+P atver drukāšanu. Šo logu aizvēršana neaizver Pilox.\r\n\r\nMeklē tekstu "
            L"pašreizējā Palīdzības vai programmas informācijas logā. Var ņemt vērā reģistru, meklēt veselus "
            L"vārdus, ierobežot atbilstības ar rindas sākumu vai beigām, izmantot regulāras izteiksmes un "
            L"meklēt atpakaļ.\r\n\r\nSADERĪBA\r\nPilox ir paredzēts Windows 8, Windows Server 2012 un "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Webtartalom lekerekített sarkok és margók nélkül" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Zavaró funkciók elrejtése és üres kezdőlap használata" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Az ablak maradjon nyitva az utolsó lap bezárásakor" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Windows 10 stílusú mikrofonikon" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"A művelet nem fejezhető be." },
        LocalizedText{ TXT_EXIT, L"Kilépés" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Magyar" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"hu-HU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"HASZNÁLAT\r\nA Pilox az értesítési területen fut. A menü megnyitásához kattintson jobb gombbal "
            L"az ikonjára.\r\n\r\nBeállítások · Súgó · Névjegy · Kilépés\r\n\r\nBEÁLLÍTÁSOK\r\nMentés\r\n"
            L"Menti és alkalmazza a beállításokat, majd bezárja az ablakot.\r\n\r\nMégse\r\nBezárja a "
            L"beállításokat. Ha a program rákérdez, eldöntheti, hogy menti-e a módosításokat.\r\n\r\nAlkalmaz"
            L"\r\nMenti és alkalmazza a beállításokat, és nyitva hagyja az ablakot.\r\n\r\nAz egérgörgő a "
            L"nem látható lapfüleket görgeti a kiválasztott lap megváltoztatása nélkül. A Ctrl+Tab a "
            L"következő lapra, a Ctrl+Shift+Tab az előző lapra vált.\r\n\r\nABLAKOK\r\n"
            L"Alt+Tab a Windows 10 stílusában\r\nAz Alt+Tab billentyűkkel előnézetek segítségével válthat az "
            L"ablakok között. Kikapcsoláskor visszaállítja az előző ablakváltót. Windows 11 x64 szükséges."
            L"\r\n\r\nSzögletes ablaksarkok\r\nA lekerekített ablaksarkokat szögletesre változtatja.\r\n\r\n"
            L"Ablakok megjelenése\r\nA „Rendszer szerinti” visszaállítja a rendszer ablakkeretét. A többi "
            L"beállítás a támogatott ablakok címsorát és keretét módosítja. A Fájlkezelő mappaablakai és a "
            L"konzolablakok megőrzik megszokott megjelenésüket.\r\n\r\nTÁLCA\r\nKompakt tálca\r\nKompaktabbá "
            L"teszi a Windows 11 tálcáját. Kikapcsoláskor vagy kilépéskor visszaáll az eredeti elrendezés. "
            L"Windows 11 x64 szükséges.\r\n\r\nRejtett ikonok nyilának animálása\r\nKikapcsolva a rejtett "
            L"ikonok nyila mozdulatlan marad.\r\n\r\nWindows 10 stílusú mikrofonikon\r\nA mikrofon "
            L"használatakor Windows 10 stílusú ikont jelenít meg. A beállítás alapértelmezés szerint be van "
            L"kapcsolva.\r\n\r\nA retró hangerőszabályzó használata\r\nBejelölve: az eredeti Windows 7-es "
            L"hangerőszabályzó. Nincs bejelölve: a Windows 10-es szabályzó. Kompakt tálcát igényel.\r\n\r\n"
            L"Első használatkor szükség lehet fájlok letöltésére az internetről."
            L"\r\n\r\nSTART MENÜ\r\nKompakt Start menü\r\nA Windows 10 stílusú, csempés Start menüt jeleníti "
            L"meg. A tálca mindkét elrendezésével működik. Kikapcsoláskor vagy kilépéskor visszaáll az előző "
            L"mód. Windows 11 x64 szükséges.\r\n\r\nFinom görgetés kikapcsolása\r\nAz egérgörgő animáció "
            L"nélkül, lépésenként görgeti a menüt.\r\n\r\nGörgetősávok állandó megjelenítése\r\nA kompakt "
            L"Start szükséges görgetősávjai rámutatás nélkül is láthatók. Kikapcsolva a Windows beállítása "
            L"érvényes.\r\n\r\nMindig legyen elérhető a fájl helyének megnyitása\r\nHozzáadja a parancsot az "
            L"alkalmazás helyi menüjéhez, ha a Pilox megtalálja a fájlt vagy mappát.\r\n\r\nGépház ikon\r\n"
            L"Megjeleníti az eredeti Gépház gombot a kompakt Start menü bal oldali oszlopában. Ugyanazt a "
            L"Windows Gépházat nyitja meg, mint a Win+I.\r\n\r\nFÁJLKEZELŐ\r\nA Windows 10 immerzív helyi "
            L"menüi\r\nA fájlokhoz és mappákhoz Windows 10 stílusú helyi menüket használ. Windows 11 x64 "
            L"szükséges.\r\n\r\nPonttal kezdődő fájlok és mappák elrejtése\r\nA Fájlkezelőben elrejti a "
            L"ponttal kezdődő nevű elemeket, például a .git mappát. A módosítás után frissítse a mappát. Az "
            L"elemek megtekintéséhez kapcsolja be a rejtett elemek megjelenítését.\r\n\r\nIntéző címének és "
            L"ikonjának elrejtése\r\nElrejti a címet és az ikont a Fájlkezelő mappaablakainak címsorában.\r\n"
            L"\r\nMICROSOFT EDGE\r\nEzek a beállítások alapértelmezés szerint be vannak kapcsolva. A Pilox "
            L"futás közben fenntartja a böngésző kiválasztott beállításait.\r\n\r\nWebtartalom lekerekített "
            L"sarkok és margók nélkül\r\nEltávolítja a weboldalak lekerekített sarkait és belső keretét, és "
            L"módosítja a lapok és a címsor megjelenését. A nagy grafikai igényű webalkalmazások ezzel a "
            L"beállítással lassabbak lehetnek.\r\n\r\nZavaró funkciók elrejtése és üres kezdőlap "
            L"használata\r\nÜres kezdőoldalakat és új lapokat használ. Elrejti a Copilotot, a Rewardsot, a "
            L"vásárlási javaslatokat és a lapok előnézetét, valamint letiltja a reklámüzeneteket és az "
            L"automatikus importálást más böngészőkből. A háttérben futást is kikapcsolja. A Pilox az üres "
            L"új lapokhoz bekapcsolja a bővítmények fejlesztői módját. Ez a mód a Pilox bezárása után is "
            L"bekapcsolva marad.\r\n\r\nAz "
            L"ablak maradjon nyitva az utolsó lap "
            L"bezárásakor\r\nAz utolsó weboldallap bezárásakor a normál ablak nyitva marad egy új lappal. "
            L"Edge 159 vagy újabb verzió szükséges. Nem vonatkozik az InPrivate és vendégablakokra. Ha az "
            L"üres új lapok engedélyezettek, az ablak a helyettesítő lap bezárásakor is nyitva marad. A "
            L"személyes Microsoft-fiókok megakadályozhatják a "
            L"beállítás kényszerítését.\r\n\r\nA beállítások módosítása után zárja be az Edge összes "
            L"ablakát, majd nyissa meg újra a böngészőt. Egy beállítás kikapcsolása vagy a Pilox bezárása "
            L"visszaállítja a mentett böngészőbeállításokat.\r\n\r\nÁLTALÁNOS\r\nAlkalmazás "
            L"nyelve\r\nVálasszon nyelvet a beállításokban. A nyelv a beállítások"
            L" alkalmazásakor azonnal megváltozik, és a választás megmarad a későbbi indításokra. Kezdetben a"
            L" Windows felületének nyelve vagy az amerikai angol használatos.\r\n\r\nBeállítások mentése "
            L"XML-formátumban\r\nA Pilox beállításait és ablakainak helyét XML-fájlba menti.\r\n\r\nIndítás a"
            L" Windowszal\r\nA Windowsba való bejelentkezéskor automatikusan elindítja a Piloxot. Ha másik "
            L"mappába helyezi át a programot, kapcsolja be újra az automatikus indítást.\r\n\r\n"
            L"Figyelmeztetés a nem mentett módosításokra\r\nA beállítások mentetlen módosításokkal történő "
            L"bezárásakor a program rákérdez a mentésre.\r\n\r\nXML importálása… / XML exportálása…\r\nAz "
            L"exportálás először menti és alkalmazza az aktuális beállításokat, majd másolatot ment a "
            L"kiválasztott XML-fájlba. Az importálás a mentett beállításokat az XML-fájlban lévőkre cseréli, "
            L"és azonnal alkalmazza őket.\r\n\r\nSÚGÓ\r\nA Beállítások ablakban az F1 megnyitja a súgót.\r\n"
            L"\r\nA Súgó és a Névjegy ablakban a Ctrl+F megnyitja a keresést, az F3 és a Shift+F3 a következő"
            L" és előző találatra lép, a Ctrl+P pedig megnyitja a nyomtatást. Ezeknek az ablakoknak a "
            L"bezárása nem állítja le a Piloxot.\r\n\r\nAz aktuális Súgó vagy Névjegy ablak szövegében keres."
            L" Megkülönböztethetők a kis- és nagybetűk, kereshetők teljes szavak, a találatok a sor elejére "
            L"vagy végére korlátozhatók, használhatók reguláris kifejezések, és visszafelé is lehet keresni."
            L"\r\n\r\nKOMPATIBILITÁS\r\nA Pilox Windows 8, Windows Server 2012 és újabb rendszerekhez "
            L"készült. Egyes funkciókhoz Windows 11 x64 szükséges. Az adott rendszeren nem használható "
            L"beállítások szürkék és nem érhetők el."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Kontenut tal-web mingħajr kantunieri tondi u marġini" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Aħbi d-distrazzjonijiet u uża paġna ewlenija vojta" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Żomm it-tieqa miftuħa meta tingħalaq l-aħħar tab" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona tal-mikrofonu fl-istil ta’ Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"L-operazzjoni ma setgħetx titlesta." },
        LocalizedText{ TXT_EXIT, L"Oħroġ" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Malti" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"mt-MT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UŻU\r\nPilox jaħdem fiż-żona tan-notifika. Ikklikkja bil-lemin fuq l-ikona tiegħu biex tiftaħ "
            L"il-menu.\r\n\r\nIssettjar · Għajnuna · Dwar · Oħroġ\r\n\r\nISSETTJAR\r\nIssejvja\r\nIsalva u "
            L"japplika s-settings u jagħlaq it-tieqa.\r\n\r\nIkkanċella\r\nJagħlaq is-settings. Jekk tidher "
            L"mistoqsija, tista’ tagħżel jekk tridx issalva l-bidliet pendenti.\r\n\r\nApplika\r\nIsalva u "
            L"japplika s-settings u jżomm it-tieqa miftuħa.\r\n\r\nIr-rota tal-maws fuq l-intestaturi "
            L"tat-tabs li ma jidħlux tiskrolljahom mingħajr ma tbiddel it-tab magħżula. Ctrl+Tab jaqleb "
            L"għat-tab li jmiss; Ctrl+Shift+Tab jaqleb għat-tab ta’ qabel.\r\n\r\nTWIEQI\r\n"
            L"Alt+Tab fl-istil ta’ Windows 10\r\nAgħfas Alt+Tab biex taqleb bejn it-twieqi u tara "
            L"l-previżjonijiet tagħhom. Id-diżattivazzjoni tirrestawra s-swiċċer preċedenti. Jeħtieġ Windows "
            L"11 x64.\r\n\r\nKantunieri kwadri tat-twieqi\r\nJibdel il-kantunieri ttondjati tat-twieqi "
            L"f’kantunieri kwadri.\r\n\r\nDehra tat-twieqi\r\nTas-sistema jirrestawra l-qafas tas-sistema. "
            L"L-għażliet l-oħra jbiddlu l-istrixxi tat-titlu u l-gwarniċi tat-twieqi appoġġati. It-twieqi "
            L"tal-folders fl-Esploratur u t-twieqi tal-konsola jżommu d-dehra tas-soltu.\r\n\r\nSTRIXXA "
            L"TAL-KOMPITI\r\nTaskbar kompatta\r\nJagħmel it-taskbar ta’ Windows 11 aktar kompatta. "
            L"Id-diżattivazzjoni jew il-ħruġ jirrestawra t-tqassim oriġinali. Jeħtieġ Windows 11 x64.\r\n\r\n"
            L"Anima l-vleġġa tal-ikoni moħbija\r\nMeta tkun mitfija, il-vleġġa tal-ikoni moħbija tibqa’ "
            L"wieqfa.\r\n\r\nIkona tal-mikrofonu fl-istil ta’ Windows 10\r\nJuri ikona fl-istil ta’ Windows "
            L"10 meta l-mikrofonu jkun qed jintuża. Din l-għażla tkun mixgħula b’mod awtomatiku.\r\n\r\nUża "
            L"l-kontroll tal-volum retro\r\nImmarkat: il-kontroll oriġinali tal-volum ta’ Windows 7. Mhux "
            L"immarkat: il-kontroll ta’ Windows 10. Jeħtieġ l-istrixxa tal-kompiti kompatta.\r\n"
            L"\r\nMal-ewwel użu jista’ jkun meħtieġ li jitniżżlu fajls mill-internet.\r\n\r\nMENU START\r\n"
            L"Menu Start kompatt\r\nJuri menu Start bil-madum fl-istil ta’ Windows 10. Jaħdem biż-żewġ "
            L"arranġamenti tal-istrixxa tal-kompiti. Meta jiġi diżattivat jew jingħalaq il-programm, jerġa’ "
            L"lura l-mod preċedenti. Jeħtieġ Windows 11 x64.\r\n\r\nIddiżattiva l-iskrolljar bla xkiel\r\n"
            L"Ir-rota tal-maws tmexxi l-menu pass pass, mingħajr animazzjoni.\r\n\r\nDejjem uri l-vireg "
            L"tal-iskrolljar\r\nIl-vireg meħtieġa jibqgħu jidhru fi Start kompatt mingħajr ma tpoġġi "
            L"l-pointer fuqhom. Itfih biex issegwi l-issettjar tal-Windows.\r\n\r\nDejjem offri li tiftaħ "
            L"il-post tal-fajl\r\nIżid il-kmand mal-menu li jinfetaħ bi klikk tal-lemin fuq app meta Pilox "
            L"isib il-fajl jew il-folder tagħha.\r\n\r\nIkona tal-Issettjar\r\nTuri l-buttuna oriġinali "
            L"tal-issettjar fil-kolonna tax-xellug ta’ Start kompatt. Tiftaħ l-istess issettjar tal-Windows "
            L"bħal Win+I.\r\n\r\nESPLORATUR\r\nMenus tal-kuntest immersivi ta’ Windows 10\r\nJuża menus "
            L"tal-kuntest fl-istil ta’ Windows 10 għall-fajls u l-folders. Jeħtieġ Windows 11 x64.\r\n\r\n"
            L"Aħbi fajls u folders li jibdew b’punt\r\nJaħbi fl-Esploratur l-oġġetti li isimhom jibda b’punt,"
            L" bħal .git. Aġġorna l-folder wara li tibdel dan l-issettjar. Biex tarahom, ixgħel l-għażla li "
            L"turi l-oġġetti moħbija.\r\n\r\nAħbi t-titlu u l-ikona ta’ Explorer\r\nJaħbi t-titlu u l-ikona "
            L"fl-istrixxi tat-titlu tat-twieqi tal-folders tal-Explorer.\r\n\r\nMICROSOFT EDGE\r\nDawn "
            L"l-għażliet huma mixgħula b’mod awtomatiku. Pilox iżomm is-settings magħżula tal-browser "
            L"fis-seħħ waqt li jkun qed jaħdem.\r\n\r\nKontenut tal-web mingħajr kantunieri tondi u "
            L"marġini\r\nIneħħi l-kantunieri ttondjati u l-qafas ta’ ġewwa tal-paġni web u jaġġusta t-tabs u "
            L"l-istrixxa tal-indirizzi. Apps tal-web bi grafika intensiva jistgħu jaħdmu aktar bil-mod b’din "
            L"l-għażla.\r\n\r\nAħbi d-distrazzjonijiet u uża paġna ewlenija vojta\r\nJuża paġni tal-bidu u "
            L"tabs ġodda vojta. Jaħbi Copilot, Rewards, suġġerimenti tax-xiri u previżjonijiet tat-tabs, u "
            L"jwaqqaf messaġġi promozzjonali u importazzjonijiet awtomatiċi minn browsers oħra. Jiddiżattiva "
            L"wkoll it-tħaddim fl-isfond. Pilox jattiva l-modalità tal-iżviluppatur tal-estensjonijiet għal "
            L"tabs ġodda vojta. Din il-modalità tibqa’ attiva wara li jingħalaq Pilox.\r\n\r\nŻomm "
            L"it-tieqa miftuħa meta tingħalaq l-aħħar tab\r\nMeta tingħalaq l-aħħar tab b’paġna web, tieqa "
            L"normali tibqa’ miftuħa b’tab ġdida. Jeħtieġ Edge 159 jew aktar ġdid. Ma japplikax għal "
            L"InPrivate jew twieqi tal-mistiedna. Meta tabs ġodda vojta jkunu attivati, it-tieqa tibqa’ "
            L"miftuħa wkoll meta tingħalaq it-tab ta’ sostituzzjoni. Kontijiet "
            L"personali ta’ Microsoft jistgħu jipprevjenu l-infurzar ta’ dan is-setting.\r\n\r\nWara li "
            L"tibdel dawn l-għażliet, agħlaq it-twieqi kollha ta’ Edge u erġa’ iftaħ il-browser. It-tifi ta’ "
            L"għażla jew l-għeluq ta’ Pilox jirrestawra s-settings salvati tal-browser.\r\n\r\n"
            L"ĠENERALI\r\nLingwa "
            L"tal-applikazzjoni\r\nAgħżel il-lingwa mis-settings. Il-lingwa tinbidel meta tapplika s-settings"
            L" u l-għażla tinżamm għad-darba li jmiss. Għall-ewwel tintuża l-lingwa tal-interface "
            L"tal-Windows, jew l-Ingliż Amerikan.\r\n\r\nIssejvja s-settings f’XML\r\nIsalva l-issettjar ta’ "
            L"Pilox u l-pożizzjonijiet tat-twieqi f’fajl XML.\r\n\r\nIbda mal-Windows\r\nJibda Pilox "
            L"awtomatikament meta tidħol f’Windows. Wara li tmexxi l-programm għal folder ieħor, erġa’ attiva"
            L" l-bidu awtomatiku.\r\n\r\nAvża dwar bidliet mhux issejvjati\r\nMeta tagħlaq is-settings "
            L"b’bidliet mhux issejvjati, tintalab tissejvjahom.\r\n\r\nImporta XML… / Esporta XML…\r\n"
            L"L-esportazzjoni l-ewwel issalva u tapplika l-għażliet attwali, imbagħad issalva kopja fil-fajl "
            L"XML magħżul. L-importazzjoni tissostitwixxi l-għażliet issejvjati bis-settings minn fajl XML u "
            L"tapplikahom minnufih.\r\n\r\nGĦAJNUNA\r\nAgħfas F1 fl-Issettjar biex tiftaħ l-Għajnuna.\r\n\r\n"
            L"Fl-Għajnuna u Dwar, Ctrl+F jiftaħ it-tiftix, F3 u Shift+F3 isibu l-qbil li jmiss u ta’ qabel, u"
            L" Ctrl+P jiftaħ l-istampar. Meta tagħlaq dawn il-formoli, Pilox jibqa’ jaħdem.\r\n\r\nIfittex "
            L"fit-test tat-tieqa attwali Għajnuna jew Dwar. Tista’ tqis id-differenza bejn ittri kbar u "
            L"żgħar, tfittex kliem sħiħ, tillimita l-qbil għall-bidu jew it-tmiem ta’ linja, tuża "
            L"espressjonijiet regolari u tfittex lura.\r\n\r\nKOMPATIBBILTÀ\r\nPilox huwa maħsub għal Windows"
            L" 8, Windows Server 2012 u verżjonijiet aktar ġodda. Xi funzjonijiet jeħtieġu Windows 11 x64. "
            L"Għażliet li ma japplikawx għas-sistema jidhru bil-griż u ma jkunux disponibbli."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Webinhoud zonder afgeronde hoeken en marges" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Afleidingen verbergen en een lege startpagina gebruiken" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Venster openhouden als het laatste tabblad sluit" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Microfoonpictogram in Windows 10-stijl" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"De bewerking kon niet worden voltooid." },
        LocalizedText{ TXT_EXIT, L"Afsluiten" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Nederlands" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"nl-NL" },
        LocalizedText{ TXT_HELP_TEXT,
            L"GEBRUIK\r\nPilox draait in het systeemvak. Klik met de rechtermuisknop op het pictogram om het "
            L"menu te openen.\r\n\r\nInstellingen · Help · Info · Afsluiten\r\n\r\nINSTELLINGEN\r\nOpslaan"
            L"\r\nSlaat de instellingen op, past ze toe en sluit het venster.\r\n\r\nAnnuleren\r\nSluit de "
            L"instellingen. Als er een vraag verschijnt, kunt u de openstaande wijzigingen opslaan of "
            L"verwerpen.\r\n\r\nToepassen\r\nSlaat de instellingen op, past ze toe en houdt het venster open."
            L"\r\n\r\nHet muiswiel boven tabbladkoppen die niet passen, verschuift de koppen zonder het "
            L"geselecteerde tabblad te wijzigen. Ctrl+Tab gaat naar het volgende tabblad; Ctrl+Shift+Tab "
            L"gaat naar het vorige tabblad.\r\n\r\nVENSTERS\r\nAlt+Tab in Windows 10-stijl\r\nDruk op "
            L"Alt+Tab om tussen vensters te wisselen en hun miniaturen te zien. Uitschakelen herstelt de "
            L"vorige vensterwisselaar. Vereist Windows 11 x64.\r\n\r\nRechte vensterhoeken\r\nVervangt "
            L"afgeronde vensterhoeken door rechte hoeken.\r\n\r\nVensterweergave\r\nSysteemstandaard herstelt"
            L" het systeemkader. De overige opties wijzigen de titelbalken en randen van ondersteunde "
            L"vensters. Mapvensters in Verkenner en consolevensters behouden hun gebruikelijke uiterlijk.\r\n"
            L"\r\nTAAKBALK\r\nCompacte taakbalk\r\nMaakt de taakbalk van Windows 11 compacter. Uitschakelen "
            L"of afsluiten herstelt de oorspronkelijke indeling. Vereist Windows 11 x64.\r\n\r\nPijl voor "
            L"verborgen pictogrammen animeren\r\nBij uitschakeling blijft het pijltje voor verborgen "
            L"pictogrammen stilstaan.\r\n\r\nMicrofoonpictogram in Windows 10-stijl\r\nToont een pictogram in"
            L" Windows 10-stijl wanneer de microfoon in gebruik is. Deze optie staat standaard aan.\r\n\r\nDe"
            L" volumeregeling in retrostijl gebruiken\r\nAangevinkt: de oorspronkelijke volumeregeling van "
            L"Windows 7. Niet aangevinkt: de regeling van Windows 10. Vereist de compacte taakbalk.\r\n\r\n"
            L"Bij het eerste gebruik moeten mogelijk bestanden van "
            L"internet worden gedownload.\r\n\r\nSTARTMENU\r\nCompact startmenu\r\nToont een Startmenu met "
            L"tegels in de stijl van Windows 10. Het werkt met beide taakbalkindelingen. Uitschakelen of "
            L"afsluiten herstelt de vorige modus. Vereist Windows 11 x64.\r\n\r\nVloeiend scrollen "
            L"uitschakelen\r\nHet muiswiel scrolt het menu in stappen zonder animatie.\r\n\r\nSchuifbalken "
            L"altijd weergeven\r\nBenodigde schuifbalken blijven in Compact Start zichtbaar zonder de "
            L"aanwijzer erboven te houden. Schakel uit om de Windows-instelling te volgen.\r\n\r\nAltijd "
            L"aanbieden om de bestandslocatie te openen\r\nVoegt de opdracht toe aan het snelmenu van een app"
            L" als Pilox het bijbehorende bestand of de map kan vinden.\r\n\r\nPictogram Instellingen\r\n"
            L"Toont de oorspronkelijke knop Instellingen in de linkerkolom van Compact Start. De knop opent "
            L"dezelfde Windows-instellingen als Win+I.\r\n\r\nVERKENNER\r\nImmersieve contextmenu’s van "
            L"Windows 10\r\nGebruikt contextmenu’s in Windows 10-stijl voor bestanden en mappen. Vereist "
            L"Windows 11 x64.\r\n\r\nBestanden en mappen die met een punt beginnen verbergen\r\nVerbergt in "
            L"Verkenner items waarvan de naam met een punt begint, zoals .git. Vernieuw de map nadat je deze "
            L"instelling hebt gewijzigd. Schakel de weergave van verborgen items in om ze te zien.\r\n\r\n"
            L"Titel en pictogram van Verkenner verbergen\r\nVerbergt de titel en het pictogram in de "
            L"titelbalken van mapvensters van Verkenner.\r\n\r\nMICROSOFT EDGE\r\nDeze opties staan "
            L"standaard aan. Pilox houdt de gekozen browserinstellingen actief zolang het programma "
            L"draait.\r\n\r\nWebinhoud zonder afgeronde hoeken en marges\r\nVerwijdert afgeronde hoeken en "
            L"het binnenkader van webpagina’s en past tabbladen en de adresbalk aan. Grafisch veeleisende "
            L"webapps kunnen met deze optie trager werken.\r\n\r\nAfleidingen verbergen en een lege "
            L"startpagina gebruiken\r\nGebruikt lege startpagina’s en nieuwe tabbladen. Verbergt Copilot, "
            L"Rewards, winkeltips en tabbladvoorbeelden en onderdrukt reclameberichten en automatische "
            L"imports uit andere browsers. Ook wordt uitvoering op de achtergrond uitgeschakeld. Pilox "
            L"schakelt de ontwikkelaarsmodus voor extensies in voor lege nieuwe tabbladen. Deze modus blijft "
            L"ingeschakeld nadat Pilox is afgesloten.\r\n\r\nVenster "
            L"openhouden als het laatste tabblad sluit\r\nNa het "
            L"sluiten van het laatste webpaginatabblad blijft een normaal venster open met een nieuw "
            L"tabblad. Vereist Edge 159 of nieuwer. Geldt niet voor InPrivate of gastvensters. Met lege "
            L"nieuwe tabbladen ingeschakeld blijft het venster ook open als het vervangende tabblad wordt "
            L"gesloten. Persoonlijke Microsoft-accounts kunnen het afdwingen van "
            L"deze instelling verhinderen.\r\n\r\nSluit na wijzigingen alle Edge-vensters en open de browser "
            L"opnieuw. Als u een optie uitschakelt of Pilox afsluit, worden de opgeslagen "
            L"browserinstellingen hersteld.\r\n\r\nALGEMEEN\r\nTaal van toepassing\r\nKies de "
            L"taal in de instellingen. De taal verandert zodra u de instellingen toepast en de keuze blijft "
            L"bewaard voor volgende starts. Aanvankelijk wordt de taal van de Windows-interface gebruikt, met"
            L" Amerikaans Engels als alternatief.\r\n\r\nInstellingen opslaan in XML\r\nSlaat de "
            L"Pilox-instellingen en vensterposities op in een XML-bestand.\r\n\r\nStarten met Windows\r\n"
            L"Start Pilox automatisch wanneer u zich aanmeldt bij Windows. Schakel automatisch starten "
            L"opnieuw in nadat u het programma naar een andere map hebt verplaatst.\r\n\r\nWaarschuwen voor "
            L"niet-opgeslagen wijzigingen\r\nBij het sluiten van Instellingen met niet-opgeslagen wijzigingen"
            L" wordt gevraagd of u deze wilt opslaan.\r\n\r\nXML importeren… / XML exporteren…\r\nExport "
            L"slaat eerst de huidige keuzes op en past ze toe, en slaat daarna een kopie op in het gekozen "
            L"XML-bestand. Import vervangt de opgeslagen keuzes door instellingen uit een XML-bestand en past"
            L" ze direct toe.\r\n\r\nHELP\r\nDruk in Instellingen op F1 om Help te openen.\r\n\r\nIn Help en "
            L"Over opent Ctrl+F de zoekfunctie, zoeken F3 en Shift+F3 de volgende en vorige overeenkomst en "
            L"opent Ctrl+P het afdrukken. Na het sluiten van deze formulieren blijft Pilox actief.\r\n\r\n"
            L"Doorzoekt de tekst in het huidige Help- of Over-venster. U kunt hoofdletters onderscheiden, "
            L"hele woorden zoeken, overeenkomsten tot het begin of einde van een regel beperken, reguliere "
            L"expressies gebruiken en achteruit zoeken.\r\n\r\nCOMPATIBILITEIT\r\nPilox is bedoeld voor "
            L"Windows 8, Windows Server 2012 en nieuwer. Sommige functies vereisen Windows 11 x64. Opties die"
            L" niet van toepassing zijn op het systeem, zijn grijs en niet beschikbaar."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Conținut web fără colțuri rotunjite și margini" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ascunde distragerile și folosește o pagină de pornire goală" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Păstrează fereastra deschisă după ultima filă" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Pictogramă de microfon în stilul Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operația nu a putut fi finalizată." },
        LocalizedText{ TXT_EXIT, L"Ieșire" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Română" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ro-RO" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILIZARE\r\nPilox rulează în zona de notificare. Faceți clic dreapta pe pictograma sa pentru a"
            L" deschide meniul.\r\n\r\nSetări · Ajutor · Despre · Ieșire\r\n\r\nSETĂRI\r\nSalvare\r\nSalvează"
            L" și aplică setările și închide fereastra.\r\n\r\nAnulare\r\nÎnchide setările. Dacă apare o "
            L"întrebare, puteți alege dacă salvați modificările în așteptare.\r\n\r\nSe aplică\r\nSalvează și"
            L" aplică setările și păstrează fereastra deschisă.\r\n\r\nRotița deasupra antetelor de file "
            L"care nu încap le derulează fără a schimba fila selectată. Ctrl+Tab trece la fila următoare; "
            L"Ctrl+Shift+Tab trece la fila anterioară.\r\n\r\nFERESTRE\r\nAlt+Tab în stilul "
            L"Windows 10\r\nApăsați Alt+Tab pentru a comuta între ferestre cu previzualizări. Dezactivarea "
            L"restabilește comutatorul anterior. Necesită Windows 11 x64.\r\n\r\nColțuri drepte ale "
            L"ferestrelor\r\nÎnlocuiește colțurile rotunjite ale ferestrelor cu colțuri drepte.\r\n\r\n"
            L"Aspectul ferestrelor\r\nSistem restabilește cadrul sistemului. Celelalte opțiuni schimbă barele"
            L" de titlu și cadrele ferestrelor compatibile. Ferestrele de foldere din Explorator și "
            L"ferestrele consolei își păstrează aspectul obișnuit.\r\n\r\nBARĂ DE ACTIVITĂȚI\r\nBară de "
            L"activități compactă\r\nFace bara de activități din Windows 11 mai compactă. Dezactivarea sau "
            L"închiderea restabilește aspectul inițial. Necesită Windows 11 x64.\r\n\r\nAnimează săgeata "
            L"pictogramelor ascunse\r\nDezactivarea lasă nemișcată săgeata pictogramelor ascunse.\r\n\r\n"
            L"Pictogramă de microfon în stilul Windows 10\r\nAfișează o pictogramă în stilul Windows 10 când "
            L"microfonul este în uz. Opțiunea este activată implicit.\r\n\r\nFolosește controlul retro al "
            L"volumului\r\nBifat: controlul de volum original din Windows 7. Debifat: controlul din Windows "
            L"10. Necesită bara de activități compactă.\r\n\r\nLa prima utilizare poate "
            L"fi necesară descărcarea unor fișiere de pe internet.\r\n\r\nMENIU START\r\nMeniu Start compact"
            L"\r\nAfișează un meniu Start cu dale în stilul Windows 10. Funcționează cu ambele aspecte ale "
            L"barei de activități. Dezactivarea sau închiderea restabilește modul anterior. Necesită Windows "
            L"11 x64.\r\n\r\nDezactivează derularea lină\r\nRotița mouse-ului derulează meniul în pași, fără "
            L"animație.\r\n\r\nAfișează întotdeauna barele de defilare\r\nÎn Start compact, barele necesare "
            L"rămân vizibile fără a trece indicatorul peste ele. Dezactivați pentru a urma setarea Windows."
            L"\r\n\r\nOferă întotdeauna deschiderea locației fișierului\r\nAdaugă comanda în meniul "
            L"contextual al aplicației dacă Pilox îi poate găsi fișierul sau folderul.\r\n\r\nPictograma "
            L"Setări\r\nAfișează butonul Setări original în coloana din stânga a meniului Start compact. "
            L"Deschide aceleași Setări Windows ca Win+I.\r\n\r\nEXPLORATOR\r\nMeniuri contextuale imersive "
            L"din Windows 10\r\nFolosește meniuri contextuale în stil Windows 10 pentru fișiere și foldere. "
            L"Necesită Windows 11 x64.\r\n\r\nAscunde fișierele și folderele care încep cu punct\r\nAscunde "
            L"în Explorator elementele ale căror nume încep cu punct, de exemplu .git. Reîmprospătați "
            L"folderul după ce schimbați această setare. Activați afișarea elementelor ascunse pentru a le "
            L"vedea.\r\n\r\nAscunde titlul și pictograma Explorer\r\nAscunde titlul și pictograma din barele "
            L"de titlu ale ferestrelor de foldere din Explorer.\r\n\r\nMICROSOFT EDGE\r\nAceste opțiuni sunt "
            L"activate implicit. Pilox menține setările alese ale browserului cât timp rulează.\r\n\r\n"
            L"Conținut web fără colțuri rotunjite și margini\r\nElimină colțurile rotunjite și cadrul "
            L"interior al paginilor web și ajustează filele și bara de adrese. Aplicațiile web cu grafică "
            L"solicitantă pot funcționa mai lent cu această opțiune.\r\n\r\nAscunde distragerile și "
            L"folosește o pagină de pornire goală\r\nFolosește pagini de pornire și file noi goale. Ascunde "
            L"Copilot, Rewards, sugestiile de cumpărături și previzualizările filelor și suprimă mesajele "
            L"promoționale și importurile automate din alte browsere. Dezactivează și rularea în fundal. "
            L"Pilox activează modul pentru dezvoltatori al extensiilor pentru filele noi goale. Acest mod "
            L"rămâne activ după închiderea Pilox.\r\n\r\nPăstrează fereastra deschisă "
            L"după ultima filă\r\nLa închiderea ultimei file cu o pagină web, fereastra normală rămâne "
            L"deschisă cu o filă nouă. Necesită Edge 159 sau mai nou. Nu se aplică ferestrelor InPrivate sau "
            L"celor pentru invitați. Cu filele noi goale activate, fereastra rămâne deschisă și la "
            L"închiderea filei de înlocuire. Conturile Microsoft "
            L"personale pot împiedica impunerea acestei setări.\r\n\r\nDupă modificarea acestor opțiuni, "
            L"închideți toate ferestrele Edge și redeschideți browserul. Dezactivarea unei opțiuni sau "
            L"închiderea Pilox restabilește setările salvate ale browserului.\r\n\r\nGENERAL\r\nLimba "
            L"aplicației\r\nAlegeți"
            L" limba din setări. Limba se schimbă imediat ce aplicați setările, iar alegerea se păstrează "
            L"pentru pornirile ulterioare. Inițial se folosește limba interfeței Windows sau engleza "
            L"americană.\r\n\r\nSalvează setările în XML\r\nSalvează setările Pilox și pozițiile ferestrelor "
            L"într-un fișier XML.\r\n\r\nPornire odată cu Windows\r\nPornește Pilox automat la conectarea în "
            L"Windows. După mutarea programului în alt folder, activați din nou pornirea automată.\r\n\r\n"
            L"Avertizează despre modificările nesalvate\r\nLa închiderea setărilor cu modificări nesalvate se"
            L" solicită salvarea acestora.\r\n\r\nImport XML… / Export XML…\r\nExportul salvează și aplică "
            L"mai întâi opțiunile curente, apoi salvează o copie în fișierul XML ales. Importul înlocuiește "
            L"opțiunile salvate cu setările dintr-un fișier XML și le aplică imediat.\r\n\r\nAJUTOR\r\n"
            L"Apăsați F1 în Setări pentru a deschide ajutorul.\r\n\r\nÎn Ajutor și Despre, Ctrl+F deschide "
            L"căutarea, F3 și Shift+F3 găsesc potrivirea următoare și anterioară, iar Ctrl+P deschide "
            L"imprimarea. Închiderea acestor formulare nu închide Pilox.\r\n\r\nCaută în textul ferestrei "
            L"curente Ajutor sau Despre. Puteți distinge majusculele de minuscule, căuta cuvinte întregi, "
            L"limita potrivirile la începutul sau sfârșitul liniei, folosi expresii regulate și căuta înapoi."
            L"\r\n\r\nCOMPATIBILITATE\r\nPilox este destinat sistemelor Windows 8, Windows Server 2012 și "
            L"versiunilor ulterioare. Unele funcții necesită Windows 11 x64. Opțiunile neaplicabile "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Περιεχόμενο ιστού χωρίς στρογγυλεμένες γωνίες και περιθώρια" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Απόκρυψη περισπασμών και χρήση κενής αρχικής σελίδας" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Διατήρηση παραθύρου μετά την τελευταία καρτέλα" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Εικονίδιο μικροφώνου στο στιλ των Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Δεν ήταν δυνατή η ολοκλήρωση της λειτουργίας." },
        LocalizedText{ TXT_EXIT, L"Έξοδος" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Ελληνικά" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"el-GR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ΧΡΗΣΗ\r\nΤο Pilox εκτελείται στην περιοχή ειδοποιήσεων. Κάντε δεξί κλικ στο εικονίδιό του για "
            L"να ανοίξετε το μενού.\r\n\r\nΡυθμίσεις · Βοήθεια · Πληροφορίες · Έξοδος\r\n\r\nΡΥΘΜΙΣΕΙΣ\r\n"
            L"Αποθήκευση\r\nΑποθηκεύει και εφαρμόζει τις ρυθμίσεις και κλείνει το παράθυρο.\r\n\r\nΆκυρο\r\n"
            L"Κλείνει τις ρυθμίσεις. Αν εμφανιστεί ερώτηση, μπορείτε να αποθηκεύσετε ή να απορρίψετε τις "
            L"αλλαγές.\r\n\r\nΕφαρμογή\r\nΑποθηκεύει και εφαρμόζει τις ρυθμίσεις και διατηρεί το παράθυρο "
            L"ανοιχτό.\r\n\r\nΟ τροχός πάνω από κεφαλίδες καρτελών που δεν χωρούν τις μετακινεί χωρίς να "
            L"αλλάζει την επιλεγμένη καρτέλα. Το Ctrl+Tab μεταβαίνει στην επόμενη καρτέλα· το Ctrl+Shift+Tab "
            L"στην προηγούμενη καρτέλα.\r\n\r\nΠΑΡΑΘΥΡΑ\r\nAlt+Tab στο στυλ των Windows 10\r\nΠατήστε "
            L"Alt+Tab για εναλλαγή μεταξύ παραθύρων με προεπισκοπήσεις. Η απενεργοποίηση επαναφέρει την "
            L"προηγούμενη εναλλαγή. Απαιτούνται Windows 11 x64.\r\n\r\nΤετράγωνες γωνίες παραθύρων\r\nΑλλάζει"
            L" τις στρογγυλεμένες γωνίες των παραθύρων σε τετράγωνες.\r\n\r\nΕμφάνιση παραθύρων\r\nΗ επιλογή "
            L"«Συστήματος» επαναφέρει το πλαίσιο του συστήματος. Οι υπόλοιπες επιλογές αλλάζουν τις γραμμές "
            L"τίτλου και τα περιγράμματα των υποστηριζόμενων παραθύρων. Τα παράθυρα φακέλων στην Εξερεύνηση "
            L"αρχείων και τα παράθυρα κονσόλας διατηρούν τη συνηθισμένη τους εμφάνιση.\r\n\r\nΓΡΑΜΜΗ ΕΡΓΑΣΙΩΝ"
            L"\r\nΣυμπαγής γραμμή εργασιών\r\nΚάνει τη γραμμή εργασιών των Windows 11 πιο συμπαγή. Η "
            L"απενεργοποίηση ή έξοδος επαναφέρει την αρχική διάταξη. Απαιτούνται Windows 11 x64.\r\n\r\n"
            L"Κίνηση του βέλους κρυφών εικονιδίων\r\nΗ απενεργοποίηση αφήνει ακίνητο το βέλος των κρυφών "
            L"εικονιδίων.\r\n\r\nΕικονίδιο μικροφώνου στο στιλ των Windows 10\r\nΕμφανίζει εικονίδιο στο στιλ"
            L" των Windows 10 όταν χρησιμοποιείται το μικρόφωνο. Η επιλογή είναι ενεργοποιημένη από "
            L"προεπιλογή.\r\n\r\nΧρήση του ρετρό ελέγχου έντασης\r\nΕπιλεγμένο: ο αρχικός έλεγχος έντασης των"
            L" Windows 7. Μη επιλεγμένο: ο έλεγχος των Windows 10. Απαιτεί τη συμπαγή γραμμή εργασιών.\r\n"
            L"\r\nΚατά την πρώτη χρήση μπορεί να χρειαστεί λήψη αρχείων από το διαδίκτυο.\r\n\r\nΜΕΝΟΥ ΕΝΑΡΞΗ"
            L"\r\nΣυμπαγές μενού Έναρξη\r\nΕμφανίζει μενού Έναρξη με πλακίδια στο στιλ των Windows 10. "
            L"Λειτουργεί και με τις δύο διατάξεις της γραμμής εργασιών. Η απενεργοποίηση ή η έξοδος "
            L"επαναφέρει την προηγούμενη λειτουργία. Απαιτούνται Windows 11 x64.\r\n\r\nΑπενεργοποίηση ομαλής"
            L" κύλισης\r\nΟ τροχός του ποντικιού μετακινεί το μενού βηματικά, χωρίς κίνηση μετάβασης.\r\n\r\n"
            L"Να εμφανίζονται πάντα οι γραμμές κύλισης\r\nΟι απαραίτητες γραμμές κύλισης στη συμπαγή Έναρξη "
            L"παραμένουν ορατές χωρίς κατάδειξη. Απενεργοποιήστε το για να ακολουθείται η ρύθμιση των "
            L"Windows.\r\n\r\nΝα προσφέρεται πάντα άνοιγμα της θέσης αρχείου\r\nΠροσθέτει την εντολή στο "
            L"μενού δεξιού κλικ της εφαρμογής, όταν το Pilox μπορεί να βρει το αρχείο ή τον φάκελό της.\r\n"
            L"\r\nΕικονίδιο Ρυθμίσεων\r\nΕμφανίζει το αρχικό κουμπί Ρυθμίσεων στην αριστερή στήλη της "
            L"συμπαγούς Έναρξης. Ανοίγει τις ίδιες Ρυθμίσεις των Windows με το Win+I.\r\n\r\nΕΞΕΡΕΥΝΗΣΗ\r\n"
            L"Καθηλωτικά μενού περιβάλλοντος των Windows 10\r\nΧρησιμοποιεί μενού περιβάλλοντος σε στυλ "
            L"Windows 10 για αρχεία και φακέλους. Απαιτούνται Windows 11 x64.\r\n\r\nΑπόκρυψη αρχείων και "
            L"φακέλων που αρχίζουν με τελεία\r\nΑποκρύπτει στην Εξερεύνηση αρχείων στοιχεία με όνομα που "
            L"αρχίζει με τελεία, όπως το .git. Ανανεώστε τον φάκελο μετά την αλλαγή της ρύθμισης. "
            L"Ενεργοποιήστε την εμφάνιση κρυφών στοιχείων για να τα δείτε.\r\n\r\nΑπόκρυψη τίτλου και "
            L"εικονιδίου Εξερεύνησης\r\nΑποκρύπτει τον τίτλο και το εικονίδιο στις γραμμές τίτλου των "
            L"παραθύρων φακέλων της Εξερεύνησης.\r\n\r\nMICROSOFT EDGE\r\nΑυτές οι επιλογές είναι ενεργές "
            L"από προεπιλογή. Το Pilox διατηρεί τις επιλεγμένες ρυθμίσεις του προγράμματος περιήγησης όσο "
            L"εκτελείται.\r\n\r\nΠεριεχόμενο ιστού χωρίς στρογγυλεμένες γωνίες και περιθώρια\r\nΑφαιρεί τις "
            L"στρογγυλεμένες γωνίες και το εσωτερικό πλαίσιο των ιστοσελίδων και προσαρμόζει τις καρτέλες "
            L"και τη γραμμή διευθύνσεων. Οι εφαρμογές ιστού με απαιτητικά γραφικά μπορεί να είναι πιο "
            L"αργές.\r\n\r\nΑπόκρυψη περισπασμών και χρήση κενής αρχικής σελίδας\r\nΧρησιμοποιεί κενές "
            L"αρχικές σελίδες και νέες καρτέλες. Κρύβει τα Copilot και Rewards, τις προτάσεις αγορών και τις "
            L"προεπισκοπήσεις καρτελών και καταστέλλει διαφημιστικά μηνύματα και αυτόματες εισαγωγές από "
            L"άλλα προγράμματα περιήγησης. Απενεργοποιεί επίσης την εκτέλεση στο παρασκήνιο. Το Pilox "
            L"ενεργοποιεί τη λειτουργία προγραμματιστή επεκτάσεων για κενές νέες καρτέλες. Αυτή η λειτουργία "
            L"παραμένει ενεργή μετά το κλείσιμο του Pilox.\r\n\r\n"
            L"Διατήρηση παραθύρου μετά την τελευταία καρτέλα\r\nΤο "
            L"κλείσιμο της τελευταίας καρτέλας ιστοσελίδας αφήνει το κανονικό παράθυρο ανοιχτό με νέα "
            L"καρτέλα. Απαιτεί Edge 159 ή νεότερο. Δεν ισχύει για InPrivate ή παράθυρα επισκέπτη. Με ενεργές "
            L"τις κενές νέες καρτέλες, το παράθυρο παραμένει ανοιχτό και όταν κλείνει η καρτέλα "
            L"αντικατάστασης. Οι προσωπικοί λογαριασμοί Microsoft ενδέχεται να "
            L"εμποδίζουν την επιβολή αυτής της ρύθμισης.\r\n\r\nΜετά τις αλλαγές, κλείστε όλα τα παράθυρα "
            L"του Edge και ανοίξτε ξανά το πρόγραμμα περιήγησης. Η απενεργοποίηση μιας επιλογής ή το "
            L"κλείσιμο του Pilox επαναφέρει τις αποθηκευμένες ρυθμίσεις περιήγησης.\r\n\r\nΓΕΝΙΚΑ\r\nΓλώσσα "
            L"εφαρμογής\r\n"
            L"Επιλέξτε γλώσσα από τις"
            L" ρυθμίσεις. Η γλώσσα αλλάζει μόλις εφαρμόσετε τις ρυθμίσεις και η επιλογή διατηρείται για τις "
            L"επόμενες εκκινήσεις. Αρχικά χρησιμοποιείται η γλώσσα των Windows ή τα αγγλικά ΗΠΑ.\r\n\r\n"
            L"Αποθήκευση ρυθμίσεων σε XML\r\nΑποθηκεύει τις ρυθμίσεις του Pilox και τις θέσεις των παραθύρων "
            L"του σε αρχείο XML.\r\n\r\nΕκκίνηση με τα Windows\r\nΞεκινά αυτόματα το Pilox όταν συνδέεστε στα"
            L" Windows. Αν μετακινήσετε το πρόγραμμα σε άλλον φάκελο, ενεργοποιήστε ξανά την αυτόματη "
            L"εκκίνηση.\r\n\r\nΠροειδοποίηση για μη αποθηκευμένες αλλαγές\r\nΤο κλείσιμο των ρυθμίσεων με μη "
            L"αποθηκευμένες αλλαγές ζητά την αποθήκευσή τους.\r\n\r\nΕισαγωγή XML… / Εξαγωγή XML…\r\nΗ "
            L"εξαγωγή αποθηκεύει και εφαρμόζει πρώτα τις τρέχουσες επιλογές και έπειτα αποθηκεύει ένα "
            L"αντίγραφο στο επιλεγμένο αρχείο XML. Η εισαγωγή αντικαθιστά τις αποθηκευμένες επιλογές με "
            L"ρυθμίσεις από αρχείο XML και τις εφαρμόζει αμέσως.\r\n\r\nΒΟΗΘΕΙΑ\r\nΠατήστε F1 στις Ρυθμίσεις "
            L"για να ανοίξετε τη Βοήθεια.\r\n\r\nΣτη Βοήθεια και τις Πληροφορίες, το Ctrl+F ανοίγει την "
            L"αναζήτηση, τα F3 και Shift+F3 βρίσκουν την επόμενη και την προηγούμενη αντιστοιχία και το "
            L"Ctrl+P ανοίγει την εκτύπωση. Το κλείσιμο αυτών των παραθύρων δεν τερματίζει το Pilox.\r\n\r\n"
            L"Αναζητά στο κείμενο του τρέχοντος παραθύρου Βοήθειας ή Πληροφοριών. Μπορείτε να κάνετε διάκριση"
            L" πεζών-κεφαλαίων, να αναζητήσετε ολόκληρες λέξεις, να περιορίσετε τις αντιστοιχίες στην αρχή ή "
            L"το τέλος γραμμής, να χρησιμοποιήσετε κανονικές εκφράσεις και να αναζητήσετε προς τα πίσω.\r\n"
            L"\r\nΣΥΜΒΑΤΟΤΗΤΑ\r\nΤο Pilox προορίζεται για Windows 8, Windows Server 2012 και νεότερα. "
            L"Ορισμένες λειτουργίες απαιτούν Windows 11 x64. Οι επιλογές που δεν ισχύουν για το σύστημα "
            L"εμφανίζονται γκρι και δεν είναι διαθέσιμες."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web sadržaj bez zaobljenih uglova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće funkcije i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ne zatvaraj prozor zatvaranjem posljednje kartice" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofona u stilu Windowsa 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Bosanski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"bs-Latn-BA" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u području obavijesti. Desnim klikom na njegovu ikonu otvara se meni."
            L"\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\nSačuvaj\r\nČuva i primjenjuje "
            L"postavke i zatvara prozor.\r\n\r\nOtkaži\r\nZatvara postavke. Ako se pojavi upit, možete "
            L"sačuvati ili odbaciti promjene.\r\n\r\nPrimijeni\r\nČuva i primjenjuje postavke i ostavlja "
            L"prozor otvorenim.\r\n\r\nTočkić miša iznad zaglavlja kartica koja ne stanu pomjera zaglavlja "
            L"bez promjene odabrane kartice. Ctrl+Tab prelazi na sljedeću karticu; Ctrl+Shift+Tab prelazi na "
            L"prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10\r\nPritisnite "
            L"Alt+Tab da prelazite s jednog prozora na drugi uz pretpregled. Isključivanje vraća prethodni "
            L"prebacivač. Zahtijeva Windows 11 x64.\r\n\r\nOštri uglovi prozora\r\nMijenja zaobljene uglove "
            L"prozora u oštre.\r\n\r\nIzgled prozora\r\n„Sistemski“ vraća sistemski okvir. Ostale opcije "
            L"mijenjaju naslovne trake i okvire podržanih prozora. Prozori mapa u Istraživaču i prozori "
            L"konzole zadržavaju uobičajeni izgled.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka\r\n"
            L"Smanjuje traku zadataka u Windowsu 11. Isključivanje ili izlazak vraća izvorni raspored. "
            L"Zahtijeva Windows 11 x64.\r\n\r\nAnimiraj strelicu skrivenih ikona\r\nIsključivanje ostavlja "
            L"strelicu skrivenih ikona nepomičnom.\r\n\r\nIkona mikrofona u stilu Windowsa 10\r\nPrikazuje "
            L"ikonu u stilu Windowsa 10 dok se mikrofon koristi. Opcija je uključena prema zadanim "
            L"postavkama.\r\n\r\nKoristi retro kontrolu jačine zvuka\r\nOznačeno: izvorna kontrola glasnoće "
            L"iz Windowsa 7. Neoznačeno: kontrola iz Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\n"
            L"Pri prvoj upotrebi možda će biti potrebno preuzeti datoteke "
            L"s interneta.\r\n\r\nMENI START\r\nKompaktni meni Start\r\nPrikazuje meni Start s pločicama u "
            L"stilu Windowsa 10. Radi s oba rasporeda trake zadataka. Isključivanje ili izlazak vraća "
            L"prethodni režim. Zahtijeva Windows 11 x64.\r\n\r\nIsključi glatko pomicanje\r\nTočkić miša "
            L"pomjera meni u koracima, bez animacije.\r\n\r\nUvijek prikazuj klizače\r\nPotrebni klizači u "
            L"kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za korištenje postavke "
            L"Windowsa.\r\n\r\nUvijek ponudi otvaranje lokacije datoteke\r\nDodaje naredbu u kontekstni meni "
            L"aplikacije ako Pilox može pronaći njenu datoteku ili mapu.\r\n\r\nIkona postavki\r\nPrikazuje "
            L"izvorno dugme postavki u lijevoj koloni kompaktnog Starta. Otvara iste postavke Windowsa kao "
            L"Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa 10\r\nKoristi kontekstne "
            L"menije u stilu Windowsa 10 za datoteke i fascikle. Zahtijeva Windows 11 x64.\r\n\r\nSakrij "
            L"datoteke i mape čiji naziv počinje tačkom\r\nSkriva u Istraživaču stavke čiji naziv počinje "
            L"tačkom, kao što je .git. Osvježite mapu nakon promjene postavke. Uključite prikaz skrivenih "
            L"stavki da biste ih vidjeli.\r\n\r\nSakrij naslov i ikonu Explorera\r\nSkriva naslov i ikonu u "
            L"naslovnim trakama prozora fascikli Explorera.\r\n\r\nMICROSOFT EDGE\r\nOve opcije su "
            L"podrazumijevano uključene. Pilox održava izabrane postavke preglednika dok radi.\r\n\r\nWeb "
            L"sadržaj bez zaobljenih uglova i margina\r\nUklanja zaobljene uglove i unutrašnji okvir "
            L"web-stranica i prilagođava kartice i adresnu traku. Grafički zahtjevne web-aplikacije mogu "
            L"raditi sporije uz ovu opciju.\r\n\r\nSakrij ometajuće funkcije i koristi praznu početnu "
            L"stranicu\r\nKoristi prazne početne stranice i nove kartice. Skriva Copilot, Rewards, "
            L"prijedloge za kupovinu i preglede kartica te potiskuje promotivne poruke i automatski uvoz iz "
            L"drugih preglednika. Isključuje i rad u pozadini. Pilox uključuje razvojni način rada "
            L"proširenja za prazne nove kartice. Taj način ostaje uključen nakon zatvaranja Piloxa.\r\n\r\n"
            L"Ne zatvaraj prozor zatvaranjem "
            L"posljednje kartice\r\nZatvaranje "
            L"posljednje kartice s web-stranicom ostavlja običan prozor otvoren s novom karticom. Zahtijeva "
            L"Edge 159 ili noviji. Ne odnosi se na InPrivate ili prozore gosta. Kada su uključene prazne "
            L"nove kartice, prozor ostaje otvoren i nakon zatvaranja zamjenske kartice. Lični Microsoft "
            L"računi mogu spriječiti nametanje ove postavke.\r\n\r\nNakon promjene "
            L"ovih opcija zatvorite sve prozore Edgea i ponovo otvorite preglednik. Isključivanje opcije ili "
            L"zatvaranje Piloxa vraća sačuvane postavke preglednika.\r\n\r\nOPĆENITO\r\nJezik programa\r\n"
            L"Odaberite "
            L"jezik u postavkama. Jezik se mijenja čim primijenite postavke, a izbor se čuva za naredna "
            L"pokretanja. Prvi put koristi se jezik Windows interfejsa ili američki engleski.\r\n\r\nČuvaj "
            L"postavke u XML formatu\r\nSprema postavke Piloxa i položaje njegovih prozora u XML datoteku."
            L"\r\n\r\nPokreni uz Windows\r\nAutomatski pokreće Pilox nakon prijave u Windows. Nakon "
            L"premještanja programa u drugu fasciklu ponovo uključite automatsko pokretanje.\r\n\r\nUpozori "
            L"na nesačuvane promjene\r\nPri zatvaranju postavki s nesačuvanim promjenama postavlja se pitanje"
            L" o čuvanju.\r\n\r\nUvezi XML… / Izvezi XML…\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a"
            L" zatim čuva njihovu kopiju u odabranu XML datoteku. Uvoz zamjenjuje sačuvane opcije postavkama "
            L"iz XML datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Postavkama da otvorite "
            L"pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i "
            L"prethodno podudaranje, a Ctrl+P otvara štampanje. Zatvaranje ovih obrazaca ne zatvara Pilox."
            L"\r\n\r\nPretražuje tekst u trenutnom prozoru Pomoć ili O programu. Možete razlikovati velika i "
            L"mala slova, tražiti cijele riječi, ograničiti podudaranje na početak ili kraj reda, koristiti "
            L"regularne izraze i pretraživati unazad.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows"
            L" 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije koje nisu "
            L"primjenjive na sistem su sive i nedostupne."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web-sadržaj bez zaobljenih kutova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće značajke i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ne zatvaraj prozor zatvaranjem posljednje kartice" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofona u stilu sustava Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Nije moguće dovršiti radnju." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Hrvatski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"hr-HR" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u području obavijesti. Desnim klikom na njegovu ikonu otvara se "
            L"izbornik.\r\n\r\nPostavke · Pomoć · O programu · Izlaz\r\n\r\nPOSTAVKE\r\nSpremi\r\nSprema i "
            L"primjenjuje postavke i zatvara prozor.\r\n\r\nOdustani\r\nZatvara postavke. Ako se prikaže "
            L"upit, možete spremiti ili odbaciti promjene.\r\n\r\nPrimijeni\r\nSprema i primjenjuje postavke "
            L"i ostavlja prozor otvorenim.\r\n\r\nKotačić miša iznad zaglavlja kartica koja ne stanu pomiče "
            L"zaglavlja bez promjene odabrane kartice. Ctrl+Tab prelazi na sljedeću karticu; Ctrl+Shift+Tab "
            L"prelazi na prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10\r\n"
            L"Pritisnite Alt+Tab za prebacivanje između prozora uz pretpregled. Isključivanje vraća prethodni"
            L" prebacivač. Zahtijeva Windows 11 x64.\r\n\r\nOštri kutovi prozora\r\nMijenja zaobljene kutove "
            L"prozora u oštre.\r\n\r\nIzgled prozora\r\n„Sistemski” vraća okvir sustava. Ostale mogućnosti "
            L"mijenjaju naslovne trake i okvire podržanih prozora. Prozori mapa u Eksploreru i prozori "
            L"konzole zadržavaju uobičajeni izgled.\r\n\r\nPROGRAMSKA TRAKA\r\nKompaktna programska traka\r\n"
            L"Smanjuje programsku traku u sustavu Windows 11. Isključivanje ili izlazak vraća izvorni "
            L"raspored. Zahtijeva Windows 11 x64.\r\n\r\nAnimiraj strelicu skrivenih ikona\r\nIsključivanje "
            L"ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nIkona mikrofona u stilu sustava Windows 10"
            L"\r\nPrikazuje ikonu u stilu sustava Windows 10 dok se mikrofon koristi. Mogućnost je uključena "
            L"prema zadanim postavkama.\r\n\r\nKoristi retro kontrolu glasnoće\r\nOznačeno: izvorna kontrola "
            L"glasnoće iz sustava Windows 7. Neoznačeno: kontrola iz sustava Windows 10. Zahtijeva kompaktnu "
            L"programsku traku.\r\n\r\nPri prvoj upotrebi možda će biti potrebno preuzeti "
            L"datoteke s interneta.\r\n\r\nIZBORNIK START\r\nKompaktni izbornik Start\r\nPrikazuje izbornik "
            L"Start s pločicama u stilu sustava Windows 10. Radi s oba rasporeda programske trake. "
            L"Isključivanje ili izlazak vraća prethodni način rada. Zahtijeva Windows 11 x64.\r\n\r\nIsključi"
            L" glatko pomicanje\r\nKotačić miša pomiče izbornik u koracima, bez animacije.\r\n\r\nUvijek "
            L"prikazuj klizače\r\nPotrebni klizači u kompaktnom Startu ostaju vidljivi bez prelaska "
            L"pokazivačem. Isključite za primjenu postavke sustava Windows.\r\n\r\nUvijek ponudi otvaranje "
            L"mjesta datoteke\r\nDodaje naredbu u kontekstni izbornik aplikacije ako Pilox može pronaći "
            L"njezinu datoteku ili mapu.\r\n\r\nIkona Postavki\r\nPrikazuje izvorni gumb Postavki u lijevom "
            L"stupcu kompaktnog Starta. Otvara iste postavke sustava Windows kao Win+I.\r\n\r\nEXPLORER\r\n"
            L"Uranjajući kontekstni izbornici sustava Windows 10\r\nKoristi kontekstne izbornike u stilu "
            L"Windowsa 10 za datoteke i mape. Zahtijeva Windows 11 x64.\r\n\r\nSakrij datoteke i mape čiji "
            L"naziv počinje točkom\r\nSakriva u Eksploreru stavke čiji naziv počinje točkom, kao što je .git."
            L" Osvježite mapu nakon promjene postavke. Uključite prikaz skrivenih stavki da biste ih vidjeli."
            L"\r\n\r\nSakrij naslov i ikonu Explorera\r\nSkriva naslov i ikonu u naslovnim trakama prozora "
            L"mapa Explorera.\r\n\r\nMICROSOFT EDGE\r\nOve su mogućnosti uključene prema zadanim postavkama. "
            L"Pilox održava odabrane postavke preglednika dok je pokrenut.\r\n\r\nWeb-sadržaj bez zaobljenih "
            L"kutova i margina\r\nUklanja zaobljene kutove i unutarnji okvir web-stranica te prilagođava "
            L"kartice i adresnu traku. Grafički zahtjevne web-aplikacije mogu raditi sporije uz ovu "
            L"mogućnost.\r\n\r\nSakrij ometajuće značajke i koristi praznu početnu stranicu\r\nUpotrebljava "
            L"prazne početne stranice i nove kartice. Skriva Copilot, Rewards, prijedloge za kupnju i "
            L"pretpreglede kartica te suzbija promotivne poruke i automatski uvoz iz drugih preglednika. "
            L"Isključuje i rad u pozadini. Pilox uključuje način rada za razvojne programere proširenja za "
            L"prazne nove kartice. Taj način ostaje uključen nakon zatvaranja Piloxa.\r\n\r\nNe zatvaraj "
            L"prozor zatvaranjem posljednje "
            L"kartice\r\nZatvaranjem "
            L"posljednje kartice s web-stranicom običan prozor ostaje otvoren s novom karticom. Zahtijeva "
            L"Edge 159 ili noviji. Ne odnosi se na InPrivate ili prozore gosta. Kada su uključene prazne "
            L"nove kartice, prozor ostaje otvoren i nakon zatvaranja zamjenske kartice. Osobni Microsoftovi "
            L"računi mogu spriječiti nametanje te postavke.\r\n\r\nNakon "
            L"promjene ovih mogućnosti zatvorite sve prozore Edgea i ponovno otvorite preglednik. "
            L"Isključivanje mogućnosti ili zatvaranje Piloxa vraća spremljene postavke preglednika.\r\n\r\n"
            L"OPĆENITO\r\nJezik programa\r\nOdaberite jezik u postavkama. Jezik se "
            L"mijenja čim primijenite postavke, a odabir se sprema za buduća pokretanja. Prvi se put koristi "
            L"jezik sučelja Windowsa ili američki engleski.\r\n\r\nSpremaj postavke u XML formatu\r\nSprema "
            L"postavke Piloxa i položaje njegovih prozora u XML datoteku.\r\n\r\nPokreni sa sustavom Windows"
            L"\r\nAutomatski pokreće Pilox nakon prijave u Windows. Nakon premještanja programa u drugu mapu "
            L"ponovno uključite automatsko pokretanje.\r\n\r\nUpozori na nespremljene promjene\r\nPri "
            L"zatvaranju postavki s nespremljenim promjenama postavlja se pitanje o spremanju.\r\n\r\nUvezi "
            L"XML… / Izvezi XML…\r\nIzvoz prvo sprema i primjenjuje trenutačne mogućnosti, a zatim sprema "
            L"njihovu kopiju u odabranu XML datoteku. Uvoz zamjenjuje spremljene mogućnosti postavkama iz XML"
            L" datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Postavkama za otvaranje "
            L"pomoći.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretraživanje, F3 i Shift+F3 pronalaze "
            L"sljedeće i prethodno podudaranje, a Ctrl+P otvara ispis. Zatvaranje ovih obrazaca ne zatvara "
            L"Pilox.\r\n\r\nPretražuje tekst u trenutačnom prozoru Pomoć ili O programu. Možete razlikovati "
            L"velika i mala slova, tražiti cijele riječi, ograničiti podudaranje na početak ili kraj retka, "
            L"koristiti regularne izraze i pretraživati unatrag.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen"
            L" za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. "
            L"Mogućnosti koje nisu primjenjive na sustav sive su i nedostupne."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Spletna vsebina brez zaobljenih vogalov in robov" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skrij moteče funkcije in uporabi prazno domačo stran" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ob zaprtju zadnjega zavihka ohrani odprto okno" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofona v slogu sistema Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Dejanja ni bilo mogoče dokončati." },
        LocalizedText{ TXT_EXIT, L"Izhod" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenščina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sl-SI" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPORABA\r\nPilox deluje v območju za obvestila. Z desnim klikom njegove ikone odprete meni.\r\n"
            L"\r\nNastavitve · Pomoč · O programu · Izhod\r\n\r\nNASTAVITVE\r\nShrani\r\nShrani in uveljavi "
            L"nastavitve ter zapre okno.\r\n\r\nPrekliči\r\nZapre nastavitve. Če se prikaže vprašanje, lahko "
            L"spremembe shranite ali zavržete.\r\n\r\nUporabi\r\nShrani in uveljavi nastavitve ter pusti okno"
            L" odprto.\r\n\r\nMiškino kolesce nad glavami zavihkov, ki ne gredo v prostor, premika glave "
            L"brez spremembe izbranega zavihka. Ctrl+Tab preklopi na naslednji zavihek; Ctrl+Shift+Tab "
            L"preklopi na prejšnji zavihek.\r\n\r\nOKNA\r\nAlt+Tab v slogu sistema Windows 10\r\nPritisnite "
            L"Alt+Tab za preklapljanje med okni s predogledi. Izklop obnovi prejšnji preklopnik. Zahteva "
            L"Windows 11 x64.\r\n\r\nOstri vogali oken\r\nSpremeni zaobljene vogale oken v ostre.\r\n\r\n"
            L"Videz oken\r\nMožnost »Sistemski« obnovi sistemski okvir. Druge možnosti spremenijo naslovne "
            L"vrstice in okvirje podprtih oken. Okna map v Raziskovalcu in okna konzole ohranijo običajen "
            L"videz.\r\n\r\nOPRAVILNA VRSTICA\r\nKompaktna opravilna vrstica\r\nZmanjša opravilno vrstico "
            L"sistema Windows 11. Izklop ali izhod obnovi prvotno postavitev. Zahteva Windows 11 x64.\r\n\r\n"
            L"Animiraj puščico skritih ikon\r\nČe možnost izklopite, ostane puščica skritih ikon nepremična."
            L"\r\n\r\nIkona mikrofona v slogu sistema Windows 10\r\nMed uporabo mikrofona prikaže ikono v "
            L"slogu sistema Windows 10. Možnost je privzeto vklopljena.\r\n\r\nUporabi retro nadzor glasnosti"
            L"\r\nOznačeno: izvirni nadzor glasnosti iz sistema Windows 7. Neoznačeno: nadzor iz sistema "
            L"Windows 10. Zahteva strnjeno opravilno vrstico.\r\n\r\nOb"
            L" prvi uporabi bo morda treba prenesti datoteke iz interneta.\r\n\r\nMENI START\r\nStrnjen meni "
            L"Start\r\nPrikaže meni Start s ploščicami v slogu sistema Windows 10. Deluje z obema "
            L"postavitvama opravilne vrstice. Izklop ali izhod obnovi prejšnji način. Zahteva Windows 11 x64."
            L"\r\n\r\nOnemogoči gladko pomikanje\r\nMiškino kolesce pomika meni po korakih, brez animacije."
            L"\r\n\r\nVedno pokaži drsne trakove\r\nPotrebni drsni trakovi v strnjenem meniju Start ostanejo "
            L"vidni brez kazalca miške nad njimi. Izklopite za uporabo nastavitve sistema Windows.\r\n\r\n"
            L"Vedno ponudi odpiranje mesta datoteke\r\nDoda ukaz v priročni meni aplikacije, če Pilox lahko "
            L"najde njeno datoteko ali mapo.\r\n\r\nIkona Nastavitev\r\nPrikaže izvirni gumb Nastavitev v "
            L"levem stolpcu strnjenega menija Start. Odpre iste nastavitve sistema Windows kot Win+I.\r\n\r\n"
            L"RAZISKOVALEC\r\nPotopni priročni meniji sistema Windows 10\r\nZa datoteke in mape uporablja "
            L"priročne menije v slogu sistema Windows 10. Zahteva Windows 11 x64.\r\n\r\nSkrij datoteke in "
            L"mape, katerih ime se začne s piko\r\nV Raziskovalcu skrije elemente, katerih ime se začne s "
            L"piko, na primer .git. Po spremembi nastavitve osvežite mapo. Za ogled vklopite prikaz skritih "
            L"elementov.\r\n\r\nSkrij naslov in ikono Raziskovalca\r\nSkrije naslov in ikono v naslovnih "
            L"vrsticah oken map Raziskovalca.\r\n\r\nMICROSOFT EDGE\r\nTe možnosti so privzeto vključene. "
            L"Pilox med delovanjem ohranja izbrane nastavitve brskalnika.\r\n\r\nSpletna vsebina brez "
            L"zaobljenih vogalov in robov\r\nOdstrani zaobljene vogale in notranji okvir spletnih strani ter "
            L"prilagodi zavihke in naslovno vrstico. Grafično zahtevne spletne aplikacije lahko s to "
            L"možnostjo delujejo počasneje.\r\n\r\nSkrij moteče funkcije in uporabi prazno domačo stran\r\n"
            L"Uporablja prazne začetne strani in nove zavihke. Skrije Copilot, Rewards, nakupovalne predloge "
            L"in predoglede zavihkov ter preprečuje promocijska sporočila in samodejni uvoz iz drugih "
            L"brskalnikov. Izklopi tudi delovanje v ozadju. Pilox za prazne nove zavihke vklopi razvijalski "
            L"način za razširitve. Ta način ostane vklopljen tudi po zaprtju Piloxa.\r\n\r\nOb zaprtju "
            L"zadnjega zavihka ohrani odprto "
            L"okno\r\nPo zaprtju zadnjega "
            L"zavihka s spletno stranjo ostane običajno okno odprto z novim zavihkom. Zahteva Edge 159 ali "
            L"novejši. Ne velja za InPrivate ali gostujoča okna. Ko so vključeni prazni novi zavihki, ostane "
            L"okno odprto tudi ob zaprtju nadomestnega zavihka. Osebni "
            L"Microsoftovi računi lahko preprečijo uveljavljanje te nastavitve.\r\n\r\nPo spremembi teh "
            L"možnosti zaprite vsa okna Edge in ponovno odprite brskalnik. Izklop možnosti ali zaprtje "
            L"Piloxa obnovi shranjene nastavitve brskalnika.\r\n\r\n"
            L"SPLOŠNO\r\nJezik programa\r\nJezik izberite v "
            L"nastavitvah. Sprememba začne veljati takoj, ko uporabite nastavitve, in se shrani za prihodnje "
            L"zagone. Sprva se uporabi jezik vmesnika Windows ali ameriška angleščina.\r\n\r\nShranjuj "
            L"nastavitve v obliki XML\r\nShrani nastavitve Piloxa in položaje njegovih oken v datoteko XML."
            L"\r\n\r\nZaženi s sistemom Windows\r\nSamodejno zažene Pilox ob prijavi v Windows. Po premiku "
            L"programa v drugo mapo znova vključite samodejni zagon.\r\n\r\nOpozori na neshranjene spremembe"
            L"\r\nOb zapiranju nastavitev z neshranjenimi spremembami se pojavi vprašanje o shranjevanju.\r\n"
            L"\r\nUvozi XML… / Izvozi XML…\r\nIzvoz najprej shrani in uveljavi trenutne izbire, nato shrani "
            L"njihovo kopijo v izbrano datoteko XML. Uvoz zamenja shranjene izbire z nastavitvami iz datoteke"
            L" XML in jih takoj uveljavi.\r\n\r\nPOMOČ\r\nV Nastavitvah pritisnite F1, da odprete pomoč.\r\n"
            L"\r\nV Pomoči in O programu Ctrl+F odpre iskanje, F3 in Shift+F3 poiščeta naslednje in prejšnje "
            L"ujemanje, Ctrl+P pa odpre tiskanje. Zapiranje teh obrazcev ne zapre Piloxa.\r\n\r\nIšče po "
            L"besedilu trenutnega okna Pomoč ali O programu. Lahko razlikujete velike in male črke, iščete "
            L"cele besede, omejite ujemanje na začetek ali konec vrstice, uporabite regularne izraze in "
            L"iščete nazaj.\r\n\r\nZDRUŽLJIVOST\r\nPilox je namenjen sistemom Windows 8, Windows Server 2012 "
            L"in novejšim. Nekatere funkcije zahtevajo Windows 11 x64. Možnosti, ki ne veljajo za sistem, so "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web sadržaj bez zaobljenih uglova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće funkcije i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ne zatvaraj prozor zatvaranjem posljednje kartice" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Ikona mikrofona u stilu Windowsa 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_EXIT, L"Izlaz" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Crnogorski" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sr-Latn-ME" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPOTREBA\r\nPilox radi u oblasti obavještenja. Desnim klikom na njegovu ikonu otvara se meni."
            L"\r\n\r\nPodešavanja · Pomoć · O programu · Izlaz\r\n\r\nPODEŠAVANJA\r\nSačuvaj\r\nČuva i "
            L"primjenjuje podešavanja i zatvara prozor.\r\n\r\nOtkaži\r\nZatvara podešavanja. Ako se pojavi "
            L"upit, možete sačuvati ili odbaciti izmjene.\r\n\r\nPrimijeni\r\nČuva i primjenjuje podešavanja "
            L"i ostavlja prozor otvorenim.\r\n\r\nTočkić miša iznad zaglavlja kartica koja ne stanu pomjera "
            L"zaglavlja bez promjene izabrane kartice. Ctrl+Tab prelazi na sljedeću karticu; Ctrl+Shift+Tab "
            L"prelazi na prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10\r\n"
            L"Pritisnite Alt+Tab da prelazite s jednog prozora na drugi uz pregled. Isključivanje vraća "
            L"prethodni prebacivač. Zahtijeva Windows 11 x64.\r\n\r\nOštri uglovi prozora\r\nMijenja "
            L"zaobljene uglove prozora u oštre.\r\n\r\nIzgled prozora\r\n„Sistemski“ vraća sistemski okvir. "
            L"Ostale opcije mijenjaju naslovne trake i okvire podržanih prozora. Prozori fascikli u "
            L"Istraživaču i prozori konzole zadržavaju uobičajeni izgled.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna "
            L"traka zadataka\r\nSmanjuje traku zadataka u Windowsu 11. Isključivanje ili izlazak vraća "
            L"izvorni raspored. Zahtijeva Windows 11 x64.\r\n\r\nAnimiraj strelicu skrivenih ikona\r\n"
            L"Isključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nIkona mikrofona u stilu "
            L"Windowsa 10\r\nPrikazuje ikonu u stilu Windowsa 10 dok se mikrofon koristi. Opcija je "
            L"podrazumijevano uključena.\r\n\r\nKoristi retro kontrolu jačine zvuka\r\nOznačeno: izvorna "
            L"kontrola jačine zvuka iz Windowsa 7. Neoznačeno: kontrola iz Windowsa 10. Zahtijeva kompaktnu "
            L"traku zadataka.\r\n\r\nPri prvoj upotrebi možda će biti potrebno "
            L"preuzeti datoteke s interneta.\r\n\r\nMENI START\r\nKompaktni meni Start\r\nPrikazuje meni "
            L"Start s pločicama u stilu Windowsa 10. Radi s oba rasporeda trake zadataka. Isključivanje ili "
            L"izlazak vraća prethodni režim. Zahtijeva Windows 11 x64.\r\n\r\nIsključi glatko pomjeranje\r\n"
            L"Točkić miša pomjera meni u koracima, bez animacije.\r\n\r\nUvijek prikazuj klizače\r\nPotrebni "
            L"klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za korišćenje "
            L"podešavanja Windowsa.\r\n\r\nUvijek ponudi otvaranje lokacije datoteke\r\nDodaje komandu u "
            L"kontekstni meni aplikacije ako Pilox može pronaći njenu datoteku ili fasciklu.\r\n\r\nIkona "
            L"podešavanja\r\nPrikazuje izvorno dugme podešavanja u lijevoj koloni kompaktnog Starta. Otvara "
            L"ista podešavanja Windowsa kao Win+I.\r\n\r\nISTRAŽIVAČ\r\nImerzivni kontekstni meniji Windowsa "
            L"10\r\nKoristi kontekstne menije u stilu Windowsa 10 za datoteke i fascikle. Zahtijeva Windows "
            L"11 x64.\r\n\r\nSakrij datoteke i fascikle čiji naziv počinje tačkom\r\nSakriva u Istraživaču "
            L"stavke čiji naziv počinje tačkom, na primjer .git. Osvježite fasciklu nakon promjene "
            L"podešavanja. Uključite prikaz skrivenih stavki da biste ih vidjeli.\r\n\r\nSakrij naslov i "
            L"ikonu Explorera\r\nSkriva naslov i ikonu u naslovnim trakama prozora fascikli Explorera.\r\n"
            L"\r\nMICROSOFT EDGE\r\nOve opcije su podrazumijevano uključene. Pilox održava izabrana "
            L"podešavanja pregledača dok radi.\r\n\r\nWeb sadržaj bez zaobljenih uglova i margina\r\nUklanja "
            L"zaobljene uglove i unutrašnji okvir veb-stranica i prilagođava kartice i adresnu traku. "
            L"Grafički zahtjevne veb-aplikacije mogu raditi sporije uz ovu opciju.\r\n\r\nSakrij ometajuće "
            L"funkcije i koristi praznu početnu stranicu\r\nKoristi prazne početne stranice i nove kartice. "
            L"Skriva Copilot, Rewards, prijedloge za kupovinu i preglede kartica te potiskuje promotivne "
            L"poruke i automatski uvoz iz drugih pregledača. Isključuje i rad u pozadini. Pilox uključuje "
            L"režim za programere proširenja za prazne nove kartice. Taj režim ostaje uključen nakon "
            L"zatvaranja Piloxa.\r\n\r\nNe zatvaraj "
            L"prozor zatvaranjem "
            L"posljednje kartice\r\nZatvaranje posljednje kartice s veb-stranicom ostavlja običan prozor "
            L"otvoren s novom karticom. Zahtijeva Edge 159 ili noviji. Ne odnosi se na InPrivate ili prozore "
            L"gosta. Kada su uključene prazne nove kartice, prozor ostaje otvoren i nakon zatvaranja "
            L"zamjenske kartice. Lični Microsoft nalozi mogu spriječiti "
            L"nametanje ovog podešavanja.\r\n\r\nNakon promjene ovih opcija zatvorite sve prozore Edgea i "
            L"ponovo otvorite pregledač. Isključivanje opcije ili zatvaranje Piloxa vraća sačuvana "
            L"podešavanja pregledača.\r\n\r\nOPŠTE\r\nJezik programa\r\nIzaberite jezik u "
            L"podešavanjima. Jezik se mijenja čim "
            L"primijenite podešavanja, a izbor se čuva za naredna pokretanja. Prvi put koristi se jezik "
            L"Windows interfejsa ili američki engleski.\r\n\r\nČuvaj podešavanja u XML formatu\r\nČuva "
            L"podešavanja Piloxa i položaje njegovih prozora u XML datoteci.\r\n\r\nPokreni uz Windows\r\n"
            L"Automatski pokreće Pilox nakon prijave u Windows. Nakon premještanja programa u drugu fasciklu "
            L"ponovo uključite automatsko pokretanje.\r\n\r\nUpozori na nesačuvane izmjene\r\nPri zatvaranju "
            L"podešavanja s nesačuvanim promjenama postavlja se pitanje o čuvanju.\r\n\r\nUvezi XML… / Izvezi"
            L" XML…\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a zatim čuva njihovu kopiju u izabranu "
            L"XML datoteku. Uvoz zamjenjuje sačuvane opcije podešavanjima iz XML datoteke i odmah ih "
            L"primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Podešavanjima da otvorite pomoć.\r\n\r\nU Pomoći i"
            L" O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno poklapanje, a "
            L"Ctrl+P otvara štampanje. Zatvaranje ovih obrazaca ne zatvara Pilox.\r\n\r\nPretražuje tekst u "
            L"trenutnom prozoru Pomoć ili O programu. Možete razlikovati velika i mala slova, tražiti cijele "
            L"riječi, ograničiti podudaranje na početak ili kraj reda, koristiti regularne izraze i "
            L"pretraživati unazad.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, Windows Server "
            L"2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije koje nijesu primjenjive na "
            L"sistem su sive i nedostupne."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Вэб-змесціва без закругленых вуглоў і палёў" },
        LocalizedText{ TXT_EDGE_SIMPLIFY,
            L"Схаваць адцягваючыя функцыі і выкарыстоўваць пустую хатнюю старонку"
        },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не закрываць акно пасля закрыцця апошняй укладкі" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Значок мікрафона ў стылі Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Не ўдалося завяршыць аперацыю." },
        LocalizedText{ TXT_EXIT, L"Выйсці" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Беларуская" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"be-BY" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ВЫКАРЫСТАННЕ\r\nPilox працуе ў вобласці апавяшчэнняў. Каб адкрыць меню, пстрыкніце яго значок "
            L"правай кнопкай мышы.\r\n\r\nНалады · Даведка · Пра праграму · Выйсці\r\n\r\nНАЛАДЫ\r\nЗахаваць"
            L"\r\nЗахоўвае і ўжывае налады і закрывае акно.\r\n\r\nСкасаваць\r\nЗакрывае налады. Калі "
            L"з’явіцца запыт, можна захаваць або адхіліць змены.\r\n\r\nУжыць\r\nЗахоўвае і ўжывае налады і "
            L"пакідае акно адкрытым.\r\n\r\nКола мышы над загалоўкамі ўкладак, якія не змяшчаюцца, "
            L"пракручвае іх без змены выбранай укладкі. Ctrl+Tab пераключае на наступную ўкладку; "
            L"Ctrl+Shift+Tab пераключае на папярэднюю ўкладку.\r\n\r\nВОКНЫ\r\nAlt+Tab у стылі Windows 10\r\n"
            L"Націсніце "
            L"Alt+Tab, каб пераключацца паміж вокнамі з папярэднім праглядам. Выключэнне аднаўляе папярэдні "
            L"пераключальнік. Патрабуецца Windows 11 x64.\r\n\r\nВострыя вуглы вокнаў\r\nЗамяняе закругленыя "
            L"вуглы вокнаў на прамыя.\r\n\r\nВыгляд вокнаў\r\n«Сістэмны» аднаўляе сістэмную рамку. Астатнія "
            L"параметры змяняюць загалоўкі і рамкі вокнаў, якія падтрымліваюцца. Вокны папак Правадыра і "
            L"вокны кансолі захоўваюць звычайны выгляд.\r\n\r\nПАНЭЛЬ ЗАДАЧ\r\nКампактная панэль задач\r\n"
            L"Робіць панэль задач Windows 11 больш кампактнай. Адключэнне або выхад аднаўляе зыходнае "
            L"размяшчэнне. Патрабуецца Windows 11 x64.\r\n\r\nАнімаваць стрэлку схаваных значкоў\r\nПры "
            L"адключэнні стрэлка схаваных значкоў застаецца нерухомай.\r\n\r\nЗначок мікрафона ў стылі "
            L"Windows 10\r\nПаказвае значок у стылі Windows 10, калі мікрафон выкарыстоўваецца. Параметр "
            L"уключаны па змаўчанні.\r\n\r\nВыкарыстоўваць рэгулятар гучнасці ў стылі рэтра\r\nПазначана: "
            L"зыходны рэгулятар гучнасці Windows 7. Не пазначана: рэгулятар Windows 10. Патрабуе кампактнай "
            L"панэлі задач.\r\n\r\nПры першым выкарыстанні можа спатрэбіцца "
            L"спампаваць файлы з інтэрнэту.\r\n\r\nМЕНЮ «ПУСК»\r\nКампактнае меню Пуск\r\nПаказвае меню "
            L"«Пуск» з пліткамі ў стылі Windows 10. Працуе з абодвума варыянтамі панэлі задач. Выключэнне або"
            L" выхад аднаўляе папярэдні рэжым. Патрабуецца Windows 11 x64.\r\n\r\nАдключыць плаўную пракрутку"
            L"\r\nКола мышы пракручвае меню па кроках, без анімацыі.\r\n\r\nЗаўсёды паказваць палосы "
            L"пракруткі\r\nПатрэбныя палосы пракруткі ў кампактным меню Пуск бачныя без навядзення "
            L"ўказальніка. Выключыце, каб выкарыстоўваць наладу Windows.\r\n\r\nЗаўсёды прапаноўваць адкрыццё"
            L" месца файла\r\nДадае каманду ў кантэкстнае меню праграмы, калі Pilox можа знайсці яе файл або "
            L"папку.\r\n\r\nЗначок Параметраў\r\nПаказвае зыходную кнопку Параметраў у левым слупку "
            L"кампактнага меню Пуск. Яна адкрывае тыя ж параметры Windows, што і Win+I.\r\n\r\nПРАВАДЫР\r\n"
            L"Імерсіўныя кантэкстныя меню Windows 10\r\nВыкарыстоўвае кантэкстныя меню ў стылі Windows 10 для"
            L" файлаў і папак. Патрабуецца Windows 11 x64.\r\n\r\nХаваць файлы і папкі, назвы якіх пачынаюцца"
            L" з кропкі\r\nХавае ў Правадыры элементы, назвы якіх пачынаюцца з кропкі, напрыклад .git. Пасля "
            L"змены параметра абнавіце папку. Каб убачыць гэтыя элементы, уключыце паказ схаваных элементаў."
            L"\r\n\r\nСхаваць загаловак і значок Правадыра\r\nХавае загаловак і значок у радках загалоўкаў "
            L"вокнаў папак Правадыра.\r\n\r\nMICROSOFT EDGE\r\nГэтыя параметры ўключаны па змаўчанні. Pilox "
            L"падтрымлівае выбраныя налады браўзера, пакуль працуе.\r\n\r\nВэб-змесціва без закругленых "
            L"вуглоў і палёў\r\nПрыбірае закругленыя вуглы і ўнутраную рамку вэб-старонак, змяняе выгляд "
            L"укладак і адраснага радка. Графічна патрабавальныя вэб-праграмы з гэтым параметрам могуць "
            L"працаваць павольней.\r\n\r\nСхаваць адцягваючыя функцыі і выкарыстоўваць пустую хатнюю "
            L"старонку\r\nВыкарыстоўвае пустыя пачатковыя старонкі і новыя ўкладкі. Хавае Copilot, Rewards, "
            L"прапановы пакупак і папярэдні прагляд укладак, а таксама блакуе рэкламныя паведамленні і "
            L"аўтаматычны імпарт з іншых браўзераў. Таксама адключае працу ў фоне. Pilox уключае рэжым "
            L"распрацоўшчыка пашырэнняў для пустых новых укладак. Гэты рэжым застаецца ўключаным пасля "
            L"закрыцця Pilox.\r\n\r\nНе закрываць акно "
            L"пасля закрыцця апошняй "
            L"укладкі\r\nПасля закрыцця апошняй укладкі з вэб-старонкай звычайнае акно застаецца адкрытым з "
            L"новай укладкай. Патрабуе Edge 159 або навейшы. Не датычыцца InPrivate ці гасцявых вокнаў. Калі "
            L"ўключаны пустыя новыя ўкладкі, акно застаецца адкрытым і пасля закрыцця заменнай укладкі. "
            L"Асабістыя ўліковыя запісы Microsoft могуць перашкаджаць "
            L"прымусоваму ўжыванню гэтай налады.\r\n\r\nПасля змены гэтых параметраў зачыніце ўсе вокны Edge "
            L"і зноў адкрыйце браўзер. Адключэнне параметра або закрыццё Pilox аднаўляе захаваныя налады "
            L"браўзера.\r\n\r\nАГУЛЬНЫЯ\r\nМова праграмы\r\nВыберыце мову ў наладах. Мова "
            L"змяняецца адразу пасля ўжывання налад, а выбар захоўваецца для наступных запускаў. Спачатку "
            L"выкарыстоўваецца мова інтэрфейсу Windows або амерыканская англійская.\r\n\r\nЗахоўваць налады ў"
            L" фармаце XML\r\nЗахоўвае налады Pilox і размяшчэнне яго вокнаў у файле XML.\r\n\r\nЗапускаць "
            L"разам з Windows\r\nАўтаматычна запускае Pilox пасля ўваходу ў Windows. Пасля пераносу праграмы "
            L"ў іншую папку зноў уключыце аўтаматычны запуск.\r\n\r\nПапярэджваць пра незахаваныя змены\r\n"
            L"Пры закрыцці налад з незахаванымі зменамі прапануецца захаваць іх.\r\n\r\nІмпартаваць XML… / "
            L"Экспартаваць XML…\r\nЭкспарт спачатку захоўвае і ўжывае бягучыя параметры, а потым захоўвае іх "
            L"копію ў выбраны файл XML. Імпарт замяняе захаваныя параметры наладамі з файла XML і адразу іх "
            L"ужывае.\r\n\r\nДАВЕДКА\r\nНацісніце F1 у Наладах, каб адкрыць Даведку.\r\n\r\nУ Даведцы і Пра "
            L"праграму Ctrl+F адкрывае пошук, F3 і Shift+F3 знаходзяць наступнае і папярэдняе супадзенне, а "
            L"Ctrl+P адкрывае друк. Закрыццё гэтых форм не закрывае Pilox.\r\n\r\nШукае ў тэксце бягучага "
            L"акна Даведкі або Пра праграму. Можна ўлічваць рэгістр літар, шукаць цэлыя словы, абмяжоўваць "
            L"супадзенні пачаткам або канцом радка, выкарыстоўваць рэгулярныя выразы і шукаць назад.\r\n\r\n"
            L"СУМЯШЧАЛЬНАСЦЬ\r\nPilox прызначаны для Windows 8, Windows Server 2012 і навейшых сістэм. "
            L"Некаторыя функцыі патрабуюць Windows 11 x64. Непрыдатныя для сістэмы параметры паказваюцца "
            L"шэрымі і недаступныя."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Уеб съдържание без заоблени ъгли и полета" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Скриване на разсейващите функции и празна начална страница" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не затваряй прозореца след последния раздел" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Икона на микрофона в стил Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцията не можа да бъде завършена." },
        LocalizedText{ TXT_EXIT, L"Изход" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Български" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"bg-BG" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox работи в областта за уведомяване. Щракнете с десния бутон върху иконата му, "
            L"за да отворите менюто.\r\n\r\nНастройки · Помощ · За програмата · Изход\r\n\r\nНАСТРОЙКИ\r\n"
            L"Запази\r\nЗаписва и прилага настройките и затваря прозореца.\r\n\r\nОтказ\r\nЗатваря "
            L"настройките. Ако се появи запитване, можете да запазите или отхвърлите промените.\r\n\r\n"
            L"Приложи\r\nЗаписва и прилага настройките и оставя прозореца отворен.\r\n\r\nКолелцето над "
            L"заглавията на разделите, които не се побират, ги превърта, без да сменя избрания раздел. "
            L"Ctrl+Tab преминава към следващия раздел; Ctrl+Shift+Tab преминава към предишния раздел.\r\n"
            L"\r\nПРОЗОРЦИ\r\nAlt+Tab в стила на Windows 10\r\nНатиснете Alt+Tab, за да превключвате между "
            L"прозорци с предварителен преглед. Изключването възстановява предишния превключвател. Изисква "
            L"Windows 11 x64.\r\n\r\nПравоъгълни ъгли на прозорците\r\nЗаменя заоблените ъгли на прозорците с"
            L" прави.\r\n\r\nОблик на прозорците\r\n„Системен“ възстановява системната рамка. Другите опции "
            L"променят заглавните ленти и рамките на поддържаните прозорци. Прозорците на папки във Файловия "
            L"мениджър и прозорците на конзолата запазват обичайния си вид.\r\n\r\nЛЕНТА НА ЗАДАЧИТЕ\r\n"
            L"Компактна лента на задачите\r\nПрави лентата на задачите в Windows 11 по-компактна. "
            L"Изключването или изходът възстановява първоначалното оформление. Изисква Windows 11 x64.\r\n"
            L"\r\nАнимирай стрелката на скритите икони\r\nИзключването оставя стрелката на скритите икони "
            L"неподвижна.\r\n\r\nИкона на микрофона в стил Windows 10\r\nПоказва икона в стил Windows 10, "
            L"когато микрофонът се използва. Опцията е включена по подразбиране.\r\n\r\nИзползвай ретро "
            L"регулатора на силата на звука\r\nОтметнато: оригиналното управление на силата на звука от "
            L"Windows 7. Неотметнато: управлението от Windows 10. Изисква компактната лента на задачите.\r\n"
            L"\r\nПри първа употреба може да се наложи изтегляне на файлове"
            L" от интернет.\r\n\r\nМЕНЮ „СТАРТ“\r\nКомпактно меню Старт\r\nПоказва меню „Старт“ с плочки в "
            L"стила на Windows 10. Работи и с двете оформления на лентата на задачите. Изключването или "
            L"излизането възстановява предишния режим. Изисква Windows 11 x64.\r\n\r\nИзключване на плавното "
            L"превъртане\r\nКолелцето на мишката превърта менюто на стъпки, без анимация.\r\n\r\nВинаги "
            L"показвай лентите за превъртане\r\nНужните ленти за превъртане в компактното меню Старт остават "
            L"видими без посочване с мишката. Изключете за използване на настройката на Windows.\r\n\r\n"
            L"Винаги предлагай отваряне на местоположението на файла\r\nДобавя командата в контекстното меню "
            L"на приложението, ако Pilox може да намери неговия файл или папка.\r\n\r\nИкона Настройки\r\n"
            L"Показва оригиналния бутон Настройки в лявата колона на компактното меню Старт. Отваря същите "
            L"настройки на Windows като Win+I.\r\n\r\nФАЙЛОВ МЕНИДЖЪР\r\nПоглъщащи контекстни менюта на "
            L"Windows 10\r\nИзползва контекстни менюта в стила на Windows 10 за файлове и папки. Изисква "
            L"Windows 11 x64.\r\n\r\nСкриване на файлове и папки с имена, започващи с точка\r\nСкрива във "
            L"Файловия мениджър елементите, чиито имена започват с точка, например .git. Обновете папката "
            L"след промяната. За да видите тези елементи, включете показването на скрити елементи.\r\n\r\n"
            L"Скриване на заглавието и иконата на Explorer\r\nСкрива заглавието и иконата в заглавните ленти "
            L"на прозорците на папки в Explorer.\r\n\r\nMICROSOFT EDGE\r\nТези опции са включени по "
            L"подразбиране. Pilox поддържа избраните настройки на браузъра, докато работи.\r\n\r\nУеб "
            L"съдържание без заоблени ъгли и полета\r\nПремахва заоблените ъгли и вътрешната рамка на уеб "
            L"страниците и променя разделите и адресната лента. Уеб приложенията с тежка графика може да "
            L"работят по-бавно с тази опция.\r\n\r\nСкриване на разсейващите функции и празна начална "
            L"страница\r\nИзползва празни начални страници и нови раздели. Скрива Copilot, Rewards, "
            L"предложенията за пазаруване и прегледите на раздели и потиска рекламните съобщения и "
            L"автоматичното импортиране от други браузъри. Изключва и работата във фонов режим. Pilox "
            L"включва режима за програмисти на разширения за празните нови раздели. Този режим остава "
            L"включен след затваряне на Pilox.\r\n\r\nНе "
            L"затваряй прозореца след последния "
            L"раздел\r\nСлед затваряне на последния раздел с уеб страница обикновеният прозорец остава "
            L"отворен с нов раздел. Изисква Edge 159 или по-нов. Не се отнася за InPrivate или прозорци за "
            L"гости. При включени празни нови раздели прозорецът остава отворен и след затваряне на "
            L"заместващия раздел. Личните акаунти в Microsoft може да попречат "
            L"на налагането на тази настройка.\r\n\r\nСлед промяна на тези опции затворете всички прозорци "
            L"на Edge и отворете браузъра отново. Изключването на опция или затварянето на Pilox "
            L"възстановява запазените настройки на браузъра.\r\n\r\nОБЩИ\r\nЕзик на програмата\r\n"
            L"Изберете език от "
            L"настройките. Езикът се сменя веднага след прилагането им, а изборът се запазва за следващите "
            L"стартирания. Първоначално се използва езикът на интерфейса на Windows или американски "
            L"английски.\r\n\r\nЗаписвай настройките във формат XML\r\nЗапазва настройките на Pilox и "
            L"позициите на прозорците му в XML файл.\r\n\r\nСтартирай с Windows\r\nСтартира Pilox автоматично"
            L" при влизане в Windows. След преместване на програмата в друга папка включете отново "
            L"автоматичното стартиране.\r\n\r\nПредупреждавай за незаписани промени\r\nПри затваряне на "
            L"настройките с незаписани промени се пита дали да бъдат записани.\r\n\r\nИмпортирай XML… / "
            L"Експортирай XML…\r\nЕкспортирането първо записва и прилага текущите опции, след което записва "
            L"тяхно копие в избрания XML файл. Импортирането заменя запазените опции с настройки от XML файл "
            L"и ги прилага веднага.\r\n\r\nПОМОЩ\r\nНатиснете F1 в Настройки, за да отворите помощта.\r\n\r\n"
            L"В Помощ и Относно Ctrl+F отваря търсенето, F3 и Shift+F3 намират следващото и предишното "
            L"съвпадение, а Ctrl+P отваря печатането. Затварянето на тези формуляри не затваря Pilox.\r\n\r\n"
            L"Търси в текста на текущия прозорец Помощ или Относно. Може да различава главни и малки букви, "
            L"да търси цели думи, да ограничава съвпаденията до началото или края на реда, да използва "
            L"регулярни изрази и да търси назад.\r\n\r\nСЪВМЕСТИМОСТ\r\nPilox е предназначен за Windows 8, "
            L"Windows Server 2012 и по-нови версии. Някои функции изискват Windows 11 x64. Неприложимите за "
            L"системата опции са сиви и недостъпни."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Веб-содржина без заоблени агли и маргини" },
        LocalizedText{ TXT_EDGE_SIMPLIFY,
            L"Сокриј ги функциите што одвлекуваат внимание и користи празна почетна страница"
        },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не затворај го прозорецот по последното јазиче" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Икона за микрофон во стилот на Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцијата не можеше да се заврши." },
        LocalizedText{ TXT_EXIT, L"Излез" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Македонски" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"mk-MK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox работи во областа за известувања. Со десен клик на неговата икона се отвора "
            L"менито.\r\n\r\nПоставки · Помош · За програмата · Излез\r\n\r\nПОСТАВКИ\r\nЗачувај\r\nГи "
            L"зачувува и применува поставките и го затвора прозорецот.\r\n\r\nОткажи\r\nГи затвора "
            L"поставките. Ако се појави прашање, можете да ги зачувате или отфрлите промените.\r\n\r\nПримени"
            L"\r\nГи зачувува и применува поставките и го остава прозорецот отворен.\r\n\r\nТркалцето над "
            L"заглавијата на јазичињата што не се собираат ги лизга без да го менува избраното јазиче. "
            L"Ctrl+Tab преминува на следното јазиче; Ctrl+Shift+Tab преминува на претходното јазиче.\r\n"
            L"\r\nПРОЗОРЦИ\r\nAlt+Tab во стилот на Windows 10\r\nПритиснете Alt+Tab за да се префрлате меѓу "
            L"прозорци со преглед. Исклучувањето го враќа претходниот префрлувач. Потребен е Windows 11 x64."
            L"\r\n\r\nОстри агли на прозорците\r\nГи менува заоблените агли на прозорците во прави.\r\n\r\n"
            L"Изглед на прозорците\r\n„Системски“ ја враќа системската рамка. Другите опции ги менуваат "
            L"насловните ленти и рамките на поддржаните прозорци. Прозорците со папки во Истражувачот и "
            L"прозорците на конзолата го задржуваат вообичаениот изглед.\r\n\r\nЛЕНТА СО ЗАДАЧИ\r\nКомпактна "
            L"лента со задачи\r\nЈа прави лентата со задачи во Windows 11 покомпактна. Исклучувањето или "
            L"излезот го враќа првобитниот распоред. Потребен е Windows 11 x64.\r\n\r\nАнимирај ја стрелката "
            L"за скриени икони\r\nИсклучувањето ја остава стрелката на скриените икони неподвижна.\r\n\r\n"
            L"Икона за микрофон во стилот на Windows 10\r\nПрикажува икона во стилот на Windows 10 кога се "
            L"користи микрофонот. Опцијата е стандардно вклучена.\r\n\r\nКористи ја ретро контролата за "
            L"јачина на звук\r\nОзначено: првичната контрола за јачина на звукот од Windows 7. Неозначено: "
            L"контролата од Windows 10. Ја бара компактната лента со задачи."
            L"\r\n\r\nПри првата употреба може да биде потребно преземање датотеки од интернет.\r\n\r\nМЕНИ "
            L"СТАРТ\r\nКомпактно мени Старт\r\nПрикажува мени Старт со плочки во стилот на Windows 10. Работи"
            L" со двата распореда на лентата со задачи. Исклучувањето или излезот го враќа претходниот режим."
            L" Потребен е Windows 11 x64.\r\n\r\nИсклучи мазно лизгање\r\nТркалцето на глувчето го лизга "
            L"менито во чекори, без анимација.\r\n\r\nСекогаш прикажувај ленти за лизгање\r\nПотребните ленти"
            L" за лизгање во компактното Старт-мени остануваат видливи без покажување со глувчето. Исклучете "
            L"за да се следи поставката на Windows.\r\n\r\nСекогаш понуди отворање на локацијата на "
            L"датотеката\r\nЈа додава командата во контекстното мени на апликацијата ако Pilox може да ја "
            L"најде нејзината датотека или папка.\r\n\r\nИкона Поставки\r\nГо прикажува изворното копче "
            L"Поставки во левата колона на компактното Старт-мени. Ги отвора истите поставки на Windows како "
            L"Win+I.\r\n\r\nИСТРАЖУВАЧ\r\nИмерзивни контекстни менија на Windows 10\r\nКористи контекстни "
            L"менија во стилот на Windows 10 за датотеки и папки. Потребен е Windows 11 x64.\r\n\r\nСокриј "
            L"датотеки и папки чии имиња почнуваат со точка\r\nГи крие во Истражувачот ставките чие име "
            L"почнува со точка, на пример .git. Освежете ја папката откако ќе ја смените поставката. Вклучете"
            L" го приказот на скриени ставки за да ги видите.\r\n\r\nСкриј наслов и икона на Explorer\r\nГи "
            L"крие насловот и иконата во насловните ленти на прозорците на папки во Explorer.\r\n\r\n"
            L"MICROSOFT EDGE\r\nОвие опции се стандардно вклучени. Pilox ги одржува избраните поставки на "
            L"прелистувачот додека работи.\r\n\r\nВеб-содржина без заоблени агли и маргини\r\nГи отстранува "
            L"заоблените агли и внатрешната рамка на веб-страниците и ги приспособува јазичињата и адресната "
            L"лента. Веб-апликациите со сложена графика може да работат побавно со оваа опција.\r\n\r\n"
            L"Сокриј ги функциите што одвлекуваат внимание и користи празна почетна страница\r\nКористи "
            L"празни почетни страници и нови јазичиња. Ги крие Copilot, Rewards, предлозите за купување и "
            L"прегледите на јазичињата и ги спречува рекламните пораки и автоматското увезување од други "
            L"прелистувачи. Исто така ја исклучува работата во заднина. Pilox го вклучува програмерскиот "
            L"режим за додатоци за празни нови јазичиња. Овој режим останува вклучен по затворањето на "
            L"Pilox.\r\n\r\nНе затворај го прозорецот по последното "
            L"јазиче\r\nПо затворањето на "
            L"последното јазиче со веб-страница, обичниот прозорец останува отворен со ново јазиче. Бара "
            L"Edge 159 или понов. Не важи за InPrivate или гостински прозорци. Кога се вклучени празни нови "
            L"јазичиња, прозорецот останува отворен и по затворањето на заменското јазиче. Личните сметки на "
            L"Microsoft може да го спречат наметнувањето на оваа "
            L"поставка.\r\n\r\nПо промена на овие опции, затворете ги сите прозорци на Edge и повторно "
            L"отворете го прелистувачот. Исклучувањето опција или затворањето на Pilox ги враќа зачуваните "
            L"поставки на прелистувачот.\r\n\r\nОПШТО"
            L"\r\nЈазик на програмата\r\nИзберете јазик од поставките. Јазикот се менува штом ги примените "
            L"поставките, а изборот се зачувува за следните стартувања. Првично се користи јазикот на "
            L"интерфејсот на Windows или американски англиски.\r\n\r\nЗачувувај ги поставките во формат XML"
            L"\r\nГи зачувува поставките на Pilox и позициите на неговите прозорци во XML-датотека.\r\n\r\n"
            L"Стартувај со Windows\r\nАвтоматски го стартува Pilox по најавувањето во Windows. По "
            L"преместувањето на програмата во друга папка повторно вклучете го автоматското стартување.\r\n"
            L"\r\nПредупреди за незачувани промени\r\nПри затворање на поставките со незачувани промени се "
            L"поставува прашање дали да се зачуваат.\r\n\r\nУвези XML… / Извези XML…\r\nИзвезувањето прво ги "
            L"зачувува и применува тековните опции, а потоа зачувува нивна копија во избраната XML-датотека. "
            L"Увезувањето ги заменува зачуваните опции со поставки од XML-датотека и веднаш ги применува.\r\n"
            L"\r\nПОМОШ\r\nПритиснете F1 во Поставки за да ја отворите помошта.\r\n\r\nВо Помош и За "
            L"програмата Ctrl+F отвора пребарување, F3 и Shift+F3 го наоѓаат следното и претходното "
            L"совпаѓање, а Ctrl+P отвора печатење. Затворањето на овие формулари не го затвора Pilox.\r\n\r\n"
            L"Пребарува во текстот на тековниот прозорец Помош или За програмата. Може да разликува големи и "
            L"мали букви, да бара цели зборови, да ги ограничи совпаѓањата на почетокот или крајот на редот, "
            L"да користи регуларни изрази и да пребарува наназад.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox е наменет за"
            L" Windows 8, Windows Server 2012 и понови верзии. Некои функции бараат Windows 11 x64. Опциите "
            L"што не се применливи за системот се сиви и недостапни."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Веб-садржај без заобљених углова и маргина" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Сакриј ометајуће функције и користи празну почетну страницу" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не затварај прозор затварањем последње картице" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Икона микрофона у стилу система Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцију није могуће довршити." },
        LocalizedText{ TXT_EXIT, L"Излаз" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Српски" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sr-Cyrl-RS" },
        LocalizedText{ TXT_HELP_TEXT,
            L"УПОТРЕБА\r\nPilox ради у области обавештења. Десним кликом на његову икону отвара се мени.\r\n"
            L"\r\nПодешавања · Помоћ · О програму · Излаз\r\n\r\nПОДЕШАВАЊА\r\nСачувај\r\nЧува и примењује "
            L"подешавања и затвара прозор.\r\n\r\nОткажи\r\nЗатвара подешавања. Ако се појави упит, можете да"
            L" сачувате или одбаците измене.\r\n\r\nПримени\r\nЧува и примењује подешавања и оставља прозор "
            L"отвореним.\r\n\r\nТочкић миша изнад заглавља картица која не стају помера заглавља без промене "
            L"изабране картице. Ctrl+Tab прелази на следећу картицу; Ctrl+Shift+Tab прелази на претходну "
            L"картицу.\r\n\r\nПРОЗОРИ\r\nAlt+Tab у стилу Windowsa 10\r\nПритисните Alt+Tab да "
            L"прелазите с једног прозора на други уз преглед. Искључивање враћа претходни пребацивач. Захтева"
            L" Windows 11 x64.\r\n\r\nОштри углови прозора\r\nМења заобљене углове прозора у оштре.\r\n\r\n"
            L"Изглед прозора\r\n„Системски“ враћа системски оквир. Остале опције мењају насловне траке и "
            L"оквире подржаних прозора. Прозори фасцикли у Истраживачу и прозори конзоле задржавају "
            L"уобичајени изглед.\r\n\r\nТРАКА ЗАДАТАКА\r\nКомпактна трака задатака\r\nСмањује траку задатака "
            L"у Windows-у 11. Искључивање или излазак враћа изворни распоред. Захтева Windows 11 x64.\r\n\r\n"
            L"Анимирај стрелицу скривених икона\r\nИскључивање оставља стрелицу скривених икона непомичном."
            L"\r\n\r\nИкона микрофона у стилу система Windows 10\r\nПриказује икону у стилу система Windows "
            L"10 док се микрофон користи. Опција је подразумевано укључена.\r\n\r\nКористи ретро контролу "
            L"јачине звука\r\nОзначено: изворна контрола јачине звука из Windows-а 7. Неозначено: контрола из"
            L" Windows-а 10. Захтева компактну траку задатака.\r\n\r\nПри"
            L" првој употреби можда ће бити потребно преузети датотеке с интернета.\r\n\r\nМЕНИ СТАРТ\r\n"
            L"Компактни мени Старт\r\nПриказује мени Старт с плочицама у стилу Windowsa 10. Ради с оба "
            L"распореда траке задатака. Искључивање или излазак враћа претходни режим. Захтева Windows 11 "
            L"x64.\r\n\r\nИскључи глатко померање\r\nТочкић миша помера мени у корацима, без анимације.\r\n"
            L"\r\nУвек приказуј траке за померање\r\nПотребне траке за померање у компактном Старту остају "
            L"видљиве без преласка показивачем. Искључите за примену поставке Windows-а.\r\n\r\nУвек понуди "
            L"отварање локације датотеке\r\nДодаје команду у контекстни мени апликације ако Pilox може да "
            L"пронађе њену датотеку или фасциклу.\r\n\r\nИкона Подешавања\r\nПриказује изворно дугме "
            L"Подешавања у левој колони компактног Старта. Отвара иста подешавања Windows-а као Win+I.\r\n"
            L"\r\nИСТРАЖИВАЧ\r\nИмерзивни контекстни менији Windows-а 10\r\nКористи контекстне меније у стилу"
            L" Windows-а 10 за датотеке и фасцикле. Захтева Windows 11 x64.\r\n\r\nСакриј датотеке и фасцикле"
            L" чији назив почиње тачком\r\nСакрива у Истраживачу ставке чији назив почиње тачком, на пример "
            L".git. Освежите фасциклу након промене подешавања. Укључите приказ скривених ставки да бисте их "
            L"видели.\r\n\r\nСакриј наслов и икону Explorera\r\nСкрива наслов и икону у насловним тракама "
            L"прозора фасцикли Explorera.\r\n\r\nMICROSOFT EDGE\r\nОве опције су подразумевано укључене. "
            L"Pilox одржава изабрана подешавања прегледача док ради.\r\n\r\nВеб-садржај без заобљених углова "
            L"и маргина\r\nУклања заобљене углове и унутрашњи оквир веб-страница и прилагођава картице и "
            L"адресну траку. Графички захтевне веб-апликације могу радити спорије уз ову опцију.\r\n\r\n"
            L"Сакриј ометајуће функције и користи празну почетну страницу\r\nКористи празне почетне странице "
            L"и нове картице. Скрива Copilot, Rewards, предлоге за куповину и прегледе картица и потискује "
            L"промотивне поруке и аутоматски увоз из других прегледача. Искључује и рад у позадини. Pilox "
            L"укључује режим за програмере проширења за празне нове картице. Тај режим остаје укључен након "
            L"затварања Pilox-а.\r\n\r\nНе "
            L"затварај прозор затварањем "
            L"последње картице\r\nЗатварање последње картице са веб-страницом оставља обичан прозор отворен "
            L"са новом картицом. Захтева Edge 159 или новији. Не односи се на InPrivate или прозоре госта. "
            L"Када су укључене празне нове картице, прозор остаје отворен и након затварања заменске "
            L"картице. Лични Microsoft налози могу спречити наметање овог "
            L"подешавања.\r\n\r\nНакон промене ових опција затворите све прозоре Edge-а и поново отворите "
            L"прегледач. Искључивање опције или затварање Pilox-а враћа сачувана подешавања "
            L"прегледача.\r\n\r\nОПШТЕ\r\nЈезик програма\r\nИзаберите "
            L"језик у подешавањима. "
            L"Језик се мења чим примените подешавања, а избор се чува за наредна покретања. Први пут користи "
            L"се језик Windows интерфејса или амерички енглески.\r\n\r\nЧувај подешавања у XML формату\r\n"
            L"Чува подешавања Piloxa и положаје његових прозора у XML датотеци.\r\n\r\nПокрени уз Windows\r\n"
            L"Аутоматски покреће Pilox после пријаве у Windows. Након премештања програма у другу фасциклу "
            L"поново укључите аутоматско покретање.\r\n\r\nУпозори на несачуване измене\r\nПри затварању "
            L"подешавања са несачуваним променама поставља се питање о чувању.\r\n\r\nУвези XML… / Извези "
            L"XML…\r\nИзвоз прво чува и примењује тренутне опције, а затим чува њихову копију у изабрану XML "
            L"датотеку. Увоз замењује сачуване опције подешавањима из XML датотеке и одмах их примењује.\r\n"
            L"\r\nПОМОЋ\r\nПритисните F1 у Подешавањима да отворите помоћ.\r\n\r\nУ Помоћи и О програму "
            L"Ctrl+F отвара претрагу, F3 и Shift+F3 проналазе следеће и претходно поклапање, а Ctrl+P отвара "
            L"штампање. Затварање ових образаца не затвара Pilox.\r\n\r\nПретражује текст у тренутном прозору"
            L" Помоћ или О програму. Можете разликовати велика и мала слова, тражити целе речи, ограничити "
            L"подударање на почетак или крај реда, користити регуларне изразе и претраживати уназад.\r\n\r\n"
            L"КОМПАТИБИЛНОСТ\r\nPilox је намењен за Windows 8, Windows Server 2012 и новије. Неке функције "
            L"захтевају Windows 11 x64. Опције које нису применљиве на систем сиве су и недоступне."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Вебвміст без заокруглених кутів і полів" },
        LocalizedText{ TXT_EDGE_SIMPLIFY,
            L"Приховати відволікальні функції й використовувати порожню домашню сторінку"
        },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не закривати вікно після останньої вкладки" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Піктограма мікрофона в стилі Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Не вдалося завершити операцію." },
        LocalizedText{ TXT_EXIT, L"Вийти" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Українська" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"uk-UA" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ВИКОРИСТАННЯ\r\nPilox працює в області сповіщень. Щоб відкрити меню, клацніть його піктограму "
            L"правою кнопкою миші.\r\n\r\nНалаштування · Довідка · Про програму · Вийти\r\n\r\nНАЛАШТУВАННЯ"
            L"\r\nЗберегти\r\nЗберігає й застосовує налаштування та закриває вікно.\r\n\r\nСкасувати\r\n"
            L"Закриває налаштування. Якщо з’явиться запит, можна зберегти або відхилити зміни.\r\n\r\n"
            L"Застосувати\r\nЗберігає й застосовує налаштування та залишає вікно відкритим.\r\n\r\nКоліщатко "
            L"над заголовками вкладок, які не вміщуються, прокручує їх, не змінюючи вибраної вкладки. "
            L"Ctrl+Tab перемикає на наступну вкладку; Ctrl+Shift+Tab перемикає на попередню вкладку.\r\n\r\n"
            L"ВІКНА\r\nAlt+Tab у стилі Windows 10\r\nНатисніть Alt+Tab, щоб перемикатися між вікнами з "
            L"попереднім переглядом. Вимкнення відновлює попередній перемикач. Потрібна Windows 11 x64.\r\n"
            L"\r\nПрямі кути вікон\r\nЗамінює заокруглені кути вікон на прямі.\r\n\r\nВигляд вікон\r\n"
            L"«Системний» відновлює системну рамку. Інші параметри змінюють заголовки й рамки підтримуваних "
            L"вікон. Вікна папок у Провіднику та вікна консолі зберігають звичний вигляд.\r\n\r\nПАНЕЛЬ "
            L"ЗАВДАНЬ\r\nКомпактна панель завдань\r\nРобить панель завдань Windows 11 компактнішою. Вимкнення"
            L" або вихід відновлює початкове розташування. Потрібна Windows 11 x64.\r\n\r\nАнімувати стрілку "
            L"прихованих піктограм\r\nЯкщо вимкнути цю опцію, стрілка прихованих піктограм залишається "
            L"нерухомою.\r\n\r\nПіктограма мікрофона в стилі Windows 10\r\nПоказує піктограму в стилі Windows"
            L" 10, коли мікрофон використовується. Параметр увімкнено за замовчуванням.\r\n\r\n"
            L"Використовувати регулятор гучності в стилі ретро\r\nПозначено: початковий регулятор гучності "
            L"Windows 7. Не позначено: регулятор Windows 10. Потребує компактної панелі завдань.\r\n\r\nПід "
            L"час першого використання може знадобитися завантаження файлів з "
            L"інтернету.\r\n\r\nМЕНЮ «ПУСК»\r\nКомпактне меню Пуск\r\nПоказує меню «Пуск» із плитками в стилі"
            L" Windows 10. Працює з обома варіантами панелі завдань. Вимкнення або вихід відновлює попередній"
            L" режим. Потрібна Windows 11 x64.\r\n\r\nВимкнути плавне прокручування\r\nКоліщатко миші "
            L"прокручує меню кроками, без анімації.\r\n\r\nЗавжди показувати смуги прокручування\r\nПотрібні "
            L"смуги прокручування в компактному меню Пуск залишаються видимими без наведення вказівника. "
            L"Вимкніть, щоб використовувати параметр Windows.\r\n\r\nЗавжди пропонувати відкриття "
            L"розташування файлу\r\nДодає команду до контекстного меню програми, якщо Pilox може знайти її "
            L"файл або папку.\r\n\r\nПіктограма Параметрів\r\nПоказує початкову кнопку Параметрів у лівому "
            L"стовпці компактного меню Пуск. Відкриває ті самі параметри Windows, що й Win+I.\r\n\r\n"
            L"ПРОВІДНИК\r\nІмерсивні контекстні меню Windows 10\r\nВикористовує контекстні меню у стилі "
            L"Windows 10 для файлів і папок. Потрібна Windows 11 x64.\r\n\r\nПриховувати файли й папки, назви"
            L" яких починаються з крапки\r\nПриховує у Провіднику елементи, назви яких починаються з крапки, "
            L"наприклад .git. Після зміни параметра оновіть папку. Щоб побачити ці елементи, увімкніть показ "
            L"прихованих елементів.\r\n\r\nПриховати заголовок і піктограму Провідника\r\nПриховує заголовок "
            L"і піктограму в рядках заголовків вікон папок Провідника.\r\n\r\nMICROSOFT EDGE\r\nЦі параметри "
            L"ввімкнено типово. Pilox підтримує вибрані налаштування браузера, поки працює.\r\n\r\nВебвміст "
            L"без заокруглених кутів і полів\r\nПрибирає заокруглені кути й внутрішню рамку вебсторінок та "
            L"змінює вигляд вкладок і адресного рядка. Графічно вимогливі вебзастосунки з цим параметром "
            L"можуть працювати повільніше.\r\n\r\nПриховати відволікальні функції й використовувати порожню "
            L"домашню сторінку\r\nВикористовує порожні початкові сторінки й нові вкладки. Приховує Copilot, "
            L"Rewards, пропозиції покупок і попередній перегляд вкладок та блокує рекламні повідомлення й "
            L"автоматичний імпорт з інших браузерів. Також вимикає роботу у фоновому режимі. Pilox вмикає "
            L"режим розробника розширень для порожніх нових вкладок. Цей режим залишається ввімкненим після "
            L"закриття Pilox.\r\n\r\nНе закривати "
            L"вікно після останньої вкладки\r\n"
            L"Після закриття останньої вкладки з вебсторінкою звичайне вікно залишається відкритим із новою "
            L"вкладкою. Потребує Edge 159 або новішого. Не стосується InPrivate або гостьових вікон. Якщо "
            L"ввімкнено порожні нові вкладки, вікно залишається відкритим і після закриття замінної вкладки. "
            L"Особисті облікові записи Microsoft можуть перешкоджати "
            L"примусовому застосуванню цього налаштування.\r\n\r\nПісля зміни цих параметрів закрийте всі "
            L"вікна Edge й знову відкрийте браузер. Вимкнення параметра або закриття Pilox відновлює "
            L"збережені налаштування браузера.\r\n\r\nЗАГАЛЬНІ\r\nМова програми\r\n"
            L"Виберіть мову в налаштуваннях. Мова змінюється одразу після застосування налаштувань, а вибір "
            L"зберігається для наступних запусків. Спочатку використовується мова інтерфейсу Windows або "
            L"американська англійська.\r\n\r\nЗберігати налаштування у форматі XML\r\nЗберігає налаштування "
            L"Pilox і розташування його вікон у файлі XML.\r\n\r\nЗапускати разом із Windows\r\nАвтоматично "
            L"запускає Pilox після входу до Windows. Після переміщення програми в іншу папку знову ввімкніть "
            L"автоматичний запуск.\r\n\r\nПопереджати про незбережені зміни\r\nПід час закриття налаштувань "
            L"із незбереженими змінами пропонується зберегти їх.\r\n\r\nІмпортувати XML… / Експортувати XML…"
            L"\r\nЕкспорт спочатку зберігає й застосовує поточні параметри, а потім зберігає їхню копію у "
            L"вибраний файл XML. Імпорт замінює збережені параметри налаштуваннями з файлу XML й одразу їх "
            L"застосовує.\r\n\r\nДОВІДКА\r\nНатисніть F1 у Налаштуваннях, щоб відкрити довідку.\r\n\r\nУ "
            L"Довідці та Про програму Ctrl+F відкриває пошук, F3 і Shift+F3 знаходять наступний і попередній "
            L"збіг, а Ctrl+P відкриває друк. Закриття цих форм не закриває Pilox.\r\n\r\nШукає в тексті "
            L"поточного вікна Довідки або Про програму. Можна враховувати регістр літер, шукати цілі слова, "
            L"обмежувати збіги початком чи кінцем рядка, використовувати регулярні вирази та шукати назад."
            L"\r\n\r\nСУМІСНІСТЬ\r\nPilox призначено для Windows 8, Windows Server 2012 і новіших систем. "
            L"Деякі функції потребують Windows 11 x64. Непридатні для поточної системи параметри сірі та "
            L"недоступні."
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Веб-содержимое без скруглённых углов и полей" },
        LocalizedText{ TXT_EDGE_SIMPLIFY,
            L"Скрыть отвлекающие функции и использовать пустую домашнюю страницу"
        },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не закрывать окно после последней вкладки" },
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
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Значок микрофона в стиле Windows 10" },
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
        LocalizedText{ TXT_OPERATION_FAILED, L"Не удалось завершить операцию." },
        LocalizedText{ TXT_EXIT, L"Выход" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Русский" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ru-RU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ИСПОЛЬЗОВАНИЕ\r\nPilox работает в области уведомлений. Чтобы открыть меню, щёлкните его значок "
            L"правой кнопкой мыши.\r\n\r\nНастройки · Справка · О программе · Выход\r\n\r\nНАСТРОЙКИ\r\n"
            L"Сохранить\r\nСохраняет и применяет настройки и закрывает окно.\r\n\r\nОтмена\r\nЗакрывает "
            L"настройки. Если появится запрос, можно сохранить или отбросить изменения.\r\n\r\nПрименить\r\n"
            L"Сохраняет и применяет настройки и оставляет окно открытым.\r\n\r\nКолесо над заголовками "
            L"вкладок, которые не помещаются, прокручивает их, не меняя выбранную вкладку. Ctrl+Tab "
            L"переключает на следующую вкладку; Ctrl+Shift+Tab переключает на предыдущую вкладку.\r\n\r\n"
            L"ОКНА\r\n"
            L"Alt+Tab в стиле Windows 10\r\nНажмите Alt+Tab для переключения между окнами с предпросмотром. "
            L"Выключение восстанавливает предыдущий переключатель. Требуется Windows 11 x64.\r\n\r\nПрямые "
            L"углы окон\r\nЗаменяет скруглённые углы окон прямыми.\r\n\r\nВид окон\r\n«Системный» "
            L"восстанавливает системную рамку. Остальные параметры меняют заголовки и рамки поддерживаемых "
            L"окон. Окна папок Проводника и окна консоли сохраняют привычный вид.\r\n\r\nПАНЕЛЬ ЗАДАЧ\r\n"
            L"Компактная панель задач\r\nДелает панель задач Windows 11 компактнее. Отключение или выход "
            L"восстанавливает исходное расположение. Требуется Windows 11 x64.\r\n\r\nАнимировать стрелку "
            L"скрытых значков\r\nПри отключении стрелка скрытых значков остаётся неподвижной.\r\n\r\nЗначок "
            L"микрофона в стиле Windows 10\r\nПоказывает значок в стиле Windows 10, когда используется "
            L"микрофон. Параметр включён по умолчанию.\r\n\r\nИспользовать регулятор громкости в стиле ретро"
            L"\r\nОтмечено: исходный регулятор громкости Windows 7. Не отмечено: регулятор Windows 10. "
            L"Требуется компактная панель задач.\r\n\r\nПри первом "
            L"использовании может потребоваться загрузка файлов из интернета.\r\n\r\nМЕНЮ «ПУСК»\r\n"
            L"Компактное меню Пуск\r\nПоказывает меню «Пуск» с плитками в стиле Windows 10. Работает с обоими"
            L" вариантами панели задач. Отключение или выход восстанавливает предыдущий режим. Требуется "
            L"Windows 11 x64.\r\n\r\nОтключить плавную прокрутку\r\nКолесо мыши прокручивает меню по шагам, "
            L"без анимации.\r\n\r\nВсегда показывать полосы прокрутки\r\nНужные полосы прокрутки в компактном"
            L" меню Пуск видны без наведения указателя. Выключите, чтобы использовать настройку Windows.\r\n"
            L"\r\nВсегда предлагать открытие расположения файла\r\nДобавляет команду в контекстное меню "
            L"приложения, если Pilox может найти его файл или папку.\r\n\r\nЗначок Параметров\r\nПоказывает "
            L"исходную кнопку Параметров в левом столбце компактного меню Пуск. Открывает те же параметры "
            L"Windows, что и Win+I.\r\n\r\nПРОВОДНИК\r\nИммерсивные контекстные меню Windows 10\r\nИспользует"
            L" контекстные меню в стиле Windows 10 для файлов и папок. Требуется Windows 11 x64.\r\n\r\n"
            L"Скрывать файлы и папки, имена которых начинаются с точки\r\nСкрывает в Проводнике элементы, "
            L"названия которых начинаются с точки, например .git. После изменения настройки обновите папку. "
            L"Чтобы увидеть эти элементы, включите показ скрытых элементов.\r\n\r\nСкрыть заголовок и значок "
            L"Проводника\r\nСкрывает заголовок и значок в строках заголовков окон папок Проводника.\r\n\r\n"
            L"MICROSOFT EDGE\r\nЭти параметры включены по умолчанию. Pilox поддерживает выбранные настройки "
            L"браузера, пока работает.\r\n\r\nВеб-содержимое без скруглённых углов и полей\r\nУбирает "
            L"закруглённые углы и внутреннюю рамку веб-страниц и меняет вид вкладок и адресной строки. "
            L"Графически требовательные веб-приложения с этим параметром могут работать медленнее.\r\n\r\n"
            L"Скрыть отвлекающие функции и использовать пустую домашнюю страницу\r\nИспользует пустые "
            L"начальные страницы и новые вкладки. Скрывает Copilot, Rewards, предложения покупок и "
            L"предпросмотр вкладок, а также блокирует рекламные сообщения и автоматический импорт из других "
            L"браузеров. Также отключает работу в фоновом режиме. Pilox включает режим разработчика "
            L"расширений для пустых новых вкладок. Этот режим остаётся включённым после закрытия "
            L"Pilox.\r\n\r\nНе закрывать окно после последней вкладки\r\n"
            L"После закрытия последней "
            L"вкладки с веб-страницей обычное окно остаётся открытым с новой вкладкой. Требуется Edge 159 "
            L"или новее. Не относится к InPrivate или гостевым окнам. При включённых пустых новых вкладках "
            L"окно остаётся открытым и после закрытия заменяющей вкладки. "
            L"Личные учётные записи Microsoft могут препятствовать принудительному применению этой "
            L"настройки.\r\n\r\nПосле изменения этих параметров закройте все окна Edge и снова откройте "
            L"браузер. Отключение параметра или закрытие Pilox восстанавливает сохранённые настройки "
            L"браузера.\r\n\r\n"
            L"ОБЩИЕ\r\nЯзык программы\r\nВыберите язык в настройках. Язык меняется сразу после применения "
            L"настроек, а выбор сохраняется для следующих запусков. Изначально используется язык интерфейса "
            L"Windows или американский английский.\r\n\r\nСохранять настройки в формате XML\r\nСохраняет "
            L"настройки Pilox и расположение его окон в файле XML.\r\n\r\nЗапускать вместе с Windows\r\n"
            L"Автоматически запускает Pilox после входа в Windows. После переноса программы в другую папку "
            L"снова включите автоматический запуск.\r\n\r\nПредупреждать о несохранённых изменениях\r\nПри "
            L"закрытии настроек с несохранёнными изменениями предлагается сохранить их.\r\n\r\nИмпортировать "
            L"XML… / Экспортировать XML…\r\nЭкспорт сначала сохраняет и применяет текущие параметры, а затем "
            L"сохраняет их копию в выбранный файл XML. Импорт заменяет сохранённые параметры настройками из "
            L"файла XML и сразу их применяет.\r\n\r\nСПРАВКА\r\nНажмите F1 в Настройках, чтобы открыть "
            L"справку.\r\n\r\nВ Справке и О программе Ctrl+F открывает поиск, F3 и Shift+F3 находят следующее"
            L" и предыдущее совпадение, а Ctrl+P открывает печать. Закрытие этих форм не закрывает Pilox.\r\n"
            L"\r\nИщет в тексте текущего окна Справки или О программе. Можно учитывать регистр букв, искать "
            L"целые слова, ограничивать совпадения началом или концом строки, использовать регулярные "
            L"выражения и искать назад.\r\n\r\nСОВМЕСТИМОСТЬ\r\nPilox предназначен для Windows 8, Windows "
            L"Server 2012 и более новых систем. Некоторым функциям нужна Windows 11 x64. Неприменимые к "
            L"текущей системе параметры отображаются серыми и недоступны."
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

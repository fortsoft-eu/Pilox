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
 * Last modified for version 1.4.3.1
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
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skrýt rušivé prvky a nastavit prázdnou úvodní stránku" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Nezavírat okno po zavření poslední karty" },
        LocalizedText{ TXT_GENERAL_TAB, L"Obecné" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importovat XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Exportovat X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Textový dokument (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"Soubor neobsahuje platné nastavení aplikace Pilox." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Nastavení se nepodařilo exportovat." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Upozornit na neuložené změny" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Chcete před zavřením uložit změny nastavení?\r\n\r\nNeuložené změny se ztratí."
        },
        LocalizedText{ TXT_XML_STORAGE_LABEL, L"Nastavení ukládat do &XML" },
        LocalizedText{ TXT_START_WITH_WINDOWS, L"Spouštět s &Windows" },
        LocalizedText{ TXT_PRINT_FAILED, L"Dokument se nepodařilo vytisknout." },
        LocalizedText{ TXT_FIND_BACKWARD, L"Hledat z&pětně" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Modré záhlaví aktivního okna" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktní Průzkumník ve stylu Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontextové nabídky ve stylu Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Text licence není k dispozici." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Použít ovládání hlasitosti ve stylu Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Původní rohy oken" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaci se nepodařilo dokončit." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Průzkumník se několikrát neočekávaně ukončil. Pilox pozastavil úpravy hlavního panelu a "
            L"kontextových nabídek. Zkusit znovu?"
        },
        LocalizedText{ TXT_EXIT, L"Konec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Čeština" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"cs-CZ" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITÍ\r\nPilox běží v oznamovací oblasti. Kliknutím pravým tlačítkem myši na jeho ikonu "
            L"otevřete nabídku.\r\n\r\nNastavení · Nápověda · O programu · Konec\r\n\r\nNASTAVENÍ\r\nUložit"
            L"\r\nUloží a použije nastavení a zavře okno.\r\n\r\nZrušit\r\nZavře okno nastavení. Pokud se "
            L"zobrazí dotaz, můžete změny uložit nebo zahodit.\r\n\r\nPoužít\r\nUloží a použije nastavení a "
            L"ponechá okno otevřené.\r\n\r\nPokud se všechny karty nevejdou, posouvejte jejich záhlaví "
            L"kolečkem myši. Klávesami Ctrl+Tab přejdete na další kartu a klávesami Ctrl+Shift+Tab na "
            L"předchozí.\r\n\r\nOKNA\r\nAlt+Tab ve stylu Windows 10\r\nKlávesami Alt+Tab můžete přepínat mezi"
            L" okny s náhledy. Po vypnutí této volby se obnoví původní přepínač oken. Vyžaduje Windows 11 "
            L"x64.\r\n\r\nModré záhlaví aktivního okna\r\nU oken se systémovým záhlavím zvýrazní aktivní "
            L"okno modře.\r\n\r\nOstré rohy oken\r\nZmění zaoblené rohy oken na ostré. Vyžaduje Windows "
            L"11.\r\n\r\n"
            L"Vzhled oken\r\nVolba „Systémový“ obnoví výchozí vzhled oken. Ostatní volby mění záhlaví a rámy "
            L"podporovaných oken. Okna složek Průzkumníka a konzolová okna si zachovají svůj vzhled.\r\n\r\n"
            L"HLAVNÍ PANEL\r\nKompaktní hlavní panel\r\nZmenší hlavní panel ve Windows 11. Po vypnutí volby "
            L"nebo ukončení Piloxu se obnoví původní rozložení. Vyžaduje Windows 11 x64.\r\n\r\nKompaktní "
            L"hlavní panel používá malá tlačítka a skrývá vyhledávání a widgety. Pokud Windows dovolí změnit "
            L"zásadu pro widgety, nelze je po dobu používání kompaktního panelu zapnout v nastavení Windows. "
            L"Jinak je Pilox skryje přímo na hlavním panelu. Po vypnutí volby se obnoví původní nastavení "
            L"widgetů.\r\n\r\nPokud se Průzkumník opakovaně neočekávaně ukončí, Pilox pozastaví úpravy "
            L"hlavního panelu a kontextových nabídek. Klikněte na oznámení a zvolte Opakovat. Ostatní funkce "
            L"zůstávají aktivní.\r\n\r\nPři prvním použití kompaktního hlavního panelu nebo kompaktní nabídky"
            L" Start může Pilox potřebovat připojení k Internetu.\r\n\r\nAnimovat šipku skrytých ikon\r\nKdyž"
            L" tuto volbu vypnete, šipka skrytých ikon zůstane bez pohybu.\r\n\r\nIkona mikrofonu ve stylu "
            L"Windows 10\r\nPři používání mikrofonu zobrazuje ikonu ve stylu Windows 10. Volba je ve výchozím"
            L" stavu zapnutá.\r\n\r\nPoužít ovládání hlasitosti ve stylu Windows 7\r\nPři zapnuté volbě se "
            L"zobrazí ovládání hlasitosti ve stylu Windows 7, při vypnuté ve stylu Windows 10. Volba vyžaduje"
            L" kompaktní hlavní panel.\r\n\r\nNABÍDKA START\r\nKompaktní nabídka Start\r\nZobrazí nabídku "
            L"Start s dlaždicemi ve stylu Windows 10. Funguje s oběma rozloženími hlavního panelu. Vypnutím "
            L"volby nebo ukončením Piloxu obnovíte původní nabídku Start. Vyžaduje Windows 11 x64.\r\n\r\n"
            L"Vypnout plynulé posouvání\r\nKolečko myši posouvá nabídku po krocích, bez animace.\r\n\r\nVždy "
            L"zobrazovat posuvníky\r\nZobrazí posuvníky i bez najetí myší. Po vypnutí se použije nastavení "
            L"Windows.\r\n\r\nVždy nabízet otevření umístění souboru\r\nPokud Pilox najde soubor nebo složku "
            L"aplikace, přidá do její kontextové nabídky příkaz Otevřít umístění souboru.\r\n\r\nIkona "
            L"Nastavení\r\nZobrazí v levém sloupci nabídky Start tlačítko Nastavení. Otevře stejné okno jako "
            L"klávesová zkratka Win+I.\r\n\r\nPRŮZKUMNÍK\r\nKontextové nabídky ve stylu Windows 10\r\nZobrazí"
            L" u souborů a složek kontextové nabídky ve stylu Windows 10. Vyžaduje Windows 11 x64.\r\n\r\n"
            L"Skrýt soubory a složky začínající tečkou\r\nSkryje v Průzkumníku položky s názvem začínajícím "
            L"tečkou, například .git. Po změně volby obnovte zobrazení složky. Položky uvidíte, když zapnete "
            L"zobrazení skrytých položek.\r\n\r\nKompaktní Průzkumník ve stylu Windows 10\r\nNová okna mají "
            L"sbalený pás karet a menší rozestupy mezi položkami. Už otevřená okna znovu otevřete.\r\n\r\n"
            L"Skrýt titulek a ikonu Průzkumníka\r\nV oknech složek Průzkumníka skryje titulek a ikonu v "
            L"záhlaví.\r\n\r\nMICROSOFT EDGE\r\nTyto volby jsou ve výchozím stavu zapnuté. Dokud je Pilox "
            L"spuštěný, průběžně uplatňuje zvolené nastavení prohlížeče.\r\n\r\n"
            L"Obsah webových stránek bez zaoblení a okrajů\r\nOdstraní zaoblení webových "
            L"stránek a vnitřní rámeček a upraví vzhled karet a adresního řádku. Graficky náročné webové "
            L"aplikace mohou být při této volbě pomalejší.\r\n\r\nSkrýt rušivé prvky a nastavit prázdnou "
            L"úvodní stránku\r\nOdepne tlačítko Oblíbené z panelu nástrojů a ponechá ho skryté, dokud je tato"
            L" volba zapnutá. Hvězdička v adresním řádku zůstane dostupná.\r\n\r\nPři spuštění prohlížeče i "
            L"na nových kartách zobrazí prázdnou stránku. Skryje Copilot, Rewards, nákupní doporučení a "
            L"náhledy karet. Potlačí propagační nabídky a automatický import z jiných prohlížečů. Vypne také "
            L"běh prohlížeče na pozadí.\r\n\r\nNezavírat okno po zavření poslední karty\r\nKdyž zavřete "
            L"poslední kartu s webovou stránkou, v běžném okně se otevře nová karta. Pokud se nové karty "
            L"otevírají prázdné, okno zůstane otevřené i po zavření této nové karty. Volba vyžaduje Edge 159 "
            L"nebo novější. Nevztahuje se na okna InPrivate ani na okna v režimu hosta.\r\n\r\nPo změně "
            L"těchto voleb zavřete všechna okna Edge a prohlížeč znovu spusťte. Když vypnete některou z voleb"
            L" nebo ukončíte Pilox, program obnoví uložené zásady prohlížeče i původní zástupce.\r\n\r\n"
            L"OBECNÉ\r\nJazyk aplikace\r\nJazyk vyberete v nastavení. Změnu potvrdíte tlačítkem Použít nebo "
            L"Uložit. Pilox si vaši volbu zapamatuje. Při prvním spuštění Pilox použije jazyk rozhraní "
            L"Windows. Pokud pro něj nemá překlad, použije americkou angličtinu.\r\n\r\nNastavení ukládat do "
            L"XML\r\nPři zapnuté volbě se nastavení a polohy oken ukládají do "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nSpouštět s Windows\r\nSpustí Pilox automaticky"
            L" po přihlášení do Windows. Po přesunutí programu do jiné složky je třeba automatické spouštění "
            L"znovu zapnout.\r\n\r\nUpozornit na neuložené změny\r\nPokud zavíráte okno nastavení s "
            L"neuloženými změnami, Pilox se zeptá, zda je chcete uložit.\r\n\r\nImportovat XML… / Exportovat "
            L"XML…\r\nExport nejprve uloží a použije aktuální volby a poté uloží jejich kopii do zvoleného "
            L"souboru XML. Import nahradí uložené volby nastavením ze souboru XML a ihned je použije.\r\n\r\n"
            L"NÁPOVĚDA\r\nStisknutím F1 v Nastavení otevřete Nápovědu.\r\n\r\nV oknech Nápověda a O programu "
            L"otevřete klávesami Ctrl+F hledání a klávesami Ctrl+P tisk. Klávesou F3 přejdete na další shodu "
            L"a kombinací Shift+F3 na předchozí. Po zavření obou oken zůstane Pilox spuštěný.\r\n\r\nText "
            L"můžete vyhledávat v otevřeném okně Nápověda nebo O programu. Lze rozlišovat velikost písmen, "
            L"hledat celá slova, omezit shodu na začátek či konec řádku, použít regulární výraz a hledat "
            L"zpětně.\r\n\r\nKOMPATIBILITA\r\nPilox je určen pro Windows 8, Windows Server 2012 a novější "
            L"verze. Některé funkce vyžadují Windows 11 x64. Volby, které nejsou v daném systému dostupné, "
            L"jsou zašedlé."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Import XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Save changes to your settings before closing?\r\n\r\nAny unsaved changes will be lost."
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blue title bar for the active window" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Compact Windows 10-style File Explorer" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10-style context menus" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"The license text is unavailable." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the Windows 7 volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"File Explorer closed unexpectedly several times. Pilox paused its taskbar and context menu "
            L"changes. Try again?"
        },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (US)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-US" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Press Ctrl+Tab to switch"
            L" to the next tab or Ctrl+Shift+Tab to switch to the previous tab.\r\n\r\nWINDOWS\r\nAlt+Tab in "
            L"the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. Disabling "
            L"restores the previous switcher. Requires Windows 11 x64.\r\n\r\nBlue title bar for the active "
            L"window\r\nHighlights the active window in blue when it uses the system title bar.\r\n\r\nSharp "
            L"window corners\r\nGives windows square corners. Requires Windows 11.\r\n\r\nWindow "
            L"appearance\r\nSystem default restores the system frame. The other options change the title bars"
            L" and frames of supported windows. File Explorer folders and console windows keep their usual "
            L"appearance.\r\n\r\nTASKBAR\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. "
            L"Turning off this option or exiting Pilox restores the original layout. Requires Windows 11 x64."
            L"\r\n\r\nThe compact taskbar uses small buttons and hides Search and Widgets. If Windows allows "
            L"Pilox to change the Widgets policy, the Widgets switch in Windows Settings is unavailable while"
            L" the compact taskbar is active. Otherwise, Pilox hides Widgets directly on the taskbar. Turning"
            L" off the compact taskbar restores the previous Widgets setting.\r\n\r\nIf File Explorer "
            L"repeatedly closes unexpectedly, Pilox pauses its taskbar and context menu changes. Click the "
            L"notification to try again. Other features keep working.\r\n\r\nPilox may need an Internet "
            L"connection the first time you use the compact taskbar or the compact Start menu.\r\n\r\nAnimate"
            L" the hidden icons arrow\r\nTurn off this option to stop the arrow from moving.\r\n\r\nWindows "
            L"10-style microphone icon\r\nShows a Windows 10-style icon when the microphone is in use. This "
            L"option is on by default.\r\n\r\nUse the Windows 7 volume control\r\nTurn on this option to use "
            L"the Windows 7 volume control. Turn it off to use the Windows 10 volume control. Requires the "
            L"compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start menu"
            L" with tiles. It works with either taskbar layout. Turning off this option or exiting Pilox "
            L"restores the previous Start menu. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\n"
            L"The mouse wheel scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nKeeps "
            L"scrollbars visible in the compact Start menu even when the pointer is elsewhere. Turn this "
            L"option off to follow the Windows setting.\r\n\r\n"
            L"Always offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the Settings button "
            L"on the left side of the compact Start menu. It opens Windows Settings, just like Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10-style context menus\r\nUses Windows 10-style context menus for files and"
            L" folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\nHides "
            L"items whose names start with a dot, such as .git, in File Explorer. Refresh the folder after "
            L"changing this setting. Turn on Show hidden items to see them.\r\n\r\nCompact Windows 10-style "
            L"File Explorer\r\nNew windows use a collapsed ribbon and closer item spacing. Reopen existing "
            L"windows to see the change.\r\n\r\nHide Explorer title and icon\r\nHides the title and icon in "
            L"the title bars of Explorer folder windows.\r\n\r\nMICROSOFT"
            L" EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings applied "
            L"while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves rounded "
            L"webpage corners and the inner frame, and adjusts tabs and the address bar. Graphics-intensive "
            L"web apps may run more slowly with this option.\r\n\r\nHide distractions and use a blank home "
            L"page\r\nUnpins the Favorites toolbar button and keeps it hidden while this option is enabled. "
            L"The star in the address bar remains available.\r\n\r\nUses blank startup pages and new tabs. "
            L"Hides Copilot, Rewards, shopping suggestions and tab previews, and suppresses promotional "
            L"prompts and automatic imports from other browsers. It also disables background running.\r\n\r\n"
            L"Keep the window open when the last tab closes\r\nWhen you close the last web page tab, Edge "
            L"opens a new tab in the same window. If new tabs are set to open blank, closing that tab also "
            L"leaves the window open. Requires Edge 159 or later. This option does not apply to InPrivate or "
            L"guest windows.\r\n\r\nAfter changing these options, close all Edge windows and reopen the "
            L"browser. Disabling an option or exiting Pilox restores the saved browser policies and "
            L"shortcuts.\r\n\r\nGENERAL\r\nApplication language\r\nChoose a language in Settings. It takes "
            L"effect when you apply your settings and is saved for future launches. The initial language "
            L"follows the Windows interface, falling back to US English.\r\n\r\nSave settings to XML\r\nWhen "
            L"enabled, settings and window positions are saved to %AppData%\\FortSoft\\Pilox\\settings.xml."
            L"\r\n\r\nStart with Windows\r\nStarts Pilox automatically when you sign in to Windows. After "
            L"moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about unsaved"
            L" changes\r\nIf you close Settings with unsaved changes, Pilox asks whether to save them.\r\n"
            L"\r\nImport XML… / Export XML…\r\nExport first saves and applies the current choices, then saves"
            L" a copy to the selected XML file. Import replaces the saved choices with settings from an XML "
            L"file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to open Help.\r\n\r\nIn "
            L"Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for the next match or "
            L"Shift+F3 for the previous one. Pilox keeps running when you close these windows.\r\n\r\nFind "
            L"searches the text in the current Help or About window. You can match case or whole words, limit"
            L" matches to the beginning or end of a line, use a regular expression, and search backward.\r\n"
            L"\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, Windows Server 2012 and later. Some "
            L"features require Windows 11 x64. Options that do not apply to the current system are grayed out"
            L" and unavailable."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Import XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Save changes to your settings before closing?\r\n\r\nAny unsaved changes will be lost."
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blue title bar for the active window" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Compact Windows 10-style File Explorer" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10-style context menus" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"The licence text is unavailable." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the Windows 7 volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"File Explorer closed unexpectedly several times. Pilox paused its taskbar and context menu "
            L"changes. Try again?"
        },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (UK)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-GB" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Press Ctrl+Tab to switch"
            L" to the next tab or Ctrl+Shift+Tab to switch to the previous tab.\r\n\r\nWINDOWS\r\nAlt+Tab in "
            L"the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. Disabling "
            L"restores the previous switcher. Requires Windows 11 x64.\r\n\r\nBlue title bar for the active "
            L"window\r\nHighlights the active window in blue when it uses the system title bar.\r\n\r\nSharp "
            L"window corners\r\nGives windows square corners. Requires Windows 11.\r\n\r\nWindow "
            L"appearance\r\nSystem default restores the system frame. The other options change the title bars"
            L" and frames of supported windows. File Explorer folders and console windows keep their usual "
            L"appearance.\r\n\r\nTASKBAR\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. "
            L"Turning off this option or exiting Pilox restores the original layout. Requires Windows 11 x64."
            L"\r\n\r\nThe compact taskbar uses small buttons and hides Search and Widgets. If Windows allows "
            L"Pilox to change the Widgets policy, the Widgets switch in Windows Settings is unavailable while"
            L" the compact taskbar is active. Otherwise, Pilox hides Widgets directly on the taskbar. Turning"
            L" off the compact taskbar restores the previous Widgets setting.\r\n\r\nIf File Explorer "
            L"repeatedly closes unexpectedly, Pilox pauses its taskbar and context menu changes. Click the "
            L"notification to try again. Other features keep working.\r\n\r\nPilox may need an Internet "
            L"connection the first time you use the compact taskbar or the compact Start menu.\r\n\r\nAnimate"
            L" the hidden icons arrow\r\nTurn off this option to stop the arrow from moving.\r\n\r\nWindows "
            L"10-style microphone icon\r\nShows a Windows 10-style icon when the microphone is in use. This "
            L"option is on by default.\r\n\r\nUse the Windows 7 volume control\r\nTurn on this option to use "
            L"the Windows 7 volume control. Turn it off to use the Windows 10 volume control. Requires the "
            L"compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start menu"
            L" with tiles. It works with either taskbar layout. Turning off this option or exiting Pilox "
            L"restores the previous Start menu. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\n"
            L"The mouse wheel scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nKeeps "
            L"scrollbars visible in the compact Start menu even when the pointer is elsewhere. Turn this "
            L"option off to follow the Windows setting.\r\n\r\n"
            L"Always offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the Settings button "
            L"on the left side of the compact Start menu. It opens Windows Settings, just like Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10-style context menus\r\nUses Windows 10-style context menus for files and"
            L" folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\nHides "
            L"items whose names start with a dot, such as .git, in File Explorer. Refresh the folder after "
            L"changing this setting. Turn on Show hidden items to see them.\r\n\r\nCompact Windows 10-style "
            L"File Explorer\r\nNew windows use a collapsed ribbon and closer item spacing. Reopen existing "
            L"windows to see the change.\r\n\r\nHide Explorer title and icon\r\nHides the title and icon in "
            L"the title bars of Explorer folder windows.\r\n\r\nMICROSOFT"
            L" EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings applied "
            L"while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves rounded "
            L"webpage corners and the inner frame, and adjusts tabs and the address bar. Graphics-intensive "
            L"web apps may run more slowly with this option.\r\n\r\nHide distractions and use a blank home "
            L"page\r\nUnpins the Favourites toolbar button and keeps it hidden while this option is enabled. "
            L"The star in the address bar remains available.\r\n\r\nUses blank startup pages and new tabs. "
            L"Hides Copilot, Rewards, shopping suggestions and tab previews, and suppresses promotional "
            L"prompts and automatic imports from other browsers. It also disables background running.\r\n\r\n"
            L"Keep the window open when the last tab closes\r\nWhen you close the last web page tab, Edge "
            L"opens a new tab in the same window. If new tabs are set to open blank, closing that tab also "
            L"leaves the window open. Requires Edge 159 or later. This option does not apply to InPrivate or "
            L"guest windows.\r\n\r\nAfter changing these options, close all Edge windows and reopen the "
            L"browser. Disabling an option or exiting Pilox restores the saved browser policies and "
            L"shortcuts.\r\n\r\nGENERAL\r\nApplication language\r\nChoose a language in Settings. It takes "
            L"effect when you apply your settings and is saved for future launches. The initial language "
            L"follows the Windows interface, falling back to US English.\r\n\r\nSave settings to XML\r\nWhen "
            L"enabled, settings and window positions are saved to %AppData%\\FortSoft\\Pilox\\settings.xml."
            L"\r\n\r\nStart with Windows\r\nStarts Pilox automatically when you sign in to Windows. After "
            L"moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about unsaved"
            L" changes\r\nIf you close Settings with unsaved changes, Pilox asks whether to save them.\r\n"
            L"\r\nImport XML… / Export XML…\r\nExport first saves and applies the current choices, then saves"
            L" a copy to the selected XML file. Import replaces the saved choices with settings from an XML "
            L"file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to open Help.\r\n\r\nIn "
            L"Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for the next match or "
            L"Shift+F3 for the previous one. Pilox keeps running when you close these windows.\r\n\r\nFind "
            L"searches the text in the current Help or About window. You can match case or whole words, limit"
            L" matches to the beginning or end of a line, use a regular expression, and search backward.\r\n"
            L"\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, Windows Server 2012 and later. Some "
            L"features require Windows 11 x64. Options that do not apply to the current system are greyed out"
            L" and unavailable."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Import XML…" },
        LocalizedText{ TXT_EXPORT_SETTINGS_LABEL, L"Export X&ML…" },
        LocalizedText{ TXT_XML_FILE_TYPE_LABEL, L"Extensible Markup Language (*.xml)" },
        LocalizedText{ TXT_TEXT_FILE_TYPE_LABEL, L"Text Document (*.txt)" },
        LocalizedText{ TXT_INVALID_SETTINGS_FILE, L"The file does not contain valid Pilox settings." },
        LocalizedText{ TXT_SETTINGS_EXPORT_FAILED, L"Settings could not be exported." },
        LocalizedText{ TXT_WARN_UNSAVED_CHANGES_LABEL, L"Warn about unsaved changes" },
        LocalizedText{ TXT_UNSAVED_SETTINGS_PROMPT,
            L"Save changes to your settings before closing?\r\n\r\nAny unsaved changes will be lost."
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blue title bar for the active window" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Compact Windows 10-style File Explorer" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10-style context menus" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"The licence text is unavailable." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Use the Windows 7 volume control" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Original window corners" },
        LocalizedText{ TXT_OPERATION_FAILED, L"The operation could not be completed." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"File Explorer closed unexpectedly several times. Pilox paused its taskbar and context menu "
            L"changes. Try again?"
        },
        LocalizedText{ TXT_EXIT, L"Exit" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"English (Australia)" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"en-AU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USE\r\nPilox runs in the notification area. Right-click its icon to open the menu.\r\n\r\n"
            L"Settings · Help · About · Exit\r\n\r\nSETTINGS\r\nSave\r\nSaves and applies the settings and "
            L"closes the window.\r\n\r\nCancel\r\nCloses Settings. If prompted, choose whether to save "
            L"pending changes.\r\n\r\nApply\r\nSaves and applies the settings and keeps the window open.\r\n"
            L"\r\nIf the tabs do not fit, scroll the tab strip with the mouse wheel. Press Ctrl+Tab to switch"
            L" to the next tab or Ctrl+Shift+Tab to switch to the previous tab.\r\n\r\nWINDOWS\r\nAlt+Tab in "
            L"the style of Windows 10\r\nPress Alt+Tab to switch between windows with previews. Disabling "
            L"restores the previous switcher. Requires Windows 11 x64.\r\n\r\nBlue title bar for the active "
            L"window\r\nHighlights the active window in blue when it uses the system title bar.\r\n\r\nSharp "
            L"window corners\r\nGives windows square corners. Requires Windows 11.\r\n\r\nWindow "
            L"appearance\r\nSystem default restores the system frame. The other options change the title bars"
            L" and frames of supported windows. File Explorer folders and console windows keep their usual "
            L"appearance.\r\n\r\nTASKBAR\r\nCompact taskbar\r\nMakes the Windows 11 taskbar more compact. "
            L"Turning off this option or exiting Pilox restores the original layout. Requires Windows 11 x64."
            L"\r\n\r\nThe compact taskbar uses small buttons and hides Search and Widgets. If Windows allows "
            L"Pilox to change the Widgets policy, the Widgets switch in Windows Settings is unavailable while"
            L" the compact taskbar is active. Otherwise, Pilox hides Widgets directly on the taskbar. Turning"
            L" off the compact taskbar restores the previous Widgets setting.\r\n\r\nIf File Explorer "
            L"repeatedly closes unexpectedly, Pilox pauses its taskbar and context menu changes. Click the "
            L"notification to try again. Other features keep working.\r\n\r\nPilox may need an Internet "
            L"connection the first time you use the compact taskbar or the compact Start menu.\r\n\r\nAnimate"
            L" the hidden icons arrow\r\nTurn off this option to stop the arrow from moving.\r\n\r\nWindows "
            L"10-style microphone icon\r\nShows a Windows 10-style icon when the microphone is in use. This "
            L"option is on by default.\r\n\r\nUse the Windows 7 volume control\r\nTurn on this option to use "
            L"the Windows 7 volume control. Turn it off to use the Windows 10 volume control. Requires the "
            L"compact taskbar.\r\n\r\nSTART MENU\r\nCompact Start menu\r\nShows a Windows 10-style Start menu"
            L" with tiles. It works with either taskbar layout. Turning off this option or exiting Pilox "
            L"restores the previous Start menu. Requires Windows 11 x64.\r\n\r\nDisable smooth scrolling\r\n"
            L"The mouse wheel scrolls in steps without animation.\r\n\r\nAlways show scrollbars\r\nKeeps "
            L"scrollbars visible in the compact Start menu even when the pointer is elsewhere. Turn this "
            L"option off to follow the Windows setting.\r\n\r\n"
            L"Always offer Open file location\r\nAdds the command to an app’s right-click "
            L"menu when Pilox can find its file or folder.\r\n\r\nSettings icon\r\nShows the Settings button "
            L"on the left side of the compact Start menu. It opens Windows Settings, just like Win+I.\r\n\r\n"
            L"EXPLORER\r\nWindows 10-style context menus\r\nUses Windows 10-style context menus for files and"
            L" folders. Requires Windows 11 x64.\r\n\r\nHide files and folders starting with a dot\r\nHides "
            L"items whose names start with a dot, such as .git, in File Explorer. Refresh the folder after "
            L"changing this setting. Turn on Show hidden items to see them.\r\n\r\nCompact Windows 10-style "
            L"File Explorer\r\nNew windows use a collapsed ribbon and closer item spacing. Reopen existing "
            L"windows to see the change.\r\n\r\nHide Explorer title and icon\r\nHides the title and icon in "
            L"the title bars of Explorer folder windows.\r\n\r\nMICROSOFT"
            L" EDGE\r\nThese options are on by default. Pilox keeps the selected browser settings applied "
            L"while it runs.\r\n\r\nRemove rounded corners and margins from web content\r\nRemoves rounded "
            L"webpage corners and the inner frame, and adjusts tabs and the address bar. Graphics-intensive "
            L"web apps may run more slowly with this option.\r\n\r\nHide distractions and use a blank home "
            L"page\r\nUnpins the Favourites toolbar button and keeps it hidden while this option is enabled. "
            L"The star in the address bar remains available.\r\n\r\nUses blank startup pages and new tabs. "
            L"Hides Copilot, Rewards, shopping suggestions and tab previews, and suppresses promotional "
            L"prompts and automatic imports from other browsers. It also disables background running.\r\n\r\n"
            L"Keep the window open when the last tab closes\r\nWhen you close the last web page tab, Edge "
            L"opens a new tab in the same window. If new tabs are set to open blank, closing that tab also "
            L"leaves the window open. Requires Edge 159 or later. This option does not apply to InPrivate or "
            L"guest windows.\r\n\r\nAfter changing these options, close all Edge windows and reopen the "
            L"browser. Disabling an option or exiting Pilox restores the saved browser policies and "
            L"shortcuts.\r\n\r\nGENERAL\r\nApplication language\r\nChoose a language in Settings. It takes "
            L"effect when you apply your settings and is saved for future launches. The initial language "
            L"follows the Windows interface, falling back to US English.\r\n\r\nSave settings to XML\r\nWhen "
            L"enabled, settings and window positions are saved to %AppData%\\FortSoft\\Pilox\\settings.xml."
            L"\r\n\r\nStart with Windows\r\nStarts Pilox automatically when you sign in to Windows. After "
            L"moving the program to another folder, enable automatic startup again.\r\n\r\nWarn about unsaved"
            L" changes\r\nIf you close Settings with unsaved changes, Pilox asks whether to save them.\r\n"
            L"\r\nImport XML… / Export XML…\r\nExport first saves and applies the current choices, then saves"
            L" a copy to the selected XML file. Import replaces the saved choices with settings from an XML "
            L"file and applies them immediately.\r\n\r\nHELP\r\nPress F1 in Settings to open Help.\r\n\r\nIn "
            L"Help and About, press Ctrl+F to open Find or Ctrl+P to print. Press F3 for the next match or "
            L"Shift+F3 for the previous one. Pilox keeps running when you close these windows.\r\n\r\nFind "
            L"searches the text in the current Help or About window. You can match case or whole words, limit"
            L" matches to the beginning or end of a line, use a regular expression, and search backward.\r\n"
            L"\r\nCOMPATIBILITY\r\nPilox is intended for Windows 8, Windows Server 2012 and later. Some "
            L"features require Windows 11 x64. Options that do not apply to the current system are greyed out"
            L" and unavailable."
        },
    }),
    DefineLanguage(LANG_DE, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox wird bereits im Infobereich ausgeführt." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dieses Programm unterstützt die auf Ihrem Computer ausgeführte Windows-Version nicht."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Erforderliche Dateien werden heruntergeladen…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows-Classic-Titelleisten" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Titelleisten ohne Design" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows-Basic-Titelleisten" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows-Standard-Titelleisten" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"XML &importieren…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Rückwärts suchen" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Zeilen&ende" },
        LocalizedText{ TXT_FIND_FAILED, L"Die Suche ist fehlgeschlagen." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Groß-/Kleinschreibung beachten" },
        LocalizedText{ TXT_FIND_NEXT, L"&Weitersuchen" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Text nicht gefunden." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulärer &Ausdruck" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulärer Ausdruck: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Zeilenanfang" },
        LocalizedText{ TXT_FIND_TITLE, L"Suchen — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Nur ganze Wörter" },
        LocalizedText{ TXT_FIND_WHAT, L"&Suchen nach:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blaue Titelleiste für das aktive Fenster" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakter Explorer im Stil von Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontextmenüs im Stil von Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Explorer-Titel und -Symbol ausblenden" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktes Startmenü" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Flüssiges Scrollen deaktivieren" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Bildlaufleisten immer anzeigen" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Einstellungssymbol" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"„Dateispeicherort öffnen“ immer anbieten" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Der Lizenztext ist nicht verfügbar." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"Im Standardbrowser &öffnen" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&URL kopieren" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Informationen kopieren" },
        LocalizedText{ TXT_DESCRIPTION, L"Windows mit Win32 anpassen." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Fenster ohne abgerundete Ecken" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows-Basic-Titelleisten" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Dateien und Ordner mit führendem Punkt ausblenden" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakte Taskleiste" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Lautstärkeregler von Windows 7 verwenden" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Ursprüngliche Fensterecken" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Der Vorgang konnte nicht abgeschlossen werden." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Der Explorer wurde mehrmals unerwartet beendet. Pilox hat die Anpassungen der Taskleiste und "
            L"der Kontextmenüs angehalten. Erneut versuchen?"
        },
        LocalizedText{ TXT_EXIT, L"Beenden" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Deutsch" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"de-DE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"VERWENDUNG\r\nPilox läuft im Infobereich. Ein Rechtsklick auf das Symbol öffnet das Menü.\r\n"
            L"\r\nEinstellungen · Hilfe · Info · Beenden\r\n\r\nEINSTELLUNGEN\r\nSpeichern\r\nSpeichert und "
            L"übernimmt die Einstellungen und schließt das Fenster.\r\n\r\nAbbrechen\r\nSchließt die "
            L"Einstellungen. Bei einer Rückfrage können Sie die Änderungen speichern oder verwerfen.\r\n\r\n"
            L"Übernehmen\r\nSpeichert und übernimmt die Einstellungen und lässt das Fenster geöffnet.\r\n\r\n"
            L"Wenn nicht alle Registerkarten Platz haben, können Sie die Registerleiste mit dem Mausrad "
            L"verschieben. Mit Strg+Tab wechseln Sie zur nächsten Registerkarte und mit Strg+Umschalt+Tab zur"
            L" vorherigen.\r\n\r\nFENSTER\r\nAlt+Tab im Stil von Windows 10\r\nMit Alt+Tab wechseln Sie "
            L"zwischen Fenstern mit Vorschau. Ausschalten stellt den vorherigen Fensterwechsler wieder her. "
            L"Erfordert Windows 11 x64.\r\n\r\nBlaue Titelleiste für das aktive Fenster\r\nFärbt die "
            L"Titelleiste des aktiven Fensters blau, wenn es die Systemtitelleiste verwendet.\r\n\r\nFenster "
            L"ohne abgerundete Ecken\r\nErsetzt abgerundete Fensterecken durch eckige. Erfordert Windows "
            L"11.\r\n\r\nFensterdarstellung\r\n„Systemstandard“ stellt den Systemrahmen wieder her. Die "
            L"übrigen Optionen ändern Titelleisten und Rahmen unterstützter Fenster. Ordnerfenster im "
            L"Explorer und Konsolenfenster behalten ihr gewohntes Aussehen.\r\n\r\n"
            L"TASKLEISTE\r\nKompakte Taskleiste\r\nMacht die Taskleiste von Windows 11 "
            L"kompakter. Ausschalten oder Beenden stellt das ursprüngliche Layout wieder her. Erfordert "
            L"Windows 11 x64.\r\n\r\nDie kompakte Taskleiste aktiviert kleine Schaltflächen und blendet Suche"
            L" und Widgets aus. Wenn Windows die Widgets-Richtlinie zulässt, bleibt der Widgets-Schalter "
            L"während der Nutzung der kompakten Taskleiste gesperrt. Andernfalls blendet Pilox die Widgets "
            L"direkt auf der Taskleiste aus. Das Deaktivieren stellt das ursprüngliche Taskleistenlayout und "
            L"die vorherige Verfügbarkeit der Widgets wieder her.\r\n\r\nWenn der Explorer mehrmals "
            L"unerwartet beendet wird, setzt Pilox die Anpassungen der Taskleiste und der Kontextmenüs aus. "
            L"Klicken Sie auf die Benachrichtigung, um es erneut zu versuchen. Die übrigen Funktionen bleiben"
            L" aktiv.\r\n\r\nPilox benötigt möglicherweise eine Internetverbindung, wenn Sie die kompakte "
            L"Taskleiste oder das kompakte Startmenü zum ersten Mal verwenden.\r\n\r\nPfeil für ausgeblendete"
            L" Symbole animieren\r\nOhne diese Option bleibt der Pfeil für ausgeblendete Symbole unbewegt."
            L"\r\n\r\nMikrofonsymbol im Stil von Windows 10\r\nZeigt bei Verwendung des Mikrofons ein Symbol "
            L"im Stil von Windows 10. Die Option ist standardmäßig aktiviert.\r\n\r\nLautstärkeregler von "
            L"Windows 7 verwenden\r\nAktiviert: ursprünglicher Lautstärkeregler von Windows 7. Deaktiviert: "
            L"Regler von Windows 10. Erfordert die kompakte Taskleiste.\r\n\r\nSTARTMENÜ\r\nKompaktes "
            L"Startmenü\r\nZeigt ein Startmenü mit Kacheln im Stil von Windows 10. Es funktioniert mit beiden"
            L" Taskleistenlayouts. Beim Ausschalten oder Beenden wird der vorherige Modus wiederhergestellt. "
            L"Erfordert Windows 11 x64.\r\n\r\nFlüssiges Scrollen deaktivieren\r\nDas Mausrad scrollt "
            L"schrittweise ohne Animation.\r\n\r\nBildlaufleisten immer anzeigen\r\nDie Bildlaufleisten "
            L"bleiben sichtbar, auch wenn der Mauszeiger woanders steht. Ausgeschaltet gilt die "
            L"Windows-Einstellung.\r\n\r\n„Dateispeicherort öffnen“ immer anbieten\r\nFügt den Befehl zum "
            L"Kontextmenü einer App hinzu, wenn Pilox ihre Datei oder ihren Ordner finden kann.\r\n\r\n"
            L"Einstellungssymbol\r\nZeigt die ursprüngliche Schaltfläche Einstellungen in der linken Leiste "
            L"des kompakten Startmenüs. Sie öffnet dieselben Windows-Einstellungen wie Win+I.\r\n\r\nEXPLORER"
            L"\r\nKontextmenüs im Stil von Windows 10\r\nVerwendet Kontextmenüs im Stil von Windows 10 für "
            L"Dateien und Ordner. Erfordert Windows 11 x64.\r\n\r\nDateien und Ordner mit führendem Punkt "
            L"ausblenden\r\nBlendet im Explorer Einträge aus, deren Namen mit einem Punkt beginnen, etwa "
            L".git. Aktualisieren Sie den Ordner nach einer Änderung. Blenden Sie ausgeblendete Elemente ein,"
            L" um sie zu sehen.\r\n\r\nKompakter Explorer im Stil von Windows 10\r\nNeue Fenster haben ein "
            L"minimiertes Menüband und kleinere Abstände zwischen den Einträgen. Öffnen Sie vorhandene "
            L"Fenster erneut.\r\n\r\nExplorer-Titel und -Symbol ausblenden\r\nBlendet Titel und Symbol in "
            L"den Titelleisten der Explorer-Ordnerfenster aus.\r\n\r\nMICROSOFT EDGE\r\nDiese Optionen sind "
            L"standardmäßig aktiviert. Pilox hält die gewählten Browsereinstellungen während seiner "
            L"Ausführung aufrecht.\r\n\r\nWebinhalte ohne abgerundete Ecken und Ränder\r\nEntfernt "
            L"abgerundete Ecken und den inneren Rahmen von Webseiten und passt Tabs und Adressleiste an. "
            L"Grafikintensive Webanwendungen können mit dieser Option langsamer laufen.\r\n\r\nAblenkungen "
            L"ausblenden und leere Startseite verwenden\r\nLöst die Favoriten-Schaltfläche von der "
            L"Symbolleiste und hält sie ausgeblendet, solange diese Option aktiviert ist. Der Stern in der "
            L"Adressleiste bleibt verfügbar.\r\n\r\nVerwendet leere Startseiten und neue Tabs. Blendet "
            L"Copilot, Rewards, Einkaufsempfehlungen und Tabvorschauen aus und unterdrückt Werbehinweise und "
            L"automatische Importe aus anderen Browsern. Auch die Ausführung im Hintergrund wird deaktiviert."
            L"\r\n\r\nFenster beim Schließen des letzten Tabs offen lassen\r\nNach dem Schließen des letzten "
            L"Webseiten-Tabs bleibt ein normales Fenster mit einem neuen Tab offen. Erfordert Edge 159 oder "
            L"neuer. Gilt nicht für InPrivate oder Gastfenster. Bei aktivierten leeren neuen Tabs bleibt das "
            L"Fenster auch beim Schließen des Ersatztabs offen.\r\n\r\nSchließen Sie nach Änderungen alle "
            L"Edge-Fenster und starten Sie den Browser erneut. Das Deaktivieren einer Option oder Beenden von"
            L" Pilox stellt die gespeicherten Browserrichtlinien und Verknüpfungen wieder her.\r\n\r\n"
            L"ALLGEMEIN\r\nAnwendungssprache\r\nWählen Sie die Sprache in den Einstellungen. Sie wird beim "
            L"Anwenden sofort übernommen und für spätere Starts gespeichert. Anfangs gilt die Sprache der "
            L"Windows-Oberfläche, ersatzweise US-Englisch.\r\n\r\nEinstellungen in XML speichern\r\nBei "
            L"aktivierter Option werden Einstellungen und Fensterpositionen in "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml gespeichert.\r\n\r\nMit Windows starten\r\nStartet "
            L"Pilox automatisch bei der Anmeldung bei Windows. Aktivieren Sie den automatischen Start erneut,"
            L" wenn Sie das Programm in einen anderen Ordner verschieben.\r\n\r\nVor ungespeicherten "
            L"Änderungen warnen\r\nBeim Schließen der Einstellungen mit ungespeicherten Änderungen wird "
            L"gefragt, ob sie gespeichert werden sollen.\r\n\r\nXML importieren… / XML exportieren…\r\nDer "
            L"Export speichert und übernimmt zunächst die aktuelle Auswahl und sichert dann eine Kopie in der"
            L" gewählten XML-Datei. Der Import ersetzt die gespeicherte Auswahl durch Einstellungen aus einer"
            L" XML-Datei und übernimmt sie sofort.\r\n\r\nHILFE\r\nDrücken Sie in den Einstellungen F1, um "
            L"die Hilfe zu öffnen.\r\n\r\nIn Hilfe und Info öffnet Strg+F die Suche, F3 und Umschalt+F3 "
            L"suchen den nächsten und vorherigen Treffer, Strg+P öffnet den Druckdialog. Beim Schließen "
            L"dieser Fenster läuft Pilox weiter.\r\n\r\nDurchsucht den Text im aktuellen Hilfe- oder "
            L"Infofenster. Sie können Groß-/Kleinschreibung oder ganze Wörter beachten, Treffer auf "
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
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Garder la fenêtre ouverte à la fermeture du dernier onglet" },
        LocalizedText{ TXT_GENERAL_TAB, L"Général" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importer XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Rechercher en &arrière" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Fin de ligne" },
        LocalizedText{ TXT_FIND_FAILED, L"La recherche a échoué." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Respecter la &casse" },
        LocalizedText{ TXT_FIND_NEXT, L"&Suivant" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texte introuvable." },
        LocalizedText{ TXT_FIND_REGEX, L"&Expression régulière" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expression régulière : %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Début de ligne" },
        LocalizedText{ TXT_FIND_TITLE, L"Rechercher — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Mots entiers" },
        LocalizedText{ TXT_FIND_WHAT, L"&Rechercher :" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Barre de titre bleue pour la fenêtre active" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Explorateur compact de style Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus contextuels de style Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Le texte de la licence n’est pas disponible." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Utiliser le contrôle du volume de Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Coins de fenêtre d’origine" },
        LocalizedText{ TXT_OPERATION_FAILED, L"L’opération n’a pas pu être terminée." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"L’Explorateur de fichiers s’est fermé plusieurs fois de façon inattendue. Pilox a suspendu les "
            L"modifications de la barre des tâches et des menus contextuels. Réessayer ?"
        },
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
            L"changer l’onglet sélectionné. Ctrl+Tab passe à l’onglet suivant ; Ctrl+Maj+Tab passe à l’onglet"
            L" précédent.\r\n\r\nFENÊTRES\r\nAlt+Tab dans le style de Windows 10\r\nAlt+Tab permet de passer "
            L"d’une fenêtre à l’autre avec des aperçus. La désactivation rétablit le sélecteur précédent. "
            L"Nécessite Windows 11 x64.\r\n\r\nBarre de titre bleue pour la fenêtre active\r\nColore en bleu "
            L"la barre de titre de la fenêtre active si elle utilise celle du système.\r\n\r\nCoins de "
            L"fenêtre carrés\r\nRemplace les coins arrondis des fenêtres par des coins carrés. Nécessite "
            L"Windows 11.\r\n\r\nApparence des fenêtres\r\n« Système » rétablit le cadre du système. Les "
            L"autres options modifient les barres de titre et les cadres des fenêtres prises en charge. Les "
            L"fenêtres de dossiers de l’Explorateur et les consoles gardent leur apparence habituelle.\r\n"
            L"\r\nBARRE DES TÂCHES\r\nBarre des tâches compacte\r\nRend"
            L" la barre des tâches de Windows 11 plus compacte. La désactivation ou la fermeture rétablit la "
            L"disposition initiale. Nécessite Windows 11 x64.\r\n\r\nLa barre des tâches compacte active les "
            L"petits boutons et masque Recherche et Widgets. Si Windows autorise la stratégie Widgets, le "
            L"commutateur Widgets reste indisponible tant que la barre des tâches compacte est active. Sinon,"
            L" Pilox masque les widgets directement dans la barre des tâches. La désactivation rétablit la "
            L"disposition initiale et la disponibilité précédente des widgets.\r\n\r\nSi l’Explorateur de "
            L"fichiers se ferme plusieurs fois de façon inattendue, Pilox suspend les modifications de la "
            L"barre des tâches et des menus contextuels. Cliquez sur la notification pour réessayer. Les "
            L"autres fonctions restent actives.\r\n\r\nPilox peut avoir besoin d’une connexion Internet lors "
            L"de la première utilisation de la barre des tâches compacte ou du menu Démarrer compact.\r\n\r\n"
            L"Animer la flèche des icônes masquées\r\nLa désactivation laisse immobile la flèche des icônes "
            L"masquées.\r\n\r\nIcône de microphone de style Windows 10\r\nAffiche une icône de style Windows "
            L"10 lorsque le microphone est utilisé. Cette option est activée par défaut.\r\n\r\nUtiliser le "
            L"contrôle du volume de Windows 7\r\nCoché : contrôle du volume d’origine de Windows 7. Décoché :"
            L" contrôle de Windows 10. Nécessite la barre des tâches compacte.\r\n\r\nMENU DÉMARRER\r\nMenu "
            L"Démarrer compact\r\nAffiche un menu Démarrer à vignettes dans le style de Windows 10. Il "
            L"fonctionne avec les deux dispositions de la barre des tâches. La désactivation ou la fermeture "
            L"restaure le mode précédent. Nécessite Windows 11 x64.\r\n\r\nDésactiver le défilement fluide"
            L"\r\nLa molette fait défiler le menu par étapes, sans animation.\r\n\r\nToujours afficher les "
            L"barres de défilement\r\nDans le menu Démarrer compact, les barres de défilement nécessaires "
            L"restent visibles sans survol. Désactivez cette option pour suivre le réglage de Windows.\r\n"
            L"\r\nToujours proposer l’ouverture de l’emplacement du fichier\r\nAjoute la commande au menu "
            L"contextuel d’une application si Pilox peut trouver son fichier ou son dossier.\r\n\r\nIcône "
            L"Paramètres\r\nAffiche le bouton Paramètres d’origine dans la colonne gauche du menu Démarrer "
            L"compact. Il ouvre les mêmes paramètres Windows que Win+I.\r\n\r\nEXPLORATEUR\r\nMenus "
            L"contextuels de style Windows 10\r\nUtilise des menus contextuels de style Windows 10 pour les "
            L"fichiers et les dossiers. Nécessite Windows 11 x64.\r\n\r\nMasquer les fichiers et dossiers "
            L"commençant par un point\r\nMasque dans l’Explorateur les éléments dont le nom commence par un "
            L"point, comme .git. Actualisez le dossier après avoir changé ce réglage. Affichez les éléments "
            L"masqués pour les retrouver.\r\n\r\nExplorateur compact de style Windows 10\r\nLes nouvelles "
            L"fenêtres affichent un ruban réduit et des éléments plus rapprochés. Rouvrez les fenêtres "
            L"existantes pour voir le changement.\r\n\r\nMasquer le titre et l’icône de l’Explorateur\r\n"
            L"Masque le titre et l’icône dans les barres de titre des fenêtres de dossiers de "
            L"l’Explorateur.\r\n\r\n"
            L"MICROSOFT EDGE\r\nCes options sont activées par défaut. Pilox maintient les réglages choisis du"
            L" navigateur pendant son fonctionnement.\r\n\r\nContenu web sans coins arrondis ni marges\r\n"
            L"Supprime les coins arrondis et le cadre intérieur des pages web et ajuste les onglets et la "
            L"barre d’adresse. Les applications web graphiques exigeantes peuvent être plus lentes avec cette"
            L" option.\r\n\r\nMasquer les distractions et utiliser une page d’accueil vide\r\nDétache le "
            L"bouton Favoris de la barre d’outils et le maintient masqué tant que cette option est activée. "
            L"L’étoile de la barre d’adresse reste disponible.\r\n\r\nUtilise des pages de démarrage et de "
            L"nouveaux onglets vides. Masque Copilot, Rewards, les conseils d’achat et les aperçus d’onglets,"
            L" et bloque les offres promotionnelles et les imports automatiques depuis d’autres navigateurs. "
            L"Il désactive aussi l’exécution en arrière-plan.\r\n\r\nGarder la fenêtre ouverte à la fermeture"
            L" du dernier onglet\r\nFermer le dernier onglet web laisse une fenêtre normale ouverte avec un "
            L"nouvel onglet. Nécessite Edge 159 ou ultérieur. Ne concerne pas InPrivate ni les fenêtres "
            L"invitées. Si les nouveaux onglets vides sont activés, fermer l’onglet de remplacement laisse "
            L"aussi la fenêtre ouverte.\r\n\r\nAprès une modification, fermez toutes les fenêtres Edge et "
            L"relancez le navigateur. Désactiver une option ou quitter Pilox rétablit les stratégies "
            L"enregistrées du navigateur et les raccourcis.\r\n\r\nGÉNÉRAL\r\nLangue de l’application\r\n"
            L"Choisissez la langue dans les paramètres. Elle change dès que vous appliquez les paramètres et "
            L"le choix est conservé. La langue initiale suit l’interface Windows, avec l’anglais américain en"
            L" secours.\r\n\r\nEnregistrer les paramètres au format XML\r\nSi cette option est activée, les "
            L"paramètres et la position des fenêtres sont enregistrés dans "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nDémarrer avec Windows\r\nLance Pilox "
            L"automatiquement à l’ouverture de session Windows. Après avoir déplacé le programme dans un "
            L"autre dossier, réactivez le démarrage automatique.\r\n\r\nAvertir en cas de modifications non "
            L"enregistrées\r\nLa fermeture des paramètres avec des modifications non enregistrées demande de "
            L"les enregistrer.\r\n\r\nImporter XML… / Exporter XML…\r\nL’exportation enregistre et applique "
            L"d’abord les choix actuels, puis en sauvegarde une copie dans le fichier XML choisi. "
            L"L’importation remplace les choix enregistrés par les paramètres d’un fichier XML et les "
            L"applique immédiatement.\r\n\r\nAIDE\r\nDans les paramètres, appuyez sur F1 pour ouvrir l’aide."
            L"\r\n\r\nDans Aide et À propos, Ctrl+F ouvre la recherche, F3 et Maj+F3 recherchent les "
            L"occurrences suivante et précédente, et Ctrl+P ouvre l’impression. Pilox continue de fonctionner"
            L" lorsque vous fermez ces fenêtres.\r\n\r\nRecherche dans le texte de la fenêtre Aide ou À "
            L"propos active. Vous pouvez respecter la casse, rechercher des mots entiers, limiter les "
            L"résultats au début ou à la fin d’une ligne, utiliser une expression régulière et rechercher "
            L"vers l’arrière.\r\n\r\nCOMPATIBILITÉ\r\nPilox est conçu pour Windows 8, Windows Server 2012 et "
            L"les versions ultérieures. Certaines fonctions nécessitent Windows 11 x64. Les options "
            L"inapplicables au système sont grisées et indisponibles."
        },
    }),
    DefineLanguage(LANG_ES, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox ya se está ejecutando en el área de notificación." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Este programa no es compatible con la versión de Windows que se ejecuta en su equipo."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Descargando los archivos necesarios…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Barras de título de Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barras de título sin tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Barras de título de Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Barras de título de Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Im&portar XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Buscar &hacia atrás" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Final de línea" },
        LocalizedText{ TXT_FIND_FAILED, L"La búsqueda falló." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Distinguir mayúsculas y minúsculas" },
        LocalizedText{ TXT_FIND_NEXT, L"Buscar &siguiente" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"No se encontró el texto." },
        LocalizedText{ TXT_FIND_REGEX, L"&Expresión regular" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expresión regular: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Inicio de línea" },
        LocalizedText{ TXT_FIND_TITLE, L"Buscar — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Palabras completas" },
        LocalizedText{ TXT_FIND_WHAT, L"&Buscar:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Barra de título azul en la ventana activa" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Explorador compacto al estilo de Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menús contextuales al estilo de Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"El texto de la licencia no está disponible." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Abrir en el navegador predeterminado" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiar &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiar &información" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalización nativa de Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Esquinas de ventana cuadradas" },
        LocalizedText{ TXT_BASIC_THEME, L"Barras de título de Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ocultar archivos y carpetas que empiezan por un punto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra de tareas compacta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usar el control de volumen de Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Esquinas de ventana originales" },
        LocalizedText{ TXT_OPERATION_FAILED, L"No se pudo completar la operación." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"El Explorador de archivos se ha cerrado inesperadamente varias veces. Pilox ha suspendido los "
            L"cambios en la barra de tareas y los menús contextuales. ¿Volver a intentarlo?"
        },
        LocalizedText{ TXT_EXIT, L"Salir" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Español" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"es-ES" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox se ejecuta en el área de notificación. Haga clic con el botón derecho en su icono "
            L"para abrir el menú.\r\n\r\nConfiguración · Ayuda · Acerca de · Salir\r\n\r\nCONFIGURACIÓN\r\n"
            L"Guardar\r\nGuarda y aplica la configuración y cierra la ventana.\r\n\r\nCancelar\r\nCierra "
            L"Configuración. Si se solicita confirmación, elija si desea guardar los cambios pendientes.\r\n"
            L"\r\nAplicar\r\nGuarda y aplica la configuración y mantiene la ventana abierta.\r\n\r\nLa rueda "
            L"sobre los encabezados de pestañas desbordados los desplaza sin cambiar la pestaña seleccionada."
            L" Ctrl+Tab cambia a la pestaña siguiente; Ctrl+Mayús+Tab cambia a la pestaña anterior.\r\n\r\n"
            L"VENTANAS\r\nAlt+Tab al estilo de Windows 10\r\nPulsa Alt+Tab para cambiar de ventana con vistas"
            L" previas. Al desactivarlo se restaura el selector anterior. Requiere Windows 11 x64.\r\n\r\n"
            L"Barra de título azul en la ventana activa\r\nResalta en azul la barra de título de la ventana "
            L"activa si usa la del sistema.\r\n\r\nEsquinas de ventana cuadradas\r\nCambia las esquinas "
            L"redondeadas de las ventanas por esquinas cuadradas. Requiere Windows 11.\r\n\r\nApariencia de "
            L"las ventanas\r\n«Sistema» restaura el marco del sistema. Las demás opciones cambian las barras "
            L"de título y los marcos de las ventanas compatibles. Las ventanas de carpetas del Explorador y "
            L"las consolas conservan su aspecto habitual.\r\n\r\n"
            L"BARRA DE TAREAS\r\nBarra de tareas compacta\r\nHace más compacta la barra de "
            L"tareas de Windows 11. Al desactivar o salir se restaura la distribución original. Requiere "
            L"Windows 11 x64.\r\n\r\nLa barra de tareas compacta activa los botones pequeños y oculta "
            L"Búsqueda y Widgets. Si Windows permite la directiva de Widgets, su interruptor permanece "
            L"deshabilitado mientras se usa la barra de tareas compacta. En caso contrario, Pilox oculta los "
            L"widgets directamente en la barra de tareas. Al desactivarla se restauran el diseño original y "
            L"la disponibilidad anterior de los widgets.\r\n\r\nSi el Explorador de archivos se cierra "
            L"inesperadamente varias veces, Pilox suspende los cambios en la barra de tareas y los menús "
            L"contextuales. Haga clic en la notificación para volver a intentarlo. Las demás funciones siguen"
            L" activas.\r\n\r\nPilox puede necesitar una conexión a Internet la primera vez que se use la "
            L"barra de tareas compacta o el menú Inicio compacto.\r\n\r\nAnimar la flecha de iconos ocultos"
            L"\r\nAl desactivarla, la flecha de iconos ocultos permanece inmóvil.\r\n\r\nIcono del micrófono "
            L"al estilo de Windows 10\r\nMuestra un icono al estilo de Windows 10 cuando se usa el micrófono."
            L" La opción está activada de forma predeterminada.\r\n\r\nUsar el control de volumen de Windows "
            L"7\r\nMarcado: control de volumen original de Windows 7. Desmarcado: control de Windows 10. "
            L"Requiere la barra de tareas compacta.\r\n\r\nMENÚ INICIO\r\nMenú Inicio compacto\r\nMuestra un "
            L"menú Inicio con mosaicos al estilo de Windows 10. Funciona con ambos diseños de la barra de "
            L"tareas. Al desactivarlo o salir se restaura el modo anterior. Requiere Windows 11 x64.\r\n\r\n"
            L"Desactivar el desplazamiento suave\r\nLa rueda del ratón desplaza el menú por pasos, sin "
            L"animación.\r\n\r\nMostrar siempre las barras de desplazamiento\r\nEn Inicio compacto, las "
            L"barras necesarias permanecen visibles sin pasar el puntero. Desactívelo para seguir el ajuste "
            L"de Windows.\r\n\r\nOfrecer siempre abrir la ubicación del archivo\r\nAñade el comando al menú "
            L"contextual de una aplicación si Pilox puede localizar su archivo o carpeta.\r\n\r\nIcono de "
            L"Configuración\r\nMuestra el botón original de Configuración en la columna izquierda de Inicio "
            L"compacto. Abre la misma Configuración de Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenús "
            L"contextuales al estilo de Windows 10\r\nUsa menús contextuales al estilo de Windows 10 para "
            L"archivos y carpetas. Requiere Windows 11 x64.\r\n\r\nOcultar archivos y carpetas que empiezan "
            L"por un punto\r\nOculta en el Explorador los elementos cuyo nombre empieza por un punto, como "
            L".git. Actualiza la carpeta después de cambiar este ajuste. Activa la opción de mostrar "
            L"elementos ocultos para verlos.\r\n\r\nExplorador compacto al estilo de Windows 10\r\nLas "
            L"ventanas nuevas muestran la cinta de opciones contraída y menos espacio entre elementos. "
            L"Vuelva a abrir las ventanas existentes para ver el cambio.\r\n\r\nOcultar título e icono del "
            L"Explorador\r\nOculta el título y el icono en las barras de título de las ventanas de carpetas "
            L"del Explorador.\r\n\r\n"
            L"MICROSOFT EDGE\r\nEstas opciones están activadas de forma predeterminada. Pilox mantiene los "
            L"ajustes elegidos del navegador mientras está en ejecución.\r\n\r\nContenido web sin esquinas "
            L"redondeadas ni márgenes\r\nElimina las esquinas redondeadas y el marco interior de las páginas "
            L"web y ajusta las pestañas y la barra de direcciones. Las aplicaciones web con gráficos "
            L"exigentes pueden funcionar más despacio.\r\n\r\nOcultar distracciones y usar una página de "
            L"inicio vacía\r\nDesancla el botón Favoritos de la barra de herramientas y lo mantiene oculto "
            L"mientras esta opción está activada. La estrella de la barra de direcciones sigue disponible."
            L"\r\n\r\nUsa páginas de inicio y pestañas nuevas vacías. Oculta Copilot, Rewards, las "
            L"sugerencias de compra y las vistas previas de pestañas, y suprime los avisos promocionales y "
            L"las importaciones automáticas desde otros navegadores. También desactiva la ejecución en "
            L"segundo plano.\r\n\r\nMantener la ventana abierta al cerrar la última pestaña\r\nAl cerrar la "
            L"última pestaña web, la ventana normal permanece abierta con una pestaña nueva. Requiere Edge "
            L"159 o posterior. No se aplica a InPrivate ni a ventanas de invitado. Si se activan las pestañas"
            L" nuevas en blanco, cerrar la pestaña de reemplazo también mantiene la ventana abierta.\r\n\r\n"
            L"Tras cambiar estas opciones, cierre todas las ventanas de Edge y vuelva a abrir el navegador. "
            L"Desactivar una opción o salir de Pilox restaura las directivas guardadas del navegador y los "
            L"accesos directos.\r\n\r\nGENERAL\r\nIdioma de la aplicación\r\nSeleccione el idioma en "
            L"Configuración. El cambio surte efecto al aplicar los ajustes y se guarda para los próximos "
            L"inicios. Inicialmente se usa el idioma de la interfaz de Windows o, si no es compatible, el "
            L"inglés de Estados Unidos.\r\n\r\nGuardar la configuración en XML\r\nSi se activa esta opción, "
            L"la configuración y las posiciones de las ventanas se guardan en "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nIniciar con Windows\r\nInicia Pilox "
            L"automáticamente al iniciar sesión en Windows. Tras mover el programa a otra carpeta, vuelva a "
            L"activar el inicio automático.\r\n\r\nAdvertir de cambios sin guardar\r\nAl cerrar Configuración"
            L" con cambios sin guardar se pregunta si desea guardarlos.\r\n\r\nImportar XML… / Exportar XML…"
            L"\r\nLa exportación primero guarda y aplica las opciones actuales y después guarda una copia en "
            L"el archivo XML elegido. La importación sustituye las opciones guardadas por la configuración de"
            L" un archivo XML y la aplica de inmediato.\r\n\r\nAYUDA\r\nPulsa F1 en Configuración para abrir "
            L"la ayuda.\r\n\r\nEn Ayuda y Acerca de, Ctrl+F abre la búsqueda, F3 y Mayús+F3 buscan la "
            L"coincidencia siguiente y anterior, y Ctrl+P abre la impresión. Cerrar estas ventanas no cierra "
            L"Pilox.\r\n\r\nBusca en el texto de la ventana actual de Ayuda o Acerca de. Puede distinguir "
            L"mayúsculas y minúsculas, buscar palabras completas, limitar las coincidencias al principio o "
            L"final de una línea, usar expresiones regulares y buscar hacia atrás.\r\n\r\nCOMPATIBILIDAD\r\n"
            L"Pilox está diseñado para Windows 8, Windows Server 2012 y versiones posteriores. Algunas "
            L"funciones requieren Windows 11 x64. Las opciones no aplicables al sistema aparecen atenuadas y "
            L"no están disponibles."
        },
    }),
    DefineLanguage(LANG_IT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox è già in esecuzione nell’area di notifica." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Questo programma non supporta la versione di Windows in esecuzione sul computer."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Download dei file necessari…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Barre del titolo di Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barre del titolo senza tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Barre del titolo di Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Barre del titolo di Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Finestre" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Barra delle applicazioni" },
        LocalizedText{ TXT_START_TAB, L"Menu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Esplora file" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Contenuto web senza angoli arrotondati e margini" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Nascondi le distrazioni e usa una pagina iniziale vuota" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Mantieni aperta la finestra alla chiusura dell’ultima scheda" },
        LocalizedText{ TXT_GENERAL_TAB, L"Generale" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importa XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Cerca all’indietro" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Fine riga" },
        LocalizedText{ TXT_FIND_FAILED, L"Ricerca non riuscita." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Maiuscole/minuscole" },
        LocalizedText{ TXT_FIND_NEXT, L"Trova &successivo" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Testo non trovato." },
        LocalizedText{ TXT_FIND_REGEX, L"&Espressione regolare" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Espressione regolare: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Inizio riga" },
        LocalizedText{ TXT_FIND_TITLE, L"Trova — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Parole intere" },
        LocalizedText{ TXT_FIND_WHAT, L"&Trova:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Barra del titolo blu per la finestra attiva" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Esplora file compatto in stile Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menu contestuali in stile Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Il testo della licenza non è disponibile." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Apri nel browser predefinito" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copia &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copia &informazioni" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizzazione nativa di Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Angoli delle finestre squadrati" },
        LocalizedText{ TXT_BASIC_THEME, L"Barre del titolo di Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Nascondi file e cartelle che iniziano con un punto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra delle applicazioni compatta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usa il controllo del volume di Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Angoli delle finestre originali" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Impossibile completare l’operazione." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Esplora file si è chiuso più volte in modo imprevisto. Pilox ha sospeso le modifiche alla barra"
            L" delle applicazioni e ai menu contestuali. Riprovare?"
        },
        LocalizedText{ TXT_EXIT, L"Esci" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Italiano" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"it-IT" },
        LocalizedText{ TXT_HELP_TEXT,
            L"USO\r\nPilox viene eseguito nell’area di notifica. Fare clic con il pulsante destro sulla sua "
            L"icona per aprire il menu.\r\n\r\nImpostazioni · Guida · Informazioni · Esci\r\n\r\nIMPOSTAZIONI"
            L"\r\nSalva\r\nSalva e applica le impostazioni e chiude la finestra.\r\n\r\nAnnulla\r\nChiude le "
            L"impostazioni. Se viene chiesta una conferma, scegliere se salvare le modifiche in sospeso.\r\n"
            L"\r\nApplica\r\nSalva e applica le impostazioni e lascia aperta la finestra.\r\n\r\nLa rotellina"
            L" sulle intestazioni delle schede che non rientrano le scorre senza cambiare la scheda "
            L"selezionata. Ctrl+Tab passa alla scheda successiva; Ctrl+Maiusc+Tab passa alla scheda "
            L"precedente.\r\n\r\nFINESTRE\r\nAlt+Tab nello stile di Windows 10\r\nPremi Alt+Tab per passare "
            L"da una finestra all’altra con le anteprime. Disattivandolo si ripristina il selettore "
            L"precedente. Richiede Windows 11 x64.\r\n\r\nBarra del titolo blu per la finestra attiva\r\n"
            L"Evidenzia in blu la finestra attiva se usa la barra del titolo di sistema.\r\n\r\nAngoli delle "
            L"finestre squadrati\r\nSostituisce gli angoli arrotondati delle finestre con angoli squadrati. "
            L"Richiede Windows 11.\r\n\r\nAspetto delle finestre\r\n«Sistema» ripristina la cornice di "
            L"sistema. Le altre opzioni modificano le barre del titolo e i bordi delle finestre supportate. "
            L"Le cartelle di Esplora file e le finestre della console mantengono il loro aspetto "
            L"abituale.\r\n\r\nBARRA DELLE APPLICAZIONI\r\nBarra delle applicazioni compatta\r\nRende più "
            L"compatta la barra delle applicazioni di Windows 11. La disattivazione o la chiusura ripristina "
            L"la disposizione originale. Richiede Windows 11 x64.\r\n\r\n"
            L"La barra delle applicazioni compatta attiva i pulsanti piccoli e nasconde Ricerca e "
            L"Widget. Se Windows consente il criterio dei widget, il relativo interruttore rimane "
            L"disabilitato mentre la barra compatta è attiva. In caso contrario, Pilox nasconde i widget "
            L"direttamente sulla barra delle applicazioni. La disattivazione ripristina la disposizione "
            L"originale e la precedente disponibilità dei widget.\r\n\r\nSe Esplora file si chiude più volte "
            L"in modo imprevisto, Pilox sospende le modifiche alla barra delle applicazioni e ai menu "
            L"contestuali. Fare clic sulla notifica per riprovare. Le altre funzioni restano attive.\r\n\r\n"
            L"Pilox potrebbe richiedere una connessione a Internet al primo utilizzo della barra delle "
            L"applicazioni compatta o del menu Start compatto.\r\n\r\nAnima la freccia delle icone nascoste"
            L"\r\nDisattivando l’opzione, la freccia delle icone nascoste rimane ferma.\r\n\r\nIcona del "
            L"microfono in stile Windows 10\r\nMostra un’icona in stile Windows 10 quando il microfono è in "
            L"uso. L’opzione è attiva per impostazione predefinita.\r\n\r\nUsa il controllo del volume di "
            L"Windows 7\r\nSelezionato: controllo del volume originale di Windows 7. Non selezionato: "
            L"controllo di Windows 10. Richiede la barra delle applicazioni compatta.\r\n\r\nMENU START\r\n"
            L"Menu Start compatto\r\nMostra un menu Start con riquadri in stile Windows 10. Funziona con "
            L"entrambi i layout della barra delle applicazioni. Disattivandolo o uscendo si ripristina la "
            L"modalità precedente. Richiede Windows 11 x64.\r\n\r\nDisattiva lo scorrimento fluido\r\nLa "
            L"rotellina fa scorrere il menu a scatti, senza animazione.\r\n\r\nMostra sempre le barre di "
            L"scorrimento\r\nIn Start compatto, le barre necessarie restano visibili senza passare il "
            L"puntatore. Disattivare per seguire l’impostazione di Windows.\r\n\r\nOffri sempre l’apertura "
            L"del percorso del file\r\nAggiunge il comando al menu contestuale di un’app quando Pilox riesce "
            L"a trovare il relativo file o cartella.\r\n\r\nIcona Impostazioni\r\nMostra il pulsante "
            L"Impostazioni originale nella colonna sinistra di Start compatto. Apre le stesse Impostazioni di"
            L" Windows di Win+I.\r\n\r\nESPLORA FILE\r\nMenu contestuali in stile Windows 10\r\nUsa menu "
            L"contestuali in stile Windows 10 per file e cartelle. Richiede Windows 11 x64.\r\n\r\nNascondi "
            L"file e cartelle che iniziano con un punto\r\nNasconde in Esplora file gli elementi il cui nome "
            L"inizia con un punto, come .git. Aggiorna la cartella dopo aver cambiato questa impostazione. "
            L"Per vederli, attiva la visualizzazione degli elementi nascosti.\r\n\r\nEsplora file compatto "
            L"in stile Windows 10\r\nLe nuove finestre hanno la barra multifunzione ridotta e meno spazio "
            L"tra gli elementi. Riaprire le finestre esistenti per vedere la modifica.\r\n\r\nNascondi "
            L"titolo e icona di Esplora file\r\nNasconde il titolo e l’icona nelle barre del titolo delle "
            L"finestre delle cartelle di Esplora file.\r\n\r\nMICROSOFT EDGE\r\nQueste opzioni sono attive "
            L"per impostazione predefinita. Pilox mantiene le impostazioni scelte del browser mentre è in "
            L"esecuzione.\r\n\r\n"
            L"Contenuto web senza angoli arrotondati e margini\r\nRimuove gli angoli arrotondati e la cornice"
            L" interna delle pagine web e modifica le schede e la barra degli indirizzi. Le applicazioni web "
            L"con grafica impegnativa possono risultare più lente.\r\n\r\nNascondi le distrazioni e usa una "
            L"pagina iniziale vuota\r\nRimuove il pulsante Preferiti dalla barra degli strumenti e lo "
            L"mantiene nascosto mentre questa opzione è attiva. La stella nella barra degli indirizzi rimane "
            L"disponibile.\r\n\r\nUsa pagine iniziali e nuove schede vuote. Nasconde Copilot, Rewards, i "
            L"suggerimenti per gli acquisti e le anteprime delle schede, e limita gli avvisi promozionali e "
            L"le importazioni automatiche da altri browser. Disattiva anche l’esecuzione in background.\r\n"
            L"\r\nMantieni aperta la finestra alla chiusura dell’ultima scheda\r\nChiudendo l’ultima scheda "
            L"web, la finestra normale resta aperta con una nuova scheda. Richiede Edge 159 o successivo. Non"
            L" si applica a InPrivate o alle finestre ospite. Con le nuove schede vuote attive, la finestra "
            L"resta aperta anche chiudendo la scheda sostitutiva.\r\n\r\nDopo aver modificato queste opzioni,"
            L" chiudere tutte le finestre di Edge e riaprire il browser. Disattivare un’opzione o uscire da "
            L"Pilox ripristina i criteri salvati del browser e i collegamenti.\r\n\r\nGENERALE\r\nLingua "
            L"applicazione\r\nScegliere la lingua nelle impostazioni. La modifica ha effetto quando si "
            L"applicano le impostazioni e viene salvata per gli avvii successivi. La lingua iniziale segue "
            L"l’interfaccia di Windows, altrimenti viene usato l’inglese americano.\r\n\r\nSalva le "
            L"impostazioni in XML\r\nSe l’opzione è attiva, le impostazioni e le posizioni delle finestre "
            L"vengono salvate in %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nAvvia con Windows\r\nAvvia "
            L"Pilox automaticamente all’accesso a Windows. Dopo aver spostato il programma in un’altra "
            L"cartella, riattivare l’avvio automatico.\r\n\r\nAvvisa in caso di modifiche non salvate\r\n"
            L"Chiudendo le impostazioni con modifiche non salvate viene chiesto se salvarle.\r\n\r\nImporta "
            L"XML… / Esporta XML…\r\nL’esportazione salva e applica prima le scelte attuali, quindi ne salva "
            L"una copia nel file XML selezionato. L’importazione sostituisce le scelte salvate con le "
            L"impostazioni di un file XML e le applica immediatamente.\r\n\r\nGUIDA\r\nPremi F1 nelle "
            L"impostazioni per aprire la guida.\r\n\r\nIn Guida e Informazioni, Ctrl+F apre la ricerca, F3 e "
            L"Maiusc+F3 cercano la corrispondenza successiva e precedente, e Ctrl+P apre la stampa. Pilox "
            L"rimane in esecuzione quando si chiudono queste finestre.\r\n\r\nCerca nel testo della finestra "
            L"Guida o Informazioni corrente. È possibile distinguere maiuscole e minuscole, cercare parole "
            L"intere, limitare le corrispondenze all’inizio o alla fine di una riga, usare un’espressione "
            L"regolare e cercare all’indietro.\r\n\r\nCOMPATIBILITÀ\r\nPilox è destinato a Windows 8, Windows"
            L" Server 2012 e versioni successive. Alcune funzioni richiedono Windows 11 x64. Le opzioni non "
            L"applicabili al sistema sono disattivate e visualizzate in grigio."
        },
    }),
    DefineLanguage(LANG_PT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox já está em execução na área de notificação." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Este programa não suporta a versão do Windows em execução no seu computador."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"A transferir os ficheiros necessários…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Barras de título do Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barras de título sem tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Barras de título do Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Barras de título do Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"Im&portar XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Pesquisar para &trás" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Fim da linha" },
        LocalizedText{ TXT_FIND_FAILED, L"A pesquisa falhou." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Distinguir maiúsculas de minúsculas" },
        LocalizedText{ TXT_FIND_NEXT, L"Localizar &seguinte" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texto não encontrado." },
        LocalizedText{ TXT_FIND_REGEX, L"&Expressão regular" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expressão regular: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Início da linha" },
        LocalizedText{ TXT_FIND_TITLE, L"Localizar — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Palavras inteiras" },
        LocalizedText{ TXT_FIND_WHAT, L"&Localizar:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Barra de título azul na janela ativa" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Explorador compacto ao estilo do Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus de contexto ao estilo do Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"O texto da licença não está disponível." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Abrir no navegador predefinido" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiar &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiar &informações" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalização nativa do Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Cantos das janelas quadrados" },
        LocalizedText{ TXT_BASIC_THEME, L"Barras de título do Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ocultar ficheiros e pastas cujo nome começa por um ponto" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Barra de tarefas compacta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Usar o controlo de volume do Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Cantos das janelas originais" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Não foi possível concluir a operação." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"O Explorador de Ficheiros fechou inesperadamente várias vezes. O Pilox suspendeu as alterações "
            L"à barra de tarefas e aos menus de contexto. Tentar novamente?"
        },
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
            L"separador seguinte; Ctrl+Shift+Tab muda para o separador anterior.\r\n\r\nJANELAS\r\nAlt+Tab ao"
            L" estilo do Windows 10\r\nPrima Alt+Tab para alternar entre janelas com pré-visualizações. "
            L"Desativar restaura o alternador anterior. Requer Windows 11 x64.\r\n\r\nBarra de título azul "
            L"na janela ativa\r\nRealça a azul a janela ativa se esta utilizar a barra de título do "
            L"sistema.\r\n\r\nCantos das janelas quadrados\r\nAltera os cantos arredondados das janelas para "
            L"cantos retos. Requer Windows 11.\r\n\r\n"
            L"Aspeto das janelas\r\n«Sistema» repõe a moldura do sistema. As restantes opções alteram"
            L" as barras de título e as molduras das janelas compatíveis. As janelas de pastas do Explorador "
            L"de Ficheiros e as consolas mantêm o aspeto habitual.\r\n\r\nBARRA DE TAREFAS\r\nBarra de "
            L"tarefas compacta\r\nTorna a barra de tarefas do Windows 11 mais compacta. Desativar ou sair "
            L"repõe a disposição original. Requer Windows 11 x64.\r\n\r\nA barra de tarefas compacta ativa os"
            L" botões pequenos e oculta Pesquisa e Widgets. Se o Windows permitir a política dos widgets, o "
            L"respetivo interruptor fica indisponível enquanto a barra compacta estiver ativa. Caso "
            L"contrário, o Pilox oculta os widgets diretamente na barra de tarefas. A desativação restaura a "
            L"disposição original e a disponibilidade anterior dos widgets.\r\n\r\nSe o Explorador de "
            L"Ficheiros fechar inesperadamente várias vezes, o Pilox suspende as alterações à barra de "
            L"tarefas e aos menus de contexto. Clique na notificação para tentar novamente. As restantes "
            L"funções continuam ativas.\r\n\r\nO Pilox poderá precisar de uma ligação à Internet na primeira "
            L"utilização da barra de tarefas compacta ou do menu Iniciar compacto.\r\n\r\nAnimar a seta dos "
            L"ícones ocultos\r\nDesativar mantém imóvel a seta dos ícones ocultos.\r\n\r\nÍcone do microfone "
            L"ao estilo do Windows 10\r\nMostra um ícone ao estilo do Windows 10 quando o microfone está a "
            L"ser utilizado. A opção está ativa por predefinição.\r\n\r\nUsar o controlo de volume do Windows"
            L" 7\r\nSelecionado: controlo de volume original do Windows 7. Não selecionado: controlo do "
            L"Windows 10. Requer a barra de tarefas compacta.\r\n\r\nMENU INICIAR\r\nMenu Iniciar compacto"
            L"\r\nMostra um menu Iniciar com mosaicos ao estilo do Windows 10. Funciona com ambas as "
            L"disposições da barra de tarefas. Desativar ou sair restaura o modo anterior. Requer Windows 11 "
            L"x64.\r\n\r\nDesativar o deslocamento suave\r\nA roda do rato desloca o menu por passos, sem "
            L"animação.\r\n\r\nMostrar sempre as barras de deslocamento\r\nNo Iniciar compacto, as barras "
            L"necessárias permanecem visíveis sem passar o ponteiro. Desative para seguir a definição do "
            L"Windows.\r\n\r\nOferecer sempre abrir a localização do ficheiro\r\nAdiciona o comando ao menu "
            L"de contexto da aplicação quando o Pilox consegue encontrar o respetivo ficheiro ou pasta.\r\n"
            L"\r\nÍcone Definições\r\nMostra o botão Definições original na coluna esquerda do Iniciar "
            L"compacto. Abre as mesmas Definições do Windows que Win+I.\r\n\r\nEXPLORADOR\r\nMenus de "
            L"contexto ao estilo do Windows 10\r\nUsa menus de contexto ao estilo do Windows 10 para "
            L"ficheiros e pastas. Requer Windows 11 x64.\r\n\r\nOcultar ficheiros e pastas cujo nome começa "
            L"por um ponto\r\nOculta no Explorador de Ficheiros os itens cujo nome começa por um ponto, como "
            L".git. Atualize a pasta após alterar esta opção. Para os ver, ative a apresentação de itens "
            L"ocultos.\r\n\r\nExplorador compacto ao estilo do Windows 10\r\nAs novas janelas têm o friso "
            L"minimizado e menos espaço entre os itens. Volte a abrir as janelas existentes para ver a "
            L"alteração.\r\n\r\nOcultar título e ícone do Explorador\r\nOculta o título e o ícone nas barras "
            L"de título das janelas de pastas do Explorador.\r\n\r\nMICROSOFT EDGE\r\nEstas opções estão "
            L"ativadas por predefinição. O Pilox mantém as definições escolhidas do navegador enquanto "
            L"estiver em execução.\r\n\r\nConteúdo Web sem cantos arredondados nem margens\r\nRemove os "
            L"cantos arredondados e a moldura interior das páginas Web e ajusta os separadores e a barra de "
            L"endereços. As aplicações Web com gráficos exigentes podem ficar mais lentas com esta opção.\r\n"
            L"\r\nOcultar distrações e usar uma página inicial vazia\r\nDesafixa o botão Favoritos da barra "
            L"de ferramentas e mantém-no oculto enquanto esta opção estiver ativa. A estrela na barra de "
            L"endereços continua disponível.\r\n\r\nUtiliza páginas iniciais e novos separadores vazios. "
            L"Oculta o Copilot, o Rewards, as sugestões de compras e as pré-visualizações dos separadores, e "
            L"suprime avisos promocionais e importações automáticas de outros navegadores. Também desativa a "
            L"execução em segundo plano.\r\n\r\nManter a janela aberta ao fechar o último separador\r\nAo "
            L"fechar o último separador Web, a janela normal mantém-se aberta com um novo separador. Requer o"
            L" Edge 159 ou posterior. Não se aplica ao InPrivate nem a janelas de convidado. Com novos "
            L"separadores vazios ativos, fechar o separador de substituição também mantém a janela aberta."
            L"\r\n\r\nApós alterar estas opções, feche todas as janelas do Edge e volte a abrir o navegador. "
            L"Desativar uma opção ou sair do Pilox restaura as políticas guardadas do navegador e os atalhos."
            L"\r\n\r\nGERAL\r\nIdioma da aplicação\r\nEscolha o idioma nas definições. A alteração tem efeito"
            L" ao aplicar as definições e fica guardada para os próximos arranques. Inicialmente é usado o "
            L"idioma da interface do Windows ou, se não for suportado, o inglês dos Estados Unidos.\r\n\r\n"
            L"Guardar as definições em XML\r\nQuando esta opção está ativa, as definições e as posições das "
            L"janelas são guardadas em %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nIniciar com o Windows"
            L"\r\nInicia o Pilox automaticamente ao iniciar sessão no Windows. Após mover o programa para "
            L"outra pasta, volte a ativar o início automático.\r\n\r\nAvisar sobre alterações não guardadas"
            L"\r\nAo fechar as definições com alterações por guardar, é perguntado se pretende guardá-las."
            L"\r\n\r\nImportar XML… / Exportar XML…\r\nA exportação guarda e aplica primeiro as opções atuais"
            L" e depois guarda uma cópia no ficheiro XML escolhido. A importação substitui as opções "
            L"guardadas pelas definições de um ficheiro XML e aplica-as de imediato.\r\n\r\nAJUDA\r\nNas "
            L"Definições, prima F1 para abrir a ajuda.\r\n\r\nNa Ajuda e em Acerca de, Ctrl+F abre a "
            L"pesquisa, F3 e Shift+F3 procuram a correspondência seguinte e anterior, e Ctrl+P abre a "
            L"impressão. O Pilox continua em execução quando fecha estas janelas.\r\n\r\nPesquisa no texto da"
            L" janela atual de Ajuda ou Acerca de. Pode distinguir maiúsculas de minúsculas, procurar "
            L"palavras inteiras, limitar correspondências ao início ou fim de uma linha, usar expressões "
            L"regulares e pesquisar para trás.\r\n\r\nCOMPATIBILIDADE\r\nO Pilox destina-se ao Windows 8, "
            L"Windows Server 2012 e versões posteriores. Algumas funções exigem o Windows 11 x64. As opções "
            L"não aplicáveis ao sistema estão esbatidas e indisponíveis."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importuj XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Szukaj wstecz" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Koniec wiersza" },
        LocalizedText{ TXT_FIND_FAILED, L"Wyszukiwanie nie powiodło się." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Uwzględnij wielkość liter" },
        LocalizedText{ TXT_FIND_NEXT, L"Znajdź &następny" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Nie znaleziono tekstu." },
        LocalizedText{ TXT_FIND_REGEX, L"&Wyrażenie regularne" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Wyrażenie regularne: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Początek wiersza" },
        LocalizedText{ TXT_FIND_TITLE, L"Znajdź — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Całe wyrazy" },
        LocalizedText{ TXT_FIND_WHAT, L"&Znajdź:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Niebieski pasek tytułu aktywnego okna" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktowy Eksplorator w stylu Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menu kontekstowe w stylu Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ukryj tytuł i ikonę Eksploratora" },
        LocalizedText{ TXT_COMPACT_START, L"Kompaktowe menu Start" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Wyłącz płynne przewijanie" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Zawsze pokazuj paski przewijania" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikona ustawień" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Tekst licencji jest niedostępny." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Używaj regulatora głośności z Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pierwotne narożniki okien" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nie można ukończyć operacji." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Eksplorator plików kilka razy nieoczekiwanie zakończył działanie. Pilox wstrzymał modyfikacje "
            L"paska zadań i menu kontekstowych. Spróbować ponownie?"
        },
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
            L"Ctrl+Shift+Tab przełącza na poprzednią kartę.\r\n\r\nOKNA\r\nAlt+Tab w stylu Windows 10\r\n"
            L"Naciśnij Alt+Tab, aby przełączać okna z podglądem. Wyłączenie przywraca poprzedni przełącznik. "
            L"Wymaga Windows 11 x64.\r\n\r\nNiebieski pasek tytułu aktywnego okna\r\nWyróżnia aktywne okno "
            L"na niebiesko, jeśli korzysta ono z systemowego paska tytułu.\r\n\r\nOstre narożniki okien\r\n"
            L"Zmienia zaokrąglone narożniki okien na ostre. Wymaga Windows 11.\r\n\r\nWygląd okien\r\n"
            L"„Systemowy” przywraca ramkę systemową. Pozostałe opcje zmieniają paski tytułu i obramowania "
            L"obsługiwanych okien. Okna folderów Eksploratora plików i okna konsoli zachowują swój zwykły "
            L"wygląd.\r\n\r\nPASEK ZADAŃ\r\nKompaktowy pasek zadań\r\nZmniejsza pasek zadań systemu Windows "
            L"11. Wyłączenie lub zamknięcie przywraca pierwotny układ. Wymaga Windows 11 x64.\r\n\r\n"
            L"Kompaktowy pasek zadań włącza małe przyciski i ukrywa wyszukiwanie oraz widżety. Jeśli Windows "
            L"zezwala na zmianę zasad widżetów, ich przełącznik pozostaje niedostępny podczas działania "
            L"kompaktowego paska. W przeciwnym razie Pilox ukrywa widżety bezpośrednio na pasku zadań. "
            L"Wyłączenie przywraca pierwotny układ paska i wcześniejszą dostępność widżetów.\r\n\r\nJeśli "
            L"Eksplorator plików kilka razy nieoczekiwanie zakończy działanie, Pilox wstrzyma modyfikacje "
            L"paska zadań i menu kontekstowych. Kliknij powiadomienie, aby spróbować ponownie. Pozostałe "
            L"funkcje nadal działają.\r\n\r\nPrzy pierwszym użyciu kompaktowego paska zadań lub kompaktowego "
            L"menu Start Pilox może potrzebować połączenia z Internetem.\r\n\r\n"
            L"Animuj strzałkę ukrytych ikon\r\nWyłączenie pozostawia strzałkę ukrytych "
            L"ikon nieruchomą.\r\n\r\nIkona mikrofonu w stylu Windows 10\r\nWyświetla ikonę w stylu Windows "
            L"10, gdy mikrofon jest używany. Opcja jest domyślnie włączona.\r\n\r\nUżywaj regulatora "
            L"głośności z Windows 7\r\nZaznaczone: oryginalny regulator głośności Windows 7. Niezaznaczone: "
            L"regulator Windows 10. Wymaga kompaktowego paska zadań.\r\n\r\nMENU START\r\nKompaktowe menu "
            L"Start\r\nWyświetla menu Start z kafelkami w stylu Windows 10. Działa z oboma układami paska "
            L"zadań. Wyłączenie lub zakończenie przywraca poprzedni tryb. Wymaga Windows 11 x64.\r\n\r\n"
            L"Wyłącz płynne przewijanie\r\nKółko myszy przewija menu skokowo, bez animacji.\r\n\r\nZawsze "
            L"pokazuj paski przewijania\r\nW kompaktowym menu Start potrzebne paski przewijania są widoczne "
            L"bez najeżdżania wskaźnikiem. Wyłącz tę opcję, aby używać ustawienia Windows.\r\n\r\nZawsze "
            L"oferuj otwarcie lokalizacji pliku\r\nDodaje polecenie do menu kontekstowego aplikacji, jeśli "
            L"Pilox może znaleźć jej plik lub folder.\r\n\r\nIkona ustawień\r\nPokazuje oryginalny przycisk "
            L"Ustawienia w lewej kolumnie kompaktowego menu Start. Otwiera te same ustawienia Windows co "
            L"Win+I.\r\n\r\nEKSPLORATOR\r\nMenu kontekstowe w stylu Windows 10\r\nUżywa menu kontekstowych w "
            L"stylu Windows 10 dla plików i folderów. Wymaga Windows 11 x64.\r\n\r\nUkrywaj pliki i foldery z"
            L" nazwą zaczynającą się od kropki\r\nUkrywa w Eksploratorze plików elementy o nazwach "
            L"zaczynających się od kropki, na przykład .git. Po zmianie ustawienia odśwież folder. Aby "
            L"zobaczyć te elementy, włącz wyświetlanie elementów ukrytych.\r\n\r\nKompaktowy Eksplorator w "
            L"stylu Windows 10\r\nNowe okna mają zwiniętą wstążkę i mniejsze odstępy między elementami. Aby "
            L"zobaczyć zmianę, otwórz ponownie istniejące okna.\r\n\r\nUkryj tytuł i ikonę Eksploratora\r\n"
            L"Ukrywa tytuł i ikonę na paskach tytułu okien folderów Eksploratora.\r\n\r\n"
            L"MICROSOFT EDGE\r\nTe opcje są domyślnie włączone. Pilox utrzymuje wybrane ustawienia "
            L"przeglądarki podczas działania.\r\n\r\nTreść stron bez zaokrąglonych rogów i marginesów\r\n"
            L"Usuwa zaokrąglone narożniki i wewnętrzną ramkę stron oraz zmienia wygląd kart i paska adresu. "
            L"Wymagające graficznie aplikacje WWW mogą działać wolniej przy tej opcji.\r\n\r\nUkryj "
            L"rozpraszające funkcje i ustaw pustą stronę główną\r\nOdpina przycisk Ulubione z paska narzędzi "
            L"i utrzymuje go w ukryciu, gdy ta opcja jest włączona. Gwiazdka na pasku adresu pozostaje "
            L"dostępna.\r\n\r\nUstawia puste strony startowe i nowe karty. Ukrywa Copilot, Rewards, sugestie "
            L"zakupowe i podglądy kart oraz wyłącza komunikaty promocyjne i automatyczny import z innych "
            L"przeglądarek. Wyłącza też działanie w tle.\r\n\r\nNie zamykaj okna po zamknięciu ostatniej "
            L"karty\r\nPo zamknięciu ostatniej karty ze stroną zwykłe okno pozostaje otwarte z nową kartą. "
            L"Wymaga Edge 159 lub nowszego. Nie dotyczy InPrivate ani okien gościa. Po włączeniu pustych "
            L"nowych kart okno pozostaje otwarte także po zamknięciu karty zastępczej.\r\n\r\nPo zmianie tych"
            L" opcji zamknij wszystkie okna Edge i uruchom przeglądarkę ponownie. Wyłączenie opcji lub "
            L"zamknięcie Pilox przywraca zapisane zasady przeglądarki i skróty.\r\n\r\nOGÓLNE\r\nJęzyk "
            L"aplikacji\r\nWybierz język w ustawieniach. Zmiana obowiązuje od razu po zastosowaniu ustawień i"
            L" zostaje zapisana na kolejne uruchomienia. Początkowo używany jest język interfejsu Windows lub"
            L" amerykański angielski.\r\n\r\nZapisuj ustawienia w formacie XML\r\nPo włączeniu tej opcji "
            L"ustawienia i położenie okien są zapisywane w %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\n"
            L"Uruchamiaj z systemem Windows\r\nUruchamia Pilox automatycznie po zalogowaniu do systemu "
            L"Windows. Po przeniesieniu programu do innego folderu ponownie włącz automatyczne uruchamianie."
            L"\r\n\r\nOstrzegaj o niezapisanych zmianach\r\nZamknięcie ustawień z niezapisanymi zmianami "
            L"wyświetla pytanie o ich zapisanie.\r\n\r\nImportuj XML… / Eksportuj XML…\r\nEksport najpierw "
            L"zapisuje i stosuje bieżące opcje, a następnie zapisuje ich kopię w wybranym pliku XML. Import "
            L"zastępuje zapisane opcje ustawieniami z pliku XML i od razu je stosuje.\r\n\r\nPOMOC\r\n"
            L"Naciśnij F1 w Ustawieniach, aby otworzyć pomoc.\r\n\r\nW Pomocy i oknie O programie Ctrl+F "
            L"otwiera wyszukiwanie, F3 i Shift+F3 szukają następnego i poprzedniego dopasowania, a Ctrl+P "
            L"otwiera drukowanie. Po zamknięciu tych okien Pilox nadal działa.\r\n\r\nPrzeszukuje tekst w "
            L"bieżącym oknie Pomocy lub O programie. Można uwzględniać wielkość liter, szukać całych słów, "
            L"ograniczać dopasowania do początku lub końca wiersza, używać wyrażeń regularnych i szukać "
            L"wstecz.\r\n\r\nZGODNOŚĆ\r\nPilox jest przeznaczony dla systemów Windows 8, Windows Server 2012 "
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
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Obsah webových stránok bez zaoblenia a okrajov" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Skryť rušivé prvky a nastaviť prázdnu úvodnú stránku" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Nezatvárať okno po zatvorení poslednej karty" },
        LocalizedText{ TXT_GENERAL_TAB, L"Všeobecné" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importovať XML…" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Modrý záhlavný panel aktívneho okna" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktný Prieskumník v štýle Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontextové ponuky v štýle Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Text licencie nie je k dispozícii." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Použiť ovládanie hlasitosti v štýle Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pôvodné rohy okien" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operáciu sa nepodarilo dokončiť." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Prieskumník sa viackrát neočakávane ukončil. Pilox pozastavil úpravy panela úloh a kontextových"
            L" ponúk. Skúsiť znova?"
        },
        LocalizedText{ TXT_EXIT, L"Koniec" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenčina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sk-SK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"POUŽITIE\r\nPilox beží v oblasti oznámení. Kliknutím pravým tlačidlom na jeho ikonu otvoríte "
            L"ponuku.\r\n\r\nNastavenia · Pomoc · O programe · Koniec\r\n\r\nNASTAVENIA\r\nUložiť\r\nUloží a "
            L"použije nastavenia a zavrie okno.\r\n\r\nZrušiť\r\nZavrie Nastavenia. Ak sa zobrazí otázka, "
            L"zmeny môžete uložiť alebo zahodiť.\r\n\r\nPoužiť\r\nUloží a použije nastavenia a ponechá okno "
            L"otvorené.\r\n\r\nAk sa všetky karty nezmestia, posuňte ich záhlavia kolieskom myši. Ctrl+Tab "
            L"prepne na ďalšiu kartu; Ctrl+Shift+Tab prepne na predchádzajúcu kartu.\r\n\r\nOKNÁ\r\nAlt+Tab v"
            L" štýle Windows 10\r\nAlt+Tab zobrazí pri prepínaní náhľady okien. Vypnutie obnoví "
            L"predchádzajúci prepínač. Vyžaduje Windows 11 x64.\r\n\r\nModrý záhlavný panel aktívneho "
            L"okna\r\nV oknách so systémovým záhlavím zvýrazní aktívne okno modrou farbou.\r\n\r\nOstré rohy "
            L"okien\r\nZmení zaoblené rohy okien na ostré. Vyžaduje Windows 11.\r\n\r\nVzhľad okien\r\n"
            L"„Systémový“ obnoví systémový rám. Ostatné voľby menia titulky a rámy podporovaných okien. Okná "
            L"priečinkov Prieskumníka a konzolové okná si zachovajú svoj vzhľad.\r\n\r\nPANEL ÚLOH\r\n"
            L"Kompaktný panel úloh\r\nZmenší panel úloh Windows 11. Vypnutie alebo ukončenie obnoví pôvodné "
            L"rozloženie. Vyžaduje Windows 11 x64.\r\n\r\n"
            L"Kompaktný panel úloh zapne malé tlačidlá a skryje vyhľadávanie a miniaplikácie. Ak "
            L"Windows dovolí zmenu politiky miniaplikácií, ich prepínač zostane počas používania kompaktného "
            L"panela nedostupný. Inak ich Pilox skryje priamo na paneli úloh. Vypnutie obnoví pôvodné "
            L"rozloženie panela a predchádzajúcu dostupnosť miniaplikácií.\r\n\r\nAk sa Prieskumník opakovane"
            L" neočakávane ukončí, Pilox pozastaví úpravy panela úloh a kontextových ponúk. Kliknutím na "
            L"oznámenie môžete akciu zopakovať. Ostatné funkcie zostanú aktívne.\r\n\r\nPri prvom použití "
            L"kompaktného panela úloh alebo kompaktnej ponuky Štart môže Pilox potrebovať pripojenie k "
            L"Internetu.\r\n\r\nAnimovať šípku skrytých ikon\r\nVypnutie ponechá šípku skrytých ikon bez "
            L"animácie.\r\n\r\nIkona mikrofónu v štýle Windows 10\r\nPri používaní mikrofónu zobrazí ikonu v "
            L"štýle Windows 10. Voľba je predvolene zapnutá.\r\n\r\nPoužiť ovládanie hlasitosti v štýle "
            L"Windows 7\r\nAk je voľba zapnutá, použije sa ovládanie hlasitosti v štýle Windows 7. Po vypnutí"
            L" sa použije ovládanie v štýle Windows 10. Vyžaduje kompaktný panel úloh.\r\n\r\nPONUKA ŠTART"
            L"\r\nKompaktná ponuka Štart\r\nZobrazí ponuku Štart s dlaždicami v štýle Windows 10. Funguje s "
            L"oboma rozloženiami panela úloh. Vypnutie alebo ukončenie obnoví predchádzajúci režim. Vyžaduje "
            L"Windows 11 x64.\r\n\r\nVypnúť plynulé posúvanie\r\nKoliesko myši posúva ponuku po krokoch bez "
            L"animácie.\r\n\r\nVždy zobrazovať posúvače\r\nV kompaktnej ponuke Štart zostávajú potrebné "
            L"posúvače viditeľné bez prejdenia myšou. Po vypnutí sa použije nastavenie Windows.\r\n\r\nVždy "
            L"ponúkať otvorenie umiestnenia súboru\r\nPridá príkaz do kontextovej ponuky aplikácie, ak Pilox "
            L"dokáže nájsť jej súbor alebo priečinok.\r\n\r\nIkona Nastavenia\r\nZobrazí tlačidlo Nastavenia "
            L"v ľavom stĺpci ponuky Štart. Otvorí rovnaké nastavenia systému Windows ako klávesová skratka "
            L"Win+I.\r\n\r\nPRIESKUMNÍK\r\nKontextové ponuky v štýle Windows 10\r\nPoužije pre súbory a "
            L"priečinky kontextové ponuky v štýle Windows 10. Vyžaduje Windows 11 x64.\r\n\r\nSkryť súbory a "
            L"priečinky začínajúce bodkou\r\nSkryje v Prieskumníkovi položky, ktorých názov sa začína bodkou,"
            L" napríklad .git. Po zmene nastavenia obnovte priečinok. Položky uvidíte po zapnutí zobrazenia "
            L"skrytých položiek.\r\n\r\nKompaktný Prieskumník v štýle Windows 10\r\nNové okná majú zbalený "
            L"pás s nástrojmi a menšie rozstupy medzi položkami. Už otvorené okná otvorte znova.\r\n\r\n"
            L"Skryť titulok a ikonu Prieskumníka\r\nSkryje titulok a ikonu v záhlaví okien priečinkov "
            L"Prieskumníka.\r\n\r\nMICROSOFT EDGE\r\nTieto voľby sú predvolene "
            L"zapnuté. Pilox počas behu udržiava vybrané nastavenia prehliadača.\r\n\r\nObsah webových "
            L"stránok bez zaoblenia a okrajov\r\nOdstráni zaoblenie webových stránok a vnútorný rámček a "
            L"upraví vzhľad kariet a panela s adresou. Graficky náročné webové aplikácie môžu byť pri tejto "
            L"voľbe pomalšie.\r\n\r\nSkryť rušivé prvky a nastaviť prázdnu úvodnú stránku\r\nZruší pripnutie "
            L"tlačidla Obľúbené na paneli nástrojov a ponechá ho skryté, kým je táto voľba zapnutá. "
            L"Hviezdička v paneli s adresou zostane dostupná.\r\n\r\nNastaví prázdnu úvodnú stránku aj nové "
            L"karty. Skrýva Copilot, Rewards, nákupné odporúčania a náhľady kariet a potláča propagačné "
            L"ponuky a automatické importy z iných prehliadačov. Vypína aj beh na pozadí.\r\n\r\nNezatvárať "
            L"okno po zatvorení poslednej karty\r\nPo zatvorení poslednej webovej karty ponechá bežné okno "
            L"otvorené s novou kartou. Vyžaduje Edge 159 alebo novší. Nevzťahuje sa na InPrivate ani okná "
            L"hosťa. Pri zapnutých prázdnych nových kartách zostane okno otvorené aj po zatvorení náhradnej "
            L"karty.\r\n\r\nPo zmene týchto volieb zatvorte všetky okná Edge a prehliadač znovu spustite. "
            L"Vypnutie voľby alebo ukončenie Piloxu obnoví uložené zásady prehliadača a odkazy.\r\n\r\n"
            L"VŠEOBECNÉ\r\nJazyk aplikácie\r\nJazyk vyberiete v Nastaveniach. Zmena sa prejaví hneď po "
            L"použití nastavení a zostane uložená aj pri ďalšom spustení. Prvýkrát sa použije jazyk rozhrania"
            L" Windows alebo americká angličtina.\r\n\r\nNastavenia ukladať do XML\r\nPri zapnutej voľbe sa "
            L"nastavenia a polohy okien ukladajú do %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nSpúšťať "
            L"s Windows\r\nSpustí Pilox automaticky po prihlásení do Windows. Po presunutí programu do iného "
            L"priečinka je potrebné automatické spúšťanie znova zapnúť.\r\n\r\nUpozorniť na neuložené zmeny"
            L"\r\nPri zatváraní nastavení s neuloženými zmenami sa zobrazí otázka, či sa majú uložiť.\r\n\r\n"
            L"Importovať XML… / Exportovať XML…\r\nExport najprv uloží a použije aktuálne voľby a potom uloží"
            L" ich kópiu do vybraného súboru XML. Import nahradí uložené voľby nastaveniami zo súboru XML a "
            L"ihneď ich použije.\r\n\r\nPOMOC\r\nStlačením F1 v Nastaveniach otvoríte pomoc.\r\n\r\nV oknách "
            L"Pomoc a O programe otvoríte klávesmi Ctrl+F vyhľadávanie a klávesmi Ctrl+P tlač. Klávesom F3 "
            L"prejdete na nasledujúcu zhodu a kombináciou Shift+F3 na predchádzajúcu. Zatvorením týchto okien"
            L" neukončíte Pilox.\r\n\r\nHľadá v texte práve otvorenej Pomoci alebo okna O programe. Možno "
            L"rozlišovať veľkosť písmen, hľadať celé slová, obmedziť zhodu na začiatok či koniec riadka, "
            L"použiť regulárny výraz a hľadať spätne.\r\n\r\nKOMPATIBILITA\r\nPilox je určený pre Windows 8, "
            L"Windows Server 2012 a novšie. Niektoré funkcie vyžadujú Windows 11 x64. Voľby nepoužiteľné v "
            L"danom systéme sú sivé a neaktívne."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importer XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Søg baglæns" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"L&injeslut" },
        LocalizedText{ TXT_FIND_FAILED, L"Søgningen mislykkedes." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Forskel &på store og små bogstaver" },
        LocalizedText{ TXT_FIND_NEXT, L"Find &næste" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksten blev ikke fundet." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regulært udtryk" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulært udtryk: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Linjestart" },
        LocalizedText{ TXT_FIND_TITLE, L"Find — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Kun hele ord" },
        LocalizedText{ TXT_FIND_WHAT, L"&Find:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blå titellinje i det aktive vindue" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakt Stifinder i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Genvejsmenuer som i Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licensteksten er ikke tilgængelig." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Brug lydstyrkekontrollen fra Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Oprindelige vindueshjørner" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Handlingen kunne ikke fuldføres." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Stifinder lukkede uventet flere gange. Pilox har sat ændringer af proceslinjen og "
            L"genvejsmenuerne på pause. Prøv igen?"
        },
        LocalizedText{ TXT_EXIT, L"Afslut" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Dansk" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"da-DK" },
        LocalizedText{ TXT_HELP_TEXT,
            L"BRUG\r\nPilox kører i meddelelsesområdet. Højreklik på ikonet for at åbne menuen.\r\n\r\n"
            L"Indstillinger · Hjælp · Om · Afslut\r\n\r\nINDSTILLINGER\r\nGem\r\nGemmer og anvender "
            L"indstillingerne og lukker vinduet.\r\n\r\nAnnuller\r\nLukker indstillingerne. Hvis du bliver "
            L"spurgt, kan du vælge, om ændringerne skal gemmes.\r\n\r\nAnvend\r\nGemmer og anvender "
            L"indstillingerne og holder vinduet åbent.\r\n\r\nMusehjulet over faneoverskrifter, der ikke kan "
            L"være der, ruller overskrifterne uden at ændre den valgte fane. Ctrl+Tab skifter til næste fane;"
            L" Ctrl+Skift+Tab skifter til forrige fane.\r\n\r\nVINDUER\r\nAlt+Tab i Windows 10-stil\r\nTryk "
            L"på Alt+Tab for at skifte mellem vinduer med forhåndsvisning. Deaktivering gendanner den "
            L"tidligere vinduesskifter. Kræver Windows 11 x64.\r\n\r\nBlå titellinje i det aktive vindue\r\n"
            L"Fremhæver det aktive vindue med blå, når det bruger systemets titellinje.\r\n\r\nFirkantede "
            L"vindueshjørner\r\nÆndrer afrundede vindueshjørner til firkantede. Kræver Windows 11.\r\n\r\n"
            L"Vinduers udseende\r\nSystemstandard gendanner systemets ramme. De øvrige indstillinger ændrer "
            L"titellinjer og rammer i understøttede vinduer. Mappevinduer i Stifinder og konsolvinduer "
            L"beholder deres sædvanlige udseende.\r\n\r\n"
            L"PROCESLINJE\r\nKompakt proceslinje\r\nGør proceslinjen i Windows 11 mere "
            L"kompakt. Deaktivering eller afslutning gendanner det oprindelige layout. Kræver Windows 11 x64."
            L"\r\n\r\nDen kompakte proceslinje aktiverer små knapper og skjuler Søg og Widgets. Hvis Windows "
            L"tillader politikken for widgets, er kontakten til widgets utilgængelig, mens den kompakte "
            L"proceslinje er aktiv. Ellers skjuler Pilox widgets direkte på proceslinjen. Deaktivering "
            L"gendanner det oprindelige layout og den tidligere tilgængelighed af widgets.\r\n\r\nHvis "
            L"Stifinder lukker uventet flere gange, sætter Pilox ændringer af proceslinjen og genvejsmenuerne"
            L" på pause. Klik på meddelelsen for at prøve igen. De øvrige funktioner virker stadig.\r\n\r\n"
            L"Pilox kan have brug for en Internetforbindelse, første gang du bruger den kompakte proceslinje "
            L"eller den kompakte Start-menu.\r\n\r\nAnimér pilen for skjulte ikoner\r\nDeaktivering holder "
            L"pilen til skjulte ikoner stille.\r\n\r\nMikrofonikon i Windows 10-stil\r\nViser et ikon i "
            L"Windows 10-stil, når mikrofonen er i brug. Indstillingen er slået til som standard.\r\n\r\nBrug"
            L" lydstyrkekontrollen fra Windows 7\r\nMarkeret: den oprindelige lydstyrkekontrol fra Windows 7."
            L" Ikke markeret: kontrollen fra Windows 10. Kræver den kompakte proceslinje.\r\n\r\nMENUEN START"
            L"\r\nKompakt startmenu\r\nViser en Start-menu med felter i Windows 10-stil. Den fungerer med "
            L"begge proceslinjens layout. Deaktivering eller afslutning gendanner den tidligere tilstand. "
            L"Kræver Windows 11 x64.\r\n\r\nDeaktiver jævn rulning\r\nMusehjulet ruller menuen i trin uden "
            L"animation.\r\n\r\nVis altid rullepaneler\r\nI den kompakte Start-menu er nødvendige "
            L"rullepaneler synlige uden at holde markøren over dem. Slå fra for at følge "
            L"Windows-indstillingen.\r\n\r\nTilbyd altid at åbne filplaceringen\r\nFøjer kommandoen til "
            L"appens genvejsmenu, når Pilox kan finde dens fil eller mappe.\r\n\r\nIkonet Indstillinger\r\n"
            L"Viser den oprindelige knap Indstillinger i venstre kolonne i den kompakte Start-menu. Den åbner"
            L" de samme Windows-indstillinger som Win+I.\r\n\r\nSTIFINDER\r\nGenvejsmenuer som i Windows 10"
            L"\r\nBruger genvejsmenuer i Windows 10-stil til filer og mapper. Kræver Windows 11 x64.\r\n\r\n"
            L"Skjul filer og mapper, der begynder med et punktum\r\nSkjuler elementer i Stifinder, hvis navn "
            L"begynder med punktum, f.eks. .git. Opdater mappen efter ændringen. Slå visning af skjulte "
            L"elementer til for at se dem.\r\n\r\nKompakt Stifinder i Windows 10-stil\r\nNye vinduer har "
            L"minimeret bånd og mindre afstand mellem elementerne. Åbn eksisterende vinduer igen for at se "
            L"ændringen.\r\n\r\nSkjul Stifinders titel og ikon\r\nSkjuler titel og ikon i titellinjerne på "
            L"Stifinders mappevinduer.\r\n\r\nMICROSOFT EDGE\r\nDisse indstillinger er slået"
            L" til som standard. Pilox fastholder de valgte browserindstillinger, mens programmet kører.\r\n"
            L"\r\nWebindhold uden afrundede hjørner og margener\r\nFjerner afrundede hjørner og den "
            L"indvendige ramme på websider og tilpasser faner og adresselinjen. Grafiktunge webapps kan køre "
            L"langsommere med denne indstilling.\r\n\r\nSkjul distraktioner, og brug en tom startside\r\n"
            L"Frigør knappen Favoritter fra værktøjslinjen og holder den skjult, mens denne indstilling er "
            L"aktiveret. Stjernen i adresselinjen er stadig tilgængelig.\r\n\r\nBruger tomme startsider og "
            L"nye faner. Skjuler Copilot, Rewards, indkøbsforslag og forhåndsvisning af faner og undertrykker"
            L" reklamebeskeder og automatisk import fra andre browsere. Kørsel i baggrunden deaktiveres også."
            L"\r\n\r\nBehold vinduet åbent, når den sidste fane lukkes\r\nNår den sidste websidefane lukkes, "
            L"forbliver et almindeligt vindue åbent med en ny fane. Kræver Edge 159 eller nyere. Gælder ikke "
            L"InPrivate eller gæstevinduer. Med tomme nye faner slået til forbliver vinduet også åbent, når "
            L"erstatningsfanen lukkes.\r\n\r\nLuk alle Edge-vinduer, og åbn browseren igen efter ændringer. "
            L"Hvis du slår en indstilling fra eller afslutter Pilox, gendannes de gemte browserpolitikker og "
            L"genveje.\r\n\r\nGENERELT\r\nProgramsprog\r\nVælg sproget i indstillingerne. Det skifter, når du"
            L" anvender indstillingerne, og valget gemmes til senere brug. Første gang bruges "
            L"Windows-grænsefladens sprog eller amerikansk engelsk.\r\n\r\nGem indstillinger i XML\r\nNår "
            L"indstillingen er slået til, gemmes indstillinger og vinduesplaceringer i "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nStart med Windows\r\nStarter Pilox automatisk,"
            L" når du logger på Windows. Aktivér automatisk start igen, hvis du flytter programmet til en "
            L"anden mappe.\r\n\r\nAdvar om ændringer, der ikke er gemt\r\nNår indstillinger lukkes med ugemte"
            L" ændringer, spørges der, om de skal gemmes.\r\n\r\nImporter XML… / Eksporter XML…\r\nEksport "
            L"gemmer og anvender først de aktuelle valg og gemmer derefter en kopi i den valgte XML-fil. "
            L"Import erstatter de gemte valg med indstillinger fra en XML-fil og anvender dem med det samme."
            L"\r\n\r\nHJÆLP\r\nTryk på F1 i Indstillinger for at åbne hjælpen.\r\n\r\nI Hjælp og Om åbner "
            L"Ctrl+F søgning, F3 og Skift+F3 finder næste og forrige forekomst, og Ctrl+P åbner udskrivning. "
            L"Pilox kører videre, når du lukker disse vinduer.\r\n\r\nSøger i teksten i det aktuelle Hjælp- "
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
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic -otsikkopalkit" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Otsikkopalkit ilman teemaa" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic -otsikkopalkit" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard -otsikkopalkit" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Tuo XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Etsi &taaksepäin" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rivin &loppu" },
        LocalizedText{ TXT_FIND_FAILED, L"Haku epäonnistui." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Erota &kirjainkoko" },
        LocalizedText{ TXT_FIND_NEXT, L"Etsi &seuraava" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekstiä ei löytynyt." },
        LocalizedText{ TXT_FIND_REGEX, L"Sää&nnöllinen lauseke" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Säännöllinen lauseke: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Rivin alku" },
        LocalizedText{ TXT_FIND_TITLE, L"Etsi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Vain kokonaiset sanat" },
        LocalizedText{ TXT_FIND_WHAT, L"&Etsittävä teksti:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Aktiivisen ikkunan sininen otsikkorivi" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Tiivis Windows 10 -tyylinen Resurssienhallinta" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 -tyyliset pikavalikot" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Piilota Resurssienhallinnan otsikko ja kuvake" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisenssiteksti ei ole saatavilla." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Avaa oletusselaimessa" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopioi &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopioi &tiedot" },
        LocalizedText{ TXT_DESCRIPTION, L"Windowsin natiivi mukautus." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Suorakulmaiset ikkunankulmat" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic -otsikkopalkit" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Piilota pisteellä alkavat tiedostot ja kansiot" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Tiivis tehtäväpalkki" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Käytä Windows 7:n äänenvoimakkuuden säädintä" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Alkuperäiset ikkunankulmat" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimintoa ei voitu suorittaa loppuun." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Resurssienhallinta sulkeutui odottamatta useita kertoja. Pilox keskeytti tehtäväpalkin ja "
            L"pikavalikoiden mukauttamisen. Yritetäänkö uudelleen?"
        },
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
            L"välilehteen; Ctrl+Vaihto+Tab siirtyy edelliseen välilehteen.\r\n\r\nIKKUNAT\r\nAlt+Tab Windows "
            L"10 -tyyliin\r\nVaihda ikkunasta toiseen esikatselukuvien avulla painamalla Alt+Tab. Poistaminen"
            L" käytöstä palauttaa edellisen ikkunanvaihtajan. Vaatii Windows 11 x64:n.\r\n\r\nAktiivisen "
            L"ikkunan sininen otsikkorivi\r\nKorostaa aktiivisen ikkunan sinisellä, kun ikkuna käyttää "
            L"järjestelmän otsikkoriviä.\r\n\r\nSuorakulmaiset ikkunankulmat\r\nMuuttaa pyöristetyt "
            L"ikkunankulmat suorakulmaisiksi. Vaatii Windows 11:n.\r\n\r\nIkkunoiden ulkoasu\r\nJärjestelmä "
            L"palauttaa järjestelmän kehyksen. Muut vaihtoehdot muuttavat tuettujen ikkunoiden otsikkorivejä "
            L"ja kehyksiä. Resurssienhallinnan kansioikkunat ja konsoli-ikkunat säilyttävät tavallisen "
            L"ulkoasunsa.\r\n\r\nTEHTÄVÄPALKKI\r\nTiivis tehtäväpalkki"
            L"\r\nTekee Windows 11:n tehtäväpalkista pienemmän. Poistaminen käytöstä tai sulkeminen palauttaa"
            L" alkuperäisen asettelun. Vaatii Windows 11 x64:n.\r\n\r\nTiivis tehtäväpalkki ottaa käyttöön "
            L"pienet painikkeet ja piilottaa haun ja pienoisohjelmat. Jos Windows sallii pienoisohjelmien "
            L"käytännön muuttamisen, niiden kytkin ei ole käytettävissä tiiviin tehtäväpalkin ollessa "
            L"käytössä. Muussa tapauksessa Pilox piilottaa pienoisohjelmat suoraan tehtäväpalkista. Käytöstä "
            L"poistaminen palauttaa alkuperäisen asettelun ja pienoisohjelmien aiemman käytettävyyden.\r\n"
            L"\r\nJos Resurssienhallinta sulkeutuu odottamatta useita kertoja, Pilox keskeyttää tehtäväpalkin"
            L" ja pikavalikoiden mukauttamisen. Voit yrittää uudelleen napsauttamalla ilmoitusta. Muut "
            L"toiminnot ovat edelleen käytössä.\r\n\r\nPilox saattaa tarvita Internet-yhteyden, kun käytät "
            L"tiivistä tehtäväpalkkia tai kompaktia Käynnistä-valikkoa ensimmäisen kerran.\r\n\r\nAnimoi "
            L"piilotettujen kuvakkeiden nuoli\r\nKun asetus on pois käytöstä, piilotettujen kuvakkeiden nuoli"
            L" pysyy paikallaan.\r\n\r\nWindows 10 -tyylinen mikrofonikuvake\r\nNäyttää Windows 10 -tyylisen "
            L"kuvakkeen, kun mikrofoni on käytössä. Asetus on oletusarvoisesti käytössä.\r\n\r\nKäytä Windows"
            L" 7:n äänenvoimakkuuden säädintä\r\nValittu: alkuperäinen Windows 7:n äänenvoimakkuussäädin. Ei "
            L"valittu: Windows 10:n säädin. Edellyttää tiivistä tehtäväpalkkia.\r\n\r\nKÄYNNISTÄ-VALIKKO\r\n"
            L"Kompakti Käynnistä-valikko\r\nNäyttää Windows 10 -tyylisen Käynnistä-valikon, jossa on ruutuja."
            L" Valikko toimii tehtäväpalkin kummankin asettelun kanssa. Poistaminen käytöstä tai lopettaminen"
            L" palauttaa aiemman tilan. Vaatii Windows 11 x64:n.\r\n\r\nPoista pehmeä vieritys käytöstä\r\n"
            L"Hiiren rulla vierittää valikkoa askelittain ilman animaatiota.\r\n\r\nNäytä vierityspalkit aina"
            L"\r\nTiiviissä Käynnistä-valikossa tarvittavat vierityspalkit näkyvät ilman hiiren osoitusta. "
            L"Poista käytöstä, jos haluat noudattaa Windowsin asetusta.\r\n\r\nTarjoa aina tiedoston "
            L"sijainnin avaaminen\r\nLisää komennon sovelluksen pikavalikkoon, kun Pilox löytää sen tiedoston"
            L" tai kansion.\r\n\r\nAsetukset-kuvake\r\nNäyttää alkuperäisen Asetukset-painikkeen tiiviin "
            L"Käynnistä-valikon vasemmassa sarakkeessa. Se avaa samat Windowsin asetukset kuin Win+I.\r\n\r\n"
            L"RESURSSIENHALLINTA\r\nWindows 10 -tyyliset pikavalikot\r\nKäyttää Windows 10 -tyylisiä "
            L"pikavalikoita tiedostoille ja kansioille. Vaatii Windows 11 x64:n.\r\n\r\nPiilota pisteellä "
            L"alkavat tiedostot ja kansiot\r\nPiilottaa Resurssienhallinnassa kohteet, joiden nimi alkaa "
            L"pisteellä, kuten .git. Päivitä kansio asetuksen muuttamisen jälkeen. Ota piilotetut kohteet "
            L"näkyviin, jos haluat nähdä ne.\r\n\r\nTiivis Windows 10 -tyylinen Resurssienhallinta\r\n"
            L"Uusissa ikkunoissa valintanauha on pienennetty ja kohteet ovat lähempänä toisiaan. Avaa "
            L"aiemmat ikkunat uudelleen nähdäksesi muutoksen.\r\n\r\nPiilota Resurssienhallinnan otsikko ja "
            L"kuvake\r\nPiilottaa otsikon ja kuvakkeen Resurssienhallinnan kansioikkunoiden otsikkopalkeista."
            L"\r\n\r\nMICROSOFT EDGE\r\nNämä valinnat ovat oletusarvoisesti käytössä. Pilox ylläpitää "
            L"valittuja selainasetuksia ollessaan käynnissä.\r\n\r\nVerkkosisältö ilman pyöristettyjä kulmia "
            L"ja marginaaleja\r\nPoistaa verkkosivujen pyöristetyt kulmat ja sisäkehyksen sekä muuttaa "
            L"välilehtien ja osoiterivin ulkoasua. Grafiikaltaan vaativat verkkosovellukset voivat toimia "
            L"hitaammin tämän valinnan kanssa.\r\n\r\nPiilota häiriötekijät ja käytä tyhjää aloitussivua\r\n"
            L"Poistaa Suosikit-painikkeen kiinnityksen työkaluriviltä ja pitää sen piilotettuna tämän "
            L"valinnan ollessa käytössä. Osoiterivin tähti pysyy käytettävissä.\r\n\r\nKäyttää tyhjiä "
            L"aloitussivuja ja uusia välilehtiä. Piilottaa Copilotin, Rewardsin, ostosehdotukset ja "
            L"välilehtien esikatselut sekä estää mainoskehotteita ja automaattisen tuonnin muista selaimista."
            L" Se poistaa käytöstä myös taustalla suorittamisen.\r\n\r\nPidä ikkuna auki viimeisen välilehden"
            L" sulkeutuessa\r\nViimeisen verkkosivuvälilehden sulkeminen jättää tavallisen ikkunan auki ja "
            L"avaa uuden välilehden. Vaatii Edgen version 159 tai uudemman. Ei koske InPrivatea eikä "
            L"vierasikkunoita. Kun tyhjät uudet välilehdet ovat käytössä, ikkuna pysyy auki myös korvaavan "
            L"välilehden sulkemisen jälkeen.\r\n\r\nSulje muutosten jälkeen kaikki Edge-ikkunat ja avaa "
            L"selain uudelleen. Valinnan poistaminen käytöstä tai Piloxin sulkeminen palauttaa tallennetut "
            L"selainkäytännöt ja pikakuvakkeet.\r\n\r\nYLEISET\r\nSovelluksen kieli\r\nValitse kieli "
            L"asetuksista. Kieli vaihtuu, kun otat asetukset käyttöön, ja valinta tallennetaan seuraavia "
            L"käynnistyskertoja varten. Aluksi käytetään Windowsin käyttöliittymän kieltä tai "
            L"amerikanenglantia.\r\n\r\nTallenna asetukset XML-muodossa\r\nKun asetus on käytössä, asetukset "
            L"ja ikkunoiden sijainnit tallennetaan tiedostoon %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n"
            L"\r\nKäynnistä Windowsin mukana\r\nKäynnistää Piloxin automaattisesti, kun kirjaudut Windowsiin."
            L" Jos siirrät ohjelman toiseen kansioon, ota automaattinen käynnistys uudelleen käyttöön.\r\n"
            L"\r\nVaroita tallentamattomista muutoksista\r\nAsetusten sulkeminen tallentamattomien muutosten "
            L"jälkeen kysyy, tallennetaanko muutokset.\r\n\r\nTuo XML… / Vie XML…\r\nVienti tallentaa ja "
            L"ottaa ensin nykyiset valinnat käyttöön ja tallentaa sitten niiden kopion valittuun "
            L"XML-tiedostoon. Tuonti korvaa tallennetut valinnat XML-tiedoston asetuksilla ja ottaa ne heti "
            L"käyttöön.\r\n\r\nOHJE\r\nAvaa ohje painamalla asetuksissa F1.\r\n\r\nOhje- ja "
            L"Tietoja-ikkunoissa Ctrl+F avaa haun, F3 ja Vaihto+F3 etsivät seuraavan ja edellisen osuman ja "
            L"Ctrl+P avaa tulostuksen. Näiden ikkunoiden sulkeminen ei sulje Piloxia.\r\n\r\nHakee tekstiä "
            L"nykyisestä Ohje- tai Tietoja-ikkunasta. Voit erottaa kirjainkoon, hakea kokonaisia sanoja, "
            L"rajata osumat rivin alkuun tai loppuun, käyttää säännöllisiä lausekkeita ja hakea taaksepäin."
            L"\r\n\r\nYHTEENSOPIVUUS\r\nPilox on tarkoitettu Windows 8:lle, Windows Server 2012:lle ja "
            L"uudemmille. Jotkin toiminnot vaativat Windows 11 x64:n. Järjestelmään soveltumattomat asetukset"
            L" näkyvät harmaina eivätkä ole käytettävissä."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Flytja inn XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"L&eita afturábak" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"L&ok línu" },
        LocalizedText{ TXT_FIND_FAILED, L"Leitin mistókst." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Greina á milli há- og lágstafa" },
        LocalizedText{ TXT_FIND_NEXT, L"&Finna næsta" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Textinn fannst ekki." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regluleg segð" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regluleg segð: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Upphaf línu" },
        LocalizedText{ TXT_FIND_TITLE, L"Finna — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Aðeins heil orð" },
        LocalizedText{ TXT_FIND_WHAT, L"&Leita að:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blá titilstika á virka glugganum" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Þétt skráaryfirlit í stíl Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Samhengisvalmyndir eins og í Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Fela titil og tákn Skráasafns" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Texti leyfisins er ekki tiltækur." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Nota hljóðstyrkstýringu Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Upprunaleg gluggahorn" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Ekki tókst að ljúka aðgerðinni." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Skráasafn lokaðist óvænt nokkrum sinnum. Pilox gerði hlé á breytingum á verkstiku og "
            L"samhengisvalmyndum. Reyna aftur?"
        },
        LocalizedText{ TXT_EXIT, L"Hætta" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Íslenska" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"is-IS" },
        LocalizedText{ TXT_HELP_TEXT,
            L"NOTKUN\r\nPilox keyrir á tilkynningasvæðinu. Hægrismelltu á táknið til að opna valmyndina.\r\n"
            L"\r\nStillingar · Hjálp · Um · Hætta\r\n\r\nSTILLINGAR\r\nVista\r\nVistar og virkjar "
            L"stillingarnar og lokar glugganum.\r\n\r\nHætta við\r\nLokar stillingunum. Ef spurt er má velja "
            L"hvort vista eigi óvistaðar breytingar.\r\n\r\nNota\r\nVistar og virkjar stillingarnar og heldur"
            L" glugganum opnum.\r\n\r\nMúsarhjólið yfir flipahausum sem komast ekki fyrir flettir hausunum án"
            L" þess að skipta um valinn flipa. Ctrl+Tab fer á næsta flipa; Ctrl+Shift+Tab fer á fyrri flipa."
            L"\r\n\r\nGLUGGAR\r\nAlt+Tab í stíl Windows 10\r\nÝttu á Alt+Tab til að skipta milli glugga með "
            L"forskoðun. Afvirkjun endurheimtir fyrri gluggaskipti. Krefst Windows 11 x64.\r\n\r\nBlá "
            L"titilstika á virka glugganum\r\nAuðkennir virka gluggann með bláum lit ef hann notar "
            L"titilstiku kerfisins.\r\n\r\nRétt horn á gluggum\r\nBreytir ávölum gluggahornum í rétt horn. "
            L"Krefst Windows 11.\r\n\r\nÚtlit glugga\r\nKerfissjálfgefið endurheimtir kerfisrammann. Hinir "
            L"valkostirnir breyta titilstikum og römmum glugga sem eru studdir. Möppugluggar í Skráasafni og "
            L"skipanalínugluggar halda venjulegu útliti.\r\n\r\n"
            L"VERKSTIKA\r\nÞétt verkstika\r\nGerir verkstiku Windows 11 þéttari. Slökkt er á "
            L"breytingunum við afvirkjun eða lokun. Krefst Windows 11 x64.\r\n\r\nÞétt verkstika virkjar "
            L"litla hnappa og felur leit og græjur. Ef Windows leyfir reglu fyrir græjur er rofi þeirra "
            L"óvirkur á meðan þétt verkstika er í notkun. Annars felur Pilox græjurnar á verkstikunni. Ef "
            L"slökkt er á valkostinum er upprunalegt útlit verkstikunnar og fyrra aðgengi að græjum "
            L"endurheimt.\r\n\r\nEf Skráasafn lokast ítrekað óvænt gerir Pilox hlé á breytingum á verkstiku "
            L"og samhengisvalmyndum. Smelltu á tilkynninguna til að reyna aftur. Aðrar aðgerðir virka áfram."
            L"\r\n\r\nPilox gæti þurft Internettengingu þegar þétt verkstika eða þétt upphafsvalmynd er notuð"
            L" í fyrsta sinn.\r\n\r\nHreyfa ör falinna tákna\r\nÞegar slökkt er á valkostinum helst örin "
            L"fyrir falin tákn kyrr.\r\n\r\nHljóðnematákn í stíl Windows 10\r\nSýnir tákn í stíl Windows 10 "
            L"þegar hljóðneminn er í notkun. Sjálfgefið er kveikt á valkostinum.\r\n\r\nNota "
            L"hljóðstyrkstýringu Windows 7\r\nValið: upprunaleg hljóðstyrksstýring Windows 7. Óvalið: stýring"
            L" Windows 10. Krefst þéttrar verkstiku.\r\n\r\nUPPHAFSVALMYND\r\nÞétt upphafsvalmynd\r\nSýnir "
            L"upphafsvalmynd með reitum í stíl Windows 10. Hún virkar með báðum útlitum verkstikunnar. Þegar "
            L"slökkt er á henni eða forritinu lokað er fyrri stilling endurheimt. Krefst Windows 11 x64.\r\n"
            L"\r\nSlökkva á mjúkri skrunun\r\nMúsarhjólið flettir valmyndinni í þrepum án hreyfingar.\r\n\r\n"
            L"Sýna alltaf skrunstikur\r\nNauðsynlegar skrunstikur í þéttri Start-valmynd sjást án þess að "
            L"færa músina yfir þær. Slökktu til að fylgja stillingu Windows.\r\n\r\nBjóða alltaf að opna "
            L"staðsetningu skráar\r\nBætir skipuninni við hægrismellsvalmynd forrits þegar Pilox finnur skrá "
            L"þess eða möppu.\r\n\r\nStillingatákn\r\nSýnir upprunalega stillingahnappinn í vinstri dálki "
            L"þéttu Start-valmyndarinnar. Hann opnar sömu Windows-stillingar og Win+I.\r\n\r\nSKRÁASAFN\r\n"
            L"Samhengisvalmyndir eins og í Windows 10\r\nNotar samhengisvalmyndir í Windows 10-stíl fyrir "
            L"skrár og möppur. Krefst Windows 11 x64.\r\n\r\nFela skrár og möppur sem byrja á punkti\r\nFelur"
            L" atriði í Skráasafni sem bera heiti sem byrja á punkti, til dæmis .git. Endurnýjaðu möppuna "
            L"eftir breytingu. Kveiktu á birtingu falinna atriða til að sjá þau.\r\n\r\nÞétt skráaryfirlit í "
            L"stíl Windows 10\r\nÍ nýjum gluggum er borðinn felldur saman og bilið milli atriða minna. "
            L"Opnaðu gluggana aftur til að sjá breytinguna.\r\n\r\nFela titil og tákn Skráasafns\r\nFelur "
            L"titil og tákn á titilstikum möppuglugga í Skráasafni.\r\n\r\nMICROSOFT EDGE"
            L"\r\nÞessir valkostir eru sjálfgefið virkir. Pilox viðheldur völdum stillingum vafrans meðan það"
            L" er í gangi.\r\n\r\nVefefni án ávalra horna og spássía\r\nFjarlægir ávöl horn og innri ramma "
            L"vefsíðna og breytir útliti flipa og veffangastikunnar. Vefforrit með krefjandi grafík geta "
            L"orðið hægari með þessum valkosti.\r\n\r\nFela truflandi eiginleika og nota tóma upphafssíðu\r\n"
            L"Losar Uppáhalds-hnappinn af verkfærastikunni og heldur honum földum á meðan þessi valkostur er "
            L"virkur. Stjarnan í veffangastikunni er áfram tiltæk.\r\n\r\nNotar auðar upphafssíður og nýja "
            L"flipa. Felur Copilot, Rewards, verslunartillögur og forskoðun flipa og kemur í veg fyrir "
            L"auglýsingaboð og sjálfvirkan innflutning úr öðrum vöfrum. Það slekkur einnig á keyrslu í "
            L"bakgrunni.\r\n\r\nHalda glugganum opnum þegar síðasta flipa er lokað\r\nÞegar síðasta "
            L"vefsíðuflipa er lokað helst venjulegur gluggi opinn með nýjum flipa. Krefst Edge 159 eða nýrri "
            L"útgáfu. Gildir ekki fyrir InPrivate eða gestaglugga. Með auðum nýjum flipum helst glugginn "
            L"einnig opinn þegar staðgengilsflipanum er lokað.\r\n\r\nLokaðu öllum Edge-gluggum og opnaðu "
            L"vafrann aftur eftir breytingar. Ef slökkt er á valkosti eða Pilox er lokað eru vistaðar reglur "
            L"vafrans og flýtileiðir endurheimtar.\r\n\r\nALMENNT\r\nTungumál forrits\r\nVeldu tungumál í "
            L"stillingum. Breytingin tekur gildi þegar stillingunum er beitt og valið helst við næstu "
            L"ræsingu. Fyrst er notað tungumál Windows-viðmótsins eða bandarísk enska.\r\n\r\nVista "
            L"stillingar á XML-sniði\r\nÞegar þessi valkostur er virkur eru stillingar og staðsetningar "
            L"glugga vistaðar í %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nRæsa með Windows\r\nRæsir "
            L"Pilox sjálfkrafa þegar þú skráir þig inn í Windows. Virkjaðu sjálfvirka ræsingu aftur ef þú "
            L"færir forritið í aðra möppu.\r\n\r\nVara við óvistuðum breytingum\r\nÞegar stillingum er lokað "
            L"með óvistaðar breytingar er spurt hvort eigi að vista þær.\r\n\r\nFlytja inn XML… / Flytja út "
            L"XML…\r\nÚtflutningur vistar og virkjar fyrst núverandi val og vistar síðan afrit í valda "
            L"XML-skrá. Innflutningur skiptir vistuðum valkostum út fyrir stillingar úr XML-skrá og virkjar "
            L"þær strax.\r\n\r\nHJÁLP\r\nÝttu á F1 í stillingum til að opna hjálpina.\r\n\r\nÍ Hjálp og Um "
            L"opnar Ctrl+F leit, F3 og Shift+F3 finna næstu og fyrri samsvörun og Ctrl+P opnar prentun. Pilox"
            L" heldur áfram að keyra þegar þessum gluggum er lokað.\r\n\r\nLeitar í texta núverandi Hjálpar- "
            L"eða Um-glugga. Hægt er að greina á milli há- og lágstafa, leita að heilum orðum, takmarka "
            L"samsvörun við upphaf eða enda línu, nota reglulegar segðir og leita afturábak.\r\n\r\nSAMHÆFNI"
            L"\r\nPilox er ætlað fyrir Windows 8, Windows Server 2012 og nýrri útgáfur. Sumar aðgerðir "
            L"krefjast Windows 11 x64. Valkostir sem eiga ekki við um kerfið eru gráir og óvirkir."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importer XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Sø&k bakover" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"L&injeslutt" },
        LocalizedText{ TXT_FIND_FAILED, L"Søket mislyktes." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Skill &mellom store og små bokstaver" },
        LocalizedText{ TXT_FIND_NEXT, L"&Finn neste" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksten ble ikke funnet." },
        LocalizedText{ TXT_FIND_REGEX, L"&Regulært uttrykk" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulært uttrykk: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Linjestart" },
        LocalizedText{ TXT_FIND_TITLE, L"Finn — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Bare hele ord" },
        LocalizedText{ TXT_FIND_WHAT, L"&Søk etter:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blå tittellinje i det aktive vinduet" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakt Filutforsker i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Hurtigmenyer som i Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisensteksten er ikke tilgjengelig." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Åpne i standardnettleseren" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopier &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopier &informasjon" },
        LocalizedText{ TXT_DESCRIPTION, L"Tilpass Windows med Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Firkantede vindushjørner" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-tittellinjer" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skjul filer og mapper som begynner med punktum" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt oppgavelinje" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Bruk volumkontrollen fra Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Opprinnelige vindushjørner" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operasjonen kunne ikke fullføres." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Filutforsker ble avsluttet uventet flere ganger. Pilox har satt tilpasningene av oppgavelinjen "
            L"og hurtigmenyene på pause. Prøv igjen?"
        },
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
            L"bytter til forrige fane.\r\n\r\nVINDUER\r\nAlt+Tab i Windows 10-stil\r\nTrykk Alt+Tab for å "
            L"bytte mellom vinduer med forhåndsvisning. Deaktivering gjenoppretter den tidligere "
            L"vindusbytteren. Krever Windows 11 x64.\r\n\r\nBlå tittellinje i det aktive vinduet\r\n"
            L"Fremhever det aktive vinduet med blått når det bruker systemets tittellinje.\r\n\r\nFirkantede "
            L"vindushjørner\r\nEndrer avrundede vindushjørner til firkantede. Krever Windows 11.\r\n\r\n"
            L"Vindusutseende\r\nSystemstandard gjenoppretter systemrammen. De andre valgene endrer "
            L"tittellinjer og rammer i vinduer som støttes. Mappevinduer i Filutforsker og konsollvinduer "
            L"beholder det vanlige utseendet.\r\n\r\n"
            L"OPPGAVELINJE\r\nKompakt oppgavelinje\r\nGjør oppgavelinjen i Windows 11 mer kompakt. "
            L"Deaktivering eller avslutning gjenoppretter det opprinnelige oppsettet. Krever Windows 11 x64."
            L"\r\n\r\nDen kompakte oppgavelinjen aktiverer små knapper og skjuler Søk og Widgeter. Hvis "
            L"Windows tillater policyen for widgeter, er bryteren for widgeter utilgjengelig mens den "
            L"kompakte oppgavelinjen er aktiv. Ellers skjuler Pilox widgetene direkte på oppgavelinjen. "
            L"Deaktivering gjenoppretter det opprinnelige oppsettet og den tidligere tilgjengeligheten av "
            L"widgeter.\r\n\r\nHvis Filutforsker avsluttes uventet flere ganger, setter Pilox tilpasningene "
            L"av oppgavelinjen og hurtigmenyene på pause. Klikk på varselet for å prøve igjen. De andre "
            L"funksjonene virker fortsatt.\r\n\r\nPilox kan trenge en Internettforbindelse første gang du "
            L"bruker den kompakte oppgavelinjen eller den kompakte Start-menyen.\r\n\r\nAnimer pilen for "
            L"skjulte ikoner\r\nDeaktivering holder pilen for skjulte ikoner i ro.\r\n\r\nMikrofonikon i "
            L"Windows 10-stil\r\nViser et ikon i Windows 10-stil når mikrofonen er i bruk. Alternativet er "
            L"slått på som standard.\r\n\r\nBruk volumkontrollen fra Windows 7\r\nAvkrysset: den opprinnelige"
            L" volumkontrollen fra Windows 7. Ikke avkrysset: kontrollen fra Windows 10. Krever den kompakte "
            L"oppgavelinjen.\r\n\r\nSTART-MENY\r\nKompakt Start-meny\r\nViser en Start-meny med fliser i "
            L"Windows 10-stil. Den fungerer med begge oppsett for oppgavelinjen. Deaktivering eller "
            L"avslutning gjenoppretter forrige modus. Krever Windows 11 x64.\r\n\r\nDeaktiver jevn rulling"
            L"\r\nMusehjulet ruller menyen trinnvis uten animasjon.\r\n\r\nVis alltid rullefelt\r\nNødvendige"
            L" rullefelt i kompakt Start forblir synlige uten at pekeren holdes over dem. Slå av for å følge "
            L"Windows-innstillingen.\r\n\r\nTilby alltid å åpne filplasseringen\r\nLegger kommandoen til i "
            L"hurtigmenyen til appen når Pilox finner filen eller mappen.\r\n\r\nInnstillinger-ikon\r\nViser "
            L"den opprinnelige Innstillinger-knappen i venstre kolonne i kompakt Start. Den åpner de samme "
            L"Windows-innstillingene som Win+I.\r\n\r\nFILUTFORSKER\r\nHurtigmenyer som i Windows 10\r\n"
            L"Bruker hurtigmenyer i Windows 10-stil for filer og mapper. Krever Windows 11 x64.\r\n\r\nSkjul "
            L"filer og mapper som begynner med punktum\r\nSkjuler elementer i Filutforsker som har navn som "
            L"begynner med punktum, for eksempel .git. Oppdater mappen etter at du har endret innstillingen. "
            L"Slå på visning av skjulte elementer for å se dem.\r\n\r\nKompakt Filutforsker i Windows "
            L"10-stil\r\nNye vinduer har minimert bånd og mindre avstand mellom elementene. Åpne eksisterende"
            L" vinduer på nytt for å se endringen.\r\n\r\nSkjul tittel og ikon i Filutforsker\r\nSkjuler "
            L"tittel og ikon i tittellinjene til Filutforskers mappevinduer.\r\n\r\nMICROSOFT "
            L"EDGE\r\nDisse valgene er på som standard. Pilox opprettholder de valgte nettleserinnstillingene"
            L" mens programmet kjører.\r\n\r\nNettinnhold uten avrundede hjørner og marger\r\nFjerner "
            L"avrundede hjørner og den indre rammen på nettsider og justerer faner og adresselinjen. "
            L"Grafikkrevende nettapper kan kjøre langsommere med dette valget.\r\n\r\nSkjul distraksjoner og "
            L"bruk en tom startside\r\nLøsner Favoritter-knappen fra verktøylinjen og holder den skjult mens "
            L"dette alternativet er aktivert. Stjernen i adresselinjen er fortsatt tilgjengelig.\r\n\r\n"
            L"Bruker tomme startsider og nye faner. Skjuler Copilot, Rewards, handleforslag og "
            L"forhåndsvisning av faner og undertrykker reklamevarsler og automatisk import fra andre "
            L"nettlesere. Kjøring i bakgrunnen deaktiveres også.\r\n\r\nBehold vinduet åpent når den siste "
            L"fanen lukkes\r\nNår den siste nettsidefanen lukkes, forblir et vanlig vindu åpent med en ny "
            L"fane. Krever Edge 159 eller nyere. Gjelder ikke InPrivate eller gjestevinduer. Når tomme nye "
            L"faner er aktivert, forblir vinduet også åpent når erstatningsfanen lukkes.\r\n\r\nLukk alle "
            L"Edge-vinduer og åpne nettleseren på nytt etter endringer. Hvis du slår av et valg eller "
            L"avslutter Pilox, gjenopprettes de lagrede nettleserpolicyene og snarveiene.\r\n\r\nGENERELT\r\n"
            L"Programspråk\r\nVelg språk i innstillingene. Språket endres når du tar innstillingene i bruk, "
            L"og valget lagres for senere oppstarter. Første gang brukes språket i Windows-grensesnittet "
            L"eller amerikansk engelsk.\r\n\r\nLagre innstillinger i XML\r\nNår dette valget er aktivert, "
            L"lagres innstillinger og vindusplasseringer i %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\n"
            L"Start med Windows\r\nStarter Pilox automatisk når du logger på Windows. Aktiver automatisk "
            L"oppstart på nytt hvis du flytter programmet til en annen mappe.\r\n\r\nAdvar om ulagrede "
            L"endringer\r\nNår innstillinger lukkes med ulagrede endringer, blir du spurt om å lagre dem.\r\n"
            L"\r\nImporter XML… / Eksporter XML…\r\nEksport lagrer og tar først i bruk gjeldende valg, og "
            L"lagrer deretter en kopi i den valgte XML-filen. Import erstatter de lagrede valgene med "
            L"innstillinger fra en XML-fil og tar dem i bruk med en gang.\r\n\r\nHJELP\r\nTrykk F1 i "
            L"Innstillinger for å åpne hjelpen.\r\n\r\nI Hjelp og Om åpner Ctrl+F søk, F3 og Skift+F3 finner "
            L"neste og forrige treff, og Ctrl+P åpner utskrift. Pilox fortsetter å kjøre når du lukker disse "
            L"vinduene.\r\n\r\nSøker i teksten i det gjeldende Hjelp- eller Om-vinduet. Du kan skille mellom "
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importera XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Sök &bakåt" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"R&adslut" },
        LocalizedText{ TXT_FIND_FAILED, L"Sökningen misslyckades." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Matcha gemener och versaler" },
        LocalizedText{ TXT_FIND_NEXT, L"Sök &nästa" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Texten hittades inte." },
        LocalizedText{ TXT_FIND_REGEX, L"Reguljärt &uttryck" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Reguljärt uttryck: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Radbörjan" },
        LocalizedText{ TXT_FIND_TITLE, L"Sök — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Endast hela ord" },
        LocalizedText{ TXT_FIND_WHAT, L"&Sök efter:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blå namnlist i det aktiva fönstret" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakt Utforskare i Windows 10-stil" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Snabbmenyer som i Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Dölj Utforskarens titel och ikon" },
        LocalizedText{ TXT_COMPACT_START, L"Kompakt Start-meny" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Inaktivera mjuk rullning" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Visa alltid rullningslister" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Ikonen Inställningar" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Visa alltid alternativet Öppna filsökväg" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licenstexten är inte tillgänglig." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Öppna i standardwebbläsaren" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiera &URL" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiera &information" },
        LocalizedText{ TXT_DESCRIPTION, L"Anpassa Windows med Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Fyrkantiga fönsterhörn" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic-namnlister" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Dölj filer och mappar som börjar med en punkt" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt aktivitetsfält" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Använd volymkontrollen från Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Ursprungliga fönsterhörn" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Åtgärden kunde inte slutföras." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Utforskaren avslutades oväntat flera gånger. Pilox har pausat anpassningarna av "
            L"aktivitetsfältet och snabbmenyerna. Försök igen?"
        },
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
            L"Ctrl+Skift+Tab växlar till föregående flik.\r\n\r\nFÖNSTER\r\nAlt+Tab i Windows 10-stil\r\n"
            L"Tryck på Alt+Tab för att växla mellan fönster med förhandsvisningar. Inaktivering återställer "
            L"den tidigare fönsterväxlaren. Kräver Windows 11 x64.\r\n\r\nBlå namnlist i det aktiva "
            L"fönstret\r\nMarkerar det aktiva fönstret med blått när det använder systemets namnlist.\r\n\r\n"
            L"Fyrkantiga fönsterhörn\r\nÄndrar rundade fönsterhörn till fyrkantiga. Kräver Windows 11.\r\n"
            L"\r\nFönsterutseende\r\nSystemstandard återställer systemramen. De övriga alternativen ändrar "
            L"namnlister och ramar i fönster som stöds. Mappfönster i Utforskaren och konsolfönster behåller "
            L"sitt vanliga utseende.\r\n\r\nAKTIVITETSFÄLT\r\nKompakt aktivitetsfält\r\nGör aktivitetsfältet "
            L"i Windows 11 mer kompakt. Inaktivering eller avslut återställer den ursprungliga layouten. "
            L"Kräver Windows 11 x64.\r\n\r\nDet kompakta aktivitetsfältet aktiverar små knappar och döljer "
            L"Sök och Widgetar. Om Windows tillåter principen för widgetar är deras reglage otillgängligt "
            L"medan det kompakta aktivitetsfältet används. I annat fall döljer Pilox widgetarna direkt i "
            L"aktivitetsfältet. Inaktivering återställer den ursprungliga layouten och widgetarnas tidigare "
            L"tillgänglighet.\r\n\r\nOm Utforskaren avslutas oväntat flera gånger pausar Pilox anpassningarna"
            L" av aktivitetsfältet och snabbmenyerna. Klicka på aviseringen för att försöka igen. Övriga "
            L"funktioner fortsätter att fungera.\r\n\r\nPilox kan behöva en Internetanslutning första gången "
            L"du använder det kompakta aktivitetsfältet eller den kompakta Start-menyn.\r\n\r\nAnimera pilen "
            L"för dolda ikoner\r\nOm alternativet stängs av förblir pilen för dolda ikoner stilla.\r\n\r\n"
            L"Mikrofonikon i Windows 10-stil\r\nVisar en ikon i Windows 10-stil när mikrofonen används. "
            L"Alternativet är aktiverat som standard.\r\n\r\nAnvänd volymkontrollen från Windows 7\r\n"
            L"Markerat: den ursprungliga volymkontrollen i Windows 7. Avmarkerat: kontrollen i Windows 10. "
            L"Kräver det kompakta aktivitetsfältet.\r\n\r\nSTART-MENYN\r\nKompakt Start-meny\r\nVisar en "
            L"Start-meny med paneler i Windows 10-stil. Den fungerar med båda layouterna för "
            L"aktivitetsfältet. Avaktivering eller avslutning återställer föregående läge. Kräver Windows 11 "
            L"x64.\r\n\r\nInaktivera mjuk rullning\r\nMushjulet rullar menyn stegvis utan animering.\r\n\r\n"
            L"Visa alltid rullningslister\r\nI kompakt Start förblir nödvändiga rullningslister synliga utan "
            L"att muspekaren hålls över dem. Stäng av för att följa Windows-inställningen.\r\n\r\nVisa alltid"
            L" alternativet Öppna filsökväg\r\nLägger till kommandot i appens snabbmeny när Pilox kan hitta "
            L"filen eller mappen.\r\n\r\nIkonen Inställningar\r\nVisar den ursprungliga knappen Inställningar"
            L" i vänsterspalten i kompakt Start. Den öppnar samma Windows-inställningar som Win+I.\r\n\r\n"
            L"UTFORSKAREN\r\nSnabbmenyer som i Windows 10\r\nAnvänder snabbmenyer i Windows 10-stil för filer"
            L" och mappar. Kräver Windows 11 x64.\r\n\r\nDölj filer och mappar som börjar med en punkt\r\n"
            L"Döljer objekt i Utforskaren vars namn börjar med en punkt, till exempel .git. Uppdatera mappen "
            L"när du har ändrat inställningen. Aktivera visning av dolda objekt för att se dem.\r\n\r\n"
            L"Kompakt Utforskare i Windows 10-stil\r\nNya fönster har minimerat menyfliksområde och mindre "
            L"avstånd mellan objekten. Öppna befintliga fönster igen för att se ändringen.\r\n\r\nDölj "
            L"Utforskarens titel och ikon\r\nDöljer titel och ikon i namnlisterna på Utforskarens "
            L"mappfönster.\r\n\r\nMICROSOFT EDGE\r\nDe här alternativen är aktiverade som standard. Pilox "
            L"upprätthåller de valda webbläsarinställningarna medan programmet körs.\r\n\r\nWebbinnehåll utan"
            L" rundade hörn och marginaler\r\nTar bort rundade hörn och den inre ramen på webbsidor och "
            L"justerar flikar och adressfältet. Grafikintensiva webbappar kan köras långsammare med det här "
            L"alternativet.\r\n\r\nDölj distraktioner och använd en tom startsida\r\nLossar knappen Favoriter"
            L" från verktygsfältet och håller den dold medan det här alternativet är aktiverat. Stjärnan i "
            L"adressfältet är fortfarande tillgänglig.\r\n\r\nAnvänder tomma startsidor och nya flikar. "
            L"Döljer Copilot, Rewards, shoppingförslag och förhandsvisningar av flikar och förhindrar "
            L"reklammeddelanden och automatisk import från andra webbläsare. Även körning i bakgrunden "
            L"inaktiveras.\r\n\r\nBehåll fönstret öppet när den sista fliken stängs\r\nNär den sista "
            L"webbsidesfliken stängs förblir ett vanligt fönster öppet med en ny flik. Kräver Edge 159 eller "
            L"senare. Gäller inte InPrivate eller gästfönster. Med tomma nya flikar aktiverade förblir "
            L"fönstret även öppet när ersättningsfliken stängs.\r\n\r\nStäng alla Edge-fönster och öppna "
            L"webbläsaren igen efter ändringar. Om du stänger av ett alternativ eller avslutar Pilox "
            L"återställs de sparade webbläsarprinciperna och genvägarna.\r\n\r\nALLMÄNT\r\nProgramspråk\r\n"
            L"Välj språk i inställningarna. Språket ändras när du verkställer inställningarna och valet "
            L"sparas till kommande starter. Första gången används Windows-gränssnittets språk eller "
            L"amerikansk engelska.\r\n\r\nSpara inställningar i XML\r\nNär alternativet är aktiverat sparas "
            L"inställningar och fönsterpositioner i %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nStarta "
            L"med Windows\r\nStartar Pilox automatiskt när du loggar in i Windows. Aktivera automatisk start "
            L"igen om du flyttar programmet till en annan mapp.\r\n\r\nVarna för osparade ändringar\r\nNär "
            L"inställningarna stängs med osparade ändringar visas en fråga om de ska sparas.\r\n\r\nImportera"
            L" XML… / Exportera XML…\r\nExport sparar och verkställer först de aktuella valen och sparar "
            L"sedan en kopia i den valda XML-filen. Import ersätter de sparade valen med inställningar från "
            L"en XML-fil och verkställer dem direkt.\r\n\r\nHJÄLP\r\nTryck på F1 i Inställningar för att "
            L"öppna hjälpen.\r\n\r\nI Hjälp och Om öppnar Ctrl+F sökning, F3 och Skift+F3 hittar nästa och "
            L"föregående träff och Ctrl+P öppnar utskrift. Pilox fortsätter att köras när du stänger dessa "
            L"fönster.\r\n\r\nSöker i texten i det aktuella Hjälp- eller Om-fönstret. Du kan skilja mellan "
            L"stora och små bokstäver, söka efter hela ord, begränsa träffar till början eller slutet av en "
            L"rad, använda reguljära uttryck och söka bakåt.\r\n\r\nKOMPATIBILITET\r\nPilox är avsett för "
            L"Windows 8, Windows Server 2012 och senare. Vissa funktioner kräver Windows 11 x64. Alternativ "
            L"som inte gäller för systemet är nedtonade och otillgängliga."
        },
    }),
    DefineLanguage(LANG_TR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox zaten bildirim alanında çalışıyor." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Bu program, bilgisayarınızda çalışan Windows sürümünü desteklemiyor."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Gerekli dosyalar indiriliyor…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic başlık çubukları" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Temasız başlık çubukları" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic başlık çubukları" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard başlık çubukları" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"XML &içe aktar…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Geriye doğru ara" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Satı&r sonu" },
        LocalizedText{ TXT_FIND_FAILED, L"Arama başarısız oldu." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Büyük/küçük harfe duyarlı" },
        LocalizedText{ TXT_FIND_NEXT, L"&Sonrakini bul" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Metin bulunamadı." },
        LocalizedText{ TXT_FIND_REGEX, L"&Düzenli ifade" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Düzenli ifade: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Sa&tır başı" },
        LocalizedText{ TXT_FIND_TITLE, L"Bul — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Yalnızca tam sözcükler" },
        LocalizedText{ TXT_FIND_WHAT, L"&Aranan:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Etkin pencerede mavi başlık çubuğu" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Windows 10 tarzı kompakt Dosya Gezgini" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 tarzında bağlam menüleri" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Lisans metni kullanılamıyor." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"Varsayılan tarayıcıda &aç" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&URL'yi kopyala" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Bilgileri kopyala" },
        LocalizedText{ TXT_DESCRIPTION, L"Win32 ile Windows’u özelleştirme." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kare pencere köşeleri" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic başlık çubukları" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Noktayla başlayan dosya ve klasörleri gizle" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakt görev çubuğu" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Windows 7 ses düzeyi denetimini kullan" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Özgün pencere köşeleri" },
        LocalizedText{ TXT_OPERATION_FAILED, L"İşlem tamamlanamadı." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Dosya Gezgini birkaç kez beklenmedik şekilde kapandı. Pilox görev çubuğu ve bağlam menüsü "
            L"özelleştirmelerini duraklattı. Yeniden denensin mi?"
        },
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
            L"geçer.\r\n\r\nPENCERELER\r\nWindows 10 tarzında Alt+Tab\r\nPencereler arasında önizlemelerle "
            L"geçiş yapmak için Alt+Tab’a basın. Kapatıldığında önceki değiştirici geri yüklenir. Windows 11 "
            L"x64 gerektirir.\r\n\r\nEtkin pencerede mavi başlık çubuğu\r\nSistem başlık çubuğunu kullanan "
            L"etkin pencereyi mavi renkle vurgular.\r\n\r\nKare pencere köşeleri\r\nYuvarlatılmış pencere "
            L"köşelerini keskin köşelere dönüştürür. Windows 11 gerektirir.\r\n\r\nPencere görünümü\r\n"
            L"Sistem, sistem çerçevesini geri yükler. Diğer seçenekler desteklenen pencerelerin başlık "
            L"çubuklarını ve çerçevelerini değiştirir. Dosya Gezgini klasör pencereleri ve konsol pencereleri"
            L" normal görünümlerini korur.\r\n\r\nGÖREV ÇUBUĞU\r\nKompakt görev çubuğu\r\nWindows 11 görev "
            L"çubuğunu daha kompakt hâle getirir. Kapatma veya çıkış özgün düzeni geri yükler. Windows 11 x64"
            L" gerektirir.\r\n\r\nKompakt görev çubuğu küçük düğmeleri etkinleştirir, Arama ve Pencere "
            L"Öğelerini gizler. Windows, Pencere Öğeleri ilkesine izin veriyorsa kompakt görev çubuğu "
            L"çalışırken ilgili anahtar kullanılamaz. Aksi durumda Pilox, Pencere Öğelerini doğrudan görev "
            L"çubuğunda gizler. Devre dışı bırakılması özgün görev çubuğu düzenini ve Pencere Öğelerinin "
            L"önceki kullanılabilirliğini geri yükler.\r\n\r\nDosya Gezgini art arda beklenmedik şekilde "
            L"kapanırsa Pilox görev çubuğu ve bağlam menüsü özelleştirmelerini duraklatır. Yeniden denemek "
            L"için bildirime tıklayın. Diğer özellikler çalışmaya devam eder.\r\n\r\nKompakt görev çubuğunu "
            L"veya kompakt Başlat menüsünü ilk kez kullandığınızda Pilox bir İnternet bağlantısına ihtiyaç "
            L"duyabilir.\r\n\r\nGizli simgeler okunu canlandır\r\nKapatıldığında gizli simgeler oku sabit "
            L"kalır.\r\n\r\nWindows 10 tarzı mikrofon simgesi\r\nMikrofon kullanıldığında Windows 10 tarzı "
            L"bir simge gösterir. Bu seçenek varsayılan olarak açıktır.\r\n\r\nWindows 7 ses düzeyi "
            L"denetimini kullan\r\nİşaretli: özgün Windows 7 ses denetimi. İşaretsiz: Windows 10 denetimi. "
            L"Kompakt görev çubuğu gerektirir.\r\n\r\nBAŞLAT MENÜSÜ\r\nKompakt Başlat menüsü\r\nKutucuklu, "
            L"Windows 10 tarzı bir Başlat menüsü gösterir. Her iki görev çubuğu düzeniyle de çalışır. Devre "
            L"dışı bırakmak veya çıkmak önceki modu geri yükler. Windows 11 x64 gerektirir.\r\n\r\nYumuşak "
            L"kaydırmayı devre dışı bırak\r\nFare tekerleği menüyü animasyonsuz olarak adım adım kaydırır."
            L"\r\n\r\nKaydırma çubuklarını her zaman göster\r\nKompakt Başlat’ta gerekli kaydırma çubukları, "
            L"imleç üzerine getirilmeden görünür kalır. Windows ayarını izlemek için kapatın.\r\n\r\nDosya "
            L"konumunu açmayı her zaman sun\r\nPilox uygulamanın dosyasını veya klasörünü bulabildiğinde "
            L"komutu sağ tıklama menüsüne ekler.\r\n\r\nAyarlar simgesi\r\nKompakt Başlat’ın sol sütununda "
            L"özgün Ayarlar düğmesini gösterir. Win+I ile aynı Windows Ayarlarını açar.\r\n\r\nDOSYA GEZGİNİ"
            L"\r\nWindows 10 tarzında bağlam menüleri\r\nDosya ve klasörler için Windows 10 tarzı bağlam "
            L"menülerini kullanır. Windows 11 x64 gerektirir.\r\n\r\nNoktayla başlayan dosya ve klasörleri "
            L"gizle\r\nDosya Gezgini’nde adı noktayla başlayan öğeleri gizler, örneğin .git. Ayarı "
            L"değiştirdikten sonra klasörü yenileyin. Bu öğeleri görmek için gizli öğeleri göstermeyi "
            L"etkinleştirin.\r\n\r\nWindows 10 tarzı kompakt Dosya Gezgini\r\nYeni pencerelerde şerit "
            L"daraltılır ve öğeler arasındaki boşluk azalır. Değişikliği görmek için açık pencereleri "
            L"yeniden açın.\r\n\r\nDosya Gezgini başlığını ve simgesini gizle\r\nDosya Gezgini klasör "
            L"pencerelerinin başlık çubuklarındaki başlığı ve simgeyi gizler.\r\n\r\nMICROSOFT EDGE\r\nBu "
            L"seçenekler varsayılan olarak açıktır. Pilox çalışırken seçilen tarayıcı ayarlarını korur.\r\n"
            L"\r\nWeb içeriğinde yuvarlatılmış köşeleri ve kenar boşluklarını kaldır\r\nWeb sayfalarının "
            L"yuvarlatılmış köşelerini ve iç çerçevesini kaldırır, sekmeleri ve adres çubuğunu düzenler. "
            L"Yoğun grafik kullanan web uygulamaları bu seçenekle daha yavaş çalışabilir.\r\n\r\nDikkat "
            L"dağıtan özellikleri gizle ve boş giriş sayfası kullan\r\nSık Kullanılanlar düğmesini araç "
            L"çubuğundan kaldırır ve bu seçenek etkinken gizli tutar. Adres çubuğundaki yıldız kullanılabilir"
            L" durumda kalır.\r\n\r\nBoş başlangıç sayfaları ve yeni sekmeler kullanır. Copilot, Rewards, "
            L"alışveriş önerileri ve sekme önizlemelerini gizler; tanıtım istemlerini ve diğer tarayıcılardan"
            L" otomatik içe aktarmayı engeller. Arka planda çalışmayı da devre dışı bırakır.\r\n\r\nSon sekme"
            L" kapatıldığında pencereyi açık tut\r\nSon web sayfası sekmesi kapatıldığında normal pencere "
            L"yeni bir sekmeyle açık kalır. Edge 159 veya sonrası gerekir. InPrivate veya konuk pencereleri "
            L"için geçerli değildir. Boş yeni sekmeler etkinse yerine açılan sekme kapatıldığında da pencere "
            L"açık kalır.\r\n\r\nBu seçenekleri değiştirdikten sonra tüm Edge pencerelerini kapatıp "
            L"tarayıcıyı yeniden açın. Bir seçeneği kapatmak veya Pilox'tan çıkmak, kaydedilen tarayıcı "
            L"ilkelerini ve kısayollarını geri yükler.\r\n\r\nGENEL\r\nUygulama dili\r\nDili ayarlardan "
            L"seçin. Değişiklik, ayarları uyguladığınızda hemen geçerli olur ve sonraki açılışlar için "
            L"kaydedilir. Başlangıçta Windows arayüzünün dili, desteklenmiyorsa ABD İngilizcesi kullanılır."
            L"\r\n\r\nAyarları XML biçiminde kaydet\r\nBu seçenek etkinleştirildiğinde ayarlar ve pencere "
            L"konumları %AppData%\\FortSoft\\Pilox\\settings.xml dosyasına kaydedilir.\r\n\r\nWindows ile "
            L"başlat\r\nWindows oturumu açıldığında Pilox’u otomatik olarak başlatır. Programı başka bir "
            L"klasöre taşıdıktan sonra otomatik başlatmayı yeniden etkinleştirin.\r\n\r\nKaydedilmemiş "
            L"değişiklikler için uyar\r\nKaydedilmemiş değişikliklerle ayarlar kapatılırken değişikliklerin "
            L"kaydedilip kaydedilmeyeceği sorulur.\r\n\r\nXML içe aktar… / XML dışa aktar…\r\nDışa aktarma "
            L"önce geçerli seçimleri kaydedip uygular, ardından seçilen XML dosyasına bir kopyasını kaydeder."
            L" İçe aktarma, kaydedilmiş seçimleri XML dosyasındaki ayarlarla değiştirir ve hemen uygular.\r\n"
            L"\r\nYARDIM\r\nYardımı açmak için Ayarlar’da F1’e basın.\r\n\r\nYardım ve Hakkında "
            L"pencerelerinde Ctrl+F aramayı açar, F3 ve Shift+F3 sonraki ve önceki eşleşmeyi bulur, Ctrl+P "
            L"yazdırmayı açar. Bu pencereleri kapatmak Pilox’u kapatmaz.\r\n\r\nGeçerli Yardım veya Hakkında "
            L"penceresindeki metni arar. Büyük/küçük harfe duyarlı arama, tam sözcük arama, satır başı veya "
            L"sonuyla sınırlama, düzenli ifade kullanımı ve geriye doğru arama seçenekleri vardır.\r\n\r\n"
            L"UYUMLULUK\r\nPilox, Windows 8, Windows Server 2012 ve sonrası için tasarlanmıştır. Bazı "
            L"özellikler Windows 11 x64 gerektirir. Sisteme uygulanamayan seçenekler gri ve devre dışı "
            L"gösterilir."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Impordi XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Ot&si tagasi" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rea &lõpp" },
        LocalizedText{ TXT_FIND_FAILED, L"Otsing nurjus." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Tõstutundlik" },
        LocalizedText{ TXT_FIND_NEXT, L"Otsi &järgmine" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksti ei leitud." },
        LocalizedText{ TXT_FIND_REGEX, L"R&egulaaravaldis" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulaaravaldis: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Rea algus" },
        LocalizedText{ TXT_FIND_TITLE, L"Otsi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Ainult terved sõnad" },
        LocalizedText{ TXT_FIND_WHAT, L"&Otsitav tekst:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Aktiivse akna sinine tiitliriba" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Windows 10 stiilis kompaktne File Explorer" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 stiilis kontekstimenüüd" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Peida failihalduri pealkiri ja ikoon" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Litsentsi tekst pole saadaval." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Ava vaikebrauseris" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Kopeeri aadress" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopeeri &teave" },
        LocalizedText{ TXT_DESCRIPTION, L"Windowsi kohandamine Win32-rakendusega." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kandilised aknanurgad" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basicu tiitliribad" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Peida punktiga algavad failid ja kaustad" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktne tegumiriba" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Kasuta Windows 7 helitugevuse regulaatorit" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Algsed aknanurgad" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Toimingut ei õnnestunud lõpule viia." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Failihaldur sulgus mitu korda ootamatult. Pilox peatas tegumiriba ja kontekstimenüüde "
            L"kohandamise. Kas proovida uuesti?"
        },
        LocalizedText{ TXT_EXIT, L"Välju" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Eesti" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"et-EE" },
        LocalizedText{ TXT_HELP_TEXT,
            L"KASUTAMINE\r\nPilox töötab teavitusalal. Menüü avamiseks paremklõpsake selle ikoonil.\r\n\r\n"
            L"Sätted · Spikker · Teave · Välju\r\n\r\nSÄTTED\r\nSalvesta\r\nSalvestab ja rakendab sätted ning"
            L" sulgeb akna.\r\n\r\nLoobu\r\nSulgeb sätted. Kui küsitakse kinnitust, saate valida, kas "
            L"muudatused salvestada.\r\n\r\nRakenda\r\nSalvestab ja rakendab sätted ning jätab akna avatuks."
            L"\r\n\r\nHiireratas üleulatuvate vahekaardipäiste kohal kerib päiseid valitud vahekaarti "
            L"muutmata. Ctrl+Tab viib järgmisele vahelehele; Ctrl+Shift+Tab viib eelmisele vahelehele.\r\n"
            L"\r\nAKNAD\r\nAlt+Tab Windows 10 stiilis\r\nVajutage Alt+Tab, et akende vahel liikudes näha "
            L"nende eelvaateid. Väljalülitamine taastab eelmise aknavahetaja. Vajalik on Windows 11 x64.\r\n"
            L"\r\nAktiivse akna sinine tiitliriba\r\nTõstab aktiivse akna sinisega esile, kui see kasutab "
            L"süsteemi tiitliriba.\r\n\r\nKandilised aknanurgad\r\nMuudab ümarad aknanurgad kandiliseks. "
            L"Vajalik on Windows 11.\r\n\r\nAkende kujundus\r\nSüsteemne taastab süsteemi aknaraami. Muud "
            L"valikud muudavad toetatud akende tiitliribasid ja raame. Failihalduri kaustaaknad ja "
            L"konsooliaknad säilitavad tavapärase välimuse.\r\n\r\nTEGUMIRIBA\r\nKompaktne tegumiriba\r\n"
            L"Muudab Windows 11 tegumiriba kompaktsemaks. Keelamine või väljumine taastab algse paigutuse. "
            L"Vajalik on Windows 11 x64.\r\n\r\nKompaktne tegumiriba lülitab sisse väikesed nupud ning peidab"
            L" otsingu ja vidinad. Kui Windows lubab vidinate poliitikat, ei saa nende lülitit kompaktse "
            L"tegumiriba töötamise ajal kasutada. Muul juhul peidab Pilox vidinad otse tegumiribal. "
            L"Väljalülitamine taastab tegumiriba algse paigutuse ja vidinate varasema saadavuse.\r\n\r\nKui "
            L"failihaldur sulgub mitu korda ootamatult, peatab Pilox tegumiriba ja kontekstimenüüde "
            L"kohandamise. Uuesti proovimiseks klõpsake teatisel. Muud funktsioonid töötavad edasi.\r\n\r\n"
            L"Pilox võib kompaktse tegumiriba või kompaktse menüü Start esmakordsel kasutamisel vajada "
            L"Interneti-ühendust.\r\n\r\nAnimeeri peidetud ikoonide noolt\r\nKeelamisel jääb peidetud "
            L"ikoonide nool liikumatuks.\r\n\r\nWindows 10 stiilis mikrofoniikoon\r\nKuvab Windows 10 stiilis"
            L" ikooni, kui mikrofon on kasutusel. Valik on vaikimisi sisse lülitatud.\r\n\r\nKasuta Windows 7"
            L" helitugevuse regulaatorit\r\nMärgitud: Windows 7 algne helitugevuse juhtimine. Märkimata: "
            L"Windows 10 juhtimine. Vajab kompaktset tegumiriba.\r\n\r\n"
            L"MENÜÜ START\r\nKompaktne Start-menüü\r\nKuvab Windows 10 stiilis paanidega "
            L"Start-menüü. See töötab tegumiriba mõlema paigutusega. Väljalülitamine või väljumine taastab "
            L"eelmise režiimi. Vajalik on Windows 11 x64.\r\n\r\nKeela sujuv kerimine\r\nHiireratas kerib "
            L"menüüd sammhaaval ilma animatsioonita.\r\n\r\nKuva kerimisribad alati\r\nKompaktses "
            L"Start-menüüs jäävad vajalikud kerimisribad nähtavaks ka ilma hiirega osutamata. Lülita välja, "
            L"et järgida Windowsi sätet.\r\n\r\nPaku alati faili asukoha avamist\r\nLisab käsu rakenduse "
            L"kontekstimenüüsse, kui Pilox leiab selle faili või kausta.\r\n\r\nSätete ikoon\r\nKuvab "
            L"kompaktse Start-menüü vasakus veerus algse sätete nupu. See avab samad Windowsi sätted nagu "
            L"Win+I.\r\n\r\nFAILIHALDUR\r\nWindows 10 stiilis kontekstimenüüd\r\nKasutab failide ja kaustade "
            L"jaoks Windows 10 stiilis kontekstimenüüsid. Vajalik on Windows 11 x64.\r\n\r\nPeida punktiga "
            L"algavad failid ja kaustad\r\nPeidab failihalduris üksused, mille nimi algab punktiga, näiteks "
            L".git. Pärast sätte muutmist värskendage kausta. Nende üksuste nägemiseks lülitage sisse "
            L"peidetud üksuste kuvamine.\r\n\r\nWindows 10 stiilis kompaktne File Explorer\r\nUutes akendes "
            L"on lint ahendatud ja üksuste vahed väiksemad. Muudatuse nägemiseks avage olemasolevad aknad "
            L"uuesti.\r\n\r\nPeida failihalduri pealkiri ja ikoon\r\nPeidab failihalduri kaustaakende "
            L"tiitliribal pealkirja ja ikooni.\r\n\r\nMICROSOFT EDGE\r\nNeed valikud on "
            L"vaikimisi sisse lülitatud. Pilox hoiab valitud brauseriseaded kehtivana kogu töötamise ajal."
            L"\r\n\r\nVeebisisu ilma ümarate nurkade ja veeristeta\r\nEemaldab veebilehtede ümarad nurgad ja "
            L"sisemise raami ning muudab vahelehtede ja aadressiriba välimust. Graafikamahukad "
            L"veebirakendused võivad selle valikuga aeglasemalt töötada.\r\n\r\nPeida segavad funktsioonid ja"
            L" kasuta tühja avalehte\r\nEemaldab lemmikute nupu tööriistaribalt ja hoiab selle peidetuna, kui"
            L" see valik on sisse lülitatud. Aadressiriba tärn jääb kättesaadavaks.\r\n\r\nKasutab tühje "
            L"avalehti ja uusi vahelehti. Peidab Copiloti, Rewardsi, ostusoovitused ja vahelehtede eelvaated "
            L"ning tõkestab reklaamteated ja automaatse importimise teistest brauseritest. See keelab ka "
            L"taustal töötamise.\r\n\r\nHoia aken viimase vahelehe sulgemisel avatuna\r\nViimase veebilehe "
            L"vahelehe sulgemisel jääb tavaline aken uue vahelehega avatuks. Vajab Edge’i versiooni 159 või "
            L"uuemat. Ei kehti InPrivate’i ega külalisakende kohta. Kui tühjad uued vahelehed on lubatud, "
            L"jääb aken avatuks ka asendusvahelehe sulgemisel.\r\n\r\nPärast nende valikute muutmist sulgege "
            L"kõik Edge’i aknad ja avage brauser uuesti. Valiku väljalülitamine või Piloxi sulgemine taastab "
            L"salvestatud brauseripoliitikad ja otseteed.\r\n\r\nÜLDINE\r\nRakenduse keel\r\nValige keel "
            L"sätetest. Keel muutub sätete rakendamisel ja valik salvestatakse järgmisteks käivitusteks. "
            L"Algul kasutatakse Windowsi kasutajaliidese keelt või USA inglise keelt.\r\n\r\nSalvesta sätted "
            L"XML-vormingus\r\nKui see valik on sisse lülitatud, salvestatakse sätted ja akende asukohad "
            L"faili %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nKäivita koos Windowsiga\r\nKäivitab "
            L"Piloxi automaatselt Windowsi sisselogimisel. Kui teisaldate programmi teise kausta, lubage "
            L"automaatne käivitamine uuesti.\r\n\r\nHoiata salvestamata muudatuste eest\r\nSalvestamata "
            L"muudatustega sätete sulgemisel küsitakse, kas muudatused salvestada.\r\n\r\nImpordi XML… / "
            L"Ekspordi XML…\r\nEksport salvestab ja rakendab kõigepealt praegused valikud ning salvestab "
            L"seejärel koopia valitud XML-faili. Import asendab salvestatud valikud XML-faili sätetega ja "
            L"rakendab need kohe.\r\n\r\nSPIKKER\r\nSpikri avamiseks vajutage sätetes F1.\r\n\r\nSpikris ja "
            L"teabeaknas avab Ctrl+F otsingu, F3 ja Shift+F3 leiavad järgmise ja eelmise vaste ning Ctrl+P "
            L"avab printimise. Nende akende sulgemine ei sulge Piloxit.\r\n\r\nOtsib teksti praeguses spikri-"
            L" või teabeaknas. Saate eristada suurtähti, otsida terveid sõnu, piirata vasteid rea alguse või "
            L"lõpuga, kasutada regulaaravaldisi ja otsida tagasisuunas.\r\n\r\nÜHILDUVUS\r\nPilox on mõeldud "
            L"Windows 8, Windows Server 2012 ja uuemate jaoks. Mõni funktsioon nõuab Windows 11 x64. "
            L"Süsteemile sobimatud valikud on hallid ja keelatud."
        },
    }),
    DefineLanguage(LANG_GA, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Tá Pilox ag rith sa limistéar fógraí cheana féin." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ní thacaíonn an clár seo leis an leagan de Windows atá ag rith ar do ríomhaire."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Na comhaid riachtanacha á n-íoslódáil…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Barraí teidil Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Barraí teidil gan téama" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Barraí teidil Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Barraí teidil Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Iompórtáil XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Cuardaigh ar &gcúl" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Deireadh líne" },
        LocalizedText{ TXT_FIND_FAILED, L"Theip ar an gcuardach." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Cá&s-íogair" },
        LocalizedText{ TXT_FIND_NEXT, L"Aimsigh an &chéad cheann eile" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Níor aimsíodh an téacs." },
        LocalizedText{ TXT_FIND_REGEX, L"Slonn &rialta" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Slonn rialta: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Tús líne" },
        LocalizedText{ TXT_FIND_TITLE, L"Aimsigh — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Focail iomlána amháin" },
        LocalizedText{ TXT_FIND_WHAT, L"&Aimsigh:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Theip ar shocrú an leathanaigh." },
        LocalizedText{ TXT_REGEX_INVALID, L"Slonn rialta neamhbhailí." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Seicheamh éalaithe neamhbhailí." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Lúibín cearnach ar iarraidh nó gan choinne." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Lúibín ar iarraidh nó gan choinne." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Athrá neamhbhailí." },
        LocalizedText{ TXT_REGEX_RANGE, L"Raon carachtar neamhbhailí." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Tá an slonn róchasta." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Beoigh saighead na ndeilbhíní folaithe" },
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Deilbhín micreafóin i stíl Windows 10" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab i stíl Windows 10" },
        LocalizedText{ TXT_BLUE_TITLE, L"Barra teidil gorm don fhuinneog ghníomhach" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Taiscéalaí Comhad dlúth i stíl Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Roghchláir chomhthéacs i stíl Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Folaigh teideal agus deilbhín an Taiscéalaí" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Níl téacs an cheadúnais ar fáil." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Oscail sa bhrabhsálaí réamhshocraithe" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Cóipeáil an &seoladh" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Cóipeáil an &fhaisnéis" },
        LocalizedText{ TXT_DESCRIPTION, L"Saincheapadh dúchasach Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Cúinní cearnacha fuinneog" },
        LocalizedText{ TXT_BASIC_THEME, L"Barraí teidil Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Folaigh comhaid agus fillteáin a thosaíonn le ponc" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Tascbharra dlúth" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Úsáid rialtán airde fuaime Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Cúinní bunaidh fuinneog" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Níorbh fhéidir an oibríocht a chríochnú." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Dúnadh Taiscéalaí Comhad gan choinne roinnt uaireanta. Chuir Pilox saincheapadh an tascbharra "
            L"agus na roghchlár comhthéacs ar sos. Bain triail eile as?"
        },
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
            L"cheanntásca cluaisíní nach bhfuil spás dóibh gan an cluaisín roghnaithe a athrú. Téann Ctrl+Tab"
            L" go dtí an chéad chluaisín eile; téann Ctrl+Shift+Tab go dtí an cluaisín roimhe.\r\n\r\n"
            L"FUINNEOGA\r\nAlt+Tab i stíl Windows 10\r\nBrúigh Alt+Tab chun aistriú idir fuinneoga le "
            L"réamhamhairc. Athchóirítear an seanmhalartóir nuair a dhíchumasaítear é. Teastaíonn Windows 11 "
            L"x64.\r\n\r\nBarra teidil gorm don fhuinneog ghníomhach\r\nAibhsíonn sé an fhuinneog ghníomhach "
            L"le gorm má úsáideann sí barra teidil an chórais.\r\n\r\nCúinní cearnacha fuinneog\r\nAthraíonn "
            L"sé coirnéil chruinne fuinneog go coirnéil chearnacha. Teastaíonn Windows 11.\r\n\r\nCuma na "
            L"bhfuinneog\r\nAthchóiríonn Réamhshocrú córais fráma an chórais. Athraíonn na roghanna eile "
            L"barraí teidil agus frámaí fuinneog a dtacaítear leo. Coinníonn fuinneoga fillteán an Taiscéalaí"
            L" agus fuinneoga an chonsóil a ngnáthchuma.\r\n\r\nTASCBHARRA\r\nTascbharra dlúth\r\nDéanann sé "
            L"tascbharra Windows 11 níos dlúithe. Athchóirítear an leagan amach bunaidh nuair a "
            L"dhíchumasaítear é nó nuair a scoirtear. Teastaíonn Windows 11 x64.\r\n\r\nCumasaíonn an "
            L"tascbharra dlúth cnaipí beaga agus folaíonn sé Cuardach agus Giuirléidí. Má cheadaíonn Windows "
            L"an polasaí do ghiuirléidí, ní bhíonn a lasc ar fáil fad a bhíonn an tascbharra dlúth ag rith. "
            L"Mura gceadaíonn, folaíonn Pilox na giuirléidí go díreach ar an tascbharra. Má dhíchumasaítear "
            L"é, athchóirítear leagan amach bunaidh an tascbharra agus infhaighteacht na ngiuirléidí mar a "
            L"bhí roimhe.\r\n\r\nMá dhúnann Taiscéalaí Comhad gan choinne arís agus arís eile, cuireann Pilox"
            L" saincheapadh an tascbharra agus na roghchlár comhthéacs ar sos. Cliceáil ar an bhfógra chun "
            L"triail eile a bhaint as. Leanann na gnéithe eile ag obair.\r\n\r\nD’fhéadfadh go mbeadh nasc "
            L"leis an Idirlíon de dhíth ar Pilox an chéad uair a úsáideann tú an tascbharra dlúth nó an "
            L"roghchlár Tosaigh dlúth.\r\n\r\nBeoigh saighead na ndeilbhíní folaithe\r\nFágann díchumasú an "
            L"tsaighead deilbhíní folaithe ina stad.\r\n\r\n"
            L"Deilbhín micreafóin i stíl Windows 10\r\nTaispeánann sé deilbhín i stíl Windows 10 "
            L"nuair a bhíonn an micreafón in úsáid. Bíonn an rogha seo ar siúl de réir réamhshocraithe.\r\n"
            L"\r\nÚsáid rialtán airde fuaime Windows 7\r\nTiceáilte: bunrialtán airde fuaime Windows 7. Gan "
            L"tic: rialtán Windows 10. Teastaíonn an tascbharra dlúth.\r\n\r\nROGHCHLÁR TOSAIGH\r\nRoghchlár "
            L"Tosaigh dlúth\r\nTaispeánann sé roghchlár Tosaigh le tíleanna i stíl Windows 10. Oibríonn sé "
            L"leis an dá leagan amach den tascbharra. Athchóirítear an modh roimhe nuair a dhíchumasaítear é "
            L"nó nuair a scoirtear. Teastaíonn Windows 11 x64.\r\n\r\nDíchumasaigh scrollú mín\r\nScrollaíonn"
            L" roth na luiche an roghchlár céim ar chéim, gan bheochan.\r\n\r\nTaispeáin barraí scrollaithe i"
            L" gcónaí\r\nFanann barraí scrollaithe riachtanacha le feiceáil i Start dlúth gan an pointeoir a "
            L"chur os a gcionn. Díchumasaigh é chun socrú Windows a leanúint.\r\n\r\nTairg suíomh an chomhaid"
            L" a oscailt i gcónaí\r\nCuireann sé an t-ordú le roghchlár deaschliceála an aip más féidir le "
            L"Pilox a comhad nó a fillteán a aimsiú.\r\n\r\nDeilbhín Socruithe\r\nTaispeánann sé an cnaipe "
            L"Socruithe bunaidh sa cholún ar chlé de Start dlúth. Osclaíonn sé na Socruithe Windows céanna le"
            L" Win+I.\r\n\r\nTAISCÉALAÍ\r\nRoghchláir chomhthéacs i stíl Windows 10\r\nÚsáideann sé "
            L"roghchláir chomhthéacs i stíl Windows 10 do chomhaid agus fillteáin. Teastaíonn Windows 11 x64."
            L"\r\n\r\nFolaigh comhaid agus fillteáin a thosaíonn le ponc\r\nFolaíonn sé míreanna sa "
            L"Taiscéalaí a dtosaíonn a n-ainm le ponc, mar shampla .git. Athnuaigh an fillteán tar éis an "
            L"socrú a athrú. Cas air taispeáint na míreanna folaithe chun iad a fheiceáil.\r\n\r\nTaiscéalaí "
            L"Comhad dlúth i stíl Windows 10\r\nBíonn an ribín leacaithe agus níos lú spáis idir míreanna i "
            L"bhfuinneoga nua. Athoscail na fuinneoga atá ar oscailt chun an t-athrú a fheiceáil.\r\n\r\n"
            L"Folaigh teideal agus deilbhín an Taiscéalaí\r\nFolaíonn sé an teideal agus an deilbhín i "
            L"mbarraí teidil fhuinneoga fillteán an Taiscéalaí.\r\n\r\nMICROSOFT EDGE\r\nTá na roghanna seo "
            L"ar siúl de réir réamhshocraithe. Coinníonn Pilox na socruithe roghnaithe brabhsálaí i bhfeidhm "
            L"agus é ag rith.\r\n\r\nÁbhar gréasáin gan coirnéil chruinne ná imeall\r\nBaineann sé cúinní "
            L"cruinnithe agus an fráma istigh de leathanaigh ghréasáin agus athraíonn sé na cluaisíní agus an"
            L" barra seoltaí. D’fhéadfadh aipeanna gréasáin le grafaicí troma a bheith níos moille.\r\n\r\n"
            L"Folaigh seachráin agus úsáid leathanach baile bán\r\nDíphionnálann sé an cnaipe Ceanáin ón "
            L"mbarra uirlisí agus coinníonn sé folaithe é fad a bhíonn an rogha seo cumasaithe. Bíonn an "
            L"réalta sa bharra seoltaí ar fáil i gcónaí.\r\n\r\nÚsáideann sé leathanaigh tosaigh agus "
            L"cluaisíní nua bána. Folaíonn sé Copilot, Rewards, moltaí siopadóireachta agus réamhamhairc "
            L"cluaisíní, agus cuireann sé cosc ar theachtaireachtaí fógraíochta agus ar iompórtáil "
            L"uathoibríoch ó bhrabhsálaithe eile. Díchumasaíonn sé rith sa chúlra freisin.\r\n\r\nCoinnigh an"
            L" fhuinneog ar oscailt tar éis an chluaisín deiridh\r\nMá dhúntar an cluaisín deiridh le "
            L"leathanach gréasáin, fanann gnáthfhuinneog ar oscailt le cluaisín nua. Teastaíonn Edge 159 nó "
            L"níos nuaí. Ní bhaineann sé le InPrivate ná le fuinneoga aoi. Má tá cluaisíní nua folmha "
            L"cumasaithe, fanann an fhuinneog ar oscailt freisin nuair a dhúntar an cluaisín ionaid.\r\n\r\n"
            L"Tar éis na roghanna seo a athrú, dún gach fuinneog Edge agus oscail an brabhsálaí arís. Má "
            L"mhúchann tú rogha nó má scoireann tú de Pilox, athchóirítear na polasaithe brabhsálaí agus na "
            L"haicearraí a sábháladh.\r\n\r\nGINEARÁLTA\r\nTeanga an fheidhmchláir\r\nRoghnaigh an teanga sna"
            L" socruithe. Athraíonn sí nuair a chuireann tú na socruithe i bhfeidhm agus coinnítear an rogha "
            L"do thosuithe ina dhiaidh sin. Úsáidtear teanga chomhéadan Windows ar dtús, nó Béarla SAM mura "
            L"dtacaítear léi.\r\n\r\nSábháil socruithe in XML\r\nNuair atá an rogha seo cumasaithe, "
            L"sábháiltear na socruithe agus suíomhanna na bhfuinneog in "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nTosaigh le Windows\r\n"
            L"Tosaíonn sé Pilox go huathoibríoch nuair a shíníonn tú isteach i Windows. Má bhogann tú an clár"
            L" go fillteán eile, cumasaigh an tosú uathoibríoch arís.\r\n\r\nTabhair rabhadh faoi athruithe "
            L"gan sábháil\r\nNuair a dhúntar Socruithe le hathruithe gan sábháil, fiafraítear an bhfuil siad "
            L"le sábháil.\r\n\r\nIompórtáil XML… / Easpórtáil XML…\r\nSábhálann easpórtáil na roghanna reatha"
            L" agus cuireann sí i bhfeidhm iad ar dtús, ansin sábhálann sí cóip sa chomhad XML roghnaithe. "
            L"Cuireann iompórtáil socruithe ó chomhad XML in ionad na roghanna sábháilte agus cuireann sí i "
            L"bhfeidhm iad láithreach.\r\n\r\nCABHAIR\r\nBrúigh F1 sna Socruithe chun Cabhair a oscailt.\r\n"
            L"\r\nIn Cabhair agus Maidir leis, osclaíonn Ctrl+F an cuardach, aimsíonn F3 agus Shift+F3 an "
            L"chéad mheaitseáil eile agus an mheaitseáil roimhe, agus osclaíonn Ctrl+P priontáil. Leanann "
            L"Pilox ag rith nuair a dhúntar na fuinneoga seo.\r\n\r\nCuardaíonn sé téacs san fhuinneog reatha"
            L" Cabhair nó Maidir leis. Is féidir cás litreacha nó focail iomlána a mheaitseáil, torthaí a "
            L"theorannú do thús nó deireadh líne, slonn rialta a úsáid agus cuardach siar.\r\n\r\n"
            L"COMHOIRIÚNACHT\r\nTá Pilox dírithe ar Windows 8, Windows Server 2012 agus leaganacha níos nuaí."
            L" Teastaíonn Windows 11 x64 ó roinnt gnéithe. Bíonn roghanna nach mbaineann leis an gcóras liath"
            L" agus díchumasaithe."
        },
    }),
    DefineLanguage(LANG_LT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox jau veikia pranešimų srityje." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ši programa nepalaiko jūsų kompiuteryje veikiančios Windows versijos."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Atsiunčiami reikalingi failai…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic pavadinimo juostos" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Pavadinimo juostos be temos" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic pavadinimo juostos" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard pavadinimo juostos" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importuoti XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Ieškoti atgal" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Eilutės &pabaiga" },
        LocalizedText{ TXT_FIND_FAILED, L"Paieška nepavyko." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Skirti didžiąsias ir mažąsias raides" },
        LocalizedText{ TXT_FIND_NEXT, L"&Rasti kitą" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekstas nerastas." },
        LocalizedText{ TXT_FIND_REGEX, L"Re&guliarusis reiškinys" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Reguliarusis reiškinys: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Eilutės pradžia" },
        LocalizedText{ TXT_FIND_TITLE, L"Rasti — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Tik pilni žodžiai" },
        LocalizedText{ TXT_FIND_WHAT, L"&Ko ieškoti:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Mėlyna aktyvaus lango pavadinimo juosta" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktiška „Windows 10“ stiliaus naršyklė" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 stiliaus kontekstiniai meniu" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Slėpti failų naršyklės pavadinimą ir piktogramą" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licencijos tekstas nepasiekiamas." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Atidaryti numatytojoje naršyklėje" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Kopijuoti adresą" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopijuoti &informaciją" },
        LocalizedText{ TXT_DESCRIPTION, L"„Windows“ tinkinimas naudojant „Win32“." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Statūs langų kampai" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic pavadinimo juostos" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Slėpti tašku prasidedančius failus ir aplankus" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktiška užduočių juosta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Naudoti „Windows 7“ garsumo valdiklį" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Pradiniai langų kampai" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nepavyko užbaigti operacijos." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Failų naršyklė kelis kartus netikėtai užsidarė. „Pilox“ pristabdė užduočių juostos ir "
            L"kontekstinių meniu tinkinimą. Bandyti dar kartą?"
        },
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
            L"kortelę; Ctrl+Shift+Tab perjungia į ankstesnę kortelę.\r\n\r\nLANGAI\r\nWindows 10 stiliaus "
            L"Alt+Tab\r\nPaspauskite Alt+Tab, kad perjungtumėte langus su peržiūromis. Išjungus atkuriamas "
            L"ankstesnis perjungiklis. Reikia Windows 11 x64.\r\n\r\nMėlyna aktyvaus lango pavadinimo "
            L"juosta\r\nJei naudojama sistemos pavadinimo juosta, aktyvus langas paryškinamas mėlynai.\r\n"
            L"\r\nStatūs langų kampai\r\nPakeičia užapvalintus langų kampus stačiais. Reikia Windows 11.\r\n"
            L"\r\nLangų išvaizda\r\n„Sistemos“ atkuria sistemos rėmelį. Kitos parinktys keičia palaikomų "
            L"langų pavadinimo juostas ir rėmelius. Failų naršyklės aplankų langai ir konsolės langai išlaiko"
            L" įprastą išvaizdą.\r\n\r\nUŽDUOČIŲ JUOSTA\r\nKompaktiška užduočių juosta\r\nPadaro „Windows 11“"
            L" užduočių juostą kompaktiškesnę. Išjungus ar užvėrus atkuriamas pradinis išdėstymas. Reikia "
            L"Windows 11 x64.\r\n\r\nKompaktiška užduočių juosta įjungia mažus mygtukus ir paslepia paiešką "
            L"bei valdiklius. Jei Windows leidžia keisti valdiklių strategiją, jų jungiklis nepasiekiamas, "
            L"kol veikia kompaktiška užduočių juosta. Kitu atveju „Pilox“ paslepia valdiklius tiesiogiai "
            L"užduočių juostoje. Išjungus atkuriamas pradinis juostos išdėstymas ir ankstesnis valdiklių "
            L"pasiekiamumas.\r\n\r\nJei failų naršyklė kelis kartus netikėtai užsidaro, „Pilox“ pristabdo "
            L"užduočių juostos ir kontekstinių meniu tinkinimą. Jei norite bandyti dar kartą, spustelėkite "
            L"pranešimą. Kitos funkcijos veikia toliau.\r\n\r\n"
            L"Pirmą kartą naudojant kompaktišką užduočių juostą arba kompaktišką Pradžios "
            L"meniu, Pilox gali reikėti Interneto ryšio.\r\n\r\nAnimuoti paslėptų piktogramų rodyklę\r\n"
            L"Išjungus paslėptų piktogramų rodyklė lieka nejudanti.\r\n\r\n„Windows 10“ stiliaus mikrofono "
            L"piktograma\r\nKai mikrofonas naudojamas, rodoma „Windows 10“ stiliaus piktograma. Parinktis "
            L"įjungta pagal numatytuosius parametrus.\r\n\r\nNaudoti „Windows 7“ garsumo valdiklį\r\n"
            L"Pažymėta: originalus Windows 7 garsumo valdiklis. Nepažymėta: Windows 10 valdiklis. Reikalinga "
            L"kompaktiška užduočių juosta.\r\n\r\nPRADŽIOS MENIU\r\nKompaktiškas meniu Pradėti\r\nRodo "
            L"„Windows 10“ stiliaus Pradžios meniu su plytelėmis. Jis veikia su abiem užduočių juostos "
            L"išdėstymais. Išjungus arba uždarius atkuriamas ankstesnis režimas. Reikia Windows 11 x64.\r\n"
            L"\r\nIšjungti sklandų slinkimą\r\nPelės ratukas slenka meniu žingsniais, be animacijos.\r\n\r\n"
            L"Visada rodyti slinkties juostas\r\nKompaktiškame pradžios meniu reikalingos slinkties juostos "
            L"matomos neužvedus žymiklio. Išjunkite, kad būtų taikoma Windows nuostata.\r\n\r\nVisada siūlyti"
            L" atverti failo vietą\r\nĮtraukia komandą į programos kontekstinį meniu, jei „Pilox“ randa jos "
            L"failą arba aplanką.\r\n\r\nParametrų piktograma\r\nRodo originalų parametrų mygtuką kompaktiško"
            L" pradžios meniu kairiajame stulpelyje. Jis atveria tuos pačius Windows parametrus kaip Win+I."
            L"\r\n\r\nFAILŲ NARŠYKLĖ\r\nWindows 10 stiliaus kontekstiniai meniu\r\nFailams ir aplankams "
            L"naudoja Windows 10 stiliaus kontekstinius meniu. Reikia Windows 11 x64.\r\n\r\nSlėpti tašku "
            L"prasidedančius failus ir aplankus\r\nFailų naršyklėje paslepia elementus, kurių pavadinimas "
            L"prasideda tašku, pavyzdžiui, .git. Pakeitę nuostatą atnaujinkite aplanko rodinį. Norėdami "
            L"matyti šiuos elementus, įjunkite paslėptų elementų rodymą.\r\n\r\nKompaktiška „Windows 10“ "
            L"stiliaus naršyklė\r\nNaujuose languose juostelė sutraukta, o tarpai tarp elementų mažesni. Kad "
            L"pamatytumėte pakeitimą, iš naujo atverkite esamus langus.\r\n\r\nSlėpti failų naršyklės "
            L"pavadinimą ir piktogramą\r\nPaslepia pavadinimą ir piktogramą Failų naršyklės aplankų langų "
            L"pavadinimų juostose.\r\n\r\nMICROSOFT EDGE\r\nŠios parinktys įjungtos pagal numatytuosius "
            L"nustatymus. Kol Pilox veikia, jis palaiko pasirinktus naršyklės nustatymus.\r\n\r\nŽiniatinklio"
            L" turinys be užapvalintų kampų ir paraščių\r\nPašalina užapvalintus tinklalapių kampus ir vidinį"
            L" rėmelį, pakeičia kortelių ir adreso juostos išvaizdą. Daug grafikos naudojančios žiniatinklio "
            L"programos su šia parinktimi gali veikti lėčiau.\r\n\r\nSlėpti dėmesį blaškančias funkcijas ir "
            L"naudoti tuščią pradžios puslapį\r\nAtsega parankinių mygtuką nuo įrankių juostos ir išlaiko jį "
            L"paslėptą, kol ši parinktis įjungta. Žvaigždutė adreso juostoje lieka pasiekiama.\r\n\r\nNaudoja"
            L" tuščius pradžios puslapius ir naujas korteles. Paslepia Copilot, Rewards, apsipirkimo "
            L"pasiūlymus ir kortelių peržiūras, slopina reklaminius pranešimus ir automatinį importavimą iš "
            L"kitų naršyklių. Taip pat išjungiamas veikimas fone.\r\n\r\nUždarius paskutinę kortelę palikti "
            L"langą atvertą\r\nUždarius paskutinę tinklalapio kortelę įprastas langas lieka atvertas su nauja"
            L" kortele. Reikia Edge 159 ar naujesnės versijos. Netaikoma InPrivate ar svečio langams. Įjungus"
            L" tuščias naujas korteles, langas lieka atvertas ir uždarius pakaitinę kortelę.\r\n\r\nPakeitę "
            L"šias parinktis, uždarykite visus Edge langus ir vėl atidarykite naršyklę. Išjungus parinktį "
            L"arba uždarius Pilox, atkuriamos išsaugotos naršyklės strategijos ir nuorodos.\r\n\r\nBENDROSIOS"
            L"\r\nProgramos kalba\r\nKalbą pasirinkite nuostatose. Pritaikius nuostatas kalba iškart "
            L"pasikeičia, o pasirinkimas išsaugomas kitiems paleidimams. Iš pradžių naudojama Windows sąsajos"
            L" kalba arba JAV anglų kalba.\r\n\r\nĮrašyti parametrus XML formatu\r\nĮjungus šią parinktį, "
            L"parametrai ir langų padėtys įrašomi į %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nPaleisti"
            L" kartu su Windows\r\nAutomatiškai paleidžia „Pilox“ prisijungus prie „Windows“. Perkėlę "
            L"programą į kitą aplanką, vėl įjunkite automatinį paleidimą.\r\n\r\nĮspėti apie neįrašytus "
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
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Windows Classic virsrakstjoslas" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Virsrakstjoslas bez dizaina" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Windows Basic virsrakstjoslas" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Windows Standard virsrakstjoslas" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importēt XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"M&eklēt atpakaļ" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"Rindas &beigas" },
        LocalizedText{ TXT_FIND_FAILED, L"Meklēšana neizdevās." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Reģistrjutīgs" },
        LocalizedText{ TXT_FIND_NEXT, L"&Atrast nākamo" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Teksts nav atrasts." },
        LocalizedText{ TXT_FIND_REGEX, L"Regulārā &izteiksme" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regulārā izteiksme: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Rindas &sākums" },
        LocalizedText{ TXT_FIND_TITLE, L"Atrast — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Tikai veseli vārdi" },
        LocalizedText{ TXT_FIND_WHAT, L"&Meklēt:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Zila aktīvā loga virsrakstjosla" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakts failu pārlūks Windows 10 stilā" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontekstizvēlnes Windows 10 stilā" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Paslēpt failu pārlūka virsrakstu un ikonu" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Licences teksts nav pieejams." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Atvērt noklusējuma pārlūkprogrammā" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Kopēt adresi" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopēt &informāciju" },
        LocalizedText{ TXT_DESCRIPTION, L"Windows pielāgošana ar Win32." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Taisni logu stūri" },
        LocalizedText{ TXT_BASIC_THEME, L"Windows Basic virsrakstjoslas" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Slēpt failus un mapes, kuru nosaukums sākas ar punktu" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompakta uzdevumjosla" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Izmantot Windows 7 skaļuma vadīklu" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Sākotnējie logu stūri" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Darbību neizdevās pabeigt." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Failu pārlūks vairākas reizes negaidīti aizvērās. Pilox apturēja uzdevumjoslas un "
            L"kontekstizvēļņu pielāgošanu. Mēģināt vēlreiz?"
        },
        LocalizedText{ TXT_EXIT, L"Iziet" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Latviešu" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"lv-LV" },
        LocalizedText{ TXT_HELP_TEXT,
            L"LIETOŠANA\r\nPilox darbojas paziņojumu apgabalā. Lai atvērtu izvēlni, ar peles labo pogu "
            L"noklikšķiniet uz tā ikonas.\r\n\r\nIestatījumi · Palīdzība · Par programmu · Iziet\r\n\r\n"
            L"IESTATĪJUMI\r\nSaglabāt\r\nSaglabā un lieto iestatījumus un aizver logu.\r\n\r\nAtcelt\r\n"
            L"Aizver iestatījumus. Ja tiek parādīts jautājums, varat izvēlēties, vai saglabāt izmaiņas.\r\n"
            L"\r\nLietot\r\nSaglabā un lieto iestatījumus un atstāj logu atvērtu.\r\n\r\nPeles ritenītis virs"
            L" cilņu virsrakstiem, kas neietilpst, tos ritina, nemainot atlasīto cilni. Ctrl+Tab pārslēdz uz "
            L"nākamo cilni; Ctrl+Shift+Tab pārslēdz uz iepriekšējo cilni.\r\n\r\nLOGI\r\nAlt+Tab Windows 10 "
            L"stilā\r\nNospiediet Alt+Tab, lai pārslēgtos starp logiem ar priekšskatījumiem. Izslēgšana "
            L"atjauno iepriekšējo pārslēdzēju. Nepieciešama Windows 11 x64.\r\n\r\nZila aktīvā loga "
            L"virsrakstjosla\r\nIezīmē aktīvo logu zilā krāsā, ja tam ir sistēmas virsrakstjosla.\r\n\r\n"
            L"Taisni logu stūri\r\nMaina noapaļotus logu stūrus uz taisniem. Nepieciešama Windows 11.\r\n\r\n"
            L"Logu izskats\r\n„Sistēmas“ atjauno sistēmas rāmi. Pārējās opcijas maina atbalstīto logu "
            L"virsrakstjoslas un rāmjus. Failu pārlūka mapju logi un konsoles logi saglabā ierasto "
            L"izskatu.\r\n\r\nUZDEVUMJOSLA\r\nKompakta uzdevumjosla\r\nPadara Windows 11 uzdevumjoslu "
            L"kompaktāku. Izslēgšana vai aizvēršana atjauno sākotnējo izkārtojumu. Nepieciešama Windows 11 "
            L"x64.\r\n\r\nKompaktā uzdevumjosla ieslēdz mazās pogas un paslēpj meklēšanu un logrīkus. Ja "
            L"Windows atļauj mainīt logrīku politiku, to slēdzis nav pieejams, kamēr darbojas kompaktā "
            L"uzdevumjosla. Pretējā gadījumā Pilox paslēpj logrīkus tieši uzdevumjoslā. Izslēgšana atjauno "
            L"sākotnējo izkārtojumu un logrīku iepriekšējo pieejamību.\r\n\r\n"
            L"Ja failu pārlūks vairākas reizes negaidīti aizveras, Pilox aptur uzdevumjoslas un "
            L"kontekstizvēļņu pielāgošanu. Lai mēģinātu vēlreiz, noklikšķiniet uz paziņojuma. Pārējās "
            L"funkcijas turpina darboties.\r\n\r\nPirmo reizi izmantojot kompakto uzdevumjoslu vai kompakto "
            L"sākuma izvēlni, Pilox var būt nepieciešams Interneta savienojums.\r\n\r\nAnimēt slēpto ikonu "
            L"bultiņu\r\nIzslēdzot šo opciju, paslēpto ikonu bultiņa paliek nekustīga.\r\n\r\nWindows 10 "
            L"stila mikrofona ikona\r\nRāda Windows 10 stila ikonu, kad mikrofons tiek lietots. Šī opcija ir "
            L"ieslēgta pēc noklusējuma.\r\n\r\nIzmantot Windows 7 skaļuma vadīklu\r\nAtzīmēts: sākotnējā "
            L"Windows 7 skaļuma vadīkla. Nav atzīmēts: Windows 10 vadīkla. Nepieciešama kompaktā "
            L"uzdevumjosla.\r\n\r\nSĀKUMA IZVĒLNE\r\nKompakta sākuma izvēlne\r\nRāda Windows 10 stila Sākuma "
            L"izvēlni ar elementu mozaīku. Tā darbojas ar abiem uzdevumjoslas izkārtojumiem. Izslēdzot vai "
            L"aizverot tiek atjaunots iepriekšējais režīms. Nepieciešama Windows 11 x64.\r\n\r\nAtspējot "
            L"vienmērīgu ritināšanu\r\nPeles ritenītis ritina izvēlni pa soļiem bez animācijas.\r\n\r\n"
            L"Vienmēr rādīt ritjoslas\r\nKompaktajā Sākuma izvēlnē nepieciešamās ritjoslas paliek redzamas "
            L"bez peles kursora novietošanas virs tām. Izslēdziet, lai izmantotu Windows iestatījumu.\r\n\r\n"
            L"Vienmēr piedāvāt atvērt faila atrašanās vietu\r\nPievieno komandu programmas kontekstizvēlnei, "
            L"ja Pilox var atrast tās failu vai mapi.\r\n\r\nIestatījumu ikona\r\nRāda sākotnējo iestatījumu "
            L"pogu kompaktās Sākuma izvēlnes kreisajā kolonnā. Tā atver tos pašus Windows iestatījumus kā "
            L"Win+I.\r\n\r\nFAILU PĀRLŪKS\r\nKontekstizvēlnes Windows 10 stilā\r\nFailiem un mapēm izmanto "
            L"Windows 10 stila kontekstizvēlnes. Nepieciešama Windows 11 x64.\r\n\r\nSlēpt failus un mapes, "
            L"kuru nosaukums sākas ar punktu\r\nPaslēpj Failu pārlūkā vienumus, kuru nosaukums sākas ar "
            L"punktu, piemēram, .git. Pēc iestatījuma maiņas atsvaidziniet mapi. Lai šos vienumus redzētu, "
            L"ieslēdziet paslēpto vienumu rādīšanu.\r\n\r\nKompakts failu pārlūks Windows 10 stilā\r\nJaunos "
            L"logos lente ir sakļauta, un atstarpes starp vienumiem ir mazākas. Lai redzētu izmaiņas, "
            L"vēlreiz atveriet esošos logus.\r\n\r\nPaslēpt failu pārlūka virsrakstu un ikonu\r\nPaslēpj "
            L"virsrakstu un ikonu Failu pārlūka mapju logu virsrakstjoslās.\r\n\r\nMICROSOFT EDGE\r\n"
            L"Šīs opcijas pēc noklusējuma ir ieslēgtas. Pilox darbības laikā uztur izvēlētos pārlūka "
            L"iestatījumus.\r\n\r\nTīmekļa saturs bez noapaļotiem stūriem un apmalēm\r\nNoņem tīmekļa lapu "
            L"noapaļotos stūrus un iekšējo rāmi un pielāgo cilnes un adreses joslu. Grafiski prasīgas tīmekļa"
            L" lietotnes ar šo opciju var darboties lēnāk.\r\n\r\nPaslēpt traucējošās iespējas un izmantot "
            L"tukšu sākumlapu\r\nAtsprauž izlases pogu no rīkjoslas un saglabā to paslēptu, kamēr šī opcija "
            L"ir ieslēgta. Zvaigznīte adreses joslā joprojām ir pieejama.\r\n\r\nIzmanto tukšas sākumlapas un"
            L" jaunas cilnes. Paslēpj Copilot, Rewards, iepirkšanās ieteikumus un ciļņu priekšskatījumus, kā "
            L"arī novērš reklāmas paziņojumus un automātisku importēšanu no citiem pārlūkiem. Tiek izslēgta "
            L"arī darbība fonā.\r\n\r\nNeaizvērt logu, aizverot pēdējo cilni\r\nAizverot pēdējo tīmekļa lapas"
            L" cilni, parastais logs paliek atvērts ar jaunu cilni. Nepieciešams Edge 159 vai jaunāks. "
            L"Neattiecas uz InPrivate vai viesa logiem. Ja ir ieslēgtas tukšas jaunās cilnes, logs paliek "
            L"atvērts arī pēc aizstājošās cilnes aizvēršanas.\r\n\r\nPēc šo opciju maiņas aizveriet visus "
            L"Edge logus un atveriet pārlūku vēlreiz. Izslēdzot opciju vai aizverot Pilox, tiek atjaunotas "
            L"saglabātās pārlūka politikas un saīsnes.\r\n\r\nVISPĀRĪGI\r\nProgrammas valoda\r\nIzvēlieties "
            L"valodu iestatījumos. Valoda mainās, tiklīdz lietojat iestatījumus, un izvēle tiek saglabāta "
            L"nākamajām palaišanas reizēm. Sākumā tiek izmantota Windows saskarnes valoda vai ASV angļu "
            L"valoda.\r\n\r\nSaglabāt iestatījumus XML formātā\r\nJa šī opcija ir ieslēgta, iestatījumi un "
            L"logu novietojumi tiek saglabāti failā %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nPalaist "
            L"kopā ar Windows\r\nAutomātiski palaiž Pilox, piesakoties Windows. Pēc programmas pārvietošanas "
            L"uz citu mapi atkal ieslēdziet automātisko palaišanu.\r\n\r\nBrīdināt par nesaglabātām izmaiņām"
            L"\r\nAizverot iestatījumus ar nesaglabātām izmaiņām, tiek jautāts, vai tās saglabāt.\r\n\r\n"
            L"Importēt XML… / Eksportēt XML…\r\nEksportēšana vispirms saglabā un lieto pašreizējās izvēles, "
            L"pēc tam saglabā to kopiju izvēlētajā XML failā. Importēšana aizstāj saglabātās izvēles ar XML "
            L"faila iestatījumiem un nekavējoties tos lieto.\r\n\r\nPALĪDZĪBA\r\nIestatījumu logā nospiediet "
            L"F1, lai atvērtu palīdzību.\r\n\r\nPalīdzības un programmas informācijas logos Ctrl+F atver "
            L"meklēšanu, F3 un Shift+F3 atrod nākamo un iepriekšējo atbilstību, bet Ctrl+P atver drukāšanu. "
            L"Šo logu aizvēršana neaizver Pilox.\r\n\r\nMeklē tekstu pašreizējā Palīdzības vai programmas "
            L"informācijas logā. Var ņemt vērā reģistru, meklēt veselus vārdus, ierobežot atbilstības ar "
            L"rindas sākumu vai beigām, izmantot regulāras izteiksmes un meklēt atpakaļ.\r\n\r\nSADERĪBA\r\n"
            L"Pilox ir paredzēts Windows 8, Windows Server 2012 un jaunākām versijām. Dažām funkcijām "
            L"nepieciešama Windows 11 x64. Sistēmai nepiemērotās opcijas ir pelēkotas un nav pieejamas."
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"XML &importálása…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"K&eresés visszafelé" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"S&or vége" },
        LocalizedText{ TXT_FIND_FAILED, L"A keresés sikertelen." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"Kis- és &nagybetűk megkülönböztetése" },
        LocalizedText{ TXT_FIND_NEXT, L"Kö&vetkező keresése" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"A szöveg nem található." },
        LocalizedText{ TXT_FIND_REGEX, L"&Reguláris kifejezés" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Reguláris kifejezés: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Sor eleje" },
        LocalizedText{ TXT_FIND_TITLE, L"Keresés — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Csak teljes szavak" },
        LocalizedText{ TXT_FIND_WHAT, L"&Keresett szöveg:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Az aktív ablak címsora legyen kék" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompakt Fájlkezelő a Windows 10 stílusában" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Windows 10 stílusú helyi menük" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"A Fájlkezelő címének és ikonjának elrejtése" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"A licenc szövege nem érhető el." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"A Windows 7 hangerőszabályzójának használata" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Eredeti ablaksarkok" },
        LocalizedText{ TXT_OPERATION_FAILED, L"A művelet nem fejezhető be." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"A Fájlkezelő többször váratlanul leállt. A Pilox szünetelteti a tálca és a helyi menük "
            L"testreszabását. Újrapróbálja?"
        },
        LocalizedText{ TXT_EXIT, L"Kilépés" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Magyar" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"hu-HU" },
        LocalizedText{ TXT_HELP_TEXT,
            L"HASZNÁLAT\r\nA Pilox az értesítési területen fut. A menü megnyitásához kattintson jobb gombbal "
            L"az ikonjára.\r\n\r\nBeállítások · Súgó · Névjegy · Kilépés\r\n\r\nBEÁLLÍTÁSOK\r\nMentés\r\n"
            L"Menti és alkalmazza a beállításokat, majd bezárja az ablakot.\r\n\r\nMégse\r\nBezárja a "
            L"beállításokat. Ha a program rákérdez, eldöntheti, hogy menti-e a módosításokat.\r\n\r\nAlkalmaz"
            L"\r\nMenti és alkalmazza a beállításokat, és nyitva hagyja az ablakot.\r\n\r\nAz egérgörgő a nem"
            L" látható lapfüleket görgeti a kiválasztott lap megváltoztatása nélkül. A Ctrl+Tab a következő "
            L"lapra, a Ctrl+Shift+Tab az előző lapra vált.\r\n\r\nABLAKOK\r\nAlt+Tab a Windows 10 stílusában"
            L"\r\nAz Alt+Tab billentyűkkel előnézetek segítségével válthat az ablakok között. Kikapcsoláskor "
            L"visszaállítja az előző ablakváltót. Windows 11 x64 szükséges.\r\n\r\nAz aktív ablak címsora "
            L"legyen kék\r\nKékkel emeli ki az aktív ablakot, ha az a rendszer címsorát használja.\r\n\r\n"
            L"Szögletes ablaksarkok\r\nA lekerekített ablaksarkokat szögletesre változtatja. Windows 11 "
            L"szükséges.\r\n\r\nAblakok megjelenése\r\nA „Rendszer szerinti” visszaállítja a rendszer "
            L"ablakkeretét. A többi beállítás a támogatott ablakok címsorát és keretét módosítja. A "
            L"Fájlkezelő mappaablakai és a konzolablakok megőrzik megszokott megjelenésüket.\r\n\r\nTÁLCA\r\n"
            L"Kompakt tálca\r\nKompaktabbá teszi a Windows 11 tálcáját. Kikapcsoláskor vagy kilépéskor "
            L"visszaáll az eredeti elrendezés. Windows 11 x64 szükséges.\r\n\r\nA kompakt tálca bekapcsolja a"
            L" kis gombokat, és elrejti a keresést és a minialkalmazásokat. Ha a Windows engedélyezi a "
            L"minialkalmazások házirendjének módosítását, a kapcsolójuk nem érhető el, amíg a kompakt tálca "
            L"működik. Ellenkező esetben a Pilox közvetlenül a tálcán rejti el a minialkalmazásokat. A "
            L"kikapcsolás visszaállítja a tálca eredeti elrendezését és a minialkalmazások korábbi "
            L"elérhetőségét.\r\n\r\nHa a Fájlkezelő többször váratlanul leáll, a Pilox szünetelteti a tálca "
            L"és a helyi menük testreszabását. Az újrapróbálkozáshoz kattintson az értesítésre. A többi "
            L"funkció továbbra is működik.\r\n\r\nA kompakt tálca vagy a kompakt Start menü első "
            L"használatakor a Piloxnak Internetkapcsolatra lehet szüksége.\r\n\r\n"
            L"Rejtett ikonok nyilának animálása\r\nKikapcsolva a rejtett ikonok nyila "
            L"mozdulatlan marad.\r\n\r\nWindows 10 stílusú mikrofonikon\r\nA mikrofon használatakor Windows "
            L"10 stílusú ikont jelenít meg. A beállítás alapértelmezés szerint be van kapcsolva.\r\n\r\nA "
            L"Windows 7 hangerőszabályzójának használata\r\nBejelölve: az eredeti Windows 7-es "
            L"hangerőszabályzó. Nincs bejelölve: a Windows 10-es szabályzó. Kompakt tálcát igényel.\r\n\r\n"
            L"START MENÜ\r\nKompakt Start menü\r\nA Windows 10 stílusú, csempés Start menüt jeleníti meg. A "
            L"tálca mindkét elrendezésével működik. Kikapcsoláskor vagy kilépéskor visszaáll az előző mód. "
            L"Windows 11 x64 szükséges.\r\n\r\nFinom görgetés kikapcsolása\r\nAz egérgörgő animáció nélkül, "
            L"lépésenként görgeti a menüt.\r\n\r\nGörgetősávok állandó megjelenítése\r\nA kompakt Start "
            L"szükséges görgetősávjai rámutatás nélkül is láthatók. Kikapcsolva a Windows beállítása "
            L"érvényes.\r\n\r\nMindig legyen elérhető a fájl helyének megnyitása\r\nHozzáadja a parancsot az "
            L"alkalmazás helyi menüjéhez, ha a Pilox megtalálja a fájlt vagy mappát.\r\n\r\nGépház ikon\r\n"
            L"Megjeleníti az eredeti Gépház gombot a kompakt Start menü bal oldali oszlopában. Ugyanazt a "
            L"Windows Gépházat nyitja meg, mint a Win+I.\r\n\r\nFÁJLKEZELŐ\r\nWindows 10 stílusú helyi menük"
            L"\r\nA fájlokhoz és mappákhoz Windows 10 stílusú helyi menüket használ. Windows 11 x64 "
            L"szükséges.\r\n\r\nPonttal kezdődő fájlok és mappák elrejtése\r\nA Fájlkezelőben elrejti a "
            L"ponttal kezdődő nevű elemeket, például a .git mappát. A módosítás után frissítse a mappát. Az "
            L"elemek megtekintéséhez kapcsolja be a rejtett elemek megjelenítését.\r\n\r\nKompakt Fájlkezelő "
            L"a Windows 10 stílusában\r\nAz új ablakokban a menüszalag össze van csukva, és az elemek "
            L"közelebb vannak egymáshoz. A változás megtekintéséhez nyissa meg újra a már megnyitott "
            L"ablakokat.\r\n\r\nA Fájlkezelő címének és ikonjának elrejtése\r\nElrejti a címet és az ikont a "
            L"Fájlkezelő mappaablakainak címsorában.\r\n\r\nMICROSOFT EDGE\r\nEzek a beállítások "
            L"alapértelmezés szerint be vannak kapcsolva. A Pilox futás közben fenntartja a böngésző "
            L"kiválasztott beállításait.\r\n\r\n"
            L"Webtartalom lekerekített sarkok és margók nélkül\r\nEltávolítja a weboldalak lekerekített "
            L"sarkait és belső keretét, és módosítja a lapok és a címsor megjelenését. A nagy grafikai igényű"
            L" webalkalmazások ezzel a beállítással lassabbak lehetnek.\r\n\r\nZavaró funkciók elrejtése és "
            L"üres kezdőlap használata\r\nEltávolítja a Kedvencek gomb rögzítését az eszköztárról, és rejtve "
            L"tartja, amíg ez a beállítás be van kapcsolva. A címsorban lévő csillag továbbra is elérhető."
            L"\r\n\r\nÜres kezdőoldalakat és új lapokat használ. Elrejti a Copilotot, a Rewardsot, a "
            L"vásárlási javaslatokat és a lapok előnézetét, valamint letiltja a reklámüzeneteket és az "
            L"automatikus importálást más böngészőkből. A háttérben futást is kikapcsolja.\r\n\r\nAz ablak "
            L"maradjon nyitva az utolsó lap bezárásakor\r\nHa bezárja az utolsó weblapot, a normál ablak "
            L"nyitva marad egy új lappal. Edge 159 vagy újabb verzió szükséges. Nem vonatkozik az InPrivate "
            L"és vendégablakokra. Ha az üres új lapok engedélyezettek, az ablak a helyettesítő lap "
            L"bezárásakor is nyitva marad.\r\n\r\nA beállítások módosítása után zárja be az Edge összes "
            L"ablakát, majd nyissa meg újra a böngészőt. Egy beállítás kikapcsolása vagy a Pilox bezárása "
            L"visszaállítja a mentett böngészőházirendeket és parancsikonokat.\r\n\r\nÁLTALÁNOS\r\nAlkalmazás"
            L" nyelve\r\nVálasszon nyelvet a beállításokban. A nyelv a beállítások alkalmazásakor azonnal "
            L"megváltozik, és a választás megmarad a későbbi indításokra. Kezdetben a Windows felületének "
            L"nyelve vagy az amerikai angol használatos.\r\n\r\nBeállítások mentése XML-formátumban\r\nHa ez "
            L"a beállítás engedélyezett, a beállítások és az ablakpozíciók a következő fájlba kerülnek: "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nIndítás a Windowszal\r\nA Windowsba való "
            L"bejelentkezéskor automatikusan elindítja a Piloxot. Ha másik mappába helyezi át a programot, "
            L"kapcsolja be újra az automatikus indítást.\r\n\r\nFigyelmeztetés a nem mentett módosításokra"
            L"\r\nA beállítások mentetlen módosításokkal történő bezárásakor a program rákérdez a mentésre."
            L"\r\n\r\nXML importálása… / XML exportálása…\r\nAz exportálás először menti és alkalmazza az "
            L"aktuális beállításokat, majd másolatot ment a kiválasztott XML-fájlba. Az importálás a mentett "
            L"beállításokat az XML-fájlban lévőkre cseréli, és azonnal alkalmazza őket.\r\n\r\nSÚGÓ\r\nA "
            L"Beállítások ablakban az F1 megnyitja a súgót.\r\n\r\nA Súgó és a Névjegy ablakban a Ctrl+F "
            L"megnyitja a keresést, az F3 és a Shift+F3 a következő és előző találatra lép, a Ctrl+P pedig "
            L"megnyitja a nyomtatást. Ezeknek az ablakoknak a bezárása nem állítja le a Piloxot.\r\n\r\nAz "
            L"aktuális Súgó vagy Névjegy ablak szövegében keres. Megkülönböztethetők a kis- és nagybetűk, "
            L"kereshetők teljes szavak, a találatok a sor elejére vagy végére korlátozhatók, használhatók "
            L"reguláris kifejezések, és visszafelé is lehet keresni.\r\n\r\nKOMPATIBILITÁS\r\nA Pilox Windows"
            L" 8, Windows Server 2012 és újabb rendszerekhez készült. Egyes funkciókhoz Windows 11 x64 "
            L"szükséges. Az adott rendszeren nem használható beállítások szürkék és nem érhetők el."
        },
    }),
    DefineLanguage(LANG_MT, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox diġà qed jaħdem fiż-żona tan-notifika." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Dan il-programm ma jappoġġjax il-verżjoni tal-Windows li qed taħdem fuq il-kompjuter tiegħek."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Qed jitniżżlu l-fajls meħtieġa…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Vireg tat-titlu ta’ Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Vireg tat-titlu mingħajr tema" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Vireg tat-titlu ta’ Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Vireg tat-titlu ta’ Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Importa XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Fittex &lura" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Tmiem tal-linja" },
        LocalizedText{ TXT_FIND_FAILED, L"It-tfittxija falliet." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Iddistingwi bejn ittri kbar u żgħar" },
        LocalizedText{ TXT_FIND_NEXT, L"&Sib li jmiss" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"It-test ma nstabx." },
        LocalizedText{ TXT_FIND_REGEX, L"&Espressjoni regolari" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Espressjoni regolari: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Bidu tal-linja" },
        LocalizedText{ TXT_FIND_TITLE, L"Sib — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Kliem sħaħ biss" },
        LocalizedText{ TXT_FIND_WHAT, L"&Fittex:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Barra tat-titlu blu għat-tieqa attiva" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Esploratur tal-Fajls kompatt stil Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Menus tal-kuntest fl-istil ta’ Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Aħbi t-titlu u l-ikona tal-Esploratur" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"It-test tal-liċenzja mhuwiex disponibbli." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Iftaħ fil-brawżer default" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"I&kkopja l-indirizz" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Ikkopja l-in&formazzjoni" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizzazzjoni nattiva tal-Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Kantunieri kwadri tat-twieqi" },
        LocalizedText{ TXT_BASIC_THEME, L"Vireg tat-titlu ta’ Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Aħbi fajls u folders li jibdew b’punt" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Strixxa tal-kompiti kompatta" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Uża l-kontroll tal-volum ta’ Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Kantunieri oriġinali tat-twieqi" },
        LocalizedText{ TXT_OPERATION_FAILED, L"L-operazzjoni ma setgħetx titlesta." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"L-Esploratur tal-Fajls ingħalaq bla mistenni diversi drabi. Pilox waqqaf temporanjament "
            L"il-bidliet fl-istrixxa tal-kompiti u fil-menus tal-kuntest. Erġa’ pprova?"
        },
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
            L"għat-tab li jmiss; Ctrl+Shift+Tab jaqleb għat-tab ta’ qabel.\r\n\r\nTWIEQI\r\nAlt+Tab fl-istil "
            L"ta’ Windows 10\r\nAgħfas Alt+Tab biex taqleb bejn it-twieqi u tara l-previżjonijiet tagħhom. "
            L"Id-diżattivazzjoni tirrestawra s-swiċċer preċedenti. Jeħtieġ Windows 11 x64.\r\n\r\nBarra "
            L"tat-titlu blu għat-tieqa attiva\r\nJenfasizza t-tieqa attiva bil-blu jekk tuża l-barra "
            L"tat-titlu tas-sistema.\r\n\r\nKantunieri kwadri tat-twieqi\r\nJibdel il-kantunieri ttondjati "
            L"tat-twieqi f’kantunieri kwadri. Jeħtieġ Windows 11.\r\n\r\n"
            L"Dehra tat-twieqi\r\nTas-sistema jirrestawra l-qafas tas-sistema. L-għażliet "
            L"l-oħra jbiddlu l-istrixxi tat-titlu u l-gwarniċi tat-twieqi appoġġati. It-twieqi tal-folders "
            L"fl-Esploratur u t-twieqi tal-konsola jżommu d-dehra tas-soltu.\r\n\r\nSTRIXXA TAL-KOMPITI\r\n"
            L"Strixxa tal-kompiti kompatta\r\nJagħmel l-istrixxa tal-kompiti ta’ Windows 11 aktar kompatta. "
            L"Id-diżattivazzjoni jew il-ħruġ jirrestawra t-tqassim oriġinali. Jeħtieġ Windows 11 x64.\r\n\r\n"
            L"L-istrixxa tal-kompiti kompatta tattiva buttuni żgħar u taħbi t-Tiftix u l-Widgets. Jekk "
            L"Windows jippermetti l-politika tal-widgets, is-swiċċ tagħhom jibqa’ mhux disponibbli waqt li "
            L"tkun qed taħdem l-istrixxa kompatta. Inkella, Pilox jaħbi l-widgets direttament fuq l-istrixxa "
            L"tal-kompiti. Id-diżattivazzjoni tirrestawra t-tqassim oriġinali u d-disponibbiltà preċedenti "
            L"tal-widgets.\r\n\r\nJekk l-Esploratur tal-Fajls jingħalaq bla mistenni diversi drabi, Pilox "
            L"iwaqqaf temporanjament il-bidliet fl-istrixxa tal-kompiti u fil-menus tal-kuntest. Ikklikkja "
            L"fuq in-notifika biex terġa’ tipprova. Il-funzjonijiet l-oħra jibqgħu jaħdmu.\r\n\r\nPilox "
            L"jista’ jkollu bżonn konnessjoni mal-Internet l-ewwel darba li tuża l-istrixxa tal-kompiti "
            L"kompatta jew il-menu Start kompatt.\r\n\r\nAnima l-vleġġa tal-ikoni moħbija\r\nMeta tkun "
            L"mitfija, il-vleġġa tal-ikoni moħbija tibqa’ wieqfa.\r\n\r\nIkona tal-mikrofonu fl-istil ta’ "
            L"Windows 10\r\nJuri ikona fl-istil ta’ Windows 10 meta l-mikrofonu jkun qed jintuża. Din "
            L"l-għażla tkun mixgħula b’mod awtomatiku.\r\n\r\nUża l-kontroll tal-volum ta’ Windows 7\r\n"
            L"Immarkat: il-kontroll oriġinali tal-volum ta’ Windows 7. Mhux immarkat: il-kontroll ta’ Windows"
            L" 10. Jeħtieġ l-istrixxa tal-kompiti kompatta.\r\n\r\nMENU START\r\nMenu Start kompatt\r\nJuri "
            L"menu Start bil-madum fl-istil ta’ Windows 10. Jaħdem biż-żewġ arranġamenti tal-istrixxa "
            L"tal-kompiti. Meta jiġi diżattivat jew jingħalaq il-programm, jerġa’ lura l-mod preċedenti. "
            L"Jeħtieġ Windows 11 x64.\r\n\r\nIddiżattiva l-iskrolljar bla xkiel\r\nIr-rota tal-maws tmexxi "
            L"l-menu pass pass, mingħajr animazzjoni.\r\n\r\nDejjem uri l-vireg tal-iskrolljar\r\nIl-vireg "
            L"meħtieġa jibqgħu jidhru fi Start kompatt mingħajr ma tpoġġi l-pointer fuqhom. Itfih biex "
            L"issegwi l-issettjar tal-Windows.\r\n\r\nDejjem offri li tiftaħ il-post tal-fajl\r\nIżid "
            L"il-kmand mal-menu li jinfetaħ bi klikk tal-lemin fuq app meta Pilox isib il-fajl jew il-folder "
            L"tagħha.\r\n\r\nIkona tal-Issettjar\r\nTuri l-buttuna oriġinali tal-issettjar fil-kolonna "
            L"tax-xellug ta’ Start kompatt. Tiftaħ l-istess issettjar tal-Windows bħal Win+I.\r\n\r\n"
            L"ESPLORATUR\r\nMenus tal-kuntest fl-istil ta’ Windows 10\r\nJuża menus tal-kuntest fl-istil ta’ "
            L"Windows 10 għall-fajls u l-folders. Jeħtieġ Windows 11 x64.\r\n\r\nAħbi fajls u folders li "
            L"jibdew b’punt\r\nJaħbi fl-Esploratur l-oġġetti li isimhom jibda b’punt, bħal .git. Aġġorna "
            L"l-folder wara li tibdel dan l-issettjar. Biex tarahom, ixgħel l-għażla li turi l-oġġetti "
            L"moħbija.\r\n\r\nEsploratur tal-Fajls kompatt stil Windows 10\r\nFit-twieqi ġodda ż-żigarella "
            L"tkun miġbura u jkun hemm inqas spazju bejn l-elementi. Erġa’ iftaħ it-twieqi eżistenti biex "
            L"tara l-bidla.\r\n\r\nAħbi t-titlu u l-ikona tal-Esploratur\r\nJaħbi t-titlu u l-ikona "
            L"fl-istrixxa tat-titlu tat-twieqi tal-folders fl-Esploratur.\r\n\r\nMICROSOFT EDGE\r\nDawn "
            L"l-għażliet huma mixgħula b’mod awtomatiku. Pilox iżomm is-settings magħżula tal-browser "
            L"fis-seħħ waqt li jkun qed jaħdem.\r\n\r\n"
            L"Kontenut tal-web mingħajr kantunieri tondi u marġini\r\nIneħħi l-kantunieri "
            L"ttondjati u l-qafas ta’ ġewwa tal-paġni web u jaġġusta t-tabs u l-istrixxa tal-indirizzi. Apps "
            L"tal-web bi grafika intensiva jistgħu jaħdmu aktar bil-mod b’din l-għażla.\r\n\r\nAħbi "
            L"d-distrazzjonijiet u uża paġna ewlenija vojta\r\nIneħħi l-buttuna Favoriti mill-istrixxa "
            L"tal-għodod u jżommha moħbija waqt li din l-għażla tkun attivata. L-istilla fl-istrixxa "
            L"tal-indirizzi tibqa’ disponibbli.\r\n\r\nJuża paġni tal-bidu u tabs ġodda vojta. Jaħbi Copilot,"
            L" Rewards, suġġerimenti tax-xiri u previżjonijiet tat-tabs, u jwaqqaf messaġġi promozzjonali u "
            L"importazzjonijiet awtomatiċi minn browsers oħra. Jiddiżattiva wkoll it-tħaddim fl-isfond.\r\n"
            L"\r\nŻomm it-tieqa miftuħa meta tingħalaq l-aħħar tab\r\nMeta tingħalaq l-aħħar tab b’paġna web,"
            L" tieqa normali tibqa’ miftuħa b’tab ġdida. Jeħtieġ Edge 159 jew aktar ġdid. Ma japplikax għal "
            L"InPrivate jew twieqi tal-mistiedna. Meta tabs ġodda vojta jkunu attivati, it-tieqa tibqa’ "
            L"miftuħa wkoll meta tingħalaq it-tab ta’ sostituzzjoni.\r\n\r\nWara li tibdel dawn l-għażliet, "
            L"agħlaq it-twieqi kollha ta’ Edge u erġa’ iftaħ il-browser. It-tifi ta’ għażla jew l-għeluq ta’ "
            L"Pilox jirrestawra l-politiki salvati tal-browser u s-shortcuts.\r\n\r\nĠENERALI\r\nLingwa "
            L"tal-applikazzjoni\r\nAgħżel il-lingwa mis-settings. Il-lingwa tinbidel meta tapplika s-settings"
            L" u l-għażla tinżamm għad-darba li jmiss. Għall-ewwel tintuża l-lingwa tal-interface "
            L"tal-Windows, jew l-Ingliż Amerikan.\r\n\r\nIssejvja s-settings f’XML\r\nMeta din l-għażla tkun "
            L"attivata, is-settings u l-pożizzjonijiet tat-twieqi jiġu ssejvjati "
            L"f’%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nIbda mal-Windows\r\nJibda Pilox "
            L"awtomatikament meta tidħol f’Windows. Wara li tmexxi l-programm għal folder ieħor, erġa’ attiva"
            L" l-bidu awtomatiku.\r\n\r\nAvża dwar bidliet mhux issejvjati\r\nMeta tagħlaq is-settings "
            L"b’bidliet mhux issejvjati, tintalab tissejvjahom.\r\n\r\nImporta XML… / Esporta XML…\r\n"
            L"L-esportazzjoni l-ewwel issalva u tapplika l-għażliet attwali, imbagħad issalva kopja fil-fajl "
            L"XML magħżul. L-importazzjoni tissostitwixxi l-għażliet issejvjati bis-settings minn fajl XML u "
            L"tapplikahom minnufih.\r\n\r\nGĦAJNUNA\r\nAgħfas F1 fl-Issettjar biex tiftaħ l-Għajnuna.\r\n\r\n"
            L"Fl-Għajnuna u Dwar, Ctrl+F jiftaħ it-tiftix, F3 u Shift+F3 isibu l-qbil li jmiss u ta’ qabel, u"
            L" Ctrl+P jiftaħ l-istampar. Meta tagħlaq dawn it-twieqi, Pilox jibqa’ jaħdem.\r\n\r\nIfittex "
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"XML &importeren…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"A&chteruit zoeken" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Einde van regel" },
        LocalizedText{ TXT_FIND_FAILED, L"Zoeken is mislukt." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Hoofdlettergevoelig" },
        LocalizedText{ TXT_FIND_NEXT, L"&Volgende zoeken" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst niet gevonden." },
        LocalizedText{ TXT_FIND_REGEX, L"&Reguliere expressie" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Reguliere expressie: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Begin van regel" },
        LocalizedText{ TXT_FIND_TITLE, L"Zoeken — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Alleen hele woorden" },
        LocalizedText{ TXT_FIND_WHAT, L"&Zoeken naar:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Blauwe titelbalk voor het actieve venster" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Compacte Verkenner in Windows 10-stijl" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Contextmenu’s in de stijl van Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"De licentietekst is niet beschikbaar." },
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
        LocalizedText{ TXT_CLASSIC_VOLUME, L"De volumeregeling van Windows 7 gebruiken" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Oorspronkelijke vensterhoeken" },
        LocalizedText{ TXT_OPERATION_FAILED, L"De bewerking kon niet worden voltooid." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Verkenner is meerdere keren onverwacht afgesloten. Pilox heeft de aanpassingen aan de taakbalk "
            L"en de contextmenu’s onderbroken. Opnieuw proberen?"
        },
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
            L"geselecteerde tabblad te wijzigen. Ctrl+Tab gaat naar het volgende tabblad; Ctrl+Shift+Tab gaat"
            L" naar het vorige tabblad.\r\n\r\nVENSTERS\r\nAlt+Tab in Windows 10-stijl\r\nDruk op Alt+Tab om "
            L"tussen vensters te wisselen en hun miniaturen te zien. Uitschakelen herstelt de vorige "
            L"vensterwisselaar. Vereist Windows 11 x64.\r\n\r\nBlauwe titelbalk voor het actieve venster\r\n"
            L"Markeert het actieve venster in het blauw als het de titelbalk van het systeem gebruikt.\r\n"
            L"\r\nRechte vensterhoeken\r\nVervangt afgeronde vensterhoeken door rechte hoeken. Vereist "
            L"Windows 11.\r\n\r\nVensterweergave\r\nSysteemstandaard herstelt het systeemkader. De overige "
            L"opties wijzigen de titelbalken en randen van ondersteunde vensters. Mapvensters in Verkenner en"
            L" consolevensters behouden hun gebruikelijke uiterlijk.\r\n\r\nTAAKBALK\r\nCompacte taakbalk\r\n"
            L"Maakt de taakbalk van Windows 11 compacter. Uitschakelen of afsluiten herstelt de "
            L"oorspronkelijke indeling. Vereist Windows 11 x64.\r\n\r\n"
            L"De compacte taakbalk schakelt kleine knoppen in en verbergt Zoeken en Widgets. "
            L"Als Windows het widgetbeleid toestaat, blijft de schakelaar voor widgets onbeschikbaar zolang "
            L"de compacte taakbalk actief is. Anders verbergt Pilox de widgets rechtstreeks op de taakbalk. "
            L"Uitschakelen herstelt de oorspronkelijke indeling en de eerdere beschikbaarheid van widgets."
            L"\r\n\r\nAls Verkenner meerdere keren onverwacht wordt afgesloten, onderbreekt Pilox de "
            L"aanpassingen aan de taakbalk en de contextmenu’s. Klik op de melding om het opnieuw te "
            L"proberen. De overige functies blijven werken.\r\n\r\nPilox heeft mogelijk een "
            L"Internetverbinding nodig wanneer u de compacte taakbalk of het compacte Startmenu voor het "
            L"eerst gebruikt.\r\n\r\nPijl voor verborgen pictogrammen animeren\r\nBij uitschakeling blijft "
            L"het pijltje voor verborgen pictogrammen stilstaan.\r\n\r\nMicrofoonpictogram in Windows "
            L"10-stijl\r\nToont een pictogram in Windows 10-stijl wanneer de microfoon in gebruik is. Deze "
            L"optie staat standaard aan.\r\n\r\nDe volumeregeling van Windows 7 gebruiken\r\nAangevinkt: de "
            L"oorspronkelijke volumeregeling van Windows 7. Niet aangevinkt: de regeling van Windows 10. "
            L"Vereist de compacte taakbalk.\r\n\r\nSTARTMENU\r\nCompact startmenu\r\nToont een Startmenu met "
            L"tegels in de stijl van Windows 10. Het werkt met beide taakbalkindelingen. Uitschakelen of "
            L"afsluiten herstelt de vorige modus. Vereist Windows 11 x64.\r\n\r\nVloeiend scrollen "
            L"uitschakelen\r\nHet muiswiel scrolt het menu in stappen zonder animatie.\r\n\r\nSchuifbalken "
            L"altijd weergeven\r\nBenodigde schuifbalken blijven in Compact Start zichtbaar zonder de "
            L"aanwijzer erboven te houden. Schakel uit om de Windows-instelling te volgen.\r\n\r\nAltijd "
            L"aanbieden om de bestandslocatie te openen\r\nVoegt de opdracht toe aan het snelmenu van een app"
            L" als Pilox het bijbehorende bestand of de map kan vinden.\r\n\r\nPictogram Instellingen\r\n"
            L"Toont de oorspronkelijke knop Instellingen in de linkerkolom van Compact Start. De knop opent "
            L"dezelfde Windows-instellingen als Win+I.\r\n\r\nVERKENNER\r\nContextmenu’s in de stijl van "
            L"Windows 10\r\nGebruikt contextmenu’s in Windows 10-stijl voor bestanden en mappen. Vereist "
            L"Windows 11 x64.\r\n\r\nBestanden en mappen die met een punt beginnen verbergen\r\nVerbergt in "
            L"Verkenner items waarvan de naam met een punt begint, zoals .git. Vernieuw de map nadat je deze "
            L"instelling hebt gewijzigd. Schakel de weergave van verborgen items in om ze te zien.\r\n\r\n"
            L"Compacte Verkenner in Windows 10-stijl\r\nNieuwe vensters hebben een samengevouwen lint en "
            L"minder ruimte tussen items. Open bestaande vensters opnieuw om de wijziging te zien.\r\n\r\n"
            L"Titel en pictogram van Verkenner verbergen\r\nVerbergt de titel en het pictogram in de "
            L"titelbalken van mapvensters van Verkenner.\r\n\r\nMICROSOFT EDGE\r\nDeze opties staan standaard"
            L" aan. Pilox houdt de gekozen browserinstellingen actief zolang het programma draait.\r\n\r\n"
            L"Webinhoud zonder afgeronde hoeken en marges\r\nVerwijdert afgeronde hoeken en het binnenkader "
            L"van webpagina’s en past tabbladen en de adresbalk aan. Grafisch veeleisende webapps kunnen met "
            L"deze optie trager werken.\r\n\r\nAfleidingen verbergen en een lege startpagina gebruiken\r\n"
            L"Maakt de knop Favorieten los van de werkbalk en houdt deze verborgen zolang deze optie is "
            L"ingeschakeld. De ster in de adresbalk blijft beschikbaar.\r\n\r\nGebruikt lege startpagina’s en"
            L" nieuwe tabbladen. Verbergt Copilot, Rewards, winkeltips en tabbladvoorbeelden en onderdrukt "
            L"reclameberichten en automatische imports uit andere browsers. Ook wordt uitvoering op de "
            L"achtergrond uitgeschakeld.\r\n\r\nVenster openhouden als het laatste tabblad sluit\r\nNa het "
            L"sluiten van het laatste webpaginatabblad blijft een normaal venster open met een nieuw tabblad."
            L" Vereist Edge 159 of nieuwer. Geldt niet voor InPrivate of gastvensters. Met lege nieuwe "
            L"tabbladen ingeschakeld blijft het venster ook open als het vervangende tabblad wordt gesloten."
            L"\r\n\r\nSluit na wijzigingen alle Edge-vensters en open de browser opnieuw. Als u een optie "
            L"uitschakelt of Pilox afsluit, worden het opgeslagen browserbeleid en de snelkoppelingen "
            L"hersteld.\r\n\r\nALGEMEEN\r\nTaal van toepassing\r\nKies de taal in de instellingen. De taal "
            L"verandert zodra u de instellingen toepast en de keuze blijft bewaard voor volgende starts. "
            L"Aanvankelijk wordt de taal van de Windows-interface gebruikt, met Amerikaans Engels als "
            L"alternatief.\r\n\r\nInstellingen opslaan in XML\r\nAls deze optie is ingeschakeld, worden "
            L"instellingen en vensterposities opgeslagen in %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\n"
            L"Starten met Windows\r\nStart Pilox automatisch wanneer u zich aanmeldt bij Windows. Schakel "
            L"automatisch starten opnieuw in nadat u het programma naar een andere map hebt verplaatst.\r\n"
            L"\r\nWaarschuwen voor niet-opgeslagen wijzigingen\r\nBij het sluiten van Instellingen met "
            L"niet-opgeslagen wijzigingen wordt gevraagd of u deze wilt opslaan.\r\n\r\nXML importeren… / XML"
            L" exporteren…\r\nExport slaat eerst de huidige keuzes op en past ze toe, en slaat daarna een "
            L"kopie op in het gekozen XML-bestand. Import vervangt de opgeslagen keuzes door instellingen uit"
            L" een XML-bestand en past ze direct toe.\r\n\r\nHELP\r\nDruk in Instellingen op F1 om Help te "
            L"openen.\r\n\r\nIn Help en Over opent Ctrl+F de zoekfunctie, zoeken F3 en Shift+F3 de volgende "
            L"en vorige overeenkomst en opent Ctrl+P het afdrukken. Na het sluiten van deze vensters blijft "
            L"Pilox actief.\r\n\r\nDoorzoekt de tekst in het huidige Help- of Over-venster. U kunt "
            L"hoofdletters onderscheiden, hele woorden zoeken, overeenkomsten tot het begin of einde van een "
            L"regel beperken, reguliere expressies gebruiken en achteruit zoeken.\r\n\r\nCOMPATIBILITEIT\r\n"
            L"Pilox is bedoeld voor Windows 8, Windows Server 2012 en nieuwer. Sommige functies vereisen "
            L"Windows 11 x64. Opties die niet van toepassing zijn op het systeem, zijn grijs en niet "
            L"beschikbaar."
        },
    }),
    DefineLanguage(LANG_RO, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox rulează deja în zona de notificare." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Acest program nu acceptă versiunea de Windows care rulează pe computerul dvs."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Se descarcă fișierele necesare…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Bare de titlu Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Bare de titlu fără temă" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Bare de titlu Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Bare de titlu Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Ferestre" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Bară de activități" },
        LocalizedText{ TXT_START_TAB, L"Meniu Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Explorator" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Conținut web fără colțuri rotunjite și margini" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Ascunde distragerile și folosește o pagină de pornire goală" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Păstrează fereastra deschisă la închiderea ultimei file" },
        LocalizedText{ TXT_GENERAL_TAB, L"General" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Import XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"C&aută înapoi" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Sfârșit de linie" },
        LocalizedText{ TXT_FIND_FAILED, L"Căutarea a eșuat." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Potrivire majuscule/minuscule" },
        LocalizedText{ TXT_FIND_NEXT, L"&Găsește următorul" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Textul nu a fost găsit." },
        LocalizedText{ TXT_FIND_REGEX, L"&Expresie regulată" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Expresie regulată: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Început &de linie" },
        LocalizedText{ TXT_FIND_TITLE, L"Căutare — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Numai cuvinte întregi" },
        LocalizedText{ TXT_FIND_WHAT, L"&Caută:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Bară de titlu albastră pentru fereastra activă" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Explorer compact în stilul Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Meniuri contextuale în stilul Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Ascunde titlul și pictograma din Explorator" },
        LocalizedText{ TXT_COMPACT_START, L"Meniu Start compact" },
        LocalizedText{ TXT_DISABLE_SMOOTH_SCROLL, L"Dezactivează derularea lină" },
        LocalizedText{ TXT_ALWAYS_SHOW_SCROLLBARS, L"Afișează întotdeauna barele de defilare" },
        LocalizedText{ TXT_START_SETTINGS_ICON, L"Pictograma Setări" },
        LocalizedText{ TXT_START_FILE_LOCATION, L"Oferă întotdeauna deschiderea locației fișierului" },
        LocalizedText{ TXT_NOTIFICATION_CENTER, L"Centru de notificări" },
        LocalizedText{ TXT_SETTINGS, L"Setări" },
        LocalizedText{ TXT_SAVE, L"Salvare" },
        LocalizedText{ TXT_CANCEL, L"Anulare" },
        LocalizedText{ TXT_APPLY, L"Aplicare" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Textul licenței nu este disponibil." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Deschidere în browserul implicit" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Copiere &adresă" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Copiere &informații" },
        LocalizedText{ TXT_DESCRIPTION, L"Personalizare nativă pentru Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Colțuri drepte ale ferestrelor" },
        LocalizedText{ TXT_BASIC_THEME, L"Bare de titlu Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Ascunde fișierele și folderele care încep cu punct" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Bară de activități compactă" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Folosește controlul volumului din Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Colțuri originale ale ferestrelor" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operația nu a putut fi finalizată." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Exploratorul de fișiere s-a închis pe neașteptate de mai multe ori. Pilox a suspendat "
            L"modificările barei de activități și ale meniurilor contextuale. Încercați din nou?"
        },
        LocalizedText{ TXT_EXIT, L"Ieșire" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Română" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"ro-RO" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UTILIZARE\r\nPilox rulează în zona de notificare. Faceți clic dreapta pe pictograma sa pentru a"
            L" deschide meniul.\r\n\r\nSetări · Ajutor · Despre · Ieșire\r\n\r\nSETĂRI\r\nSalvare\r\nSalvează"
            L" și aplică setările și închide fereastra.\r\n\r\nAnulare\r\nÎnchide setările. Dacă apare o "
            L"întrebare, puteți alege dacă salvați modificările în așteptare.\r\n\r\nAplicare\r\nSalvează și "
            L"aplică setările și păstrează fereastra deschisă.\r\n\r\nRotița deasupra antetelor de file care "
            L"nu încap le derulează fără a schimba fila selectată. Ctrl+Tab trece la fila următoare; "
            L"Ctrl+Shift+Tab trece la fila anterioară.\r\n\r\nFERESTRE\r\nAlt+Tab în stilul Windows 10\r\n"
            L"Apăsați Alt+Tab pentru a comuta între ferestre cu previzualizări. Dezactivarea restabilește "
            L"comutatorul anterior. Necesită Windows 11 x64.\r\n\r\nBară de titlu albastră pentru fereastra "
            L"activă\r\nEvidențiază cu albastru fereastra activă dacă folosește bara de titlu a "
            L"sistemului.\r\n\r\nColțuri drepte ale ferestrelor\r\nÎnlocuiește colțurile rotunjite ale "
            L"ferestrelor cu colțuri drepte. Necesită Windows 11.\r\n\r\n"
            L"Aspectul ferestrelor\r\nOpțiunea „Sistem” restabilește cadrul implicit al ferestrelor. "
            L"Celelalte opțiuni schimbă barele de titlu și cadrele ferestrelor compatibile. Ferestrele de "
            L"foldere din Explorator și ferestrele consolei își păstrează aspectul obișnuit.\r\n\r\nBARĂ DE "
            L"ACTIVITĂȚI\r\nBară de activități compactă\r\nFace bara de activități din Windows 11 mai "
            L"compactă. Dezactivarea sau închiderea restabilește aspectul inițial. Necesită Windows 11 x64."
            L"\r\n\r\nBara de activități compactă activează butoanele mici și ascunde Căutare și Widgeturi. "
            L"Dacă Windows permite politica pentru widgeturi, comutatorul lor rămâne indisponibil cât timp "
            L"bara compactă este activă. În caz contrar, Pilox ascunde widgeturile direct pe bara de "
            L"activități. Dezactivarea restabilește aspectul inițial și disponibilitatea anterioară a "
            L"widgeturilor.\r\n\r\nDacă Exploratorul de fișiere se închide pe neașteptate de mai multe ori, "
            L"Pilox suspendă modificările barei de activități și ale meniurilor contextuale. Faceți clic pe "
            L"notificare pentru a încerca din nou. Celelalte funcții rămân active.\r\n\r\nPilox poate avea "
            L"nevoie de o conexiune la Internet la prima utilizare a barei de activități compacte sau a "
            L"meniului Start compact.\r\n\r\nAnimează săgeata pictogramelor ascunse\r\nDezactivarea lasă "
            L"nemișcată săgeata pictogramelor ascunse.\r\n\r\nPictogramă de microfon în stilul Windows 10\r\n"
            L"Afișează o pictogramă în stilul Windows 10 când microfonul este în uz. Opțiunea este activată "
            L"implicit.\r\n\r\nFolosește controlul volumului din Windows 7\r\nBifat: controlul de volum "
            L"original din Windows 7. Debifat: controlul din Windows 10. Necesită bara de activități "
            L"compactă.\r\n\r\nMENIU START\r\nMeniu Start compact\r\nAfișează un meniu Start cu dale în "
            L"stilul Windows 10. Funcționează cu ambele aspecte ale barei de activități. Dezactivarea sau "
            L"închiderea restabilește modul anterior. Necesită Windows 11 x64.\r\n\r\nDezactivează derularea "
            L"lină\r\nRotița mouse-ului derulează meniul în pași, fără animație.\r\n\r\nAfișează întotdeauna "
            L"barele de defilare\r\nÎn Start compact, barele necesare rămân vizibile fără a trece indicatorul"
            L" peste ele. Dezactivați pentru a urma setarea Windows.\r\n\r\nOferă întotdeauna deschiderea "
            L"locației fișierului\r\nAdaugă comanda în meniul contextual al aplicației dacă Pilox îi poate "
            L"găsi fișierul sau folderul.\r\n\r\nPictograma Setări\r\nAfișează butonul Setări original în "
            L"coloana din stânga a meniului Start compact. Deschide aceleași Setări Windows ca Win+I.\r\n\r\n"
            L"EXPLORATOR\r\nMeniuri contextuale în stilul Windows 10\r\nFolosește meniuri contextuale în stil"
            L" Windows 10 pentru fișiere și foldere. Necesită Windows 11 x64.\r\n\r\nAscunde fișierele și "
            L"folderele care încep cu punct\r\nAscunde în Explorator elementele ale căror nume încep cu "
            L"punct, de exemplu .git. Reîmprospătați folderul după ce schimbați această setare. Activați "
            L"afișarea elementelor ascunse pentru a le vedea.\r\n\r\nExplorer compact în stilul Windows "
            L"10\r\nFerestrele noi au panglica restrânsă și spații mai mici între elemente. Redeschideți "
            L"ferestrele existente pentru a vedea modificarea.\r\n\r\nAscunde titlul și pictograma din "
            L"Explorator\r\nAscunde titlul și pictograma din bara de titlu a ferestrelor de foldere din "
            L"Explorator.\r\n\r\nMICROSOFT EDGE\r\nAceste opțiuni sunt activate implicit. Pilox menține "
            L"setările alese ale browserului cât timp rulează.\r\n\r\nConținut web fără colțuri rotunjite și "
            L"margini\r\nElimină colțurile rotunjite și cadrul interior al paginilor web și ajustează filele "
            L"și bara de adrese. Aplicațiile web cu grafică solicitantă pot funcționa mai lent cu această "
            L"opțiune.\r\n\r\nAscunde distragerile și folosește o pagină de pornire goală\r\nDesprinde "
            L"butonul pentru paginile favorite de pe bara de instrumente și îl menține ascuns cât timp "
            L"această opțiune este activă. Steaua din bara de adrese rămâne disponibilă.\r\n\r\nFolosește "
            L"pagini de pornire și file noi goale. Ascunde Copilot, Rewards, sugestiile de cumpărături și "
            L"previzualizările filelor și suprimă mesajele promoționale și importurile automate din alte "
            L"browsere. Dezactivează și rularea în fundal.\r\n\r\nPăstrează fereastra deschisă la închiderea "
            L"ultimei file\r\nLa închiderea ultimei file cu o pagină web, fereastra normală rămâne deschisă "
            L"cu o filă nouă. Necesită Edge 159 sau mai nou. Nu se aplică ferestrelor InPrivate sau celor "
            L"pentru invitați. Cu filele noi goale activate, fereastra rămâne deschisă și la închiderea filei"
            L" de înlocuire.\r\n\r\nDupă modificarea acestor opțiuni, închideți toate ferestrele Edge și "
            L"redeschideți browserul. Dezactivarea unei opțiuni sau închiderea Pilox restabilește politicile "
            L"salvate ale browserului și comenzile rapide.\r\n\r\nGENERAL\r\nLimba aplicației\r\nAlegeți "
            L"limba din setări. Limba se schimbă imediat ce aplicați setările, iar alegerea se păstrează "
            L"pentru pornirile ulterioare. Inițial se folosește limba interfeței Windows sau engleza "
            L"americană.\r\n\r\nSalvează setările în XML\r\nCând această opțiune este activată, setările și "
            L"pozițiile ferestrelor sunt salvate în %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nPornire "
            L"odată cu Windows\r\nPornește Pilox automat la conectarea în Windows. După mutarea programului "
            L"în alt folder, activați din nou pornirea automată.\r\n\r\nAvertizează despre modificările "
            L"nesalvate\r\nLa închiderea setărilor cu modificări nesalvate se solicită salvarea acestora.\r\n"
            L"\r\nImport XML… / Export XML…\r\nExportul salvează și aplică mai întâi opțiunile curente, apoi "
            L"salvează o copie în fișierul XML ales. Importul înlocuiește opțiunile salvate cu setările "
            L"dintr-un fișier XML și le aplică imediat.\r\n\r\nAJUTOR\r\nApăsați F1 în Setări pentru a "
            L"deschide ajutorul.\r\n\r\nÎn Ajutor și Despre, Ctrl+F deschide căutarea, F3 și Shift+F3 găsesc "
            L"potrivirea următoare și anterioară, iar Ctrl+P deschide imprimarea. Pilox continuă să ruleze "
            L"după închiderea acestor ferestre.\r\n\r\nCaută în textul ferestrei curente Ajutor sau Despre. "
            L"Puteți distinge majusculele de minuscule, căuta cuvinte întregi, limita potrivirile la "
            L"începutul sau sfârșitul liniei, folosi expresii regulate și căuta înapoi.\r\n\r\n"
            L"COMPATIBILITATE\r\nPilox este destinat sistemelor Windows 8, Windows Server 2012 și versiunilor"
            L" ulterioare. Unele funcții necesită Windows 11 x64. Opțiunile neaplicabile sistemului sunt "
            L"estompate și indisponibile."
        },
    }),
    DefineLanguage(LANG_EL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Το Pilox εκτελείται ήδη στην περιοχή ειδοποιήσεων." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Αυτό το πρόγραμμα δεν υποστηρίζει την έκδοση των Windows που εκτελείται στον υπολογιστή σας."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Λήψη απαραίτητων αρχείων…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Γραμμές τίτλου Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Γραμμές τίτλου χωρίς θέμα" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Γραμμές τίτλου Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Γραμμές τίτλου Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Παράθυρα" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Γραμμή εργασιών" },
        LocalizedText{ TXT_START_TAB, L"Μενού Έναρξη" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Εξερεύνηση" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Περιεχόμενο ιστού χωρίς στρογγυλεμένες γωνίες και περιθώρια" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Απόκρυψη περισπασμών και χρήση κενής αρχικής σελίδας" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN,
            L"Διατήρηση του παραθύρου ανοιχτού όταν κλείνει η τελευταία καρτέλα"
        },
        LocalizedText{ TXT_GENERAL_TAB, L"Γενικά" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Εισαγωγή XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Αναζήτηση προς τα πίσω" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Τέλος γραμμής" },
        LocalizedText{ TXT_FIND_FAILED, L"Η αναζήτηση απέτυχε." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Διάκριση πεζών-κεφαλαίων" },
        LocalizedText{ TXT_FIND_NEXT, L"Εύρεση ε&πόμενου" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Το κείμενο δεν βρέθηκε." },
        LocalizedText{ TXT_FIND_REGEX, L"&Κανονική έκφραση" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Κανονική έκφραση: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Αρχή &γραμμής" },
        LocalizedText{ TXT_FIND_TITLE, L"Εύρεση — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Ολόκληρες λέξεις" },
        LocalizedText{ TXT_FIND_WHAT, L"&Εύρεση:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Μπλε γραμμή τίτλου στο ενεργό παράθυρο" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Συμπαγής Εξερεύνηση αρχείων σε στυλ Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Μενού περιβάλλοντος σε στυλ Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Το κείμενο της άδειας χρήσης δεν είναι διαθέσιμο." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Άνοιγμα στο προεπιλεγμένο πρόγραμμα περιήγησης" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Αντιγραφή &διεύθυνσης" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Αντιγραφή &πληροφοριών" },
        LocalizedText{ TXT_DESCRIPTION, L"Εγγενής προσαρμογή των Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Τετράγωνες γωνίες παραθύρων" },
        LocalizedText{ TXT_BASIC_THEME, L"Γραμμές τίτλου Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Απόκρυψη αρχείων και φακέλων που αρχίζουν με τελεία" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Συμπαγής γραμμή εργασιών" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Χρήση του ρυθμιστικού έντασης ήχου των Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Αρχικές γωνίες παραθύρων" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Δεν ήταν δυνατή η ολοκλήρωση της λειτουργίας." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Η Εξερεύνηση αρχείων έκλεισε απροσδόκητα αρκετές φορές. Το Pilox ανέστειλε τις αλλαγές στη "
            L"γραμμή εργασιών και στα μενού περιβάλλοντος. Να γίνει νέα προσπάθεια;"
        },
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
            L"στην προηγούμενη καρτέλα.\r\n\r\nΠΑΡΑΘΥΡΑ\r\nAlt+Tab στο στυλ των Windows 10\r\nΠατήστε Alt+Tab"
            L" για εναλλαγή μεταξύ παραθύρων με προεπισκοπήσεις. Η απενεργοποίηση επαναφέρει την προηγούμενη "
            L"εναλλαγή. Απαιτούνται Windows 11 x64.\r\n\r\nΜπλε γραμμή τίτλου στο ενεργό παράθυρο\r\n"
            L"Επισημαίνει με μπλε το ενεργό παράθυρο όταν χρησιμοποιεί τη γραμμή τίτλου του συστήματος.\r\n"
            L"\r\nΤετράγωνες γωνίες παραθύρων\r\nΑλλάζει τις στρογγυλεμένες γωνίες των παραθύρων σε "
            L"τετράγωνες. Απαιτούνται Windows 11.\r\n\r\nΕμφάνιση παραθύρων\r\nΗ επιλογή «Συστήματος» "
            L"επαναφέρει το πλαίσιο του συστήματος. Οι υπόλοιπες επιλογές αλλάζουν τις γραμμές τίτλου και τα "
            L"περιγράμματα των υποστηριζόμενων παραθύρων. Τα παράθυρα φακέλων στην Εξερεύνηση αρχείων και τα "
            L"παράθυρα κονσόλας διατηρούν τη συνηθισμένη τους εμφάνιση.\r\n\r\n"
            L"ΓΡΑΜΜΗ ΕΡΓΑΣΙΩΝ\r\nΣυμπαγής γραμμή εργασιών\r\nΚάνει τη γραμμή εργασιών των "
            L"Windows 11 πιο συμπαγή. Η απενεργοποίηση ή έξοδος επαναφέρει την αρχική διάταξη. Απαιτούνται "
            L"Windows 11 x64.\r\n\r\nΗ συμπαγής γραμμή εργασιών ενεργοποιεί τα μικρά κουμπιά και κρύβει την "
            L"Αναζήτηση και τα Γραφικά στοιχεία. Αν τα Windows επιτρέπουν την πολιτική για τα γραφικά "
            L"στοιχεία, ο διακόπτης τους παραμένει μη διαθέσιμος όσο λειτουργεί η συμπαγής γραμμή εργασιών. "
            L"Διαφορετικά, το Pilox κρύβει τα γραφικά στοιχεία απευθείας στη γραμμή εργασιών. Η "
            L"απενεργοποίηση επαναφέρει την αρχική διάταξη και την προηγούμενη διαθεσιμότητα των γραφικών "
            L"στοιχείων.\r\n\r\nΑν η Εξερεύνηση αρχείων κλείσει απροσδόκητα αρκετές φορές, το Pilox "
            L"αναστέλλει τις αλλαγές στη γραμμή εργασιών και στα μενού περιβάλλοντος. Κάντε κλικ στην "
            L"ειδοποίηση για να δοκιμάσετε ξανά. Οι υπόλοιπες λειτουργίες παραμένουν ενεργές.\r\n\r\nΤο Pilox"
            L" μπορεί να χρειαστεί σύνδεση στο Διαδίκτυο την πρώτη φορά που χρησιμοποιείτε τη συμπαγή γραμμή "
            L"εργασιών ή το συμπαγές μενού Έναρξη.\r\n\r\nΚίνηση του βέλους κρυφών εικονιδίων\r\nΗ "
            L"απενεργοποίηση αφήνει ακίνητο το βέλος των κρυφών εικονιδίων.\r\n\r\nΕικονίδιο μικροφώνου στο "
            L"στιλ των Windows 10\r\nΕμφανίζει εικονίδιο στο στιλ των Windows 10 όταν χρησιμοποιείται το "
            L"μικρόφωνο. Η επιλογή είναι ενεργοποιημένη από προεπιλογή.\r\n\r\nΧρήση του ρυθμιστικού έντασης "
            L"ήχου των Windows 7\r\nΕπιλεγμένο: ο αρχικός έλεγχος έντασης των Windows 7. Μη επιλεγμένο: ο "
            L"έλεγχος των Windows 10. Απαιτεί τη συμπαγή γραμμή εργασιών.\r\n\r\nΜΕΝΟΥ ΕΝΑΡΞΗ\r\nΣυμπαγές "
            L"μενού Έναρξη\r\nΕμφανίζει μενού Έναρξη με πλακίδια στο στιλ των Windows 10. Λειτουργεί και με "
            L"τις δύο διατάξεις της γραμμής εργασιών. Η απενεργοποίηση ή η έξοδος επαναφέρει την προηγούμενη "
            L"λειτουργία. Απαιτούνται Windows 11 x64.\r\n\r\nΑπενεργοποίηση ομαλής κύλισης\r\nΟ τροχός του "
            L"ποντικιού μετακινεί το μενού βηματικά, χωρίς κίνηση μετάβασης.\r\n\r\nΝα εμφανίζονται πάντα οι "
            L"γραμμές κύλισης\r\nΟι απαραίτητες γραμμές κύλισης στη συμπαγή Έναρξη παραμένουν ορατές χωρίς "
            L"κατάδειξη. Απενεργοποιήστε το για να ακολουθείται η ρύθμιση των Windows.\r\n\r\nΝα προσφέρεται "
            L"πάντα άνοιγμα της θέσης αρχείου\r\nΠροσθέτει την εντολή στο μενού δεξιού κλικ της εφαρμογής, "
            L"όταν το Pilox μπορεί να βρει το αρχείο ή τον φάκελό της.\r\n\r\nΕικονίδιο Ρυθμίσεων\r\n"
            L"Εμφανίζει το αρχικό κουμπί Ρυθμίσεων στην αριστερή στήλη της συμπαγούς Έναρξης. Ανοίγει τις "
            L"ίδιες Ρυθμίσεις των Windows με το Win+I.\r\n\r\nΕΞΕΡΕΥΝΗΣΗ\r\nΜενού περιβάλλοντος σε στυλ "
            L"Windows 10\r\nΧρησιμοποιεί μενού περιβάλλοντος σε στυλ Windows 10 για αρχεία και φακέλους. "
            L"Απαιτούνται Windows 11 x64.\r\n\r\nΑπόκρυψη αρχείων και φακέλων που αρχίζουν με τελεία\r\n"
            L"Αποκρύπτει στην Εξερεύνηση αρχείων στοιχεία με όνομα που αρχίζει με τελεία, όπως το .git. "
            L"Ανανεώστε τον φάκελο μετά την αλλαγή της ρύθμισης. Ενεργοποιήστε την εμφάνιση κρυφών στοιχείων "
            L"για να τα δείτε.\r\n\r\nΣυμπαγής Εξερεύνηση αρχείων σε στυλ Windows 10\r\nΤα νέα παράθυρα "
            L"έχουν συμπτυγμένη κορδέλα και μικρότερα διαστήματα μεταξύ των στοιχείων. Ανοίξτε ξανά τα "
            L"υπάρχοντα παράθυρα για να δείτε την αλλαγή.\r\n\r\nΑπόκρυψη τίτλου και εικονιδίου "
            L"Εξερεύνησης\r\nΑποκρύπτει τον τίτλο και το εικονίδιο στις γραμμές τίτλου των παραθύρων φακέλων "
            L"της Εξερεύνησης.\r\n\r\nMICROSOFT EDGE\r\nΑυτές οι επιλογές είναι ενεργές από προεπιλογή. Το "
            L"Pilox διατηρεί τις επιλεγμένες ρυθμίσεις του προγράμματος περιήγησης όσο εκτελείται.\r\n\r\n"
            L"Περιεχόμενο ιστού χωρίς στρογγυλεμένες γωνίες και περιθώρια\r\nΑφαιρεί τις στρογγυλεμένες "
            L"γωνίες και το εσωτερικό πλαίσιο των ιστοσελίδων και προσαρμόζει τις καρτέλες και τη γραμμή "
            L"διευθύνσεων. Οι εφαρμογές ιστού με απαιτητικά γραφικά μπορεί να είναι πιο αργές.\r\n\r\n"
            L"Απόκρυψη περισπασμών και χρήση κενής αρχικής σελίδας\r\nΞεκαρφιτσώνει το κουμπί Αγαπημένα από "
            L"τη γραμμή εργαλείων και το διατηρεί κρυφό όσο είναι ενεργή αυτή η επιλογή. Το αστέρι στη γραμμή"
            L" διευθύνσεων παραμένει διαθέσιμο.\r\n\r\n"
            L"Χρησιμοποιεί κενές αρχικές σελίδες και νέες καρτέλες. Κρύβει τα Copilot και Rewards, "
            L"τις προτάσεις αγορών και τις προεπισκοπήσεις καρτελών και καταστέλλει διαφημιστικά μηνύματα και"
            L" αυτόματες εισαγωγές από άλλα προγράμματα περιήγησης. Απενεργοποιεί επίσης την εκτέλεση στο "
            L"παρασκήνιο.\r\n\r\nΔιατήρηση του παραθύρου ανοιχτού όταν κλείνει η τελευταία καρτέλα\r\nΤο "
            L"κλείσιμο της τελευταίας καρτέλας ιστοσελίδας αφήνει το κανονικό παράθυρο ανοιχτό με νέα "
            L"καρτέλα. Απαιτεί Edge 159 ή νεότερο. Δεν ισχύει για InPrivate ή παράθυρα επισκέπτη. Με ενεργές "
            L"τις κενές νέες καρτέλες, το παράθυρο παραμένει ανοιχτό και όταν κλείνει η καρτέλα "
            L"αντικατάστασης.\r\n\r\nΜετά τις αλλαγές, κλείστε όλα τα παράθυρα του Edge και ανοίξτε ξανά το "
            L"πρόγραμμα περιήγησης. Η απενεργοποίηση μιας επιλογής ή το κλείσιμο του Pilox επαναφέρει τις "
            L"αποθηκευμένες πολιτικές του προγράμματος περιήγησης και τις συντομεύσεις.\r\n\r\nΓΕΝΙΚΑ\r\n"
            L"Γλώσσα εφαρμογής\r\nΕπιλέξτε γλώσσα από τις ρυθμίσεις. Η γλώσσα αλλάζει μόλις εφαρμόσετε τις "
            L"ρυθμίσεις και η επιλογή διατηρείται για τις επόμενες εκκινήσεις. Αρχικά χρησιμοποιείται η "
            L"γλώσσα των Windows ή τα αγγλικά ΗΠΑ.\r\n\r\nΑποθήκευση ρυθμίσεων σε XML\r\nΌταν η επιλογή είναι"
            L" ενεργή, οι ρυθμίσεις και οι θέσεις των παραθύρων αποθηκεύονται στο "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nΕκκίνηση με τα Windows\r\nΞεκινά αυτόματα το "
            L"Pilox όταν συνδέεστε στα Windows. Αν μετακινήσετε το πρόγραμμα σε άλλον φάκελο, ενεργοποιήστε "
            L"ξανά την αυτόματη εκκίνηση.\r\n\r\nΠροειδοποίηση για μη αποθηκευμένες αλλαγές\r\nΤο κλείσιμο "
            L"των ρυθμίσεων με μη αποθηκευμένες αλλαγές ζητά την αποθήκευσή τους.\r\n\r\nΕισαγωγή XML… / "
            L"Εξαγωγή XML…\r\nΗ εξαγωγή αποθηκεύει και εφαρμόζει πρώτα τις τρέχουσες επιλογές και έπειτα "
            L"αποθηκεύει ένα αντίγραφο στο επιλεγμένο αρχείο XML. Η εισαγωγή αντικαθιστά τις αποθηκευμένες "
            L"επιλογές με ρυθμίσεις από αρχείο XML και τις εφαρμόζει αμέσως.\r\n\r\nΒΟΗΘΕΙΑ\r\nΠατήστε F1 "
            L"στις Ρυθμίσεις για να ανοίξετε τη Βοήθεια.\r\n\r\nΣτη Βοήθεια και τις Πληροφορίες, το Ctrl+F "
            L"ανοίγει την αναζήτηση, τα F3 και Shift+F3 βρίσκουν την επόμενη και την προηγούμενη αντιστοιχία "
            L"και το Ctrl+P ανοίγει την εκτύπωση. Το κλείσιμο αυτών των παραθύρων δεν τερματίζει το Pilox."
            L"\r\n\r\nΑναζητά στο κείμενο του τρέχοντος παραθύρου Βοήθειας ή Πληροφοριών. Μπορείτε να κάνετε "
            L"διάκριση πεζών-κεφαλαίων, να αναζητήσετε ολόκληρες λέξεις, να περιορίσετε τις αντιστοιχίες στην"
            L" αρχή ή το τέλος γραμμής, να χρησιμοποιήσετε κανονικές εκφράσεις και να αναζητήσετε προς τα "
            L"πίσω.\r\n\r\nΣΥΜΒΑΤΟΤΗΤΑ\r\nΤο Pilox προορίζεται για Windows 8, Windows Server 2012 και "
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
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Naslovne trake Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Naslovne trake Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Traka zadataka" },
        LocalizedText{ TXT_START_TAB, L"Meni Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Istraživač" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web sadržaj bez zaobljenih uglova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće funkcije i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ostavi prozor otvoren nakon zatvaranja posljednje kartice" },
        LocalizedText{ TXT_GENERAL_TAB, L"Općenito" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Uvezi XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži &unazad" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Kraj reda" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraga nije uspjela." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"&Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni &izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regularni izraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"P&očetak reda" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"&Traži:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Plava naslovna traka aktivnog prozora" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktni preglednik datoteka u stilu Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontekstni meniji u stilu Windowsa 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Istraživača" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Tekst licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u podrazumijevanom pregledniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &informacije" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagođavanje Windowsa." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri uglovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i mape čiji naziv počinje tačkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna traka zadataka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi kontrolu glasnoće iz Windowsa 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni uglovi prozora" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Istraživač se više puta neočekivano zatvorio. Pilox je privremeno obustavio izmjene trake "
            L"zadataka i kontekstnih menija. Pokušati ponovo?"
        },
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
            L"prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10\r\nPritisnite Alt+Tab da "
            L"prelazite s jednog prozora na drugi uz pretpregled. Isključivanje vraća prethodni prebacivač. "
            L"Zahtijeva Windows 11 x64.\r\n\r\nPlava naslovna traka aktivnog prozora\r\nIstiče aktivni "
            L"prozor plavom bojom ako koristi sistemsku naslovnu traku.\r\n\r\nOštri uglovi prozora\r\n"
            L"Mijenja zaobljene uglove prozora u oštre. Zahtijeva Windows 11.\r\n\r\nIzgled prozora\r\n"
            L"„Sistemski“ vraća sistemski okvir. Ostale opcije mijenjaju naslovne trake i okvire podržanih "
            L"prozora. Prozori mapa u Istraživaču i prozori konzole zadržavaju uobičajeni izgled.\r\n\r\n"
            L"TRAKA ZADATAKA\r\nKompaktna traka zadataka\r\nSmanjuje traku zadataka u Windowsu 11. "
            L"Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.\r\n\r\nKompaktna "
            L"traka zadataka uključuje malu dugmad i skriva pretragu i widgete. Ako Windows dopušta pravilo "
            L"za widgete, njihov prekidač nije dostupan dok radi kompaktna traka. U suprotnom ih Pilox skriva"
            L" direktno na traci zadataka. Isključivanje vraća izvorni raspored trake i prethodnu dostupnost "
            L"widgeta.\r\n\r\nAko se Istraživač više puta neočekivano zatvori, Pilox privremeno obustavlja "
            L"izmjene trake zadataka i kontekstnih menija. Kliknite na obavijest da pokušate ponovo. Ostale "
            L"funkcije i dalje rade.\r\n\r\nPilox može trebati vezu s Internetom pri prvoj upotrebi kompaktne"
            L" trake zadataka ili kompaktnog menija Start.\r\n\r\n"
            L"Animiraj strelicu skrivenih ikona\r\nIsključivanje ostavlja strelicu skrivenih "
            L"ikona nepomičnom.\r\n\r\nIkona mikrofona u stilu Windowsa 10\r\nPrikazuje ikonu u stilu "
            L"Windowsa 10 dok se mikrofon koristi. Opcija je uključena prema zadanim postavkama.\r\n\r\n"
            L"Koristi kontrolu glasnoće iz Windowsa 7\r\nOznačeno: izvorna kontrola glasnoće iz Windowsa 7. "
            L"Neoznačeno: kontrola iz Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\nMENI START\r\n"
            L"Kompaktni meni Start\r\nPrikazuje meni Start s pločicama u stilu Windowsa 10. Radi s oba "
            L"rasporeda trake zadataka. Isključivanje ili izlazak vraća prethodni režim. Zahtijeva Windows 11"
            L" x64.\r\n\r\nIsključi glatko pomicanje\r\nTočkić miša pomjera meni u koracima, bez animacije."
            L"\r\n\r\nUvijek prikazuj klizače\r\nPotrebni klizači u kompaktnom Startu ostaju vidljivi bez "
            L"prelaska pokazivačem. Isključite za korištenje postavke Windowsa.\r\n\r\nUvijek ponudi "
            L"otvaranje lokacije datoteke\r\nDodaje naredbu u kontekstni meni aplikacije ako Pilox može "
            L"pronaći njenu datoteku ili mapu.\r\n\r\nIkona postavki\r\nPrikazuje izvorno dugme postavki u "
            L"lijevoj koloni kompaktnog Starta. Otvara iste postavke Windowsa kao Win+I.\r\n\r\nISTRAŽIVAČ"
            L"\r\nKontekstni meniji u stilu Windowsa 10\r\nKoristi kontekstne menije u stilu Windowsa 10 za "
            L"datoteke i mape. Zahtijeva Windows 11 x64.\r\n\r\nSakrij datoteke i mape čiji naziv počinje "
            L"tačkom\r\nSkriva u Istraživaču stavke čiji naziv počinje tačkom, kao što je .git. Osvježite "
            L"mapu nakon promjene postavke. Uključite prikaz skrivenih stavki da biste ih vidjeli.\r\n\r\n"
            L"Kompaktni preglednik datoteka u stilu Windowsa 10\r\nNovi prozori imaju skupljenu vrpcu i "
            L"manji razmak između stavki. Ponovo otvorite postojeće prozore da vidite promjenu.\r\n\r\n"
            L"Sakrij naslov i ikonu Istraživača\r\nSkriva naslov i ikonu na naslovnoj traci prozora mapa u "
            L"Istraživaču.\r\n\r\nMICROSOFT EDGE\r\nOve opcije su podrazumijevano uključene. Pilox održava "
            L"izabrane postavke preglednika dok radi.\r\n\r\nWeb sadržaj bez zaobljenih uglova i margina\r\n"
            L"Uklanja zaobljene uglove i unutrašnji okvir web-stranica i prilagođava kartice i adresnu traku."
            L" Grafički zahtjevne web-aplikacije mogu raditi sporije uz ovu opciju.\r\n\r\nSakrij ometajuće "
            L"funkcije i koristi praznu početnu stranicu\r\nOtkači dugme Favoriti s alatne trake i drži ga "
            L"skrivenim dok je ova opcija uključena. Zvjezdica u adresnoj traci ostaje dostupna.\r\n\r\n"
            L"Koristi prazne početne stranice i nove kartice. Skriva Copilot, Rewards, prijedloge za kupovinu"
            L" i preglede kartica te potiskuje promotivne poruke i automatski uvoz iz drugih preglednika. "
            L"Isključuje i rad u pozadini.\r\n\r\nOstavi prozor otvoren nakon zatvaranja posljednje kartice"
            L"\r\nZatvaranje posljednje kartice s web-stranicom ostavlja običan prozor otvoren s novom "
            L"karticom. Zahtijeva Edge 159 ili noviji. Ne odnosi se na InPrivate ili prozore gosta. Kada su "
            L"uključene prazne nove kartice, prozor ostaje otvoren i nakon zatvaranja zamjenske kartice.\r\n"
            L"\r\nNakon promjene ovih opcija zatvorite sve prozore Edgea i ponovo otvorite preglednik. "
            L"Isključivanje opcije ili zatvaranje Piloxa vraća sačuvana pravila preglednika i prečice.\r\n"
            L"\r\nOPĆENITO\r\nJezik programa\r\nOdaberite jezik u postavkama. Jezik se mijenja čim "
            L"primijenite postavke, a izbor se čuva za naredna pokretanja. Prvi put koristi se jezik Windows "
            L"interfejsa ili američki engleski.\r\n\r\nČuvaj postavke u XML formatu\r\nKada je ova opcija "
            L"uključena, postavke i položaji prozora čuvaju se u %AppData%\\FortSoft\\Pilox\\settings.xml."
            L"\r\n\r\nPokreni uz Windows\r\nAutomatski pokreće Pilox nakon prijave u Windows. Nakon "
            L"premještanja programa u drugu fasciklu ponovo uključite automatsko pokretanje.\r\n\r\nUpozori "
            L"na nesačuvane promjene\r\nPri zatvaranju postavki s nesačuvanim promjenama postavlja se pitanje"
            L" o čuvanju.\r\n\r\nUvezi XML… / Izvezi XML…\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a"
            L" zatim čuva njihovu kopiju u odabranu XML datoteku. Uvoz zamjenjuje sačuvane opcije postavkama "
            L"iz XML datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Postavkama da otvorite "
            L"pomoć.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i "
            L"prethodno podudaranje, a Ctrl+P otvara štampanje. Pilox nastavlja raditi nakon zatvaranja ovih "
            L"prozora.\r\n\r\nPretražuje tekst u trenutnom prozoru Pomoć ili O programu. Možete razlikovati "
            L"velika i mala slova, tražiti cijele riječi, ograničiti podudaranje na početak ili kraj reda, "
            L"koristiti regularne izraze i pretraživati unazad.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen "
            L"za Windows 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije "
            L"koje nisu primjenjive na sistem su sive i nedostupne."
        },
    }),
    DefineLanguage(LANG_HR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox je već pokrenut u području obavijesti." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ovaj program ne podržava inačicu sustava Windows koja se izvodi na vašem računalu."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Preuzimanje potrebnih datoteka…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Naslovne trake Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Naslovne trake Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Programska traka" },
        LocalizedText{ TXT_START_TAB, L"Izbornik Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Eksplorer" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web-sadržaj bez zaobljenih kutova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće značajke i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ostavi prozor otvoren nakon zatvaranja posljednje kartice" },
        LocalizedText{ TXT_GENERAL_TAB, L"Općenito" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Uvezi XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži &unatrag" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Kraj retka" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraživanje nije uspjelo." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"&Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni &izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regularni izraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"P&očetak retka" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"&Traži:" },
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
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab u stilu sustava Windows 10" },
        LocalizedText{ TXT_BLUE_TITLE, L"Plava naslovna traka aktivnog prozora" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Sažeti Eksplorer za datoteke u stilu sustava Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontekstni izbornici u stilu sustava Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Eksplorera" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Tekst licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u zadanom pregledniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &informacije" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorna prilagodba sustava Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri kutovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i mape čiji naziv počinje točkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna programska traka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi kontrolu glasnoće iz sustava Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni kutovi prozora" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Nije moguće dovršiti radnju." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Eksplorer za datoteke nekoliko se puta neočekivano zatvorio. Pilox je privremeno obustavio "
            L"prilagodbe programske trake i kontekstnih izbornika. Pokušati ponovno?"
        },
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
            L"prelazi na prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu sustava Windows 10\r\n"
            L"Pritisnite Alt+Tab za prebacivanje između prozora uz pretpregled. Isključivanje vraća prethodni"
            L" prebacivač. Zahtijeva Windows 11 x64.\r\n\r\nPlava naslovna traka aktivnog prozora\r\nIstiče "
            L"aktivni prozor plavom bojom ako koristi naslovnu traku sustava.\r\n\r\nOštri kutovi prozora\r\n"
            L"Mijenja zaobljene kutove prozora u oštre. Zahtijeva Windows 11.\r\n\r\nIzgled prozora\r\n"
            L"„Sistemski” vraća okvir sustava. Ostale mogućnosti mijenjaju naslovne trake i okvire podržanih "
            L"prozora. Prozori mapa u Eksploreru i prozori konzole zadržavaju uobičajeni izgled.\r\n\r\n"
            L"PROGRAMSKA TRAKA\r\nKompaktna programska traka\r\nSmanjuje programsku traku u sustavu Windows "
            L"11. Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.\r\n\r\n"
            L"Kompaktna programska traka uključuje male gumbe i skriva pretraživanje i widgete. Ako Windows "
            L"dopušta pravilo za widgete, njihov prekidač nije dostupan dok radi kompaktna traka. U suprotnom"
            L" ih Pilox skriva izravno na programskoj traci. Isključivanje vraća izvorni raspored trake i "
            L"prethodnu dostupnost widgeta.\r\n\r\n"
            L"Ako se Eksplorer za datoteke više puta neočekivano zatvori, Pilox privremeno obustavlja"
            L" prilagodbe programske trake i kontekstnih izbornika. Kliknite obavijest da biste pokušali "
            L"ponovno. Ostale funkcije i dalje rade.\r\n\r\nPilox može trebati vezu s Internetom pri prvoj "
            L"upotrebi kompaktne programske trake ili kompaktnog izbornika Start.\r\n\r\nAnimiraj strelicu "
            L"skrivenih ikona\r\nIsključivanje ostavlja strelicu skrivenih ikona nepomičnom.\r\n\r\nIkona "
            L"mikrofona u stilu sustava Windows 10\r\nPrikazuje ikonu u stilu sustava Windows 10 dok se "
            L"mikrofon koristi. Mogućnost je uključena prema zadanim postavkama.\r\n\r\nKoristi kontrolu "
            L"glasnoće iz sustava Windows 7\r\nOznačeno: izvorna kontrola glasnoće iz sustava Windows 7. "
            L"Neoznačeno: kontrola iz sustava Windows 10. Zahtijeva kompaktnu programsku traku.\r\n\r\n"
            L"IZBORNIK START\r\nKompaktni izbornik Start\r\nPrikazuje izbornik Start s pločicama u stilu "
            L"sustava Windows 10. Radi s oba rasporeda programske trake. Isključivanje ili izlazak vraća "
            L"prethodni način rada. Zahtijeva Windows 11 x64.\r\n\r\nIsključi glatko pomicanje\r\nKotačić "
            L"miša pomiče izbornik u koracima, bez animacije.\r\n\r\nUvijek prikazuj klizače\r\nPotrebni "
            L"klizači u kompaktnom Startu ostaju vidljivi bez prelaska pokazivačem. Isključite za primjenu "
            L"postavke sustava Windows.\r\n\r\nUvijek ponudi otvaranje mjesta datoteke\r\nDodaje naredbu u "
            L"kontekstni izbornik aplikacije ako Pilox može pronaći njezinu datoteku ili mapu.\r\n\r\nIkona "
            L"Postavki\r\nPrikazuje izvorni gumb Postavki u lijevom stupcu kompaktnog Starta. Otvara iste "
            L"postavke sustava Windows kao Win+I.\r\n\r\nEKSPLORER\r\nKontekstni izbornici u stilu sustava "
            L"Windows 10\r\nKoristi kontekstne izbornike u stilu Windowsa 10 za datoteke i mape. Zahtijeva "
            L"Windows 11 x64.\r\n\r\nSakrij datoteke i mape čiji naziv počinje točkom\r\nSakriva u Eksploreru"
            L" stavke čiji naziv počinje točkom, kao što je .git. Osvježite mapu nakon promjene postavke. "
            L"Uključite prikaz skrivenih stavki da biste ih vidjeli.\r\n\r\nSažeti Eksplorer za datoteke u "
            L"stilu sustava Windows 10\r\nNovi prozori imaju sažetu vrpcu i manji razmak između stavki. "
            L"Ponovno otvorite postojeće prozore da biste vidjeli promjenu.\r\n\r\nSakrij naslov i ikonu "
            L"Eksplorera\r\nSkriva naslov i ikonu na naslovnoj traci prozora mapa u Eksploreru.\r\n\r\n"
            L"MICROSOFT EDGE\r\nOve su mogućnosti uključene prema zadanim postavkama. Pilox održava odabrane "
            L"postavke preglednika dok je pokrenut.\r\n\r\nWeb-sadržaj bez zaobljenih kutova i margina\r\n"
            L"Uklanja zaobljene kutove i unutarnji okvir web-stranica te prilagođava kartice i adresnu traku."
            L" Grafički zahtjevne web-aplikacije mogu raditi sporije uz ovu mogućnost.\r\n\r\nSakrij "
            L"ometajuće značajke i koristi praznu početnu stranicu\r\nOtkvači gumb Favoriti s alatne trake i "
            L"drži ga skrivenim dok je ova mogućnost uključena. Zvjezdica u adresnoj traci ostaje "
            L"dostupna.\r\n\r\n"
            L"Upotrebljava prazne početne stranice i nove kartice. Skriva Copilot, Rewards, prijedloge za "
            L"kupnju i pretpreglede kartica te suzbija promotivne poruke i automatski uvoz iz drugih "
            L"preglednika. Isključuje i rad u pozadini.\r\n\r\nOstavi prozor otvoren nakon zatvaranja "
            L"posljednje kartice\r\nZatvaranjem posljednje kartice s web-stranicom običan prozor ostaje "
            L"otvoren s novom karticom. Zahtijeva Edge 159 ili noviji. Ne odnosi se na InPrivate ili prozore "
            L"gosta. Kada su uključene prazne nove kartice, prozor ostaje otvoren i nakon zatvaranja "
            L"zamjenske kartice.\r\n\r\nNakon promjene ovih mogućnosti zatvorite sve prozore Edgea i ponovno "
            L"otvorite preglednik. Isključivanje mogućnosti ili zatvaranje Piloxa vraća spremljena pravila "
            L"preglednika i prečace.\r\n\r\nOPĆENITO\r\nJezik programa\r\nOdaberite jezik u postavkama. Jezik"
            L" se mijenja čim primijenite postavke, a odabir se sprema za buduća pokretanja. Prvi se put "
            L"koristi jezik sučelja Windowsa ili američki engleski.\r\n\r\nSpremaj postavke u XML formatu\r\n"
            L"Kada je ova mogućnost uključena, postavke i položaji prozora spremaju se u "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nPokreni sa sustavom Windows\r\nAutomatski "
            L"pokreće Pilox nakon prijave u Windows. Nakon premještanja programa u drugu mapu ponovno "
            L"uključite automatsko pokretanje.\r\n\r\nUpozori na nespremljene promjene\r\nPri zatvaranju "
            L"postavki s nespremljenim promjenama postavlja se pitanje o spremanju.\r\n\r\nUvezi XML… / "
            L"Izvezi XML…\r\nIzvoz prvo sprema i primjenjuje trenutačne mogućnosti, a zatim sprema njihovu "
            L"kopiju u odabranu XML datoteku. Uvoz zamjenjuje spremljene mogućnosti postavkama iz XML "
            L"datoteke i odmah ih primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Postavkama za otvaranje "
            L"pomoći.\r\n\r\nU Pomoći i O programu Ctrl+F otvara pretraživanje, F3 i Shift+F3 pronalaze "
            L"sljedeće i prethodno podudaranje, a Ctrl+P otvara ispis. Pilox nastavlja raditi nakon "
            L"zatvaranja tih prozora.\r\n\r\nPretražuje tekst u trenutačnom prozoru Pomoć ili O programu. "
            L"Možete razlikovati velika i mala slova, tražiti cijele riječi, ograničiti podudaranje na "
            L"početak ili kraj retka, koristiti regularne izraze i pretraživati unatrag.\r\n\r\n"
            L"KOMPATIBILNOST\r\nPilox je namijenjen za Windows 8, Windows Server 2012 i novije. Neke funkcije"
            L" zahtijevaju Windows 11 x64. Mogućnosti koje nisu primjenjive na sustav sive su i nedostupne."
        },
    }),
    DefineLanguage(LANG_SL, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox se že izvaja v območju za obvestila." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ta program ne podpira različice sistema Windows, ki se izvaja v vašem računalniku."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Prenašanje potrebnih datotek…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Naslovne vrstice Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne vrstice brez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Naslovne vrstice Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Naslovne vrstice Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Uvozi XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Išči n&azaj" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Konec vrstice" },
        LocalizedText{ TXT_FIND_FAILED, L"Iskanje ni uspelo." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Razlikuj velike in male črke" },
        LocalizedText{ TXT_FIND_NEXT, L"&Najdi naslednje" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Besedila ni mogoče najti." },
        LocalizedText{ TXT_FIND_REGEX, L"R&egularni izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regularni izraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Začetek vrstice" },
        LocalizedText{ TXT_FIND_TITLE, L"Najdi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Samo cele besede" },
        LocalizedText{ TXT_FIND_WHAT, L"&Išči:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Modra naslovna vrstica aktivnega okna" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Strnjeni Raziskovalec v slogu sistema Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Priročni meniji v slogu sistema Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Besedilo licence ni na voljo." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Odpri v privzetem brskalniku" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &naslov" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &podatke" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagajanje sistema Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Ostri vogali oken" },
        LocalizedText{ TXT_BASIC_THEME, L"Naslovne vrstice Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Skrij datoteke in mape, katerih ime se začne s piko" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna opravilna vrstica" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Uporabi kontrolnik glasnosti iz sistema Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Prvotni vogali oken" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Dejanja ni bilo mogoče dokončati." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Raziskovalec se je večkrat nepričakovano zaprl. Pilox je začasno ustavil prilagajanje opravilne"
            L" vrstice in priročnih menijev. Ali želite poskusiti znova?"
        },
        LocalizedText{ TXT_EXIT, L"Izhod" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Slovenščina" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"sl-SI" },
        LocalizedText{ TXT_HELP_TEXT,
            L"UPORABA\r\nPilox deluje v območju za obvestila. Z desnim klikom njegove ikone odprete meni.\r\n"
            L"\r\nNastavitve · Pomoč · O programu · Izhod\r\n\r\nNASTAVITVE\r\nShrani\r\nShrani in uveljavi "
            L"nastavitve ter zapre okno.\r\n\r\nPrekliči\r\nZapre nastavitve. Če se prikaže vprašanje, lahko "
            L"spremembe shranite ali zavržete.\r\n\r\nUporabi\r\nShrani in uveljavi nastavitve ter pusti okno"
            L" odprto.\r\n\r\nMiškino kolesce nad glavami zavihkov, ki ne gredo v prostor, premika glave brez"
            L" spremembe izbranega zavihka. Ctrl+Tab preklopi na naslednji zavihek; Ctrl+Shift+Tab preklopi "
            L"na prejšnji zavihek.\r\n\r\nOKNA\r\nAlt+Tab v slogu sistema Windows 10\r\nPritisnite Alt+Tab za"
            L" preklapljanje med okni s predogledi. Izklop obnovi prejšnji preklopnik. Zahteva Windows 11 "
            L"x64.\r\n\r\nModra naslovna vrstica aktivnega okna\r\nAktivno okno označi modro, če uporablja "
            L"sistemsko naslovno vrstico.\r\n\r\nOstri vogali oken\r\nSpremeni zaobljene vogale oken v "
            L"ostre. Zahteva Windows 11.\r\n\r\nVidez oken\r\nMožnost »Sistemski« obnovi sistemski okvir. "
            L"Druge možnosti spremenijo naslovne vrstice in okvirje podprtih oken. Okna map v Raziskovalcu in"
            L" okna konzole ohranijo običajen videz.\r\n\r\nOPRAVILNA VRSTICA\r\nKompaktna opravilna "
            L"vrstica\r\nZmanjša opravilno vrstico sistema Windows 11. Izklop ali izhod obnovi prvotno "
            L"postavitev. Zahteva Windows 11 x64.\r\n\r\n"
            L"Kompaktna opravilna vrstica vklopi majhne gumbe ter skrije iskanje in pripomočke. Če "
            L"Windows dovoli pravilnik za pripomočke, njihovo stikalo med delovanjem kompaktne vrstice ni na "
            L"voljo. Sicer Pilox skrije pripomočke neposredno v opravilni vrstici. Izklop obnovi prvotno "
            L"postavitev vrstice in prejšnjo razpoložljivost pripomočkov.\r\n\r\nČe se Raziskovalec večkrat "
            L"nepričakovano zapre, Pilox začasno ustavi prilagajanje opravilne vrstice in priročnih menijev. "
            L"Za ponovni poskus kliknite obvestilo. Druge funkcije delujejo naprej.\r\n\r\nPilox bo ob prvi "
            L"uporabi kompaktne opravilne vrstice ali strnjenega menija Start morda potreboval povezavo z "
            L"Internetom.\r\n\r\nAnimiraj puščico skritih ikon\r\nČe možnost izklopite, ostane puščica "
            L"skritih ikon nepremična.\r\n\r\nIkona mikrofona v slogu sistema Windows 10\r\nMed uporabo "
            L"mikrofona prikaže ikono v slogu sistema Windows 10. Možnost je privzeto vklopljena.\r\n\r\n"
            L"Uporabi kontrolnik glasnosti iz sistema Windows 7\r\nOznačeno: izvirni nadzor glasnosti iz "
            L"sistema Windows 7. Neoznačeno: nadzor iz sistema Windows 10. Zahteva strnjeno opravilno "
            L"vrstico.\r\n\r\nMENI START\r\nStrnjen meni Start\r\nPrikaže meni Start s ploščicami v slogu "
            L"sistema Windows 10. Deluje z obema postavitvama opravilne vrstice. Izklop ali izhod obnovi "
            L"prejšnji način. Zahteva Windows 11 x64.\r\n\r\nOnemogoči gladko pomikanje\r\nMiškino kolesce "
            L"pomika meni po korakih, brez animacije.\r\n\r\nVedno pokaži drsne trakove\r\nPotrebni drsni "
            L"trakovi v strnjenem meniju Start ostanejo vidni brez kazalca miške nad njimi. Izklopite za "
            L"uporabo nastavitve sistema Windows.\r\n\r\nVedno ponudi odpiranje mesta datoteke\r\nDoda ukaz v"
            L" priročni meni aplikacije, če Pilox lahko najde njeno datoteko ali mapo.\r\n\r\nIkona "
            L"Nastavitev\r\nPrikaže izvirni gumb Nastavitev v levem stolpcu strnjenega menija Start. Odpre "
            L"iste nastavitve sistema Windows kot Win+I.\r\n\r\nRAZISKOVALEC\r\nPriročni meniji v slogu "
            L"sistema Windows 10\r\nZa datoteke in mape uporablja priročne menije v slogu sistema Windows 10."
            L" Zahteva Windows 11 x64.\r\n\r\nSkrij datoteke in mape, katerih ime se začne s piko\r\nV "
            L"Raziskovalcu skrije elemente, katerih ime se začne s piko, na primer .git. Po spremembi "
            L"nastavitve osvežite mapo. Za ogled vklopite prikaz skritih elementov.\r\n\r\nStrnjeni "
            L"Raziskovalec v slogu sistema Windows 10\r\nV novih oknih je trak strnjen, razmiki med elementi "
            L"pa so manjši. Če želite videti spremembo, znova odprite obstoječa okna.\r\n\r\nSkrij naslov in "
            L"ikono Raziskovalca\r\nSkrije naslov in ikono v naslovnih vrsticah oken map Raziskovalca.\r\n"
            L"\r\nMICROSOFT EDGE\r\nTe možnosti so privzeto vključene. Pilox med delovanjem ohranja izbrane "
            L"nastavitve brskalnika.\r\n\r\nSpletna vsebina brez zaobljenih vogalov in robov\r\nOdstrani "
            L"zaobljene vogale in notranji okvir spletnih strani ter prilagodi zavihke in naslovno vrstico. "
            L"Grafično zahtevne spletne aplikacije lahko s to možnostjo delujejo počasneje.\r\n\r\nSkrij "
            L"moteče funkcije in uporabi prazno domačo stran\r\nOdpne gumb Priljubljene iz orodne vrstice in "
            L"ga ohrani skritega, dokler je ta možnost vklopljena. Zvezdica v naslovni vrstici ostane na "
            L"voljo.\r\n\r\nUporablja prazne začetne strani in nove zavihke. Skrije Copilot, Rewards, "
            L"nakupovalne predloge in predoglede zavihkov ter preprečuje promocijska sporočila in samodejni "
            L"uvoz iz drugih brskalnikov. Izklopi tudi delovanje v ozadju.\r\n\r\nOb zaprtju zadnjega zavihka"
            L" ohrani odprto okno\r\nPo zaprtju zadnjega zavihka s spletno stranjo ostane običajno okno "
            L"odprto z novim zavihkom. Zahteva Edge 159 ali novejši. Ne velja za InPrivate ali gostujoča "
            L"okna. Ko so vključeni prazni novi zavihki, ostane okno odprto tudi ob zaprtju nadomestnega "
            L"zavihka.\r\n\r\nPo spremembi teh možnosti zaprite vsa okna Edge in ponovno odprite brskalnik. "
            L"Izklop možnosti ali zaprtje Piloxa obnovi shranjene pravilnike brskalnika in bližnjice.\r\n\r\n"
            L"SPLOŠNO\r\nJezik programa\r\nJezik izberite v nastavitvah. Sprememba začne veljati takoj, ko "
            L"uporabite nastavitve, in se shrani za prihodnje zagone. Sprva se uporabi jezik vmesnika Windows"
            L" ali ameriška angleščina.\r\n\r\nShranjuj nastavitve v obliki XML\r\nKo je ta možnost "
            L"vključena, se nastavitve in položaji oken shranijo v %AppData%\\FortSoft\\Pilox\\settings.xml."
            L"\r\n\r\nZaženi s sistemom Windows\r\nSamodejno zažene Pilox ob prijavi v Windows. Po premiku "
            L"programa v drugo mapo znova vključite samodejni zagon.\r\n\r\nOpozori na neshranjene spremembe"
            L"\r\nOb zapiranju nastavitev z neshranjenimi spremembami se pojavi vprašanje o shranjevanju.\r\n"
            L"\r\nUvozi XML… / Izvozi XML…\r\nIzvoz najprej shrani in uveljavi trenutne izbire, nato shrani "
            L"njihovo kopijo v izbrano datoteko XML. Uvoz zamenja shranjene izbire z nastavitvami iz datoteke"
            L" XML in jih takoj uveljavi.\r\n\r\nPOMOČ\r\nV Nastavitvah pritisnite F1, da odprete pomoč.\r\n"
            L"\r\nV Pomoči in O programu Ctrl+F odpre iskanje, F3 in Shift+F3 poiščeta naslednje in prejšnje "
            L"ujemanje, Ctrl+P pa odpre tiskanje. Ko zaprete ti okni, Pilox še naprej deluje.\r\n\r\nIšče po "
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
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Naslovne trake Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Naslovne trake bez teme" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Naslovne trake Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Prozori" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Traka zadataka" },
        LocalizedText{ TXT_START_TAB, L"Meni Start" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Istraživač" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Web sadržaj bez zaobljenih uglova i margina" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Sakrij ometajuće funkcije i koristi praznu početnu stranicu" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Ostavi prozor otvoren nakon zatvaranja posljednje kartice" },
        LocalizedText{ TXT_GENERAL_TAB, L"Opšte" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Uvezi XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Traži &unazad" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Kraj reda" },
        LocalizedText{ TXT_FIND_FAILED, L"Pretraga nije uspjela." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Razlikuj velika i mala slova" },
        LocalizedText{ TXT_FIND_NEXT, L"&Pronađi sljedeće" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Tekst nije pronađen." },
        LocalizedText{ TXT_FIND_REGEX, L"Regularni &izraz" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Regularni izraz: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"P&očetak reda" },
        LocalizedText{ TXT_FIND_TITLE, L"Pronađi — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Samo cijele riječi" },
        LocalizedText{ TXT_FIND_WHAT, L"&Traži:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Plava naslovna traka aktivnog prozora" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Kompaktni preglednik datoteka u stilu Windowsa 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Kontekstni meniji u stilu Windowsa 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Sakrij naslov i ikonu Istraživača" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Tekst licence nije dostupan." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Otvori u podrazumijevanom pregledaču" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Kopiraj &adresu" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Kopiraj &podatke" },
        LocalizedText{ TXT_DESCRIPTION, L"Izvorno prilagođavanje Windowsa." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Oštri uglovi prozora" },
        LocalizedText{ TXT_BASIC_THEME, L"Naslovne trake Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Sakrij datoteke i fascikle čiji naziv počinje tačkom" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Kompaktna traka zadataka" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Koristi kontrolu jačine zvuka iz Windowsa 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Izvorni uglovi prozora" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Operaciju nije moguće dovršiti." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Istraživač se više puta neočekivano zatvorio. Pilox je privremeno obustavio izmjene trake "
            L"zadataka i kontekstnih menija. Pokušati ponovo?"
        },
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
            L"prelazi na prethodnu karticu.\r\n\r\nPROZORI\r\nAlt+Tab u stilu Windowsa 10\r\nPritisnite "
            L"Alt+Tab da prelazite s jednog prozora na drugi uz pregled. Isključivanje vraća prethodni "
            L"prebacivač. Zahtijeva Windows 11 x64.\r\n\r\nPlava naslovna traka aktivnog prozora\r\nIstiče "
            L"aktivni prozor plavom bojom ako koristi sistemsku naslovnu traku.\r\n\r\nOštri uglovi "
            L"prozora\r\nMijenja zaobljene uglove prozora u oštre. Zahtijeva Windows 11.\r\n\r\nIzgled "
            L"prozora\r\n„Sistemski“ vraća sistemski okvir. Ostale opcije mijenjaju naslovne trake i okvire "
            L"podržanih prozora. Prozori fascikli u Istraživaču i prozori konzole zadržavaju uobičajeni "
            L"izgled.\r\n\r\nTRAKA ZADATAKA\r\nKompaktna traka zadataka\r\nSmanjuje traku zadataka u Windowsu"
            L" 11. Isključivanje ili izlazak vraća izvorni raspored. Zahtijeva Windows 11 x64.\r\n\r\n"
            L"Kompaktna traka zadataka uključuje malu dugmad i skriva pretragu i vidžete. Ako Windows dopušta"
            L" pravilo za vidžete, njihov prekidač nije dostupan dok radi kompaktna traka. U suprotnom ih "
            L"Pilox skriva direktno na traci zadataka. Isključivanje vraća izvorni raspored trake i prethodnu"
            L" dostupnost vidžeta.\r\n\r\nAko se Istraživač više puta neočekivano zatvori, Pilox privremeno "
            L"obustavlja izmjene trake zadataka i kontekstnih menija. Kliknite na obavještenje da pokušate "
            L"ponovo. Ostale funkcije i dalje rade.\r\n\r\n"
            L"Pilox može trebati vezu s Internetom pri prvoj upotrebi kompaktne trake zadataka ili "
            L"kompaktnog menija Start.\r\n\r\nAnimiraj strelicu skrivenih ikona\r\nIsključivanje ostavlja "
            L"strelicu skrivenih ikona nepomičnom.\r\n\r\nIkona mikrofona u stilu Windowsa 10\r\nPrikazuje "
            L"ikonu u stilu Windowsa 10 dok se mikrofon koristi. Opcija je podrazumijevano uključena.\r\n\r\n"
            L"Koristi kontrolu jačine zvuka iz Windowsa 7\r\nOznačeno: izvorna kontrola jačine zvuka iz "
            L"Windowsa 7. Neoznačeno: kontrola iz Windowsa 10. Zahtijeva kompaktnu traku zadataka.\r\n\r\n"
            L"MENI START\r\nKompaktni meni Start\r\nPrikazuje meni Start s pločicama u stilu Windowsa 10. "
            L"Radi s oba rasporeda trake zadataka. Isključivanje ili izlazak vraća prethodni režim. Zahtijeva"
            L" Windows 11 x64.\r\n\r\nIsključi glatko pomjeranje\r\nTočkić miša pomjera meni u koracima, bez "
            L"animacije.\r\n\r\nUvijek prikazuj klizače\r\nPotrebni klizači u kompaktnom Startu ostaju "
            L"vidljivi bez prelaska pokazivačem. Isključite za korišćenje podešavanja Windowsa.\r\n\r\nUvijek"
            L" ponudi otvaranje lokacije datoteke\r\nDodaje komandu u kontekstni meni aplikacije ako Pilox "
            L"može pronaći njenu datoteku ili fasciklu.\r\n\r\nIkona podešavanja\r\nPrikazuje izvorno dugme "
            L"podešavanja u lijevoj koloni kompaktnog Starta. Otvara ista podešavanja Windowsa kao Win+I.\r\n"
            L"\r\nISTRAŽIVAČ\r\nKontekstni meniji u stilu Windowsa 10\r\nKoristi kontekstne menije u stilu "
            L"Windowsa 10 za datoteke i fascikle. Zahtijeva Windows 11 x64.\r\n\r\nSakrij datoteke i fascikle"
            L" čiji naziv počinje tačkom\r\nSakriva u Istraživaču stavke čiji naziv počinje tačkom, na "
            L"primjer .git. Osvježite fasciklu nakon promjene podešavanja. Uključite prikaz skrivenih stavki "
            L"da biste ih vidjeli.\r\n\r\nKompaktni preglednik datoteka u stilu Windowsa 10\r\nNovi prozori "
            L"imaju skupljenu traku i manji razmak između stavki. Ponovo otvorite postojeće prozore da "
            L"vidite promjenu.\r\n\r\nSakrij naslov i ikonu Istraživača\r\nSkriva naslov i ikonu na "
            L"naslovnoj traci prozora fascikli u Istraživaču.\r\n\r\nMICROSOFT EDGE\r\nOve opcije su "
            L"podrazumijevano uključene. Pilox održava izabrana podešavanja pregledača dok radi.\r\n\r\nWeb "
            L"sadržaj bez zaobljenih uglova i margina\r\nUklanja zaobljene uglove i unutrašnji okvir "
            L"veb-stranica i prilagođava kartice i adresnu traku. Grafički zahtjevne veb-aplikacije mogu "
            L"raditi sporije uz ovu opciju.\r\n\r\nSakrij ometajuće funkcije i koristi praznu početnu "
            L"stranicu\r\nOtkači dugme Omiljeno s alatne trake i drži ga skrivenim dok je ova opcija "
            L"uključena. Zvjezdica u adresnoj traci ostaje dostupna.\r\n\r\nKoristi prazne početne stranice i"
            L" nove kartice. Skriva Copilot, Rewards, prijedloge za kupovinu i preglede kartica te potiskuje "
            L"promotivne poruke i automatski uvoz iz drugih pregledača. Isključuje i rad u pozadini.\r\n\r\n"
            L"Ostavi prozor otvoren nakon zatvaranja posljednje kartice\r\nZatvaranje posljednje kartice s "
            L"veb-stranicom ostavlja običan prozor otvoren s novom karticom. Zahtijeva Edge 159 ili noviji. "
            L"Ne odnosi se na InPrivate ili prozore gosta. Kada su uključene prazne nove kartice, prozor "
            L"ostaje otvoren i nakon zatvaranja zamjenske kartice.\r\n\r\nNakon promjene ovih opcija "
            L"zatvorite sve prozore Edgea i ponovo otvorite pregledač. Isključivanje opcije ili zatvaranje "
            L"Piloxa vraća sačuvana pravila pregledača i prečice.\r\n\r\nOPŠTE\r\nJezik programa\r\nIzaberite"
            L" jezik u podešavanjima. Jezik se mijenja čim primijenite podešavanja, a izbor se čuva za "
            L"naredna pokretanja. Prvi put koristi se jezik Windows interfejsa ili američki engleski.\r\n\r\n"
            L"Čuvaj podešavanja u XML formatu\r\nKada je ova opcija uključena, podešavanja i položaji prozora"
            L" čuvaju se u %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nPokreni uz Windows\r\nAutomatski "
            L"pokreće Pilox nakon prijave u Windows. Nakon premještanja programa u drugu fasciklu ponovo "
            L"uključite automatsko pokretanje.\r\n\r\nUpozori na nesačuvane izmjene\r\nPri zatvaranju "
            L"podešavanja s nesačuvanim promjenama postavlja se pitanje o čuvanju.\r\n\r\nUvezi XML… / Izvezi"
            L" XML…\r\nIzvoz prvo čuva i primjenjuje trenutne opcije, a zatim čuva njihovu kopiju u izabranu "
            L"XML datoteku. Uvoz zamjenjuje sačuvane opcije podešavanjima iz XML datoteke i odmah ih "
            L"primjenjuje.\r\n\r\nPOMOĆ\r\nPritisnite F1 u Podešavanjima da otvorite pomoć.\r\n\r\nU Pomoći i"
            L" O programu Ctrl+F otvara pretragu, F3 i Shift+F3 pronalaze sljedeće i prethodno poklapanje, a "
            L"Ctrl+P otvara štampanje. Pilox nastavlja da radi nakon zatvaranja ovih prozora.\r\n\r\n"
            L"Pretražuje tekst u trenutnom prozoru Pomoć ili O programu. Možete razlikovati velika i mala "
            L"slova, tražiti cijele riječi, ograničiti podudaranje na početak ili kraj reda, koristiti "
            L"regularne izraze i pretraživati unazad.\r\n\r\nKOMPATIBILNOST\r\nPilox je namijenjen za Windows"
            L" 8, Windows Server 2012 i novije. Neke funkcije zahtijevaju Windows 11 x64. Opcije koje nijesu "
            L"primjenjive na sistem su sive i nedostupne."
        },
    }),
    DefineLanguage(LANG_BE, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox ужо працуе ў вобласці апавяшчэнняў." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Гэтая праграма не падтрымлівае версію Windows, якая працуе на вашым камп’ютары."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Спампоўваюцца патрэбныя файлы…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Радкі загалоўкаў Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Радкі загалоўкаў без тэмы" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Радкі загалоўкаў Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Радкі загалоўкаў Windows Standard" },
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
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Імпартаваць XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Шукаць назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Канец радка" },
        LocalizedText{ TXT_FIND_FAILED, L"Пошук не ўдаўся." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Улічваць рэгістр" },
        LocalizedText{ TXT_FIND_NEXT, L"Знайсці &далей" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Тэкст не знойдзены." },
        LocalizedText{ TXT_FIND_REGEX, L"&Рэгулярны выраз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Рэгулярны выраз: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Пачатак радка" },
        LocalizedText{ TXT_FIND_TITLE, L"Знайсці — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Толькі цэлыя словы" },
        LocalizedText{ TXT_FIND_WHAT, L"&Знайсці:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Сіні загаловак актыўнага акна" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Кампактны Праваднік у стылі Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Кантэкстныя меню ў стылі Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Тэкст ліцэнзіі недаступны." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Адкрыць у прадвызначаным браўзеры" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"&Капіяваць адрас" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Капіяваць &звесткі" },
        LocalizedText{ TXT_DESCRIPTION, L"Натыўнае наладжванне Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Вострыя вуглы вокнаў" },
        LocalizedText{ TXT_BASIC_THEME, L"Радкі загалоўкаў Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Хаваць файлы і папкі, назвы якіх пачынаюцца з кропкі" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Кампактная панэль задач" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Выкарыстоўваць рэгулятар гучнасці з Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Першапачатковыя вуглы вокнаў" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не ўдалося завяршыць аперацыю." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Правадыр некалькі разоў нечакана завяршыў працу. Pilox прыпыніў змены панэлі задач і "
            L"кантэкстных меню. Паўтарыць спробу?"
        },
        LocalizedText{ TXT_EXIT, L"Выйсці" },
        LocalizedText{ TXT_LANGUAGE_NAME, L"Беларуская" },
        LocalizedText{ TXT_LANGUAGE_LOCALE, L"be-BY" },
        LocalizedText{ TXT_HELP_TEXT,
            L"ВЫКАРЫСТАННЕ\r\nPilox працуе ў вобласці апавяшчэнняў. Каб адкрыць меню, пстрыкніце яго значок "
            L"правай кнопкай мышы.\r\n\r\nНалады · Даведка · Пра праграму · Выйсці\r\n\r\nНАЛАДЫ\r\nЗахаваць"
            L"\r\nЗахоўвае і ўжывае налады і закрывае акно.\r\n\r\nСкасаваць\r\nЗакрывае налады. Калі "
            L"з’явіцца запыт, можна захаваць або адхіліць змены.\r\n\r\nУжыць\r\nЗахоўвае і ўжывае налады і "
            L"пакідае акно адкрытым.\r\n\r\nКола мышы над загалоўкамі ўкладак, якія не змяшчаюцца, пракручвае"
            L" іх без змены выбранай укладкі. Ctrl+Tab пераключае на наступную ўкладку; Ctrl+Shift+Tab "
            L"пераключае на папярэднюю ўкладку.\r\n\r\nВОКНЫ\r\nAlt+Tab у стылі Windows 10\r\nНацісніце "
            L"Alt+Tab, каб пераключацца паміж вокнамі з папярэднім праглядам. Выключэнне аднаўляе папярэдні "
            L"пераключальнік. Патрабуецца Windows 11 x64.\r\n\r\nСіні загаловак актыўнага акна\r\nВылучае "
            L"актыўнае акно сінім колерам, калі яно выкарыстоўвае сістэмны радок загалоўка.\r\n\r\nВострыя "
            L"вуглы вокнаў\r\nЗамяняе закругленыя вуглы вокнаў на прамыя. Патрабуецца Windows 11.\r\n\r\n"
            L"Выгляд вокнаў\r\n«Сістэмны» аднаўляе сістэмную рамку. Астатнія параметры змяняюць загалоўкі і "
            L"рамкі вокнаў, якія падтрымліваюцца. Вокны папак Правадыра і вокны кансолі захоўваюць звычайны "
            L"выгляд.\r\n\r\nПАНЭЛЬ ЗАДАЧ\r\nКампактная панэль задач\r\nРобіць панэль задач Windows 11 больш "
            L"кампактнай. Адключэнне або выхад аднаўляе зыходнае размяшчэнне. Патрабуецца Windows 11 x64.\r\n"
            L"\r\nКампактная панэль задач уключае малыя кнопкі і хавае пошук і віджэты. Калі Windows дазваляе"
            L" палітыку віджэтаў, іх пераключальнік застаецца недаступным падчас працы кампактнай панэлі. У "
            L"адваротным выпадку Pilox хавае віджэты непасрэдна на панэлі задач. Адключэнне аднаўляе зыходнае"
            L" размяшчэнне панэлі і ранейшую даступнасць віджэтаў.\r\n\r\nКалі Правадыр некалькі разоў "
            L"нечакана завяршае працу, Pilox прыпыняе змены панэлі задач і кантэкстных меню. Націсніце на "
            L"апавяшчэнне, каб паўтарыць спробу. Астатнія функцыі працуюць і далей.\r\n\r\nПры першым "
            L"выкарыстанні кампактнай панэлі задач або кампактнага меню «Пуск» Pilox можа спатрэбіцца "
            L"падключэнне да Інтэрнэту.\r\n\r\n"
            L"Анімаваць стрэлку схаваных значкоў\r\nПры адключэнні стрэлка схаваных значкоў застаецца "
            L"нерухомай.\r\n\r\nЗначок мікрафона ў стылі Windows 10\r\nПаказвае значок у стылі Windows 10, "
            L"калі мікрафон выкарыстоўваецца. Параметр уключаны па змаўчанні.\r\n\r\nВыкарыстоўваць рэгулятар"
            L" гучнасці з Windows 7\r\nПазначана: зыходны рэгулятар гучнасці Windows 7. Не пазначана: "
            L"рэгулятар Windows 10. Патрабуе кампактнай панэлі задач.\r\n\r\nМЕНЮ «ПУСК»\r\nКампактнае меню "
            L"Пуск\r\nПаказвае меню «Пуск» з пліткамі ў стылі Windows 10. Працуе з абодвума варыянтамі панэлі"
            L" задач. Выключэнне або выхад аднаўляе папярэдні рэжым. Патрабуецца Windows 11 x64.\r\n\r\n"
            L"Адключыць плаўную пракрутку\r\nКола мышы пракручвае меню па кроках, без анімацыі.\r\n\r\n"
            L"Заўсёды паказваць палосы пракруткі\r\nПатрэбныя палосы пракруткі ў кампактным меню Пуск бачныя "
            L"без навядзення ўказальніка. Выключыце, каб выкарыстоўваць наладу Windows.\r\n\r\nЗаўсёды "
            L"прапаноўваць адкрыццё месца файла\r\nДадае каманду ў кантэкстнае меню праграмы, калі Pilox можа"
            L" знайсці яе файл або папку.\r\n\r\nЗначок Параметраў\r\nПаказвае зыходную кнопку Параметраў у "
            L"левым слупку кампактнага меню Пуск. Яна адкрывае тыя ж параметры Windows, што і Win+I.\r\n\r\n"
            L"ПРАВАДЫР\r\nКантэкстныя меню ў стылі Windows 10\r\nВыкарыстоўвае кантэкстныя меню ў стылі "
            L"Windows 10 для файлаў і папак. Патрабуецца Windows 11 x64.\r\n\r\nХаваць файлы і папкі, назвы "
            L"якіх пачынаюцца з кропкі\r\nХавае ў Правадыры элементы, назвы якіх пачынаюцца з кропкі, "
            L"напрыклад .git. Пасля змены параметра абнавіце папку. Каб убачыць гэтыя элементы, уключыце "
            L"паказ схаваных элементаў.\r\n\r\nКампактны Праваднік у стылі Windows 10\r\nУ новых вокнах "
            L"стужка згорнутая, а адлегласць паміж элементамі меншая. Каб убачыць змены, адкрыйце наяўныя "
            L"вокны нанова.\r\n\r\nСхаваць загаловак і значок Правадыра\r\nХавае загаловак і значок у радках "
            L"загалоўкаў вокнаў папак Правадыра.\r\n\r\nMICROSOFT EDGE\r\nГэтыя параметры "
            L"ўключаны па змаўчанні. Pilox падтрымлівае выбраныя налады браўзера, пакуль працуе.\r\n\r\n"
            L"Вэб-змесціва без закругленых вуглоў і палёў\r\nПрыбірае закругленыя вуглы і ўнутраную рамку "
            L"вэб-старонак, змяняе выгляд укладак і адраснага радка. Графічна патрабавальныя вэб-праграмы з "
            L"гэтым параметрам могуць працаваць павольней.\r\n\r\nСхаваць адцягваючыя функцыі і "
            L"выкарыстоўваць пустую хатнюю старонку\r\nАдмацоўвае кнопку «Абранае» ад панэлі інструментаў і "
            L"захоўвае яе схаванай, пакуль гэты параметр уключаны. Зорачка ў адрасным радку застаецца "
            L"даступнай.\r\n\r\nВыкарыстоўвае пустыя пачатковыя старонкі і новыя ўкладкі. Хавае Copilot, "
            L"Rewards, прапановы пакупак і папярэдні прагляд укладак, а таксама блакуе рэкламныя паведамленні"
            L" і аўтаматычны імпарт з іншых браўзераў. Таксама адключае працу ў фоне.\r\n\r\nНе закрываць "
            L"акно пасля закрыцця апошняй укладкі\r\nПасля закрыцця апошняй укладкі з вэб-старонкай звычайнае"
            L" акно застаецца адкрытым з новай укладкай. Патрабуе Edge 159 або навейшы. Не датычыцца "
            L"InPrivate ці гасцявых вокнаў. Калі ўключаны пустыя новыя ўкладкі, акно застаецца адкрытым і "
            L"пасля закрыцця заменнай укладкі.\r\n\r\nПасля змены гэтых параметраў зачыніце ўсе вокны Edge і "
            L"зноў адкрыйце браўзер. Адключэнне параметра або закрыццё Pilox аднаўляе захаваныя палітыкі "
            L"браўзера і цэтлікі.\r\n\r\nАГУЛЬНЫЯ\r\nМова праграмы\r\nВыберыце мову ў наладах. Мова змяняецца"
            L" адразу пасля ўжывання налад, а выбар захоўваецца для наступных запускаў. Спачатку "
            L"выкарыстоўваецца мова інтэрфейсу Windows або амерыканская англійская.\r\n\r\nЗахоўваць налады ў"
            L" фармаце XML\r\nКалі гэты параметр уключаны, налады і становішча вокнаў захоўваюцца ў "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nЗапускаць разам з Windows\r\nАўтаматычна "
            L"запускае Pilox пасля ўваходу ў Windows. Пасля пераносу праграмы ў іншую папку зноў уключыце "
            L"аўтаматычны запуск.\r\n\r\nПапярэджваць пра незахаваныя змены\r\nПры закрыцці налад з "
            L"незахаванымі зменамі прапануецца захаваць іх.\r\n\r\nІмпартаваць XML… / Экспартаваць XML…\r\n"
            L"Экспарт спачатку захоўвае і ўжывае бягучыя параметры, а потым захоўвае іх копію ў выбраны файл "
            L"XML. Імпарт замяняе захаваныя параметры наладамі з файла XML і адразу іх ужывае.\r\n\r\nДАВЕДКА"
            L"\r\nНацісніце F1 у Наладах, каб адкрыць Даведку.\r\n\r\nУ Даведцы і Пра праграму Ctrl+F "
            L"адкрывае пошук, F3 і Shift+F3 знаходзяць наступнае і папярэдняе супадзенне, а Ctrl+P адкрывае "
            L"друк. Пасля закрыцця гэтых акон Pilox працягвае працаваць.\r\n\r\nШукае ў тэксце бягучага акна "
            L"Даведкі або Пра праграму. Можна ўлічваць рэгістр літар, шукаць цэлыя словы, абмяжоўваць "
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
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Заглавни ленти на Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Заглавни ленти без тема" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Заглавни ленти на Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Заглавни ленти на Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Прозорци" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Лента на задачите" },
        LocalizedText{ TXT_START_TAB, L"Меню „Старт“" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Файлов мениджър" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Уеб съдържание без заоблени ъгли и полета" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Скриване на разсейващите функции и празна начална страница" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN,
            L"Оставяне на прозореца отворен при затваряне на последния раздел"
        },
        LocalizedText{ TXT_GENERAL_TAB, L"Общи" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Импортирай XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Търси на&зад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Край на ред" },
        LocalizedText{ TXT_FIND_FAILED, L"Търсенето е неуспешно." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Различаване на регистъра" },
        LocalizedText{ TXT_FIND_NEXT, L"&Намери следващото" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текстът не е намерен." },
        LocalizedText{ TXT_FIND_REGEX, L"Регулярен &израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Регулярен израз: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Н&ачало на ред" },
        LocalizedText{ TXT_FIND_TITLE, L"Намери — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Само цели думи" },
        LocalizedText{ TXT_FIND_WHAT, L"&Търсене на:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Синя заглавна лента на активния прозорец" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Компактен файлов мениджър в стил Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Контекстни менюта в стил Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON,
            L"Скриване на заглавието и иконата на файловия мениджър"
        },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Текстът на лиценза не е наличен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори в браузъра по подразбиране" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирай &адреса" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирай &информацията" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативно персонализиране на Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Правоъгълни ъгли на прозорците" },
        LocalizedText{ TXT_BASIC_THEME, L"Заглавни ленти на Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Скриване на файлове и папки с имена, започващи с точка" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна лента на задачите" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Използване на регулатора на силата на звука от Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Първоначални ъгли на прозорците" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцията не можа да бъде завършена." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Файловият мениджър се затвори неочаквано няколко пъти. Pilox временно спря промените в лентата "
            L"на задачите и контекстните менюта. Нов опит?"
        },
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
            L"Ctrl+Tab преминава към следващия раздел; Ctrl+Shift+Tab преминава към предишния раздел.\r\n\r\n"
            L"ПРОЗОРЦИ\r\nAlt+Tab в стила на Windows 10\r\nНатиснете Alt+Tab, за да превключвате между "
            L"прозорци с предварителен преглед. Изключването възстановява предишния превключвател. Изисква "
            L"Windows 11 x64.\r\n\r\nСиня заглавна лента на активния прозорец\r\nОткроява активния прозорец "
            L"в синьо, ако той използва системната заглавна лента.\r\n\r\nПравоъгълни ъгли на прозорците\r\n"
            L"Заменя заоблените ъгли на прозорците с прави. Изисква Windows 11.\r\n\r\nОблик на "
            L"прозорците\r\n„Системен“ възстановява системната рамка. Другите опции променят заглавните ленти"
            L" и рамките на поддържаните прозорци. Прозорците на папки във Файловия мениджър и прозорците на "
            L"конзолата запазват обичайния си вид.\r\n\r\n"
            L"ЛЕНТА НА ЗАДАЧИТЕ\r\nКомпактна лента на задачите\r\nПрави лентата на задачите в Windows 11 "
            L"по-компактна. Изключването или изходът възстановява първоначалното оформление. Изисква Windows "
            L"11 x64.\r\n\r\nКомпактната лента на задачите включва малки бутони и скрива търсенето и "
            L"уиджетите. Ако Windows позволява правилото за уиджети, превключвателят им остава недостъпен, "
            L"докато работи компактната лента. В противен случай Pilox скрива уиджетите направо от лентата на"
            L" задачите. Изключването възстановява първоначалното оформление и предишната достъпност на "
            L"уиджетите.\r\n\r\nАко файловият мениджър се затвори неочаквано няколко пъти, Pilox временно "
            L"спира промените в лентата на задачите и контекстните менюта. Щракнете върху известието, за да "
            L"опитате отново. Останалите функции продължават да работят.\r\n\r\nПри първото използване на "
            L"компактната лента на задачите или компактното меню „Старт“ Pilox може да се нуждае от връзка с "
            L"Интернет.\r\n\r\nАнимирай стрелката на скритите икони\r\nИзключването оставя стрелката на "
            L"скритите икони неподвижна.\r\n\r\nИкона на микрофона в стил Windows 10\r\nПоказва икона в стил "
            L"Windows 10, когато микрофонът се използва. Опцията е включена по подразбиране.\r\n\r\n"
            L"Използване на регулатора на силата на звука от Windows 7\r\nОтметнато: оригиналното управление "
            L"на силата на звука от Windows 7. Неотметнато: управлението от Windows 10. Изисква компактната "
            L"лента на задачите.\r\n\r\nМЕНЮ „СТАРТ“\r\nКомпактно меню Старт\r\nПоказва меню „Старт“ с плочки"
            L" в стила на Windows 10. Работи и с двете оформления на лентата на задачите. Изключването или "
            L"излизането възстановява предишния режим. Изисква Windows 11 x64.\r\n\r\nИзключване на плавното "
            L"превъртане\r\nКолелцето на мишката превърта менюто на стъпки, без анимация.\r\n\r\nВинаги "
            L"показвай лентите за превъртане\r\nНужните ленти за превъртане в компактното меню Старт остават "
            L"видими без посочване с мишката. Изключете за използване на настройката на Windows.\r\n\r\n"
            L"Винаги предлагай отваряне на местоположението на файла\r\nДобавя командата в контекстното меню "
            L"на приложението, ако Pilox може да намери неговия файл или папка.\r\n\r\nИкона Настройки\r\n"
            L"Показва оригиналния бутон Настройки в лявата колона на компактното меню Старт. Отваря същите "
            L"настройки на Windows като Win+I.\r\n\r\nФАЙЛОВ МЕНИДЖЪР\r\nКонтекстни менюта в стил Windows 10"
            L"\r\nИзползва контекстни менюта в стила на Windows 10 за файлове и папки. Изисква Windows 11 "
            L"x64.\r\n\r\nСкриване на файлове и папки с имена, започващи с точка\r\nСкрива във Файловия "
            L"мениджър елементите, чиито имена започват с точка, например .git. Обновете папката след "
            L"промяната. За да видите тези елементи, включете показването на скрити елементи.\r\n\r\n"
            L"Компактен файлов мениджър в стил Windows 10\r\nВ новите прозорци лентата е свита и разстоянието"
            L" между елементите е по-малко. Отворете отново съществуващите прозорци, за да видите "
            L"промяната.\r\n\r\nСкриване на заглавието и иконата на файловия мениджър\r\nСкрива заглавието и "
            L"иконата в заглавната лента на прозорците на папки във Файловия мениджър.\r\n\r\nMICROSOFT "
            L"EDGE\r\nТези опции са включени по подразбиране. Pilox поддържа избраните настройки на браузъра,"
            L" докато работи.\r\n\r\nУеб съдържание без заоблени ъгли и полета\r\nПремахва заоблените ъгли и "
            L"вътрешната рамка на уеб страниците и променя разделите и адресната лента. Уеб приложенията с "
            L"тежка графика може да работят по-бавно с тази опция.\r\n\r\nСкриване на разсейващите функции и "
            L"празна начална страница\r\nОткача бутона „Предпочитани“ от лентата с инструменти и го държи "
            L"скрит, докато тази опция е включена. Звездата в адресната лента остава достъпна.\r\n\r\n"
            L"Използва празни начални страници и нови раздели. Скрива Copilot, Rewards, предложенията за "
            L"пазаруване и прегледите на раздели и потиска рекламните съобщения и автоматичното импортиране "
            L"от други браузъри. Изключва и работата във фонов режим.\r\n\r\nОставяне на прозореца отворен "
            L"при затваряне на последния раздел\r\nСлед затваряне на последния раздел с уеб страница "
            L"обикновеният прозорец остава отворен с нов раздел. Изисква Edge 159 или по-нов. Не се отнася за"
            L" InPrivate или прозорци за гости. При включени празни нови раздели прозорецът остава отворен и "
            L"след затваряне на заместващия раздел.\r\n\r\nСлед промяна на тези опции затворете всички "
            L"прозорци на Edge и отворете браузъра отново. Изключването на опция или затварянето на Pilox "
            L"възстановява запазените правила на браузъра и преки пътища.\r\n\r\nОБЩИ\r\nЕзик на "
            L"програмата\r\nИзберете език от настройките. Езикът се сменя веднага след прилагането им, а "
            L"изборът се запазва за следващите стартирания. Първоначално се използва езикът на интерфейса на "
            L"Windows или американски английски.\r\n\r\nЗаписвай настройките във формат XML\r\nКогато тази "
            L"опция е включена, настройките и позициите на прозорците се записват в "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nСтартирай с Windows\r\nСтартира Pilox "
            L"автоматично при влизане в Windows. След преместване на програмата в друга папка включете отново"
            L" автоматичното стартиране.\r\n\r\nПредупреждавай за незаписани промени\r\nПри затваряне на "
            L"настройките с незаписани промени се пита дали да бъдат записани.\r\n\r\nИмпортирай XML… / "
            L"Експортирай XML…\r\nЕкспортирането първо записва и прилага текущите опции, след което записва "
            L"тяхно копие в избрания XML файл. Импортирането заменя запазените опции с настройки от XML файл "
            L"и ги прилага веднага.\r\n\r\nПОМОЩ\r\nНатиснете F1 в Настройки, за да отворите помощта.\r\n\r\n"
            L"В Помощ и Относно Ctrl+F отваря търсенето, F3 и Shift+F3 намират следващото и предишното "
            L"съвпадение, а Ctrl+P отваря печатането. След като затворите тези прозорци, Pilox продължава да "
            L"работи.\r\n\r\nТърси в текста на текущия прозорец Помощ или Относно. Може да различава главни и"
            L" малки букви, да търси цели думи, да ограничава съвпаденията до началото или края на реда, да "
            L"използва регулярни изрази и да търси назад.\r\n\r\nСЪВМЕСТИМОСТ\r\nPilox е предназначен за "
            L"Windows 8, Windows Server 2012 и по-нови версии. Някои функции изискват Windows 11 x64. "
            L"Неприложимите за системата опции са сиви и недостъпни."
        },
    }),
    DefineLanguage(LANG_MK, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox веќе работи во областа за известување." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Оваа програма не ја поддржува верзијата на Windows што работи на вашиот компјутер."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Преземање на потребните датотеки…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Насловни ленти на Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Насловни ленти без тема" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Насловни ленти на Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Насловни ленти на Windows Standard" },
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
        LocalizedText{ TXT_EDGE_KEEP_OPEN,
            L"Остави го прозорецот отворен по затворањето на последното јазиче"
        },
        LocalizedText{ TXT_GENERAL_TAB, L"Општо" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Увези XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Б&арај наназад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Крај на ред" },
        LocalizedText{ TXT_FIND_FAILED, L"Пребарувањето не успеа." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Разликувај големи и мали букви" },
        LocalizedText{ TXT_FIND_NEXT, L"&Најди следно" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текстот не е пронајден." },
        LocalizedText{ TXT_FIND_REGEX, L"Регуларен &израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Регуларен израз: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Почеток на ред" },
        LocalizedText{ TXT_FIND_TITLE, L"Најди — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Само цели зборови" },
        LocalizedText{ TXT_FIND_WHAT, L"&Барај:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Сина насловна лента на активниот прозорец" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Компактен истражувач на датотеки во стилот на Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Контекстни менија во стилот на Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Скриј ги насловот и иконата на Истражувачот" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Текстот на лиценцата не е достапен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори во стандардниот прелистувач" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирај ја &адресата" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирај ги &информациите" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативно приспособување на Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Остри агли на прозорците" },
        LocalizedText{ TXT_BASIC_THEME, L"Насловни ленти на Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Сокриј датотеки и папки чии имиња почнуваат со точка" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна лента со задачи" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Користи ја контролата за гласност од Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Првобитни агли на прозорците" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцијата не можеше да се заврши." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Истражувачот на датотеки неочекувано се затвори неколку пати. Pilox привремено ги запре "
            L"измените на лентата со задачи и на контекстните менија. Да се обидам повторно?"
        },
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
            L"Ctrl+Tab преминува на следното јазиче; Ctrl+Shift+Tab преминува на претходното јазиче.\r\n\r\n"
            L"ПРОЗОРЦИ\r\nAlt+Tab во стилот на Windows 10\r\nПритиснете Alt+Tab за да се префрлате меѓу "
            L"прозорци со преглед. Исклучувањето го враќа претходниот префрлувач. Потребен е Windows 11 x64."
            L"\r\n\r\nСина насловна лента на активниот прозорец\r\nГо истакнува активниот прозорец со сина "
            L"боја ако ја користи системската насловна лента.\r\n\r\nОстри агли на прозорците\r\nГи менува "
            L"заоблените агли на прозорците во прави. Потребен е Windows 11.\r\n\r\n"
            L"Изглед на прозорците\r\n„Системски“ ја враќа системската рамка. Другите "
            L"опции ги менуваат насловните ленти и рамките на поддржаните прозорци. Прозорците со папки во "
            L"Истражувачот и прозорците на конзолата го задржуваат вообичаениот изглед.\r\n\r\nЛЕНТА СО "
            L"ЗАДАЧИ\r\nКомпактна лента со задачи\r\nЈа прави лентата со задачи во Windows 11 покомпактна. "
            L"Исклучувањето или излезот го враќа првобитниот распоред. Потребен е Windows 11 x64.\r\n\r\n"
            L"Компактната лента со задачи вклучува мали копчиња и ги крие пребарувањето и виџетите. Ако "
            L"Windows ја дозволува политиката за виџети, нивниот прекинувач останува недостапен додека работи"
            L" компактната лента. Во спротивно, Pilox ги крие виџетите директно на лентата со задачи. "
            L"Исклучувањето го враќа првобитниот распоред и претходната достапност на виџетите.\r\n\r\nАко "
            L"Истражувачот на датотеки неочекувано се затвори неколку пати, Pilox привремено ги запира "
            L"измените на лентата со задачи и на контекстните менија. Кликнете на известувањето за да се "
            L"обидете повторно. Другите функции продолжуваат да работат.\r\n\r\nПри првата употреба на "
            L"компактната лента со задачи или компактното мени Старт, на Pilox може да му биде потребна врска"
            L" со Интернет.\r\n\r\nАнимирај ја стрелката за скриени икони\r\nИсклучувањето ја остава "
            L"стрелката на скриените икони неподвижна.\r\n\r\nИкона за микрофон во стилот на Windows 10\r\n"
            L"Прикажува икона во стилот на Windows 10 кога се користи микрофонот. Опцијата е стандардно "
            L"вклучена.\r\n\r\nКористи ја контролата за гласност од Windows 7\r\nОзначено: првичната контрола"
            L" за јачина на звукот од Windows 7. Неозначено: контролата од Windows 10. Ја бара компактната "
            L"лента со задачи.\r\n\r\nМЕНИ СТАРТ\r\nКомпактно мени Старт\r\nПрикажува мени Старт со плочки во"
            L" стилот на Windows 10. Работи со двата распореда на лентата со задачи. Исклучувањето или "
            L"излезот го враќа претходниот режим. Потребен е Windows 11 x64.\r\n\r\nИсклучи мазно лизгање\r\n"
            L"Тркалцето на глувчето го лизга менито во чекори, без анимација.\r\n\r\nСекогаш прикажувај ленти"
            L" за лизгање\r\nПотребните ленти за лизгање во компактното Старт-мени остануваат видливи без "
            L"покажување со глувчето. Исклучете за да се следи поставката на Windows.\r\n\r\nСекогаш понуди "
            L"отворање на локацијата на датотеката\r\nЈа додава командата во контекстното мени на "
            L"апликацијата ако Pilox може да ја најде нејзината датотека или папка.\r\n\r\nИкона Поставки\r\n"
            L"Го прикажува изворното копче Поставки во левата колона на компактното Старт-мени. Ги отвора "
            L"истите поставки на Windows како Win+I.\r\n\r\nИСТРАЖУВАЧ\r\nКонтекстни менија во стилот на "
            L"Windows 10\r\nКористи контекстни менија во стилот на Windows 10 за датотеки и папки. Потребен е"
            L" Windows 11 x64.\r\n\r\nСокриј датотеки и папки чии имиња почнуваат со точка\r\nГи крие во "
            L"Истражувачот ставките чие име почнува со точка, на пример .git. Освежете ја папката откако ќе "
            L"ја смените поставката. Вклучете го приказот на скриени ставки за да ги видите.\r\n\r\n"
            L"Компактен истражувач на датотеки во стилот на Windows 10\r\nНовите прозорци имаат собрана "
            L"лента и помало растојание меѓу ставките. Отворете ги постојните прозорци повторно за да ја "
            L"видите промената.\r\n\r\nСкриј ги насловот и иконата на Истражувачот\r\nГи крие насловот и "
            L"иконата во насловната лента на прозорците со папки во Истражувачот.\r\n\r\nMICROSOFT EDGE\r\n"
            L"Овие опции се стандардно вклучени. Pilox ги одржува избраните поставки на прелистувачот додека "
            L"работи.\r\n\r\n"
            L"Веб-содржина без заоблени агли и маргини\r\nГи отстранува заоблените агли и внатрешната рамка "
            L"на веб-страниците и ги приспособува јазичињата и адресната лента. Веб-апликациите со сложена "
            L"графика може да работат побавно со оваа опција.\r\n\r\nСокриј ги функциите што одвлекуваат "
            L"внимание и користи празна почетна страница\r\nГо откачува копчето Омилени од лентата со алатки "
            L"и го задржува скриено додека е вклучена оваа опција. Ѕвездата во лентата за адреса останува "
            L"достапна.\r\n\r\nКористи празни почетни страници и нови јазичиња. Ги крие Copilot, Rewards, "
            L"предлозите за купување и прегледите на јазичињата и ги спречува рекламните пораки и "
            L"автоматското увезување од други прелистувачи. Исто така ја исклучува работата во заднина.\r\n"
            L"\r\nОстави го прозорецот отворен по затворањето на последното јазиче\r\nПо затворањето на "
            L"последното јазиче со веб-страница, обичниот прозорец останува отворен со ново јазиче. Бара Edge"
            L" 159 или понов. Не важи за InPrivate или гостински прозорци. Кога се вклучени празни нови "
            L"јазичиња, прозорецот останува отворен и по затворањето на заменското јазиче.\r\n\r\nПо промена "
            L"на овие опции, затворете ги сите прозорци на Edge и повторно отворете го прелистувачот. "
            L"Исклучувањето опција или затворањето на Pilox ги враќа зачуваните политики на прелистувачот и "
            L"кратенки.\r\n\r\nОПШТО\r\nЈазик на програмата\r\nИзберете јазик од поставките. Јазикот се "
            L"менува штом ги примените поставките, а изборот се зачувува за следните стартувања. Првично се "
            L"користи јазикот на интерфејсот на Windows или американски англиски.\r\n\r\nЗачувувај ги "
            L"поставките во формат XML\r\nКога оваа опција е вклучена, поставките и положбите на прозорците "
            L"се зачувуваат во %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nСтартувај со Windows\r\n"
            L"Автоматски го стартува Pilox по најавувањето во Windows. По преместувањето на програмата во "
            L"друга папка повторно вклучете го автоматското стартување.\r\n\r\nПредупреди за незачувани "
            L"промени\r\nПри затворање на поставките со незачувани промени се поставува прашање дали да се "
            L"зачуваат.\r\n\r\nУвези XML… / Извези XML…\r\nИзвезувањето прво ги зачувува и применува "
            L"тековните опции, а потоа зачувува нивна копија во избраната XML-датотека. Увезувањето ги "
            L"заменува зачуваните опции со поставки од XML-датотека и веднаш ги применува.\r\n\r\nПОМОШ\r\n"
            L"Притиснете F1 во Поставки за да ја отворите помошта.\r\n\r\nВо Помош и За програмата Ctrl+F "
            L"отвора пребарување, F3 и Shift+F3 го наоѓаат следното и претходното совпаѓање, а Ctrl+P отвора "
            L"печатење. По затворањето на овие прозорци, Pilox продолжува да работи.\r\n\r\nПребарува во "
            L"текстот на тековниот прозорец Помош или За програмата. Може да разликува големи и мали букви, "
            L"да бара цели зборови, да ги ограничи совпаѓањата на почетокот или крајот на редот, да користи "
            L"регуларни изрази и да пребарува наназад.\r\n\r\nКОМПАТИБИЛНОСТ\r\nPilox е наменет за Windows 8,"
            L" Windows Server 2012 и понови верзии. Некои функции бараат Windows 11 x64. Опциите што не се "
            L"применливи за системот се сиви и недостапни."
        },
    }),
    DefineLanguage(LANG_SR, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox је већ покренут у области обавештења." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Овај програм не подржава верзију Windows-а која ради на вашем рачунару."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Преузимање потребних датотека…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Насловне траке за Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Насловне траке без теме" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Насловне траке за Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Насловне траке за Windows Standard" },
        LocalizedText{ TXT_STANDARD_APPEARANCE, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS_TAB, L"Прозори" },
        LocalizedText{ TXT_TASKBAR_TAB, L"Трака задатака" },
        LocalizedText{ TXT_START_TAB, L"Мени Старт" },
        LocalizedText{ TXT_EXPLORER_TAB, L"Истраживач" },
        LocalizedText{ TXT_EDGE_TAB, L"Microsoft Edge" },
        LocalizedText{ TXT_EDGE_SQUARE, L"Веб-садржај без заобљених углова и маргина" },
        LocalizedText{ TXT_EDGE_SIMPLIFY, L"Сакриј ометајуће функције и користи празну почетну страницу" },
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Остави прозор отворен након затварања последње картице" },
        LocalizedText{ TXT_GENERAL_TAB, L"Опште" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Увези XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"Тражи &уназад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Крај реда" },
        LocalizedText{ TXT_FIND_FAILED, L"Претрага није успела." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Разликуј велика и мала слова" },
        LocalizedText{ TXT_FIND_NEXT, L"&Пронађи следеће" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст није пронађен." },
        LocalizedText{ TXT_FIND_REGEX, L"Регуларни &израз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Регуларни израз: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"П&очетак реда" },
        LocalizedText{ TXT_FIND_TITLE, L"Пронађи — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Само целе речи" },
        LocalizedText{ TXT_FIND_WHAT, L"&Тражи:" },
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
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab у стилу система Windows 10" },
        LocalizedText{ TXT_BLUE_TITLE, L"Плава насловна трака активног прозора" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Компактни истраживач датотека у стилу система Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Контекстни менији у стилу система Windows 10" },
        LocalizedText{ TXT_HIDE_EXPLORER_TITLE_ICON, L"Сакриј наслов и икону Истраживача" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Текст лиценце није доступан." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Отвори у подразумеваном прегледачу" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копирај &адресу" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копирај &податке" },
        LocalizedText{ TXT_DESCRIPTION, L"Изворно прилагођавање Windows-а." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Оштри углови прозора" },
        LocalizedText{ TXT_BASIC_THEME, L"Насловне траке за Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Сакриј датотеке и фасцикле чији назив почиње тачком" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна трака задатака" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Користи контролу јачине звука из система Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Изворни углови прозора" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Операцију није могуће довршити." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Истраживач датотека се више пута неочекивано затворио. Pilox је привремено обуставио измене "
            L"траке задатака и контекстних менија. Покушати поново?"
        },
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
            L"картицу.\r\n\r\nПРОЗОРИ\r\nAlt+Tab у стилу система Windows 10\r\nПритисните Alt+Tab да "
            L"прелазите с једног прозора на други уз преглед. Искључивање враћа претходни пребацивач. Захтева"
            L" Windows 11 x64.\r\n\r\nПлава насловна трака активног прозора\r\nИстиче активни прозор плавом "
            L"бојом ако користи системску насловну траку.\r\n\r\nОштри углови прозора\r\nМења заобљене "
            L"углове прозора у оштре. Захтева Windows 11.\r\n\r\n"
            L"Изглед прозора\r\n„Системски“ враћа системски оквир. Остале опције мењају "
            L"насловне траке и оквире подржаних прозора. Прозори фасцикли у Истраживачу и прозори конзоле "
            L"задржавају уобичајени изглед.\r\n\r\nТРАКА ЗАДАТАКА\r\nКомпактна трака задатака\r\nСмањује "
            L"траку задатака у Windows-у 11. Искључивање или излазак враћа изворни распоред. Захтева Windows "
            L"11 x64.\r\n\r\nКомпактна трака задатака укључује малу дугмад и скрива претрагу и виџете. Ако "
            L"Windows допушта правило за виџете, њихов прекидач није доступан док ради компактна трака. У "
            L"супротном их Pilox скрива директно на траци задатака. Искључивање враћа изворни распоред траке "
            L"и претходну доступност виџета.\r\n\r\nАко се Истраживач датотека више пута неочекивано затвори,"
            L" Pilox привремено обуставља измене траке задатака и контекстних менија. Кликните на обавештење "
            L"да бисте покушали поново. Остале функције и даље раде.\r\n\r\nPilox може захтевати везу са "
            L"Интернетом при првој употреби компактне траке задатака или компактног менија Старт.\r\n\r\n"
            L"Анимирај стрелицу скривених икона\r\nИскључивање оставља стрелицу скривених икона непомичном."
            L"\r\n\r\nИкона микрофона у стилу система Windows 10\r\nПриказује икону у стилу система Windows "
            L"10 док се микрофон користи. Опција је подразумевано укључена.\r\n\r\nКористи контролу јачине "
            L"звука из система Windows 7\r\nОзначено: изворна контрола јачине звука из Windows-а 7. "
            L"Неозначено: контрола из Windows-а 10. Захтева компактну траку задатака.\r\n\r\nМЕНИ СТАРТ\r\n"
            L"Компактни мени Старт\r\nПриказује мени Старт с плочицама у стилу система Windows 10. Ради с оба"
            L" распореда траке задатака. Искључивање или излазак враћа претходни режим. Захтева Windows 11 "
            L"x64.\r\n\r\nИскључи глатко померање\r\nТочкић миша помера мени у корацима, без анимације.\r\n"
            L"\r\nУвек приказуј траке за померање\r\nПотребне траке за померање у компактном Старту остају "
            L"видљиве без преласка показивачем. Искључите за примену поставке Windows-а.\r\n\r\nУвек понуди "
            L"отварање локације датотеке\r\nДодаје команду у контекстни мени апликације ако Pilox може да "
            L"пронађе њену датотеку или фасциклу.\r\n\r\nИкона Подешавања\r\nПриказује изворно дугме "
            L"Подешавања у левој колони компактног Старта. Отвара иста подешавања Windows-а као Win+I.\r\n"
            L"\r\nИСТРАЖИВАЧ\r\nКонтекстни менији у стилу система Windows 10\r\nКористи контекстне меније у "
            L"стилу система Windows 10 за датотеке и фасцикле. Захтева Windows 11 x64.\r\n\r\nСакриј датотеке"
            L" и фасцикле чији назив почиње тачком\r\nСакрива у Истраживачу ставке чији назив почиње тачком, "
            L"на пример .git. Освежите фасциклу након промене подешавања. Укључите приказ скривених ставки да"
            L" бисте их видели.\r\n\r\nКомпактни истраживач датотека у стилу система Windows 10\r\nНови "
            L"прозори имају скупљену траку и мањи размак између ставки. Поново отворите постојеће прозоре да "
            L"бисте видели промену.\r\n\r\nСакриј наслов и икону Истраживача\r\nСкрива наслов и икону на "
            L"насловној траци прозора фасцикли у Истраживачу.\r\n\r\nMICROSOFT EDGE\r\nОве опције су "
            L"подразумевано укључене. Pilox одржава изабрана подешавања прегледача док ради.\r\n\r\n"
            L"Веб-садржај без заобљених углова и маргина\r\nУклања заобљене углове и унутрашњи оквир "
            L"веб-страница и прилагођава картице и адресну траку. Графички захтевне веб-апликације могу "
            L"радити спорије уз ову опцију.\r\n\r\nСакриј ометајуће функције и користи празну почетну "
            L"страницу\r\nОткачи дугме Омиљено са траке са алаткама и држи га скривеним док је ова опција "
            L"укључена. Звездица у адресној траци остаје доступна.\r\n\r\nКористи празне почетне странице и "
            L"нове картице. Скрива Copilot, Rewards, предлоге за куповину и прегледе картица и потискује "
            L"промотивне поруке и аутоматски увоз из других прегледача. Искључује и рад у позадини.\r\n\r\n"
            L"Остави прозор отворен након затварања последње картице\r\nЗатварање последње картице са "
            L"веб-страницом оставља обичан прозор отворен са новом картицом. Захтева Edge 159 или новији. Не "
            L"односи се на InPrivate или прозоре госта. Када су укључене празне нове картице, прозор остаје "
            L"отворен и након затварања заменске картице.\r\n\r\nНакон промене ових опција затворите све "
            L"прозоре Edge-а и поново отворите прегледач. Искључивање опције или затварање Pilox-а враћа "
            L"сачувана правила прегледача и пречице.\r\n\r\nОПШТЕ\r\nЈезик програма\r\nИзаберите језик у "
            L"подешавањима. Језик се мења чим примените подешавања, а избор се чува за наредна покретања. "
            L"Први пут користи се језик Windows интерфејса или амерички енглески.\r\n\r\nЧувај подешавања у "
            L"XML формату\r\nКада је ова опција укључена, подешавања и положаји прозора чувају се у "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nПокрени уз Windows\r\nАутоматски покреће Pilox"
            L" после пријаве у Windows. Након премештања програма у другу фасциклу поново укључите аутоматско"
            L" покретање.\r\n\r\nУпозори на несачуване измене\r\nПри затварању подешавања са несачуваним "
            L"променама поставља се питање о чувању.\r\n\r\nУвези XML… / Извези XML…\r\nИзвоз прво чува и "
            L"примењује тренутне опције, а затим чува њихову копију у изабрану XML датотеку. Увоз замењује "
            L"сачуване опције подешавањима из XML датотеке и одмах их примењује.\r\n\r\nПОМОЋ\r\nПритисните "
            L"F1 у Подешавањима да отворите помоћ.\r\n\r\nУ Помоћи и О програму Ctrl+F отвара претрагу, F3 и "
            L"Shift+F3 проналазе следеће и претходно поклапање, а Ctrl+P отвара штампање. Pilox наставља да "
            L"ради након затварања ових прозора.\r\n\r\nПретражује текст у тренутном прозору Помоћ или О "
            L"програму. Можете разликовати велика и мала слова, тражити целе речи, ограничити подударање на "
            L"почетак или крај реда, користити регуларне изразе и претраживати уназад.\r\n\r\nКОМПАТИБИЛНОСТ"
            L"\r\nPilox је намењен за Windows 8, Windows Server 2012 и новије. Неке функције захтевају "
            L"Windows 11 x64. Опције које нису применљиве на систем сиве су и недоступне."
        },
    }),
    DefineLanguage(LANG_UK, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox уже працює в області сповіщень." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Ця програма не підтримує версію Windows, яка працює на вашому комп’ютері."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Завантаження потрібних файлів…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Рядки заголовків Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Рядки заголовків без теми" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Рядки заголовків Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Рядки заголовків Windows Standard" },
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
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не закривати вікно після закриття останньої вкладки" },
        LocalizedText{ TXT_GENERAL_TAB, L"Загальні" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Імпортувати XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Шукати назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Кінець рядка" },
        LocalizedText{ TXT_FIND_FAILED, L"Пошук не вдався." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Враховувати регістр" },
        LocalizedText{ TXT_FIND_NEXT, L"Знайти &далі" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст не знайдено." },
        LocalizedText{ TXT_FIND_REGEX, L"&Регулярний вираз" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Регулярний вираз: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"&Початок рядка" },
        LocalizedText{ TXT_FIND_TITLE, L"Знайти — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Лише цілі слова" },
        LocalizedText{ TXT_FIND_WHAT, L"&Знайти:" },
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
        LocalizedText{ TXT_BLUE_TITLE, L"Синій заголовок активного вікна" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Компактний Провідник у стилі Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Контекстні меню у стилі Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Текст ліцензії недоступний." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Відкрити в типовому браузері" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копіювати &адресу" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"&Копіювати відомості" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативне налаштування Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Прямі кути вікон" },
        LocalizedText{ TXT_BASIC_THEME, L"Рядки заголовків Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Приховувати файли й папки, назви яких починаються з крапки" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактна панель завдань" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Використовувати регулятор гучності з Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Початкові кути вікон" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не вдалося завершити операцію." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Файловий провідник кілька разів несподівано завершив роботу. Pilox призупинив зміни панелі "
            L"завдань і контекстних меню. Повторити спробу?"
        },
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
            L"\r\nСиній заголовок активного вікна\r\nВиділяє активне вікно синім кольором, якщо воно "
            L"використовує системний рядок заголовка.\r\n\r\nПрямі кути вікон\r\nЗамінює заокруглені кути "
            L"вікон на прямі. Потрібна Windows 11.\r\n\r\n"
            L"Вигляд вікон\r\n«Системний» відновлює системну рамку. Інші параметри змінюють заголовки й рамки"
            L" підтримуваних вікон. Вікна папок у Провіднику та вікна консолі зберігають звичний вигляд.\r\n"
            L"\r\nПАНЕЛЬ ЗАВДАНЬ\r\nКомпактна панель завдань\r\nРобить панель завдань Windows 11 "
            L"компактнішою. Вимкнення або вихід відновлює початкове розташування. Потрібна Windows 11 x64."
            L"\r\n\r\nКомпактна панель завдань вмикає малі кнопки та приховує пошук і віджети. Якщо Windows "
            L"дозволяє політику віджетів, їхній перемикач залишається недоступним, поки працює компактна "
            L"панель. В іншому разі Pilox приховує віджети безпосередньо на панелі завдань. Вимкнення "
            L"відновлює початкове розташування панелі та попередню доступність віджетів.\r\n\r\nЯкщо Файловий"
            L" провідник кілька разів несподівано завершує роботу, Pilox призупиняє зміни панелі завдань і "
            L"контекстних меню. Натисніть сповіщення, щоб повторити спробу. Решта функцій працюють і далі."
            L"\r\n\r\nПід час першого використання компактної панелі завдань або компактного меню «Пуск» "
            L"Pilox може потребувати підключення до Інтернету.\r\n\r\nАнімувати стрілку прихованих піктограм"
            L"\r\nЯкщо вимкнути цю опцію, стрілка прихованих піктограм залишається нерухомою.\r\n\r\n"
            L"Піктограма мікрофона в стилі Windows 10\r\nПоказує піктограму в стилі Windows 10, коли мікрофон"
            L" використовується. Параметр увімкнено за замовчуванням.\r\n\r\nВикористовувати регулятор "
            L"гучності з Windows 7\r\nПозначено: початковий регулятор гучності Windows 7. Не позначено: "
            L"регулятор Windows 10. Потребує компактної панелі завдань.\r\n\r\nМЕНЮ «ПУСК»\r\nКомпактне меню "
            L"Пуск\r\nПоказує меню «Пуск» із плитками в стилі Windows 10. Працює з обома варіантами панелі "
            L"завдань. Вимкнення або вихід відновлює попередній режим. Потрібна Windows 11 x64.\r\n\r\n"
            L"Вимкнути плавне прокручування\r\nКоліщатко миші прокручує меню кроками, без анімації.\r\n\r\n"
            L"Завжди показувати смуги прокручування\r\nПотрібні смуги прокручування в компактному меню Пуск "
            L"залишаються видимими без наведення вказівника. Вимкніть, щоб використовувати параметр Windows."
            L"\r\n\r\nЗавжди пропонувати відкриття розташування файлу\r\nДодає команду до контекстного меню "
            L"програми, якщо Pilox може знайти її файл або папку.\r\n\r\nПіктограма Параметрів\r\nПоказує "
            L"початкову кнопку Параметрів у лівому стовпці компактного меню Пуск. Відкриває ті самі параметри"
            L" Windows, що й Win+I.\r\n\r\nПРОВІДНИК\r\nКонтекстні меню у стилі Windows 10\r\nВикористовує "
            L"контекстні меню у стилі Windows 10 для файлів і папок. Потрібна Windows 11 x64.\r\n\r\n"
            L"Приховувати файли й папки, назви яких починаються з крапки\r\nПриховує у Провіднику елементи, "
            L"назви яких починаються з крапки, наприклад .git. Після зміни параметра оновіть папку. Щоб "
            L"побачити ці елементи, увімкніть показ прихованих елементів.\r\n\r\nКомпактний Провідник у "
            L"стилі Windows 10\r\nУ нових вікнах стрічку згорнуто, а відстань між елементами зменшено. Щоб "
            L"побачити зміни, відкрийте наявні вікна знову.\r\n\r\nПриховати заголовок і піктограму "
            L"Провідника\r\nПриховує заголовок і піктограму в рядках заголовків вікон папок Провідника.\r\n"
            L"\r\nMICROSOFT EDGE\r\nЦі параметри ввімкнено типово. Pilox підтримує вибрані "
            L"налаштування браузера, поки працює.\r\n\r\nВебвміст без заокруглених кутів і полів\r\nПрибирає "
            L"заокруглені кути й внутрішню рамку вебсторінок та змінює вигляд вкладок і адресного рядка. "
            L"Графічно вимогливі вебзастосунки з цим параметром можуть працювати повільніше.\r\n\r\nПриховати"
            L" відволікальні функції й використовувати порожню домашню сторінку\r\nВідкріплює кнопку "
            L"«Уподобання» від панелі інструментів і залишає її прихованою, поки цю опцію ввімкнено. Зірочка "
            L"в адресному рядку залишається доступною.\r\n\r\nВикористовує порожні початкові сторінки й нові "
            L"вкладки. Приховує Copilot, Rewards, пропозиції покупок і попередній перегляд вкладок та блокує "
            L"рекламні повідомлення й автоматичний імпорт з інших браузерів. Також вимикає роботу у фоновому "
            L"режимі.\r\n\r\nНе закривати вікно після закриття останньої вкладки\r\nПісля закриття останньої "
            L"вкладки з вебсторінкою звичайне вікно залишається відкритим із новою вкладкою. Потребує Edge "
            L"159 або новішого. Не стосується InPrivate або гостьових вікон. Якщо ввімкнено порожні нові "
            L"вкладки, вікно залишається відкритим і після закриття замінної вкладки.\r\n\r\nПісля зміни цих "
            L"параметрів закрийте всі вікна Edge й знову відкрийте браузер. Вимкнення параметра або закриття "
            L"Pilox відновлює збережені політики браузера та ярлики.\r\n\r\nЗАГАЛЬНІ\r\nМова програми\r\n"
            L"Виберіть мову в налаштуваннях. Мова змінюється одразу після застосування налаштувань, а вибір "
            L"зберігається для наступних запусків. Спочатку використовується мова інтерфейсу Windows або "
            L"американська англійська.\r\n\r\nЗберігати налаштування у форматі XML\r\nЯкщо цей параметр "
            L"увімкнено, налаштування й положення вікон зберігаються у "
            L"%AppData%\\FortSoft\\Pilox\\settings.xml.\r\n\r\nЗапускати разом із Windows\r\nАвтоматично "
            L"запускає Pilox після входу до Windows. Після переміщення програми в іншу папку знову ввімкніть "
            L"автоматичний запуск.\r\n\r\nПопереджати про незбережені зміни\r\nПід час закриття налаштувань "
            L"із незбереженими змінами пропонується зберегти їх.\r\n\r\nІмпортувати XML… / Експортувати XML…"
            L"\r\nЕкспорт спочатку зберігає й застосовує поточні параметри, а потім зберігає їхню копію у "
            L"вибраний файл XML. Імпорт замінює збережені параметри налаштуваннями з файлу XML й одразу їх "
            L"застосовує.\r\n\r\nДОВІДКА\r\nНатисніть F1 у Налаштуваннях, щоб відкрити довідку.\r\n\r\nУ "
            L"Довідці та Про програму Ctrl+F відкриває пошук, F3 і Shift+F3 знаходять наступний і попередній "
            L"збіг, а Ctrl+P відкриває друк. Після закриття цих вікон Pilox продовжує працювати.\r\n\r\nШукає"
            L" в тексті поточного вікна Довідки або Про програму. Можна враховувати регістр літер, шукати "
            L"цілі слова, обмежувати збіги початком чи кінцем рядка, використовувати регулярні вирази та "
            L"шукати назад.\r\n\r\nСУМІСНІСТЬ\r\nPilox призначено для Windows 8, Windows Server 2012 і "
            L"новіших систем. Деякі функції потребують Windows 11 x64. Непридатні для поточної системи "
            L"параметри сірі та недоступні."
        },
    }),
    DefineLanguage(LANG_RU, std::initializer_list<LocalizedText>{
        LocalizedText{ TXT_ALREADY_RUNNING, L"Pilox уже работает в области уведомлений." },
        LocalizedText{ TXT_UNSUPPORTED_WINDOWS,
            L"Эта программа не поддерживает версию Windows, работающую на вашем компьютере."
        },
        LocalizedText{ TXT_DOWNLOADING_FILES, L"Загрузка необходимых файлов…" },
        LocalizedText{ TXT_CLASSIC_TITLE_BARS, L"Строки заголовков Windows Classic" },
        LocalizedText{ TXT_CLASSIC_APPEARANCE, L"Windows Classic" },
        LocalizedText{ TXT_UNTHEMED_TITLE_BARS, L"Строки заголовков без темы" },
        LocalizedText{ TXT_BASIC_TITLE_BARS, L"Строки заголовков Windows Basic" },
        LocalizedText{ TXT_STANDARD_TITLE_BARS, L"Строки заголовков Windows Standard" },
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
        LocalizedText{ TXT_EDGE_KEEP_OPEN, L"Не закрывать окно при закрытии последней вкладки" },
        LocalizedText{ TXT_GENERAL_TAB, L"Общие" },
        LocalizedText{ TXT_IMPORT_SETTINGS_LABEL, L"&Импортировать XML…" },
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
        LocalizedText{ TXT_FIND_BACKWARD, L"&Искать назад" },
        LocalizedText{ TXT_FIND_ENDS_WITH, L"&Конец строки" },
        LocalizedText{ TXT_FIND_FAILED, L"Поиск не удался." },
        LocalizedText{ TXT_FIND_MATCH_CASE, L"&Учитывать регистр" },
        LocalizedText{ TXT_FIND_NEXT, L"Найти &далее" },
        LocalizedText{ TXT_FIND_NOT_FOUND, L"Текст не найден." },
        LocalizedText{ TXT_FIND_REGEX, L"&Регулярное выражение" },
        LocalizedText{ TXT_FIND_REGEX_ERROR, L"Регулярное выражение: %s" },
        LocalizedText{ TXT_FIND_STARTS_WITH, L"Начало &строки" },
        LocalizedText{ TXT_FIND_TITLE, L"Найти — %s" },
        LocalizedText{ TXT_FIND_WHOLE_WORDS, L"&Только слова целиком" },
        LocalizedText{ TXT_FIND_WHAT, L"&Найти:" },
        LocalizedText{ TXT_PAGE_SETUP_FAILED, L"Настройка страницы не удалась." },
        LocalizedText{ TXT_REGEX_INVALID, L"Недопустимое регулярное выражение." },
        LocalizedText{ TXT_REGEX_ESCAPE, L"Недопустимая управляющая последовательность." },
        LocalizedText{ TXT_REGEX_BRACKET, L"Отсутствует или не на месте квадратная скобка." },
        LocalizedText{ TXT_REGEX_PARENTHESIS, L"Отсутствует или не на месте круглая скобка." },
        LocalizedText{ TXT_REGEX_REPEAT, L"Недопустимое повторение." },
        LocalizedText{ TXT_REGEX_RANGE, L"Недопустимый диапазон символов." },
        LocalizedText{ TXT_REGEX_COMPLEXITY, L"Выражение слишком сложное." },
        LocalizedText{ TXT_ANIMATE_TRAY_CHEVRON, L"Анимировать стрелку скрытых значков" },
        LocalizedText{ TXT_CLASSIC_MICROPHONE, L"Значок микрофона в стиле Windows 10" },
        LocalizedText{ TXT_CLASSIC_SWITCHER, L"Alt+Tab в стиле Windows 10" },
        LocalizedText{ TXT_BLUE_TITLE, L"Синий заголовок активного окна" },
        LocalizedText{ TXT_COMPACT_EXPLORER, L"Компактный Проводник в стиле Windows 10" },
        LocalizedText{ TXT_CLASSIC_EXPLORER, L"Контекстные меню в стиле Windows 10" },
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
        LocalizedText{ TXT_ABOUT_LICENSE_UNAVAILABLE, L"Текст лицензии недоступен." },
        LocalizedText{ TXT_OPEN_IN_BROWSER_LABEL, L"&Открыть в браузере по умолчанию" },
        LocalizedText{ TXT_COPY_URL_LABEL, L"Копировать &адрес" },
        LocalizedText{ TXT_COPY_INFORMATION_LABEL, L"Копировать &сведения" },
        LocalizedText{ TXT_DESCRIPTION, L"Нативная настройка Windows." },
        LocalizedText{ TXT_SHARP_CORNERS, L"Прямые углы окон" },
        LocalizedText{ TXT_BASIC_THEME, L"Строки заголовков Windows Basic" },
        LocalizedText{ TXT_WINDOWS2000, L"Windows Standard" },
        LocalizedText{ TXT_WINDOWS2000_CONTROLS, L"Windows Classic" },
        LocalizedText{ TXT_HIDE_DOTFILES, L"Скрывать файлы и папки, имена которых начинаются с точки" },
        LocalizedText{ TXT_COMPACT_TASKBAR, L"Компактная панель задач" },
        LocalizedText{ TXT_CLASSIC_VOLUME, L"Использовать регулятор громкости из Windows 7" },
        LocalizedText{ TXT_ORIGINAL_CORNERS, L"Исходные углы окон" },
        LocalizedText{ TXT_OPERATION_FAILED, L"Не удалось завершить операцию." },
        LocalizedText{ TXT_SHELL_HOOK_PAUSED,
            L"Проводник несколько раз неожиданно завершал работу. Pilox приостановил настройку панели задач и"
            L" контекстных меню. Повторить попытку?"
        },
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
            L"переключает на следующую вкладку; Ctrl+Shift+Tab переключает на предыдущую вкладку.\r\n\r\nОКНА"
            L"\r\nAlt+Tab в стиле Windows 10\r\nНажмите Alt+Tab для переключения между окнами с "
            L"предпросмотром. Выключение восстанавливает предыдущий переключатель. Требуется Windows 11 x64."
            L"\r\n\r\nСиний заголовок активного окна\r\nВыделяет активное окно синим цветом, если оно "
            L"использует системную строку заголовка.\r\n\r\nПрямые углы окон\r\nЗаменяет скруглённые углы "
            L"окон прямыми. Требуется Windows 11.\r\n\r\nВид окон\r\n«Системный» восстанавливает системную "
            L"рамку. Остальные параметры меняют заголовки и рамки поддерживаемых окон. Окна папок Проводника "
            L"и окна консоли сохраняют привычный вид.\r\n\r\n"
            L"ПАНЕЛЬ ЗАДАЧ\r\nКомпактная панель задач\r\nДелает панель задач Windows 11 "
            L"компактнее. Отключение или выход восстанавливает исходное расположение. Требуется Windows 11 "
            L"x64.\r\n\r\nКомпактная панель задач включает маленькие кнопки и скрывает поиск и "
            L"мини-приложения. Если Windows разрешает политику мини-приложений, их переключатель остаётся "
            L"недоступным, пока работает компактная панель. В противном случае Pilox скрывает мини-приложения"
            L" прямо на панели задач. Отключение восстанавливает исходное расположение панели и прежнюю "
            L"доступность мини-приложений.\r\n\r\nЕсли Проводник несколько раз неожиданно завершает работу, "
            L"Pilox приостанавливает настройку панели задач и контекстных меню. Нажмите на уведомление, чтобы"
            L" повторить попытку. Остальные функции продолжают работать.\r\n\r\nПри первом использовании "
            L"компактной панели задач или компактного меню «Пуск» Pilox может потребоваться подключение к "
            L"Интернету.\r\n\r\nАнимировать стрелку скрытых значков\r\nПри отключении стрелка скрытых значков"
            L" остаётся неподвижной.\r\n\r\nЗначок микрофона в стиле Windows 10\r\nПоказывает значок в стиле "
            L"Windows 10, когда используется микрофон. Параметр включён по умолчанию.\r\n\r\nИспользовать "
            L"регулятор громкости из Windows 7\r\nОтмечено: исходный регулятор громкости Windows 7. Не "
            L"отмечено: регулятор Windows 10. Требуется компактная панель задач.\r\n\r\nМЕНЮ «ПУСК»\r\n"
            L"Компактное меню Пуск\r\nПоказывает меню «Пуск» с плитками в стиле Windows 10. Работает с обоими"
            L" вариантами панели задач. Отключение или выход восстанавливает предыдущий режим. Требуется "
            L"Windows 11 x64.\r\n\r\nОтключить плавную прокрутку\r\nКолесо мыши прокручивает меню по шагам, "
            L"без анимации.\r\n\r\nВсегда показывать полосы прокрутки\r\nНужные полосы прокрутки в компактном"
            L" меню Пуск видны без наведения указателя. Выключите, чтобы использовать настройку Windows.\r\n"
            L"\r\nВсегда предлагать открытие расположения файла\r\nДобавляет команду в контекстное меню "
            L"приложения, если Pilox может найти его файл или папку.\r\n\r\nЗначок Параметров\r\nПоказывает "
            L"исходную кнопку Параметров в левом столбце компактного меню Пуск. Открывает те же параметры "
            L"Windows, что и Win+I.\r\n\r\nПРОВОДНИК\r\nКонтекстные меню в стиле Windows 10\r\nИспользует "
            L"контекстные меню в стиле Windows 10 для файлов и папок. Требуется Windows 11 x64.\r\n\r\n"
            L"Скрывать файлы и папки, имена которых начинаются с точки\r\nСкрывает в Проводнике элементы, "
            L"названия которых начинаются с точки, например .git. После изменения настройки обновите папку. "
            L"Чтобы увидеть эти элементы, включите показ скрытых элементов.\r\n\r\nКомпактный Проводник в "
            L"стиле Windows 10\r\nВ новых окнах лента свёрнута, а расстояние между элементами уменьшено. "
            L"Чтобы увидеть изменения, заново откройте уже открытые окна.\r\n\r\nСкрыть заголовок и значок "
            L"Проводника\r\nСкрывает заголовок и значок в строках заголовков окон папок Проводника.\r\n\r\n"
            L"MICROSOFT EDGE\r\nЭти параметры включены по умолчанию. Pilox поддерживает выбранные настройки "
            L"браузера, пока работает.\r\n\r\nВеб-содержимое без скруглённых углов и полей\r\nУбирает "
            L"закруглённые углы и внутреннюю рамку веб-страниц и меняет вид вкладок и адресной строки. "
            L"Графически требовательные веб-приложения с этим параметром могут работать медленнее.\r\n\r\n"
            L"Скрыть отвлекающие функции и использовать пустую домашнюю страницу\r\nОткрепляет кнопку "
            L"«Избранное» от панели инструментов и оставляет её скрытой, пока этот параметр включён. "
            L"Звёздочка в адресной строке остаётся доступной.\r\n\r\nИспользует пустые начальные страницы и "
            L"новые вкладки. Скрывает Copilot, Rewards, предложения покупок и предпросмотр вкладок, а также "
            L"блокирует рекламные сообщения и автоматический импорт из других браузеров. Также отключает "
            L"работу в фоновом режиме.\r\n\r\nНе закрывать окно при закрытии последней вкладки\r\nПосле "
            L"закрытия последней вкладки с веб-страницей обычное окно остаётся открытым с новой вкладкой. "
            L"Требуется Edge 159 или новее. Не относится к InPrivate или гостевым окнам. При включённых "
            L"пустых новых вкладках окно остаётся открытым и после закрытия заменяющей вкладки.\r\n\r\nПосле "
            L"изменения этих параметров закройте все окна Edge и снова откройте браузер. Отключение параметра"
            L" или закрытие Pilox восстанавливает сохранённые политики браузера и ярлыки.\r\n\r\nОБЩИЕ\r\n"
            L"Язык программы\r\nВыберите язык в настройках. Язык меняется сразу после применения настроек, а "
            L"выбор сохраняется для следующих запусков. Изначально используется язык интерфейса Windows или "
            L"американский английский.\r\n\r\nСохранять настройки в формате XML\r\nЕсли этот параметр "
            L"включён, настройки и положения окон сохраняются в %AppData%\\FortSoft\\Pilox\\settings.xml.\r\n"
            L"\r\nЗапускать вместе с Windows\r\nАвтоматически запускает Pilox после входа в Windows. После "
            L"переноса программы в другую папку снова включите автоматический запуск.\r\n\r\nПредупреждать о "
            L"несохранённых изменениях\r\nПри закрытии настроек с несохранёнными изменениями предлагается "
            L"сохранить их.\r\n\r\nИмпортировать XML… / Экспортировать XML…\r\nЭкспорт сначала сохраняет и "
            L"применяет текущие параметры, а затем сохраняет их копию в выбранный файл XML. Импорт заменяет "
            L"сохранённые параметры настройками из файла XML и сразу их применяет.\r\n\r\nСПРАВКА\r\nНажмите "
            L"F1 в Настройках, чтобы открыть справку.\r\n\r\nВ окнах «Справка» и «О программе» нажмите Ctrl+F"
            L" для поиска или Ctrl+P для печати. Для перехода к следующему совпадению нажмите F3, а к "
            L"предыдущему — Shift+F3. После закрытия этих окон Pilox продолжает работать.\r\n\r\nИщет в "
            L"тексте текущего окна Справки или О программе. Можно учитывать регистр букв, искать целые слова,"
            L" ограничивать совпадения началом или концом строки, использовать регулярные выражения и искать "
            L"назад.\r\n\r\nСОВМЕСТИМОСТЬ\r\nPilox предназначен для Windows 8, Windows Server 2012 и более "
            L"новых систем. Некоторым функциям нужна Windows 11 x64. Неприменимые к текущей системе параметры"
            L" отображаются серыми и недоступны."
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

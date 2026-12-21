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

#pragma once

#include <windows.h>

/// Supported application languages and translated text identifiers.
enum AppLanguage {
    LANG_CS,
    LANG_EN_US,
    LANG_EN_GB,
    LANG_EN_AU,
    LANG_DE,
    LANG_FR,
    LANG_ES,
    LANG_IT,
    LANG_PT,
    LANG_PL,
    LANG_SK,
    LANG_DA,
    LANG_FI,
    LANG_IS,
    LANG_NB,
    LANG_SV,
    LANG_TR,
    LANG_ET,
    LANG_GA,
    LANG_LT,
    LANG_LV,
    LANG_HU,
    LANG_MT,
    LANG_NL,
    LANG_RO,
    LANG_EL,
    LANG_BS,
    LANG_HR,
    LANG_SL,
    LANG_CNR,
    LANG_BE,
    LANG_BG,
    LANG_MK,
    LANG_SR,
    LANG_UK,
    LANG_RU,
    LANG_COUNT
};

enum TextId {
    TXT_SETTINGS,
    TXT_SAVE,
    TXT_CANCEL,
    TXT_APPLY,
    TXT_UNTHEMED_TITLE_BARS,
    TXT_BASIC_TITLE_BARS,
    TXT_STANDARD_TITLE_BARS,
    TXT_STANDARD_APPEARANCE,
    TXT_CLASSIC_TITLE_BARS,
    TXT_CLASSIC_APPEARANCE,
    TXT_NATIVE_STYLES,
    TXT_VISUAL_STYLES_GROUP,
    TXT_HELP,
    TXT_ABOUT,
    TXT_CLOSE,
    TXT_LANGUAGE,
    TXT_ABOUT_VERSION_LABEL,
    TXT_ABOUT_PLATFORM_LABEL,
    TXT_ABOUT_WEBSITE_LABEL,
    TXT_HELP_WINDOW_TITLES,
    TXT_ABOUT_VISIT_TOOLTIP,
    TXT_ABOUT_WEBSITE_FAILED,
    TXT_ABOUT_COPY_URL_FAILED,
    TXT_ABOUT_COPY_INFORMATION_FAILED,
    TXT_ABOUT_LICENSE_UNAVAILABLE,
    TXT_OPEN_IN_BROWSER_LABEL,
    TXT_COPY_URL_LABEL,
    TXT_COPY_INFORMATION_LABEL,
    TXT_DESCRIPTION,
    TXT_SHARP_CORNERS,
    TXT_BASIC_THEME,
    TXT_WINDOWS2000,
    TXT_WINDOWS2000_CONTROLS,
    TXT_HIDE_DOTFILES,
    TXT_COMPACT_TASKBAR,
    TXT_ORIGINAL_CORNERS,
    TXT_OPERATION_FAILED,
    TXT_EXIT,
    TXT_LANGUAGE_NAME,
    TXT_LANGUAGE_LOCALE,
    TXT_HELP_TEXT,
    TXT_NOTIFICATION_CENTER,
    TXT_COMPACT_START,
    TXT_DISABLE_SMOOTH_SCROLL,
    TXT_ALWAYS_SHOW_SCROLLBARS,
    TXT_START_SETTINGS_ICON,
    TXT_START_FILE_LOCATION,
    TXT_ANIMATE_TRAY_CHEVRON,
    TXT_CLASSIC_MICROPHONE,
    TXT_CLASSIC_SWITCHER,
    TXT_CLASSIC_EXPLORER,
    TXT_COMPACT_EXPLORER,
    TXT_BLUE_TITLE,
    TXT_HIDE_EXPLORER_TITLE_ICON,
    TXT_CLASSIC_VOLUME,
    TXT_FIND_BACKWARD,
    TXT_FIND_ENDS_WITH,
    TXT_FIND_FAILED,
    TXT_FIND_MATCH_CASE,
    TXT_FIND_NEXT,
    TXT_FIND_NOT_FOUND,
    TXT_FIND_REGEX,
    TXT_FIND_REGEX_ERROR,
    TXT_FIND_STARTS_WITH,
    TXT_FIND_TITLE,
    TXT_FIND_WHOLE_WORDS,
    TXT_FIND_WHAT,
    TXT_PAGE_SETUP_FAILED,
    TXT_REGEX_INVALID,
    TXT_REGEX_ESCAPE,
    TXT_REGEX_BRACKET,
    TXT_REGEX_PARENTHESIS,
    TXT_REGEX_REPEAT,
    TXT_REGEX_RANGE,
    TXT_REGEX_COMPLEXITY,
    TXT_PRINT_FAILED,
    TXT_WINDOWS_TAB,
    TXT_TASKBAR_TAB,
    TXT_START_TAB,
    TXT_EXPLORER_TAB,
    TXT_EDGE_TAB,
    TXT_EDGE_SQUARE,
    TXT_EDGE_SIMPLIFY,
    TXT_EDGE_KEEP_OPEN,
    TXT_GENERAL_TAB,
    TXT_START_WITH_WINDOWS,
    TXT_XML_STORAGE_LABEL,
    TXT_IMPORT_SETTINGS_LABEL,
    TXT_EXPORT_SETTINGS_LABEL,
    TXT_XML_FILE_TYPE_LABEL,
    TXT_TEXT_FILE_TYPE_LABEL,
    TXT_INVALID_SETTINGS_FILE,
    TXT_SETTINGS_EXPORT_FAILED,
    TXT_WARN_UNSAVED_CHANGES_LABEL,
    TXT_UNSAVED_SETTINGS_PROMPT,
    TXT_ALREADY_RUNNING,
    TXT_UNSUPPORTED_WINDOWS,
    TXT_DOWNLOADING_FILES,
    TXT_SHELL_HOOK_PAUSED,
    TXT_COUNT
};

/// Pairs a translated text identifier with its localized value.
struct LocalizedText {
    TextId id;
    const wchar_t* text;
};

/// Stores one language identifier and its complete indexed translation table.
struct LocalizedLanguage {
    AppLanguage id;
    const wchar_t* texts[TXT_COUNT];
};

/// Returns the compile-time checked translation for a valid language and named text key.
const wchar_t* GetLocalizedText(AppLanguage language, TextId id);

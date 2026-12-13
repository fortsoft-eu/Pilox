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

#include "EdgeSettingsController.h"
#include "EdgeSettingsState.h"
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <algorithm>
#include <filesystem>
#include <cwchar>
#include <cstring>

/// Defines one documented DWORD browser policy and its enforced value.
struct EdgePolicy {
    const wchar_t* name;
    DWORD value;
};

/// Browser policy location and distraction controls.
static constexpr wchar_t PolicyPath[] = L"Software\\Policies\\Microsoft\\Edge";
static constexpr EdgePolicy CleanPolicies[] = {
    EdgePolicy{ L"AutoImportAtFirstRun", 4 },
    EdgePolicy{ L"ExtensionDeveloperModeSettings", 0 },
    EdgePolicy{ L"StartupBoostEnabled", 0 },
    EdgePolicy{ L"BackgroundModeEnabled", 0 },
    EdgePolicy{ L"ImportOnEachLaunch", 0 },
    EdgePolicy{ L"HideFirstRunExperience", 1 },
    EdgePolicy{ L"DefaultBrowserSettingsCampaignEnabled", 0 },
    EdgePolicy{ L"ShowRecommendationsEnabled", 0 },
    EdgePolicy{ L"PromotionalTabsEnabled", 0 },
    EdgePolicy{ L"ShowPDFDefaultRecommendationsEnabled", 0 },
    EdgePolicy{ L"SpotlightExperiencesAndRecommendationsEnabled", 0 },
    EdgePolicy{ L"ShowMicrosoftRewards", 0 },
    EdgePolicy{ L"EdgeShoppingAssistantEnabled", 0 },
    EdgePolicy{ L"HubsSidebarEnabled", 0 },
    EdgePolicy{ L"StandaloneHubsSidebarEnabled", 0 },
    EdgePolicy{ L"Microsoft365CopilotChatIconEnabled", 0 },
    EdgePolicy{ L"CopilotNewTabPageEnabled", 0 },
    EdgePolicy{ L"CopilotAddressBarSuggestionsEnabled", 0 },
    EdgePolicy{ L"ShareBrowsingHistoryWithCopilotSearchAllowed", 0 },
    EdgePolicy{ L"NewTabPageContentEnabled", 0 },
    EdgePolicy{ L"NewTabPageAllowedBackgroundTypes", 3 },
    EdgePolicy{ L"NewTabPageQuickLinksEnabled", 0 },
    EdgePolicy{ L"NewTabPagePrerenderEnabled", 0 },
    EdgePolicy{ L"HomepageIsNewTabPage", 0 },
    EdgePolicy{ L"RestoreOnStartup", 4 },
    EdgePolicy{ L"SearchbarAllowed", 0 },
    EdgePolicy{ L"SearchbarIsEnabledOnStartup", 0 },
    EdgePolicy{ L"LaunchEdgeOnWindowsStartupEnabled", 0 },
    EdgePolicy{ L"ShowTabPreviewEnabled", 0 },
    EdgePolicy{ L"TabServicesEnabled", 0 },
    EdgePolicy{ L"PersonalizationReportingEnabled", 0 }
};

/// Existing Edge shell handlers whose arguments are maintained.
static constexpr const wchar_t* CommandPaths[] = {
    L"Software\\Classes\\MSEdgeHTM\\shell\\open\\command",
    L"Software\\Classes\\MSEdgePDF\\shell\\open\\command",
    L"Software\\Classes\\MSEdgeMHT\\shell\\open\\command",
    L"Software\\Classes\\microsoft-edge\\shell\\open\\command",
    L"Software\\Clients\\StartMenuInternet\\Microsoft Edge\\shell\\open\\command"
};

/// Native shortcut locations checked for Edge launchers.
static constexpr const KNOWNFOLDERID* ShortcutFolders[] = {
    &FOLDERID_Desktop,
    &FOLDERID_PublicDesktop,
    &FOLDERID_StartMenu,
    &FOLDERID_CommonStartMenu,
    &FOLDERID_UserPinned
};

/// Permission-free blank-tab resources stored in the flat runtime directory.
static constexpr char BlankManifest[] = "{\"manifest_version\":3,\"name\":\"Pilox Blank Page\","
    "\"version\":\"1.0\",\"chrome_url_overrides\":{\"newtab\":\"EdgeBlankPage.html\"}}\r\n";
static constexpr char BlankPage[] = "<!DOCTYPE html><html><head><title></title>"
    "<meta name=\"color-scheme\" content=\"light dark\">"
    "<meta http-equiv=\"refresh\" content=\"0;url=about:blank\"></head><body></body></html>\r\n";

/// Validates that recovery entries belong to Edge before any original values are restored.
static bool IsExpectedState(const std::vector<EdgeRegistryValue>& values,
        const std::vector<EdgeShortcutState>& shortcuts) {
    for (const EdgeRegistryValue& value : values) {
        bool expected = value.root == HKEY_CURRENT_USER
            && (value.path == PolicyPath && !value.name.empty()
                || value.path == L"Software\\Policies\\Microsoft\\Edge\\RestoreOnStartupURLs"
                    && value.name == L"1");
        if (!expected
                && value.name.empty()
                && value.present
                && (value.root == HKEY_CURRENT_USER || value.root == HKEY_LOCAL_MACHINE)) {
            for (const wchar_t* path : CommandPaths) {
                if (value.path == path) {
                    expected = true;
                    break;
                }
            }
        }
        if (!expected) {
            return false;
        }
    }
    for (const EdgeShortcutState& state : shortcuts) {
        std::filesystem::path path(state.path);
        if (!path.is_absolute() || _wcsicmp(path.extension().c_str(), L".lnk") != 0) {
            return false;
        }
    }
    return true;
}

/// Retains the first failed operation while allowing independent updates to finish.
static void RecordFailure(HRESULT& result, HRESULT operation) {
    if (SUCCEEDED(result) && FAILED(operation)) {
        result = operation;
    }
}

/// Reads a 64-bit registry value and distinguishes a missing value from an empty one.
static HRESULT ReadValue(HKEY root, const wchar_t* path, const wchar_t* name, bool& present, DWORD& type,
        std::vector<BYTE>& data) {
    present = false;
    data.clear();
    HKEY key = nullptr;
    LSTATUS result = RegOpenKeyExW(root, path, 0, KEY_QUERY_VALUE | KEY_WOW64_64KEY, &key);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_OK;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    DWORD size = 0;
    result = RegQueryValueExW(key, name, nullptr, &type, nullptr, &size);
    if (result == ERROR_SUCCESS) {
        data.resize(size);
        result = RegQueryValueExW(key, name, nullptr, &type, data.data(), &size);
    }
    RegCloseKey(key);
    if (result == ERROR_FILE_NOT_FOUND) {
        return S_OK;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    data.resize(size);
    present = true;
    return S_OK;
}

/// Writes a value through the native 64-bit registry view.
static HRESULT SetValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size) {
    HKEY key = nullptr;
    LSTATUS result = RegCreateKeyExW(root, path, 0, nullptr, 0, KEY_SET_VALUE | KEY_WOW64_64KEY,
        nullptr, &key, nullptr);
    if (result == ERROR_SUCCESS) {
        result = RegSetValueExW(key, name, 0, type, static_cast<const BYTE*>(data), size);
        RegCloseKey(key);
    }
    return HRESULT_FROM_WIN32(result);
}

/// Quotes one argument using Windows command-line backslash and quotation rules.
static std::wstring QuoteArgument(const std::wstring& argument) {
    if (!argument.empty()
            && argument.find_first_of(L" \t\"") == std::wstring::npos
            && argument != L"%1"
            && argument != L"%L") {
        return argument;
    }
    std::wstring quoted = L"\"";
    size_t backslashes = 0;
    for (wchar_t character : argument) {
        if (character == L'\\') {
            ++backslashes;
        } else {
            quoted.append(character == L'"' ? 2 * backslashes + 1 : backslashes, L'\\');
            quoted += character;
            backslashes = 0;
        }
    }
    quoted.append(2 * backslashes, L'\\');
    quoted += L'"';
    return quoted;
}

/// Merges comma-separated switches without losing or duplicating existing entries.
static void AddListArgument(std::vector<std::wstring>& arguments, const wchar_t* prefix,
        const std::wstring& additions) {
    if (additions.empty()) {
        return;
    }
    size_t prefixLength = wcslen(prefix);
    size_t selected = 0;
    for (size_t index = arguments.size(); index > 1; --index) {
        if (arguments[index - 1].compare(0, prefixLength, prefix) == 0) {
            selected = index - 1;
            break;
        }
    }
    if (selected == 0) {
        arguments.insert(arguments.begin() + 1, std::wstring(prefix) + additions);
        return;
    }
    std::wstring existing = L"," + arguments[selected].substr(prefixLength) + L",";
    size_t offset = 0;
    while (offset < additions.size()) {
        size_t end = additions.find(L',', offset);
        std::wstring feature = additions.substr(offset, end == std::wstring::npos ? end : end - offset);
        if (existing.find(L"," + feature + L",") == std::wstring::npos) {
            arguments[selected] += L"," + feature;
            existing += feature + L",";
        }
        if (end == std::wstring::npos) {
            break;
        }
        offset = end + 1;
    }
}

/// Updates a blank-tab resource only when its existing bytes differ.
static HRESULT WritePageFile(const std::wstring& path, const char* text, DWORD size) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr,
        OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    LARGE_INTEGER length = {};
    HRESULT result = S_OK;
    if (!GetFileSizeEx(file, &length)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else if (length.QuadPart == size) {
        std::vector<char> existing(size);
        DWORD read = 0;
        if (!ReadFile(file, existing.data(), size, &read, nullptr)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else if (read == size && memcmp(existing.data(), text, size) == 0) {
            CloseHandle(file);
            return S_OK;
        }
    }
    LARGE_INTEGER beginning = {};
    DWORD written = 0;
    if (SUCCEEDED(result) && !SetFilePointerEx(file, beginning, nullptr, FILE_BEGIN)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    if (SUCCEEDED(result)) {
        if (!WriteFile(file, text, size, &written, nullptr)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else if (written != size) {
            result = HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);
        } else if (!SetEndOfFile(file)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    CloseHandle(file);
    return result;
}

/// Loads an existing native shortcut for inspecting its target and arguments.
static HRESULT OpenShortcut(const std::wstring& path, IShellLinkW** link, IPersistFile** file) {
    HRESULT result = CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(link));
    if (SUCCEEDED(result)) {
        result = (*link)->QueryInterface(IID_PPV_ARGS(file));
    }
    if (SUCCEEDED(result)) {
        result = (*file)->Load(path.c_str(), STGM_READ);
    }
    return result;
}

/// Restores owned overrides and records any restoration failure in the debugger output.
EdgeSettingsController::~EdgeSettingsController() {
    HRESULT result = Stop();
    if (FAILED(result)) {
        wchar_t diagnostic[128] = {};
        swprintf_s(diagnostic, L"Pilox: restoring Edge settings failed: 0x%08lX.\r\n", result);
        OutputDebugStringW(diagnostic);
    }
}

/// Persists the original value before applying or updating an owned registry override.
HRESULT EdgeSettingsController::WriteValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type,
        const void* data, DWORD size) {
    EdgeRegistryValue current;
    current.root = root;
    current.path = path;
    current.name = name;
    HRESULT result = ReadValue(root, path, name, current.present, current.type, current.data);
    if (FAILED(result)) {
        return result;
    }
    const BYTE* bytes = static_cast<const BYTE*>(data);
    std::vector<BYTE> requested(bytes, bytes + size);
    if (current.present && current.type == type && current.data == requested) {
        return S_OK;
    }
    for (EdgeRegistryValue& value : values) {
        if (value.root == root && value.path == path && value.name == name) {
            value.appliedType = type;
            value.appliedData = requested;
            result = SaveState();
            if (FAILED(result)) {
                return result;
            }
            return SetValue(root, path, name, type, data, size);
        }
    }
    current.appliedType = type;
    current.appliedData = requested;
    values.push_back(current);
    result = SaveState();
    if (FAILED(result)) {
        return result;
    }
    return SetValue(root, path, name, type, data, size);
}

/// Maintains startup, blank-page, last-tab, and distraction policies for the selected options.
HRESULT EdgeSettingsController::ApplyPolicies() {
    HRESULT result = S_OK;
    DWORD disabled = 0;
    if (keepWindowOpen) {
        DWORD enabled = 1;
        RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath,
            L"SpawnNtpOnLastTabCloseEnabled", REG_DWORD, &enabled, sizeof(enabled)));
    }
    RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath, L"StartupBoostEnabled", REG_DWORD,
        &disabled, sizeof(disabled)));
    RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath, L"BackgroundModeEnabled", REG_DWORD,
        &disabled, sizeof(disabled)));
    if (simplify) {
        for (const EdgePolicy& policy : CleanPolicies) {
            RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath, policy.name, REG_DWORD,
                &policy.value, sizeof(policy.value)));
        }
        const wchar_t blank[] = L"about:blank";
        RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath, L"NewTabPageLocation", REG_SZ,
            blank, sizeof(blank)));
        RecordFailure(result, WriteValue(HKEY_CURRENT_USER, PolicyPath, L"HomepageLocation", REG_SZ,
            blank, sizeof(blank)));
        RecordFailure(result, WriteValue(HKEY_CURRENT_USER,
            L"Software\\Policies\\Microsoft\\Edge\\RestoreOnStartupURLs", L"1", REG_SZ, blank,
            sizeof(blank)));
    }
    return result;
}

/// Locates the flat runtime directory and persistent recovery record.
HRESULT EdgeSettingsController::InitializeStorage() {
    wchar_t* local = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local);
    if (FAILED(result)) {
        return result;
    }
    std::wstring directory = std::wstring(local) + L"\\FortSoft\\Pilox";
    extensionPath = directory;
    statePath = directory + L"\\EdgeSettingsBackup.bin";
    CoTaskMemFree(local);
    int created = SHCreateDirectoryExW(nullptr, extensionPath.c_str(), nullptr);
    if (created != ERROR_SUCCESS && created != ERROR_ALREADY_EXISTS && created != ERROR_FILE_EXISTS) {
        return HRESULT_FROM_WIN32(created);
    }
    return S_OK;
}

/// Saves the outstanding overrides or removes an empty recovery record.
HRESULT EdgeSettingsController::SaveState() const {
    if (statePath.empty()) {
        return S_OK;
    }
    return WriteEdgeSettingsState(statePath, values, shortcuts);
}

/// Maintains the two local files required for a permission-free blank new tab.
HRESULT EdgeSettingsController::PrepareBlankPage() const {
    HRESULT result = WritePageFile(extensionPath + L"\\manifest.json", BlankManifest,
        sizeof(BlankManifest) - 1);
    if (SUCCEEDED(result)) {
        result = WritePageFile(extensionPath + L"\\EdgeBlankPage.html", BlankPage, sizeof(BlankPage) - 1);
    }
    return result;
}

/// Builds Edge switches while preserving profiles, existing features, and navigation targets.
/// Square content uses software composition to avoid the partially repainted toolbar separator.
std::wstring EdgeSettingsController::ConfigureArguments(const std::wstring& arguments,
        bool executable) const {
    std::wstring command = executable ? arguments : L"Pilox " + arguments;
    int count = 0;
    wchar_t** parsed = CommandLineToArgvW(command.c_str(), &count);
    if (parsed == nullptr) {
        wchar_t diagnostic[128] = {};
        swprintf_s(diagnostic, L"Pilox: parsing Edge launch arguments failed: %lu.\r\n", GetLastError());
        OutputDebugStringW(diagnostic);
        return arguments;
    }
    if (executable && (count == 0 || _wcsicmp(PathFindFileNameW(parsed[0]), L"msedge.exe") != 0)) {
        LocalFree(parsed);
        return arguments;
    }
    std::vector<std::wstring> configured;
    bool hasPage = false;
    for (int index = 0; index < count; ++index) {
        configured.push_back(std::wstring(parsed[index]));
        if (index > 0 && parsed[index][0] != L'-' && *parsed[index]) {
            hasPage = true;
        }
    }
    LocalFree(parsed);
    std::wstring disabled;
    if (squareContent) {
        disabled = L"msFeatureGroupNewLookAndFeelHoldout,msSemanticNonColorTokenCentralized,"
            L"msVisualRejuvConnectedTabs,msOmniboxFocusRingRoundEmphasize,msEdgeInactiveTabRoundedVisualPath";
        bool softwareComposition = std::find(configured.begin(), configured.end(),
            L"--disable-gpu-compositing") != configured.end();
        if (!softwareComposition) {
            configured.insert(configured.begin() + 1, std::wstring(L"--disable-gpu-compositing"));
        }
    }
    if (simplify) {
        if (!disabled.empty()) {
            disabled += L',';
        }
        disabled += L"msHubAppsFramework,msCopilotOmniboxEntryPoint,msCopilotBasedNTP,msShowSignInIndicator";
        AddListArgument(configured, L"--load-extension=", extensionPath);
        if (std::find(configured.begin(), configured.end(), L"--no-first-run") == configured.end()) {
            configured.insert(configured.begin() + 1, std::wstring(L"--no-first-run"));
        }
        bool hasBrowserCheck = std::find(configured.begin(), configured.end(),
            L"--no-default-browser-check") != configured.end();
        if (!hasBrowserCheck) {
            configured.insert(configured.begin() + 1, std::wstring(L"--no-default-browser-check"));
        }
        bool background =
            std::find(configured.begin(), configured.end(), L"--no-startup-window") != configured.end();
        if (!hasPage && !background) {
            configured.push_back(std::wstring(L"about:blank"));
        }
    }
    if (keepWindowOpen) {
        AddListArgument(configured, L"--enable-features=",
            L"msSpawnNtpOnLastTabClose,msSpawnNtpOnLastTabClosePrefsDefaultOn");
    }
    AddListArgument(configured, L"--disable-features=", disabled);
    std::wstring result;
    for (size_t index = executable ? 0 : 1; index < configured.size(); ++index) {
        if (!result.empty()) {
            result += L' ';
        }
        result += QuoteArgument(configured[index]);
    }
    return result;
}

/// Updates existing registered Edge launch commands while retaining their original values.
HRESULT EdgeSettingsController::ApplyRegistryCommands() {
    HRESULT result = S_OK;
    const HKEY roots[]{ HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };
    for (HKEY root : roots) {
        for (const wchar_t* path : CommandPaths) {
            bool present = false;
            DWORD type = REG_NONE;
            std::vector<BYTE> data;
            HRESULT read = ReadValue(root, path, L"", present, type, data);
            RecordFailure(result, read);
            if (FAILED(read)
                    || !present
                    || type != REG_SZ && type != REG_EXPAND_SZ
                    || data.size() < sizeof(wchar_t)
                    || data.size() % sizeof(wchar_t) != 0) {
                continue;
            }
            const wchar_t* command = reinterpret_cast<const wchar_t*>(data.data());
            if (command[data.size() / sizeof(wchar_t) - 1] != L'\0') {
                RecordFailure(result, HRESULT_FROM_WIN32(ERROR_INVALID_DATA));
                continue;
            }
            std::wstring original(reinterpret_cast<const wchar_t*>(data.data()),
                data.size() / sizeof(wchar_t) - 1);
            for (const EdgeRegistryValue& value : values) {
                if (value.root == root
                        && value.path == path
                        && value.name.empty()
                        && value.appliedData == data) {
                    original.assign(reinterpret_cast<const wchar_t*>(value.data.data()),
                        value.data.size() / sizeof(wchar_t) - 1);
                    break;
                }
            }
            std::wstring configured = ConfigureArguments(original, true);
            DWORD size = static_cast<DWORD>((configured.size() + 1) * sizeof(wchar_t));
            RecordFailure(result, WriteValue(root, path, L"", type, configured.c_str(), size));
        }
    }
    return result;
}

/// Tracks and updates one Edge shortcut while leaving unrelated launchers unchanged.
HRESULT EdgeSettingsController::ApplyShortcut(const std::wstring& path) {
    IShellLinkW* link = nullptr;
    IPersistFile* file = nullptr;
    std::vector<wchar_t> target(32768);
    std::vector<wchar_t> arguments(32768);
    HRESULT result = OpenShortcut(path, &link, &file);
    bool edgeTarget = false;
    if (SUCCEEDED(result)) {
        result = link->GetPath(target.data(), static_cast<int>(target.size()), nullptr, SLGP_RAWPATH);
    }
    if (SUCCEEDED(result) && _wcsicmp(PathFindFileNameW(target.data()), L"msedge.exe") != 0) {
        result = S_FALSE;
    } else if (SUCCEEDED(result)) {
        edgeTarget = true;
        result = link->GetArguments(arguments.data(), static_cast<int>(arguments.size()));
        if (SUCCEEDED(result)) {
            std::wstring original = arguments.data();
            EdgeShortcutState* tracked = nullptr;
            for (EdgeShortcutState& state : shortcuts) {
                if (state.path == path) {
                    tracked = &state;
                    if (state.appliedArguments == original) {
                        original = state.arguments;
                    }
                    break;
                }
            }
            std::wstring configured = ConfigureArguments(original, false);
            if (configured != arguments.data()) {
                if (tracked != nullptr) {
                    tracked->appliedArguments = configured;
                } else {
                    EdgeShortcutState state{ path, original, configured };
                    shortcuts.push_back(state);
                }
                result = SaveState();
                if (SUCCEEDED(result)) {
                    result = link->SetArguments(configured.c_str());
                }
                if (SUCCEEDED(result)) {
                    result = file->Save(path.c_str(), TRUE);
                }
                if (SUCCEEDED(result)) {
                    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, path.c_str(), nullptr);
                }
            }
        }
    }
    if (file != nullptr) {
        file->Release();
    }
    if (link != nullptr) {
        link->Release();
    }
    if (FAILED(result) && !edgeTarget) {
        bool tracked = false;
        for (const EdgeShortcutState& state : shortcuts) {
            if (state.path == path) {
                tracked = true;
                break;
            }
        }
        if (!tracked) {
            wchar_t status[32] = {};
            swprintf_s(status, L" (0x%08lX).\r\n", result);
            std::wstring diagnostic = L"Pilox: could not inspect shortcut " + path + status;
            OutputDebugStringW(diagnostic.c_str());
            result = S_FALSE;
        }
    }
    return result;
}

/// Checks native desktop, Start menu, and pinned-shortcut folders for Edge launchers.
HRESULT EdgeSettingsController::ApplyShortcuts() {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        return initialized;
    }
    HRESULT result = S_OK;
    for (const KNOWNFOLDERID* folder : ShortcutFolders) {
        wchar_t* directory = nullptr;
        HRESULT found = SHGetKnownFolderPath(*folder, 0, nullptr, &directory);
        if (SUCCEEDED(found)) {
            std::error_code error;
            std::filesystem::path root(directory);
            std::filesystem::recursive_directory_iterator current(root,
                std::filesystem::directory_options::skip_permission_denied, error);
            std::filesystem::recursive_directory_iterator end;
            while (current != end && !error) {
                const std::filesystem::directory_entry& entry = *current;
                if (entry.is_regular_file(error)
                        && _wcsicmp(entry.path().extension().c_str(), L".lnk") == 0) {
                    RecordFailure(result, ApplyShortcut(entry.path().wstring()));
                }
                current.increment(error);
            }
            if (error && error.value() != ERROR_PATH_NOT_FOUND && error.value() != ERROR_FILE_NOT_FOUND) {
                RecordFailure(result, HRESULT_FROM_WIN32(error.value()));
            }
            CoTaskMemFree(directory);
        } else if (found != HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)
                && found != HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND)) {
            RecordFailure(result, found);
        }
    }
    CoUninitialize();
    return result;
}

/// Recovers an interrupted session and reapplies overrides when the selected options change.
HRESULT EdgeSettingsController::SetEnabled(bool square, bool clean, bool keepOpen) {
    if (!recovered) {
        HRESULT result = InitializeStorage();
        if (FAILED(result)) {
            return result;
        }
        result = ReadEdgeSettingsState(statePath, values, shortcuts);
        if (SUCCEEDED(result) && !IsExpectedState(values, shortcuts)) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
        }
        if (FAILED(result)) {
            values.clear();
            shortcuts.clear();
            statePath.clear();
            return result;
        }
        recovered = true;
        result = Stop();
        if (FAILED(result)) {
            return result;
        }
    }
    if (squareContent != square || simplify != clean || keepWindowOpen != keepOpen) {
        HRESULT result = Stop();
        if (FAILED(result)) {
            return result;
        }
        squareContent = square;
        simplify = clean;
        keepWindowOpen = keepOpen;
    }
    return Refresh(true);
}

/// Reasserts selected overrides at ten-second intervals or immediately when forced.
HRESULT EdgeSettingsController::Refresh(bool force) {
    if (!squareContent && !simplify && !keepWindowOpen) {
        return S_OK;
    }
    ULONGLONG now = GetTickCount64();
    if (!force && now - refreshed < 10000) {
        return lastError;
    }
    refreshed = now;
    HRESULT result = ApplyPolicies();
    if (simplify) {
        HRESULT prepared = PrepareBlankPage();
        if (FAILED(prepared)) {
            lastError = prepared;
            return lastError;
        }
        bool present = false;
        DWORD type = REG_NONE;
        std::vector<BYTE> executable;
        HRESULT found = ReadValue(HKEY_LOCAL_MACHINE,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\msedge.exe", L"", present, type,
            executable);
        if (SUCCEEDED(found) && present && type == REG_SZ && executable.size() >= sizeof(wchar_t)) {
            executable.resize(executable.size() + sizeof(wchar_t));
            const wchar_t* path = reinterpret_cast<const wchar_t*>(executable.data());
            std::wstring arguments = L"\"" + std::wstring(path);
            arguments += L"\" --no-startup-window";
            arguments = ConfigureArguments(arguments, true);
            RecordFailure(result, extensionBootstrap.Refresh(arguments, extensionPath));
        } else {
            RecordFailure(result, found);
        }
    }
    RecordFailure(result, ApplyRegistryCommands());
    RecordFailure(result, ApplyShortcuts());
    lastError = result;
    return lastError;
}

/// Restores values still owned by Pilox and retains failed recovery entries for a later retry.
HRESULT EdgeSettingsController::Stop() {
    extensionBootstrap.Stop();
    if (values.empty() && shortcuts.empty()) {
        squareContent = false;
        simplify = false;
        keepWindowOpen = false;
        refreshed = 0;
        lastError = SaveState();
        return lastError;
    }
    HRESULT result = S_OK;
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(initialized)) {
        for (size_t index = shortcuts.size(); index > 0; --index) {
            EdgeShortcutState& state = shortcuts[index - 1];
            IShellLinkW* link = nullptr;
            IPersistFile* file = nullptr;
            std::vector<wchar_t> arguments(32768);
            std::vector<wchar_t> target(32768);
            HRESULT restored = OpenShortcut(state.path, &link, &file);
            bool edgeTarget = false;
            if (SUCCEEDED(restored)) {
                restored = link->GetPath(target.data(), static_cast<int>(target.size()), nullptr,
                    SLGP_RAWPATH);
                edgeTarget = SUCCEEDED(restored)
                    && _wcsicmp(PathFindFileNameW(target.data()), L"msedge.exe") == 0;
            }
            if (SUCCEEDED(restored) && edgeTarget) {
                restored = link->GetArguments(arguments.data(), static_cast<int>(arguments.size()));
            }
            if (SUCCEEDED(restored) && edgeTarget && state.appliedArguments == arguments.data()) {
                restored = link->SetArguments(state.arguments.c_str());
                if (SUCCEEDED(restored)) {
                    restored = file->Save(state.path.c_str(), TRUE);
                }
            }
            if (file != nullptr) {
                file->Release();
            }
            if (link != nullptr) {
                link->Release();
            }
            if (restored == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
                restored = S_OK;
            }
            if (SUCCEEDED(restored)) {
                shortcuts.erase(shortcuts.begin() + index - 1);
            }
            RecordFailure(result, restored);
        }
        CoUninitialize();
    } else if (!shortcuts.empty()) {
        RecordFailure(result, initialized);
    }
    for (size_t index = values.size(); index > 0; --index) {
        const EdgeRegistryValue& value = values[index - 1];
        bool present = false;
        DWORD type = REG_NONE;
        std::vector<BYTE> data;
        HRESULT restored = ReadValue(value.root, value.path.c_str(), value.name.c_str(), present, type, data);
        if (SUCCEEDED(restored) && present && type == value.appliedType && data == value.appliedData) {
            if (value.present) {
                restored = SetValue(value.root, value.path.c_str(), value.name.c_str(), value.type,
                    value.data.data(), static_cast<DWORD>(value.data.size()));
            } else {
                HKEY key = nullptr;
                LSTATUS opened = RegOpenKeyExW(value.root, value.path.c_str(), 0,
                    KEY_SET_VALUE | KEY_WOW64_64KEY, &key);
                if (opened == ERROR_SUCCESS) {
                    opened = RegDeleteValueW(key, value.name.c_str());
                    RegCloseKey(key);
                }
                if (opened == ERROR_FILE_NOT_FOUND || opened == ERROR_PATH_NOT_FOUND) {
                    opened = ERROR_SUCCESS;
                }
                restored = HRESULT_FROM_WIN32(opened);
            }
        }
        if (SUCCEEDED(restored)) {
            values.erase(values.begin() + index - 1);
        }
        RecordFailure(result, restored);
    }
    RecordFailure(result, SaveState());
    if (SUCCEEDED(result)) {
        squareContent = false;
        simplify = false;
        keepWindowOpen = false;
        refreshed = 0;
    }
    lastError = result;
    return lastError;
}

/// Returns whether square, edge-to-edge webpage content is requested.
bool EdgeSettingsController::HasSquareContent() const {
    return squareContent;
}

/// Returns whether distraction suppression and blank pages are requested.
bool EdgeSettingsController::IsSimplified() const {
    return simplify;
}

/// Returns whether closing the last webpage should keep a regular Edge window open.
bool EdgeSettingsController::KeepsWindowOpen() const {
    return keepWindowOpen;
}

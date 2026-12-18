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
 * Last modified for version 1.4.2.0
 */

#pragma once

#include <windows.h>
#include <string>

/// Versioned shell-host protocol, feature bits and diagnostics classes.
inline constexpr DWORD TaskbarProtocolVersion = 18;
inline constexpr wchar_t TaskbarAttachMessage[] = L"Pilox.Taskbar.Attach";
inline constexpr wchar_t TaskbarAttachResult[] = L"Pilox.Taskbar.Attach.Result";
inline constexpr DWORD TaskbarIdentityProtocolVersion = 2;
inline constexpr DWORD ShellFeatureTaskbar = 0x01;
inline constexpr DWORD ShellFeatureExplorer = 0x02;
inline constexpr DWORD ShellFeatureModernVolume = 0x04;
inline constexpr CLSID TaskbarXamlProbeClass = {
    0x6B3D428B,
    0x8ED7,
    0x4E81,
    { 0xA8, 0x62, 0x83, 0x97, 0xA4, 0x15, 0xC2, 0x6F }
};

inline constexpr CLSID TaskbarXamlStylerClass = {
    0x381B622F,
    0x40F5,
    0x4EE0,
    { 0x96, 0xF2, 0xD3, 0x97, 0x02, 0xAE, 0x60, 0x9C }
};

/// Stores symbol identities and resolved offsets needed by the shell hooks.
struct TaskbarHookTargets {
    GUID signature{};
    DWORD age = 0;
    DWORD frameSize = 0;
    DWORD iconInstance = 0;
    DWORD iconEnum = 0;
    GUID traySignature{};
    DWORD trayAge = 0;
    DWORD clockCurrent = 0;
    DWORD clockPrevious = 0;
    DWORD networkClick = 0;
    DWORD languageClick = 0;
    DWORD volumeClick = 0;
    DWORD powerClick = 0;
    DWORD flyoutEntrance = 0;
};

/// Reports one native tray-popup invocation and its result.
struct TrayPopupStatus {
    DWORD calls = 0;
    DWORD threadId = 0;
    HRESULT result = E_PENDING;
};

/// Identifies a native module by PDB signature, age and image size.
struct TaskbarModuleIdentity {
    GUID signature{};
    DWORD age = 0;
    DWORD imageSize = 0;
};

/// Carries module identities across the versioned shell-host mapping.
struct TaskbarIdentityStatus {
    DWORD version = TaskbarIdentityProtocolVersion;
    DWORD size = sizeof(TaskbarIdentityStatus);
    LONG result = E_PENDING;
    TaskbarModuleIdentity identity{};
    TaskbarModuleIdentity trayIdentity{};
};

static_assert(sizeof(TaskbarIdentityStatus) == 60);

/// Carries feature requests, hook targets and restoration status across the shell-host mapping.
struct TaskbarStyleStatus {
    DWORD version = TaskbarProtocolVersion;
    DWORD size = sizeof(TaskbarStyleStatus);
    DWORD nativeMetrics = 0;
    DWORD features = ShellFeatureTaskbar;
    DWORD ownerProcess = 0;
    TaskbarHookTargets targets{};
    LONG error = S_OK;
    LONG mutations = 0;
    LONG restoreResult = E_PENDING;
    LONG active = 0;
    double frameBefore = 0;
    double frameActive = 0;
    double frameRestored = 0;
    TrayPopupStatus popups[6]{};
    LONG explorerRequested = 0;
    LONG explorerActive = 0;
    DWORD explorerProcess = 0;
    DWORD explorerExitCode = STILL_ACTIVE;
};

static_assert(sizeof(TaskbarStyleStatus) == 232);

/// Owns the security descriptor used for shell-host synchronization objects.
class TaskbarIpcSecurity {

public:
    TaskbarIpcSecurity() = default;
    ~TaskbarIpcSecurity();
    TaskbarIpcSecurity(const TaskbarIpcSecurity& other) = delete;
    TaskbarIpcSecurity& operator=(const TaskbarIpcSecurity& other) = delete;
    HRESULT Initialize();
    SECURITY_ATTRIBUTES* Get();

private:
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    SECURITY_ATTRIBUTES attributes{ sizeof(SECURITY_ATTRIBUTES), nullptr, FALSE };
};

/// Shell-host discovery, diagnostics connection and native module identity lookup.
HRESULT FindTaskbarProcess(DWORD& processId);

HRESULT ConnectTaskbarDiagnostics(DWORD processId, const wchar_t* modulePath, REFCLSID clsid,
    const wchar_t* initializationData);

HRESULT ReadTaskbarModuleIdentity(HMODULE module, TaskbarModuleIdentity& identity);
HRESULT ReportTaskbarModuleIdentity(const wchar_t* owner);

HRESULT ReadTaskbarProcessModuleIdentity(DWORD processId, const wchar_t* name,
    TaskbarModuleIdentity& identity);

HRESULT QueryTaskbarIdentity(DWORD explorer, TaskbarModuleIdentity& identity,
    TaskbarModuleIdentity* trayIdentity = nullptr);

HRESULT CaptureTaskbar(const wchar_t* modulePath, const wchar_t* outputPath, const wchar_t* imagePath,
    bool overflow = false, bool startAnimation = false);

/// Waits for module-host exit while servicing sent teardown messages.
DWORD WaitForModuleProcess(HANDLE process, DWORD timeout);

/// Refuses forced process termination while a visible native dialog awaits user confirmation.
BOOL TerminateProcessWithoutDialog(HANDLE process, UINT exitCode);

/// Waits for a cached DLL to be unmapped without writing or renaming the file.
HRESULT WaitForModuleRelease(const std::wstring& path, DWORD timeout = 5000);

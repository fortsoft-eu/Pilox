/**
 * Modifications for Pilox.
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 * Copyright (c) 2026 ExplorerPatcher Developers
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
 * Last modified for version 1.4.3.0
 */

#include "pch.h"
#include "AutoSysAppId.h"

namespace ARI::ProcessToken {

    AutoSysAppId::AutoSysAppId() : attributes(nullptr), sysAppId(nullptr) {}

    AutoSysAppId::~AutoSysAppId() {
        Close();
    }

    LSTATUS AutoSysAppId::OpenProcess(HANDLE process) {
        Close();
        HANDLE token;
        LSTATUS lastError = SysAppId::OpenTokenForProcess(process, &token);
        if (lastError == ERROR_SUCCESS) {
            lastError = SysAppId::Open(token, &attributes, &sysAppId, nullptr);
            if (token != GetCurrentProcessToken()) {
                CloseHandle(token);
            }
        }
        return lastError;
    }

    LSTATUS AutoSysAppId::Close() {
        if (IsOpen()) {
            Free(attributes);
            attributes = nullptr;
            sysAppId = nullptr;
        }
        return ERROR_SUCCESS;
    }

    bool AutoSysAppId::IsOpen() const {
        return attributes != nullptr;
    }

    LSTATUS AutoSysAppId::GetAppUserModelId(const UINT lengthAvailable, UINT* length,
            WCHAR* appUserModelId) const {
        return SysAppId::GetAppUserModelId(sysAppId, lengthAvailable, length, appUserModelId);
    }
}

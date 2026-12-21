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
#include "SysAppId.h"
#include <intsafe.h>

namespace ARI {
    template <typename T>
    T* Allocate(size_t n) {
        SIZE_T bytes;
        if (SUCCEEDED(ULongLongToSIZET(n * static_cast<ULONGLONG>(sizeof(T)), &bytes))) {
            return static_cast<T*>(HeapAlloc(GetProcessHeap(), 0, bytes));
        }
        return nullptr;
    }
    void Free(void* p) {
        if (p) {
            HeapFree(GetProcessHeap(), 0, p);
        }
    }
}

namespace ARI::ProcessToken::SysAppId {
    LSTATUS GetPackageRelativeApplicationId(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable,
            UINT* length, WCHAR* packageRelativeApplicationId) {
        const UNICODE_STRING* attributePackageRelativeApplicationId = &sysAppId->Values.pString[1];
        UINT stringLength = attributePackageRelativeApplicationId->Length / sizeof(WCHAR);
        *length = stringLength + 1;
        if (lengthAvailable >= *length) {
            memcpy(packageRelativeApplicationId, attributePackageRelativeApplicationId->Buffer,
                sizeof(WCHAR) * stringLength);
            packageRelativeApplicationId[stringLength] = 0;
            return ERROR_SUCCESS;
        }
        return ERROR_INSUFFICIENT_BUFFER;
    }

    LSTATUS GetPackageFamilyName(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable,
            UINT* length, WCHAR* packageFamilyName) {
        UNICODE_STRING* attributePackageFullName = &sysAppId->Values.pString[0];
        UINT attributePackageFullNameLength = attributePackageFullName->Length / sizeof(WCHAR);
        WCHAR* nameEnd = wcschr(attributePackageFullName->Buffer, '_');
        UINT nameLength = static_cast<UINT>(nameEnd + 1 - attributePackageFullName->Buffer);
        WCHAR* publisherId = &attributePackageFullName->Buffer[attributePackageFullNameLength
            - sizeof(WCHAR) * 13];
        *length = nameLength + 13 + 1;
        if (lengthAvailable >= *length) {
            memcpy(&packageFamilyName[0], attributePackageFullName->Buffer, sizeof(WCHAR) * nameLength);
            memcpy(&packageFamilyName[nameLength], publisherId, sizeof(WCHAR) * 13);
            packageFamilyName[nameLength + 13] = 0;
            return ERROR_SUCCESS;
        }
        return ERROR_INSUFFICIENT_BUFFER;
    }

    LSTATUS GetAppUserModelId(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable, UINT* length,
            WCHAR* appUserModelId) {
        UINT praidLength;
        LSTATUS lastError = GetPackageRelativeApplicationId(sysAppId, 0, &praidLength, nullptr);
        if (lastError == ERROR_INSUFFICIENT_BUFFER) {
            UINT familyLength;
            lastError = GetPackageFamilyName(sysAppId, lengthAvailable, &familyLength, appUserModelId);
            if (lastError == ERROR_INSUFFICIENT_BUFFER || lastError == ERROR_SUCCESS) {
                if (lastError != ERROR_INSUFFICIENT_BUFFER && lengthAvailable >= familyLength + praidLength) {
                    --familyLength;
                    appUserModelId[familyLength] = '!';
                    UINT praidLength2;
                    GetPackageRelativeApplicationId(sysAppId, lengthAvailable - familyLength - 1,
                        &praidLength2, &appUserModelId[familyLength + 1]);
                    *length = familyLength + 1 + praidLength;
                    lastError = ERROR_SUCCESS;
                } else {
                    lastError = ERROR_INSUFFICIENT_BUFFER;
                    *length = familyLength + praidLength;
                }
            }
        }
        return lastError;
    }

    LSTATUS OpenTokenForProcess(HANDLE process, HANDLE* token) {
        if (process == GetCurrentProcess()) {
            *token = GetCurrentProcessToken();
            return ERROR_SUCCESS;
        }
        if (OpenProcessToken(process, TOKEN_QUERY, token)) {
            return ERROR_SUCCESS;
        }
        return GetLastError();
    }

    LSTATUS Open(HANDLE token, TOKEN_SECURITY_ATTRIBUTES_INFORMATION** attributes,
            const TOKEN_SECURITY_ATTRIBUTE_V1** sysAppId, bool* isPackaged) {
        ULONG n;
        NTSTATUS status = NtQueryInformationToken(token, TokenSecurityAttributes, nullptr, 0, &n);
        if (status != 0xC0000023) {
            if (status) {
                return RtlNtStatusToDosErrorNoTeb(status);
            }
            return ERROR_INTERNAL_ERROR;
        }
        TOKEN_SECURITY_ATTRIBUTES_INFORMATION* sai = Allocate<TOKEN_SECURITY_ATTRIBUTES_INFORMATION>(n);
        if (!sai) {
            return ERROR_NOT_ENOUGH_MEMORY;
        }
        memset(sai, 0, n);
        status = NtQueryInformationToken(token, TokenSecurityAttributes, sai, n, &n);
        if (!NT_SUCCESS(status)) {
            LSTATUS rv = RtlNtStatusToDosErrorNoTeb(status);
            Free(sai);
            return rv;
        }
        if (sai->AttributeCount) {
            UNICODE_STRING attributeNameSYSAPPID;
            RtlInitUnicodeString(&attributeNameSYSAPPID, L"WIN://SYSAPPID");
            for (ULONG index = 0; index < sai->AttributeCount; ++index) {
                const TOKEN_SECURITY_ATTRIBUTE_V1* attribute = &sai->Attribute.pAttributeV1[index];
                if (RtlCompareUnicodeString(&attributeNameSYSAPPID, &attribute->Name, TRUE) == 0) {
                    *sysAppId = attribute;
                    *attributes = sai;
                    return ERROR_SUCCESS;
                }
            }
        }
        Free(sai);
        return ERROR_NOT_FOUND;
    }
}

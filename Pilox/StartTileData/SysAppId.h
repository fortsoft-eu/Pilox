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

#pragma once

#include <Windows.h>
#include <winternl.h>

typedef struct _TOKEN_SECURITY_ATTRIBUTE_FQBN_VALUE {
    UINT64 Version;
    UNICODE_STRING Name;
} TOKEN_SECURITY_ATTRIBUTE_FQBN_VALUE;

typedef struct _TOKEN_SECURITY_ATTRIBUTE_OCTET_STRING_VALUE {
    void* pValue;
    ULONG ValueLength;
} TOKEN_SECURITY_ATTRIBUTE_OCTET_STRING_VALUE;

typedef struct _TOKEN_SECURITY_ATTRIBUTE_V1 {
    UNICODE_STRING Name;
    WORD ValueType;
    WORD Reserved;
    ULONG Flags;
    ULONG ValueCount;
    union {
        INT64* pInt64;
        UINT64* pUint64;
        UNICODE_STRING* pString;
        TOKEN_SECURITY_ATTRIBUTE_FQBN_VALUE* pFqbn;
        TOKEN_SECURITY_ATTRIBUTE_OCTET_STRING_VALUE* pOctetString;
    } Values;
} TOKEN_SECURITY_ATTRIBUTE_V1;

typedef struct _TOKEN_SECURITY_ATTRIBUTES_INFORMATION {
    WORD Version;
    WORD Reserved;
    ULONG AttributeCount;
    union {
        TOKEN_SECURITY_ATTRIBUTE_V1* pAttributeV1;
    } Attribute;
} TOKEN_SECURITY_ATTRIBUTES_INFORMATION;

EXTERN_C NTSYSAPI NTSTATUS NTAPI NtQueryInformationToken(HANDLE TokenHandle,
    TOKEN_INFORMATION_CLASS TokenInformationClass, PVOID TokenInformation, ULONG TokenInformationLength,
    PULONG ReturnLength);
EXTERN_C NTSYSAPI LONG NTAPI RtlCompareUnicodeString(PCUNICODE_STRING String1, PCUNICODE_STRING String2,
    BOOLEAN CaseInsensitive);
EXTERN_C NTSYSAPI ULONG NTAPI RtlNtStatusToDosErrorNoTeb(NTSTATUS Status);

namespace ARI {
    void Free(void* p);
}

namespace ARI::ProcessToken::SysAppId {
    LSTATUS GetPackageRelativeApplicationId(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable,
        UINT* length, WCHAR* packageRelativeApplicationId);
    LSTATUS GetPackageFamilyName(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable,
        UINT* length, WCHAR* packageFamilyName);
    LSTATUS GetAppUserModelId(const TOKEN_SECURITY_ATTRIBUTE_V1* sysAppId, UINT lengthAvailable, UINT* length,
        WCHAR* appUserModelId);
    LSTATUS OpenTokenForProcess(HANDLE process, HANDLE* token);
    LSTATUS Open(HANDLE token, TOKEN_SECURITY_ATTRIBUTES_INFORMATION** attributes,
        const TOKEN_SECURITY_ATTRIBUTE_V1** sysAppId, bool* isPackaged);
}

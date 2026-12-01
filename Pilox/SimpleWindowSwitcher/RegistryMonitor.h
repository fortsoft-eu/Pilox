/**
 * Modifications for Pilox.
 * Original source: Simple Window Switcher (see README.md).
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2 of the GNU General Public License
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. See license.txt.
 **
 * Last modified for version 1.0.0.0
 */

#ifndef _H_REGISTRYMONITOR_
#define _H_REGISTRYMONITOR_
#include <Windows.h>
#include <Shlwapi.h>
#include "error.h"

typedef LSTATUS(WINAPI* sws_RegistryReadValue)(LPCWSTR path, LPCWSTR value, SRRF flags, DWORD* type,
    void* data, DWORD* size);

typedef struct sws_RegistryMonitor {
    HKEY hKeyLM;
    HKEY hKeyCU;
    HANDLE hEvLM;
    HANDLE hEvCU;
    HANDLE hEvEx;
    wchar_t* wszPath;
    size_t lenPath;
    wchar_t* wszValueName;
    size_t lenValueName;
    REGSAM desiredAccess;
    DWORD notifyFilter;
    SRRF srrf;
    BYTE* buffer;
    DWORD szBuffer;
    void (*callback)(void* ptr);
    HANDLE hOp;
    HMODULE hLib;
    sws_RegistryReadValue SHRegGetValueFromHKCUHKLMFunc;
    void* ptr;
} sws_RegistryMonitor;

sws_error_t sws_RegistryMonitor_Notify(sws_RegistryMonitor* _this, DWORD dwWakeMask);

void sws_RegistryMonitor_Clear(sws_RegistryMonitor* _this);

sws_error_t sws_RegistryMonitor_Initialize(sws_RegistryMonitor* _this, wchar_t* wszPath,
    wchar_t* wszValueName, REGSAM desiredAccess, DWORD notifyFilter, SRRF srrf, BYTE* buffer, DWORD szBuffer,
    void (*callback)(void* ptr), void* ptr, HANDLE hEvEx);
#endif

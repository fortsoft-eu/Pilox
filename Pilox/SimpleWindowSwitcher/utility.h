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
 * Last modified for version 1.2.1.0
 */

#ifndef _H_SWS_UTILITY_H_
#define _H_SWS_UTILITY_H_
#include <Windows.h>

inline long long sws_milliseconds_now() {
    LARGE_INTEGER s_frequency;
    BOOL s_use_qpc = QueryPerformanceFrequency(&s_frequency);
    if (s_use_qpc) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        return (1000LL * now.QuadPart) / s_frequency.QuadPart;
    } else {
        return GetTickCount64();
    }
}

// https://stackoverflow.com/questions/13397571/precise-thread-sleep-needed-max-1ms-error
// Declarations
// Timer handle
// Time defintion
// Create timer
// Set timer properties
// Start & wait for timer
// Clean resources
// Slept without problems
inline BOOLEAN sws_nanosleep(LONGLONG ns) {
    HANDLE timer;
    LARGE_INTEGER li = { 0 };
    if (!(timer = CreateWaitableTimer(NULL, TRUE, NULL))) {
        return FALSE;
    }
    li.QuadPart = -ns;
    if (!SetWaitableTimer(timer, &li, 0, NULL, NULL, FALSE)) {
        CloseHandle(timer);
        return FALSE;
    }
    WaitForSingleObject(timer, INFINITE);
    CloseHandle(timer);
    return TRUE;
}
#endif

/**
 * Modifications for Pilox.
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 * Copyright (c) 2026 ExplorerPatcher Developers
 * Copyright (c) Microsoft Corporation. All rights reserved.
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

// External headers may include the deprecated ntassert.h. Undefine its macros here to catch accidental uses.
#undef _DBGRAISEASSERTIONFAILURE_
#undef BREAK_DEBUG_BASE
#undef ASSERT_BREAKPOINT
#undef NT_ANALYSIS_ASSUME
#undef NT_ASSERT_ACTION
#undef NT_ASSERTMSG_ACTION
#undef NT_ASSERTMSGW_ACTION
#undef NT_ASSERT_ASSUME
#undef NT_ASSERTMSG_ASSUME
#undef NT_ASSERTMSGW_ASSUME
#undef NT_ASSERT_NOASSUME
#undef NT_ASSERTMSG_NOASSUME
#undef NT_ASSERTMSGW_NOASSUME
#undef NT_VERIFY
#undef NT_VERIFYMSG
#undef NT_VERIFYMSGW
#undef NT_FRE_ASSERT
#undef NT_FRE_ASSERTMSG
#undef NT_FRE_ASSERTMSGW
#undef NT_ASSERT
#undef NT_ASSERTMSG
#undef NT_ASSERTMSGW
#undef WIN_ASSERT
#undef WIN_ASSERTMSG
#undef WIN_ASSERTMSGW
#undef WIN_VERIFY
#undef WIN_VERIFYMSG
#undef WIN_VERIFYMSGW

// These headers use NT_ASSERT macros without including ntassert.h.
//     dxaml\external\private\inc\internal\onecoreuapshell\inc\PropVariant.h
//     dxaml\external\private\inc\internal\minwin\priv_sdk\inc\telemetry\MicrosoftTelemetryAssert.h

// Telemetry assertions use NT_ASSERT macros in expressions. The ASSERT macros below require a statement.
#if DBG

#if defined(_PREFAST_)
#define NT_ASSERT(cond) (_Analysis_assume_(!!(cond)))
#else
#define NT_ASSERT(cond) (!(cond) ? DbgRaiseAssertionFailure() : (void)0)
#endif

#define NT_ASSERTMSG(msg, cond) NT_ASSERT(cond)
#define NT_VERIFY(cond) NT_ASSERT(cond)

#else

#define NT_ASSERT(cond) ((void)0)
#define NT_ASSERTMSG(msg, cond) ((void)0)
#define NT_VERIFY(cond) ((!!cond) ? TRUE : FALSE)

#endif

#if DBG

#define XCPW(x) L##x

// Avoid using the optional wprintf-style format string and arguments. Formatting may not work.

// Keep __annotation and DbgRaiseAssertionFailure in the calling function so WER can identify it.
// _Analysis_assume_ can mask static analysis findings when free builds skip the condition.
#define VERIFY(cond, ...) ASSERT(cond, _VA_ARGS_)
#define VERIFYHR(hr, ...) ASSERTSUCCEEDED(hr, _VA_ARGS_)

#if !defined(EXP_CLANG)
#define VERIFY_COND(expr, cond, ...) ASSERT(expr ## cond, _VA_ARGS_)
#else
// Debug version of this macro is not portable as it relies on MSVC, non-conformant way of macro expansion.
#define VERIFY_COND(expr, cond, ...) (expr)
#endif

// Suppress warning 4127 because if and while may have constant conditions.
#define ASSERT(cond, ...) \
    do { \
        _Analysis_assume_(!!(cond)); \
        __pragma(warning(suppress : 4127)) \
        if (!(cond)) { \
            FAIL_ASSERT_HERE(XCPW(#cond)); \
        } \
    } __pragma(warning(suppress : 4127)) while (0)

#define ASSERTFN(fn, ...) \
    do { \
        _Analysis_assume_(!(fn)); \
        __pragma(warning(suppress : 4127)) \
        if ((fn)) { \
            FAIL_ASSERT_HERE((XCPW(#fn) L" == 0")); \
        } \
    } __pragma(warning(suppress : 4127)) while (0)

#define ASSERTSUCCEEDED(hr, ...) \
    do { \
        _Analysis_assume_(SUCCEEDED(hr)); \
        __pragma(warning(suppress : 4127)) \
        if (!SUCCEEDED(hr)) { \
            FAIL_ASSERT_HERE((L"SUCCEEDED(" XCPW(#hr) L")")); \
        } \
    } __pragma(warning(suppress : 4127)) while (0)

#else

// Outside PREfast, _Analysis_assume_ expands to nothing and would leave the comma without a left operand.
#if defined(_PREFAST_)
#define VERIFY(cond, ...) (_Analysis_assume_(!!cond), ((cond) ? TRUE : FALSE))
#define VERIFYHR(hr, ...) (_Analysis_assume_(SUCCEEDED(hr)), (SUCCEEDED(hr) ? TRUE : FALSE))
#define ASSERT(cond, ...) (_Analysis_assume_(!!(cond)))
#else
#define VERIFY(cond, ...) (!!(cond) ? TRUE : FALSE)
#define VERIFYHR(hr, ...) (SUCCEEDED(hr) ? TRUE : FALSE)
#define ASSERT(cond, ...) ((void)0)
#endif

#define VERIFY_COND(expr, cond, ...) (expr)

#define ASSERTFN(fn, ...)
#define ASSERTSUCCEEDED(hr, ...)

#endif

// Define FAIL_ASSERT_HERE last so individual translation units can override it.
// Core XAML uses FAILFAST unless a debugger is attached (see minerror.h).
#define FAIL_ASSERT_HERE(x) \
    do { \
        __annotation(L"Debug", L"AssertFail", (x)); \
        DbgRaiseAssertionFailure(); \
    } __pragma(warning(suppress : 4127)) while (0)

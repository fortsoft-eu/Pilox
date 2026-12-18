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
 * Last modified for version 1.4.1.0
 */

#include "ShellRecoveryState.h"

/// Recovery window and number of abnormal shell exits before automatic injection is paused.
constexpr ULONGLONG ShellCrashWindow = 120000;
constexpr unsigned ShellCrashThreshold = 3;

/// Records an exception or forced termination once for each affected Explorer process.
bool ShellRecoveryState::RecordExit(DWORD process, DWORD code, ULONGLONG time) {
    if (!process || process == previousProcess || !(code & 0x80000000)) {
        return false;
    }
    if (crashes && time - previousExit >= ShellCrashWindow) {
        crashes = 0;
    }
    previousProcess = process;
    previousExit = time;
    if (crashes < ShellCrashThreshold) {
        ++crashes;
    }
    return IsPaused();
}

/// Returns whether repeated abnormal shell exits require a deliberate new attempt.
bool ShellRecoveryState::IsPaused() const {
    return crashes >= ShellCrashThreshold;
}

/// Separates recovery attempts so a newly started shell can finish its initialization.
ULONGLONG ShellRecoveryState::RetryInterval() const {
    return 5000ULL << crashes;
}

/// Starts a new recovery cycle after the user explicitly requests another attempt.
void ShellRecoveryState::Reset() {
    previousProcess = 0;
    crashes = 0;
    previousExit = 0;
}

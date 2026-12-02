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
 * Last modified for version 1.0.0.0
 */

#pragma once

#include "SettingsStorage.h"
#include <windows.h>

/// Renders and restores only the caption, caption buttons and nonclient frame.
class WindowHeader {

public:
    static HRESULT Apply(HWND window, HWND owner, WindowHeaderStyle style);

private:
    struct Layout {
        RECT bounds{};
        RECT caption{};
        RECT icon{};
        RECT buttons[3]{};
        int borderX = 0;
        int borderY = 0;
    };

    HWND window;
    HWND owner;
    HFONT captionFont = nullptr;
    HRGN originalRegion = nullptr;
    HRGN appliedRegion = nullptr;
    LOGFONTW fontDescription = {};

    /// Invisible native margins retain menu and client coordinates under the thinner frame.
    RECT frameInsets = {};
    WindowHeaderStyle headerStyle;
    LONG references = 1;
    UINT dpi = 96;
    UINT displayDpi = 96;
    int captionWidth = 0;
    int captionHeight = 0;
    int pressed = HTNOWHERE;
    bool active = false;
    bool pressedInside = false;
    bool changingRegion = false;

    WindowHeader(HWND target, HWND controller, WindowHeaderStyle selected);
    ~WindowHeader();

    /// Releases an installed-window or active-callback reference to the caption state.
    static void Release(WindowHeader* header);

    HRESULT Refresh();
    HRESULT UpdateFrameInsets();
    static void RecalculateFrame(HWND window, const RECT& client);
    void RecalculateFrame() const;
    HRESULT CaptureRegion();
    HRESULT UpdateRegion();
    HRESULT RestoreRegion();
    int Metric(int index) const;
    Layout GetLayout() const;
    COLORREF Color(int index) const;
    bool ButtonEnabled(int hit) const;
    void PaintMenu(HDC target = nullptr) const;
    void Paint(HDC target = nullptr) const;
    LRESULT HitTest(POINT point) const;
    static bool SetNonClientCursor(int hit);
    void CancelPress();
    LRESULT HandleMessage(UINT message, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
        UINT_PTR identifier, DWORD_PTR data);
};

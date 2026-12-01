/**
 * Modifications for Pilox.
 **
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 ExplorerPatcher Developers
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

#include "Geometry.h"
#include "Set.h"

MIDL_INTERFACE("92a95f12-bd8c-4327-93f9-898f0bb01d61")
ICellArray : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CloneArray(ICellArray**) = 0;
    virtual const GUID STDMETHODCALLTYPE GetCellValue(const int, const int) = 0;
    virtual const Geometry::CRect& STDMETHODCALLTYPE GetArrayBounds() = 0;
    virtual void STDMETHODCALLTYPE GetItemsInRect(const Geometry::CRect&, CSet<GUID>*) = 0;
    virtual void STDMETHODCALLTYPE FixCoordinatesToBeNonNegative() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetItem(REFGUID, const Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetArrayBounds(const Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddIgnoredItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveIgnoredItem(REFGUID) = 0;
};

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

#include <shtypes.h>

#include "SharedModelCommon.h"

class TileGridMetricsCalculator final
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        ITileGridMetricsCalculator> {
    const float c_displayWidthPhablet;
    const float c_displayWidthSmallTablet;
    const float c_displayWidthMediumTablet;
    const float c_tileSizeFixedSize;
    const float c_tileSpacing;
    const float c_groupSpacing;
    const float c_minimumAppListWidth;
    const float c_screenDiagonalMediumPhone;

public:
    TileGridMetricsCalculator();
    ~TileGridMetricsCalculator() override;

    HRESULT RuntimeClassInitialize(const TileSizingMode tileSizingMode, const float displayWidth,
        const float displayHeight, const float screenDiagonal);

    //~ Begin ITileGridMetricsCalculator Interface
    STDMETHODIMP GetGroupWidthOptions(ULONG* groupWidthOptions, ULONG groupWidthOptionsBufferSize,
        ULONG* groupWidthOptionsWritten, ULONG* defaultGroupWidthOption, ULONG* numGroups,
        ULONG* numGroupsRotated) override;
    STDMETHODIMP GetTileSize(const DEVICE_SCALE_FACTOR scaleFactor, const ULONG groupWidth,
        float* tileSize) override;
    //~ End ITileGridMetricsCalculator Interface

private:
    TileSizingMode m_tileSizingMode{};
    float m_displayWidth{};
    float m_displayHeight{};
    float m_screenDiagonal{};
};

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

#include "pch.h"

#include "SharedModelCommon.h"

using namespace Microsoft::WRL;

class DECLSPEC_UUID("7bd7ab1c-f2c5-60c2-8d00-c2e50336a954") StartLayoutFactory final
        : public RuntimeClass<RuntimeClassFlags<ClassicCom>, FtmBase, IStartLayoutFactory> {
public:
    //~ Begin IStartLayoutFactory Interface
    STDMETHODIMP CreatePortraitLayoutResolver(IItemLayoutResolver** ppLayoutResolver) override;
    STDMETHODIMP CreateDesktopPortraitLayoutResolver(IItemLayoutResolver** ppLayoutResolver) override;
    STDMETHODIMP CreateGroupsLayoutResolver(IItemLayoutResolver** ppLayoutResolver) override;
    STDMETHODIMP CreateLayoutTraversalOrder(IItemLayoutResolver* layoutResolver, int maxGroupWidth,
        LayoutOrder order, ILayoutTraversalOrder** ppLayoutTraversalOrder) override;
    STDMETHODIMP CreateTileGridMetricsCalculator(const TileSizingMode tileSizingMode,
        const float displayWidth, const float displayHeight, const float screenDiagonal,
        ITileGridMetricsCalculator** tileSizeCalculator) override;
    //~ End IStartLayoutFactory Interface
};

HRESULT StartLayoutFactory::CreatePortraitLayoutResolver(IItemLayoutResolver** ppLayoutResolver) {
    RETURN_HR(SharedStartLayout_CreatePortraitLayoutResolver(ppLayoutResolver));
}

HRESULT StartLayoutFactory::CreateDesktopPortraitLayoutResolver(IItemLayoutResolver** ppLayoutResolver) {
    RETURN_HR(SharedStartLayout_CreateDesktopPortraitLayoutResolver(ppLayoutResolver));
}

HRESULT StartLayoutFactory::CreateGroupsLayoutResolver(IItemLayoutResolver** ppLayoutResolver) {
    RETURN_HR(SharedStartLayout_CreateGroupsLayoutResolver(ppLayoutResolver));
}

HRESULT StartLayoutFactory::CreateLayoutTraversalOrder(IItemLayoutResolver* layoutResolver, int maxGroupWidth,
        LayoutOrder order, ILayoutTraversalOrder** ppLayoutTraversalOrder) {
    RETURN_HR(SharedStartLayout_CreateLayoutTraversalOrder(layoutResolver, maxGroupWidth, order,
        ppLayoutTraversalOrder));
}

HRESULT StartLayoutFactory::CreateTileGridMetricsCalculator(const TileSizingMode tileSizingMode,
        const float displayWidth, const float displayHeight, const float screenDiagonal,
        ITileGridMetricsCalculator** tileSizeCalculator) {
    RETURN_HR(SharedStartLayout_CreateTileGridMetricsCalculator(tileSizingMode, displayWidth, displayHeight,
        screenDiagonal, tileSizeCalculator));
}

CoCreatableClass(StartLayoutFactory);

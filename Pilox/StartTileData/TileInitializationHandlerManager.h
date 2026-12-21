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

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    struct CollectionContext;
}

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::Internal {
    class LayoutTile;
}

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    MIDL_INTERFACE("dfdbd59d-7e05-41e6-8820-6777608d561f")
    IStartLayoutTileInitializationHandler : IUnknown {
        virtual bool STDMETHODCALLTYPE CanInitializeTile(std::shared_ptr<Internal::LayoutTile> tile) = 0;
        virtual void STDMETHODCALLTYPE InitializeTile(std::shared_ptr<Internal::LayoutTile> tile) = 0;
        virtual void STDMETHODCALLTYPE UninitializeTile(std::shared_ptr<Internal::LayoutTile> tile) = 0;
    };

    class TileInitializationHandlerManager {

    public:
        TileInitializationHandlerManager(const std::shared_ptr<CollectionContext>& context);

        void InitializeTile(std::shared_ptr<Internal::LayoutTile> tile);
        void UninitializeTile(std::shared_ptr<Internal::LayoutTile> tile);

    private:
        void InitializeKnownHandlers();

        std::vector<wil::com_ptr<IStartLayoutTileInitializationHandler>> _knownHandlers;
        std::shared_ptr<CollectionContext> _context;
    };
}

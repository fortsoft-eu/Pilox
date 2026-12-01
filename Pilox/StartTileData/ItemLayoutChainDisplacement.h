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

#include "BaseDisplacementHandler.h"

#include "Geometry.h"
#include "RefCountedObject.h"
#include "Set.h"

enum CHAIN_DISPLACEMENT_OPTION_FLAGS {
    CDOF_NONE = 0x0,
    CDOF_DISPLACE_ONLY_SAME_SIZED_ITEMS = 0x1,
};

class CItemLayoutChainDisplacement
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        Microsoft::WRL::Implements<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        CBaseDisplacementHandler>> {
public:
    CItemLayoutChainDisplacement();

    HRESULT RuntimeClassInitialize(CSimpleHashTable<UINT, RefCountedDirectionArray>* directionPrioritySets,
        int deltaOfPriorityLengthOverShortestDistance, CHAIN_DISPLACEMENT_OPTION_FLAGS options);

    //~ Begin IItemLayoutDisplacementHandler Interface
    STDMETHODIMP DisplaceItemsFromRect(const Geometry::CRect& targetRect,
        const Geometry::CRect& previousRect) override;
    //~ End IItemLayoutDisplacementHandler Interface

    struct ChainLink {
        CSet<GUID> setTilesToMove;
        Geometry::CPoint DisplacementVector;
    };

    using RefCountedChainLink = Microsoft::WRL::ComPtr<CRefCountedObject<ChainLink>>;

private:
    CSimpleHashTable<UINT, RefCountedDirectionArray> m_directionPrioritySets;
    int m_deltaOfPriorityLengthOverShortestDistance{};
    CHAIN_DISPLACEMENT_OPTION_FLAGS m_options{};

    HRESULT _TryToCreateChain(Geometry::CRect target, DISPLACEMENT_DIRECTION direction,
        CCoSimpleArray<RefCountedChainLink>* chainLinks, int* totalChainDistance);
};

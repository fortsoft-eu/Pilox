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

#include "ItemLayoutResolver.h"

class ItemLayoutResolverProxy
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        ICellArrayManagerCallback, IGroupBoundsChangeNotification> {

public:
    ItemLayoutResolverProxy();

    HRESULT RuntimeClassInitialize(CItemLayoutResolver* callback);

    void Reset(CItemLayoutResolver* callback);

    //~ Begin ICellArrayManagerCallback Interface
    STDMETHODIMP_(void) ItemBoundsUpdated(REFGUID itemID, const Geometry::CRect& rcItemBoundsCells) override;
    STDMETHODIMP_(void) CellArrayBoundsUpdated(const Geometry::CRect& rcLayoutBounds) override;
    STDMETHODIMP_(void) ItemRemovedPending(REFGUID itemID) override;
    STDMETHODIMP_(void) ItemRemoved(REFGUID itemID) override;
    //~ End ICellArrayManagerCallback Interface

    //~ Begin IGroupBoundsChangeNotification Interface
    STDMETHODIMP_(void) NewItemAddedBegin() override;
    STDMETHODIMP_(void) NewItemAddedEnd() override;
    STDMETHODIMP_(void) OnItemsMigrated(IItemLayoutResolver* pDestinationLayoutResolver,
        REFGUID groupID) override;
    STDMETHODIMP GroupBoundsChanged(REFGUID groupID) override;
    STDMETHODIMP_(void) GroupEmptiedPending(REFGUID groupID) override;
    STDMETHODIMP_(void) GroupEmptied() override;
    //~ End IGroupBoundsChangeNotification Interface

private:
    CItemLayoutResolver* m_callbackNoRef;
};

inline ItemLayoutResolverProxy::ItemLayoutResolverProxy() : m_callbackNoRef(nullptr) {}

inline HRESULT ItemLayoutResolverProxy::RuntimeClassInitialize(CItemLayoutResolver* callback) {
    m_callbackNoRef = callback;
    return S_OK;
}

inline void ItemLayoutResolverProxy::Reset(CItemLayoutResolver* callback) {
    m_callbackNoRef = callback;
}

inline void ItemLayoutResolverProxy::ItemBoundsUpdated(REFGUID itemID,
        const Geometry::CRect& rcItemBoundsCells) {
    if (m_callbackNoRef) {
        m_callbackNoRef->ItemBoundsUpdated(itemID, rcItemBoundsCells);
    }
}

inline void ItemLayoutResolverProxy::CellArrayBoundsUpdated(const Geometry::CRect& rcLayoutBounds) {
    if (m_callbackNoRef) {
        m_callbackNoRef->CellArrayBoundsUpdated(rcLayoutBounds);
    }
}

inline void ItemLayoutResolverProxy::ItemRemovedPending(REFGUID itemID) {
    if (m_callbackNoRef) {
        m_callbackNoRef->ItemRemovedPending(itemID);
    }
}

inline void ItemLayoutResolverProxy::ItemRemoved(REFGUID itemID) {
    if (m_callbackNoRef) {
        m_callbackNoRef->ItemRemoved(itemID);
    }
}

inline void ItemLayoutResolverProxy::NewItemAddedBegin() {
    if (m_callbackNoRef) {
        m_callbackNoRef->NewItemAddedBegin();
    }
}

inline void ItemLayoutResolverProxy::NewItemAddedEnd() {
    if (m_callbackNoRef) {
        m_callbackNoRef->NewItemAddedEnd();
    }
}

inline void ItemLayoutResolverProxy::OnItemsMigrated(IItemLayoutResolver* pDestinationLayoutResolver,
        REFGUID groupID) {
    if (m_callbackNoRef) {
        m_callbackNoRef->OnItemsMigrated(pDestinationLayoutResolver, groupID);
    }
}

inline HRESULT ItemLayoutResolverProxy::GroupBoundsChanged(REFGUID groupID) {
    if (m_callbackNoRef) {
        return m_callbackNoRef->GroupBoundsChanged(groupID);
    }
    return S_OK;
}

inline void ItemLayoutResolverProxy::GroupEmptiedPending(REFGUID groupID) {
    if (m_callbackNoRef) {
        m_callbackNoRef->GroupEmptiedPending(groupID);
    }
}

inline void ItemLayoutResolverProxy::GroupEmptied() {
    if (m_callbackNoRef) {
        m_callbackNoRef->GroupEmptied();
    }
}

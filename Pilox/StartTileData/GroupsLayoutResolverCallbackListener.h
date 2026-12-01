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

#include "ItemLayoutResolver.h"

class CGroupsLayoutResolverCallbackListener
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        IItemLayoutResolverInternalCallback, IItemLayoutResolverCallback> {
public:
    CGroupsLayoutResolverCallbackListener();

    HRESULT RuntimeClassInitialize(REFGUID groupID, IItemLayoutResolver* resolver);

    HRESULT RegisterCallback(IGroupBoundsChangeNotification* groupBoundsChangeNotificationCallback);
    HRESULT UnregisterCallback(IGroupBoundsChangeNotification* groupBoundsChangeNotificationCallback);

    //~ Begin IItemLayoutResolverInternalCallback Interface
    STDMETHODIMP_(void) NewItemAddedBegin() override;
    STDMETHODIMP_(void) NewItemAddedEnd() override;
    STDMETHODIMP_(void) OnItemsMigrated(IItemLayoutResolver* pDestinationLayoutResolver) override;
    //~ End IItemLayoutResolverInternalCallback Interface

    //~ Begin IItemLayoutResolverCallback Interface
    STDMETHODIMP_(void) ItemBoundsUpdated(const GUID*, const RECT*, const UINT) override;
    STDMETHODIMP_(void) LayoutBoundsUpdated(const RECT) override;
    STDMETHODIMP_(void) ItemRemovedPending(REFGUID itemID) override;
    STDMETHODIMP_(void) ItemRemoved(REFGUID itemID) override;
    STDMETHODIMP_(void) LastItemRemovedPending() override;
    STDMETHODIMP_(void) LastItemRemoved() override;
    //~ End IItemLayoutResolverCallback Interface

private:
    HRESULT _RemoveCallback(IGroupBoundsChangeNotification* groupBoundsChangeNotificationCallback);
    void _NotifyNewItemAddedBegin();
    void _NotifyNewItemAddedEnd();
    void _NotifyItemsMigrated(IItemLayoutResolver* pDestinationLayoutResolver);
    void _NotifyLayoutBoundsChanged();
    void _NotifyGroupEmptiedPending();
    void _NotifyGroupEmptied();
    void _ProcessPendingUnregisterCallbackCalls();

    bool m_iteratingOverCallbacks{};
    GUID m_groupID{};
    Microsoft::WRL::ComPtr<IItemLayoutResolver> m_resolver;
    CCoSimpleArray<IGroupBoundsChangeNotification*> m_resolversToUnregister;
    CSimpleHashTable<IGroupBoundsChangeNotification*, Microsoft::WRL::ComPtr<IGroupBoundsChangeNotification>>
        m_callbacks;
};

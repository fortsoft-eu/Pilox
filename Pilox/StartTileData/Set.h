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

#include <new>
#include "SimpleArray.h"
#include "SimpleHashTable.h"

enum INTERSECTION_TYPE {
    INTERSECTION_BOTH = 0,
    INTERSECTION_THIS = 1,
    INTERSECTION_OTHER = 2,
};

template <typename TItem>
class CSet {

public:
    CSet() : _pTable(nullptr) {}

    ~CSet() {
        if (_pTable) {
            delete _pTable;
        }
    }

    HRESULT Add(const CSet& other) {
        HRESULT hr = S_OK;
        other.Enumerate([&hr, this](const TItem& item) -> bool {
            hr = Add(item);
            return SUCCEEDED(hr);
        });

        return hr;
    }

    HRESULT Add(const TItem& item) {
        if (!_pTable) {
            _pTable = new (std::nothrow) CSimpleHashTable<TItem, bool>();
            if (!_pTable) {
                return E_OUTOFMEMORY;
            }
        }
        return _pTable->AddItem(item, true);
    }

    HRESULT Contains(const TItem& item) const {
        if (_pTable) {
            return _pTable->ContainsKey(item);
        }
        return TYPE_E_ELEMENTNOTFOUND;
    }

    size_t GetCount() const {
        if (_pTable) {
            return _pTable->GetItemCount();
        }
        return 0;
    }

    HRESULT Remove(const TItem& item) {
        if (_pTable) {
            return _pTable->DeleteItem(item);
        }
        return TYPE_E_ELEMENTNOTFOUND;
    }

    void RemoveAll() {
        if (_pTable) {
            _pTable->RemoveAll();
        }
    }

    HRESULT Single(TItem* pItem) const {
        if (!_pTable || _pTable->GetItemCount() != 1) {
            return E_FAIL;
        }
        SimpleHashTableHelpers::Enumerate(*_pTable, [&pItem](const TItem& key, bool) -> bool {
            *pItem = key;
            return true;
        });
        return S_OK;
    }

    void Swap(CSet* pOther) {
        CSimpleHashTable<TItem, bool>* pOtherTable = pOther->_pTable;
        pOther->_pTable = _pTable;
        _pTable = pOtherTable;
    }

    HRESULT AppendToArray(CCoSimpleArray<TItem>* pArray) {
        HRESULT hr = pArray->_EnsureCapacity(pArray->GetSize() + GetCount());
        if (SUCCEEDED(hr)) {
            Enumerate([&hr, &pArray](TItem item) -> bool {
                hr = pArray->Add(item);
                return SUCCEEDED(hr);
            });
        }
        return hr;
    }

    template <typename TCallback>
    bool Enumerate(const TCallback& callback) const {
        if (!_pTable) {
            return true;
        }
        return SimpleHashTableHelpers::Enumerate(*_pTable, [callback](const TItem& key, bool) -> bool {
            return callback(key);
        });
    }

    template <typename TCallback>
    bool EnumerateIntersection(const CSet& other, TCallback callback) {
        bool fContinue = true;
        if (this->_pTable) {
            fContinue = SimpleHashTableHelpers::Enumerate(*this->_pTable,
                    [&other, &callback](const TItem& key, bool) -> bool {
                return callback(key, SUCCEEDED(other.Contains(key)) ? INTERSECTION_BOTH : INTERSECTION_THIS);
            });
        }
        if (fContinue && other._pTable) {
            fContinue = SimpleHashTableHelpers::Enumerate(*other._pTable,
                    [this, &callback](const TItem& key, bool) -> bool {
                return SUCCEEDED(this->Contains(key)) || callback(key, INTERSECTION_OTHER);
            });
        }
        return fContinue;
    }

private:
    CSimpleHashTable<TItem, bool>* _pTable;
};

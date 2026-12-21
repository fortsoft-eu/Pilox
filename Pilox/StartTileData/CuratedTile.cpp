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

#include "pch.h"
#include "CuratedTile.h"

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    HRESULT CuratedTile::RuntimeClassInitialize(const std::shared_ptr<dsct::CuratedTile>& transformerTile) {
        _transformerTile = transformerTile;
        return S_OK;
    }

    HRESULT CuratedTile::get_Identifier(ut::IUnifiedTileIdentifier** value) {
        wil::com_ptr<ut::IUnifiedTileIdentifier> identifier = _transformerTile->GetTileIdentifier();
        *value = identifier.get();
        identifier->AddRef();
        return S_OK;
    }

    HRESULT CuratedTile::get_UniqueId(GUID* value) {
        try {
            *value = _transformerTile->GetLayoutId();
            return S_OK;
        } CATCH_RETURN() // 27
    }

    HRESULT CuratedTile::get_Location(wf::Point* value) {
        try {
            *value = { (float)_transformerTile->GetLocation().x, (float)_transformerTile->GetLocation().y };
            return S_OK;
        } CATCH_RETURN() // 35
    }

    HRESULT CuratedTile::put_Location(wf::Point value) {
        try {
            _transformerTile->SetLocation(POINT{ (int)value.X, (int)value.Y });
            return S_OK;
        } CATCH_RETURN() // 42
    }

    HRESULT CuratedTile::get_Size(wf::Size* value) {
        try {
            *value = { (float)_transformerTile->GetSize().cx, (float)_transformerTile->GetSize().cy };
            return S_OK;
        } CATCH_RETURN() // 50
    }

    HRESULT CuratedTile::put_Size(wf::Size value) {
        try {
            SIZE size = { (int)value.Width, (int)value.Height };
            _transformerTile->SetSize(size);
            return S_OK;
        } CATCH_RETURN() // 57
    }

    HRESULT CuratedTile::GetCustomProperty(HSTRING key, HSTRING* result) {
        Microsoft::WRL::Wrappers::HString value;
        value.Set(_transformerTile->GetCustomProperty(WindowsGetStringRawBuffer(key, nullptr)).c_str());
        *result = value.Detach();
        return S_OK;
    }

    HRESULT CuratedTile::HasCustomProperty(HSTRING key, boolean* result) {
        try {
            *result = _transformerTile->HasCustomProperty(WindowsGetStringRawBuffer(key, nullptr));
            return S_OK;
        } CATCH_RETURN() // 73
    }

    HRESULT CuratedTile::RemoveCustomProperty(HSTRING key) {
        try {
            _transformerTile->RemoveCustomProperty(WindowsGetStringRawBuffer(key, nullptr));
            return S_OK;
        } CATCH_RETURN() // 80
    }

    HRESULT CuratedTile::SetCustomProperty(HSTRING key, HSTRING value) {
        try {
            _transformerTile->SetCustomProperty(WindowsGetStringRawBuffer(key, nullptr),
                WindowsGetStringRawBuffer(value, nullptr));
            return S_OK;
        } CATCH_RETURN() // 89
    }

    std::shared_ptr<dsct::CuratedTile> CuratedTile::GetTransformerData() {
        return _transformerTile;
    }
}

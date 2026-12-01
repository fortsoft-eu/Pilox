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

#include "DataStoreCache_MoveMe.h"
#include "InitializationPipelineObjectModel.h"
#include "InternalAsync.h"
#include "ExternalFunctions.h"

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    class TransformerHelpers {
    public:
        static std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedRoot>
        EnsureTransformerRoot(const WCHAR* collectionName,
                const std::shared_ptr<CollectionContext>& context) {
            using namespace DataStoreCache::CuratedTileCollectionTransformer;

            wil::com_ptr<ICuratedTileCollectionTransformer> transformer;
            CreateCuratedTileCollectionTransformer(nullptr, context->_user.get(), &transformer);

            std::shared_ptr<CuratedRoot> transformerRoot;
            {
                transformerRoot = transformer->HasLayoutRoot(collectionName)
                    ? transformer->GetCuratedTileCollectionRoot(collectionName,
                          CuratedTileCollectionTransformerOptions_0)
                    : transformer->CreateNewLayoutRoot(collectionName,
                          CuratedTileCollectionTransformerOptions_0);
            }
            return transformerRoot;
        }

        static bool HasTransformerRoot(const WCHAR* collectionName,
                const std::shared_ptr<CollectionContext>& context) {
            using namespace DataStoreCache::CuratedTileCollectionTransformer;

            wil::com_ptr<ICuratedTileCollectionTransformer> transformer;
            CreateCuratedTileCollectionTransformer(nullptr, context->_user.get(), &transformer);

            return transformer->HasLayoutRoot(collectionName);
        }

        static std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedRoot>
        GetTransformerRoot(const WCHAR* collectionName, const std::shared_ptr<CollectionContext>& context) {
            using namespace DataStoreCache::CuratedTileCollectionTransformer;

            wil::com_ptr<ICuratedTileCollectionTransformer> transformer;
            CreateCuratedTileCollectionTransformer(nullptr, context->_user.get(), &transformer);

            return transformer->GetCuratedTileCollectionRoot(collectionName,
                CuratedTileCollectionTransformerOptions_0);
        }

        static HRESULT BatchAction(const WCHAR* collectionName,
                const std::shared_ptr<CollectionContext>& context, const wistd::function<HRESULT()>& action,
                ABI::Windows::Foundation::IAsyncAction** result) {
            using namespace DataStoreCache::CuratedTileCollectionTransformer;
            using namespace Windows::Internal;

            *result = nullptr;

            std::shared_ptr<CuratedRoot> transformerRoot = EnsureTransformerRoot(collectionName, context);

            std::shared_ptr<ICuratedCollectionBatchCookieImpl> cookie = transformerRoot->BeginBatchUpdate();
            RETURN_IF_FAILED(action());
            Concurrency::task<void> task = transformerRoot->EndBatchUpdate(cookie);

            RETURN_IF_FAILED(MakeAsyncAction<Microsoft::WRL::DisableCausality>(
                ComTaskPoolHandler(TaskApartment::Calling, TaskOptions::None), result, BaseTrust,
                [task](CNoResult&) -> HRESULT {
                    (void)WaitTask(task);
                    return S_OK;
                }));

            return S_OK;
        }
    };
}

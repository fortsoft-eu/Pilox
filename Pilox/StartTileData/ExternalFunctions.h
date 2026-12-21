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

namespace CommonStartTelemetry {
    class LogAllTilesActivity;
}

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    class BaseTileCollectionInitializer;
}

typedef void(__thiscall* LogAllTilesActivity_Dtor_t)(CommonStartTelemetry::LogAllTilesActivity* _this);
EXTERN_C inline __declspec(dllexport) LogAllTilesActivity_Dtor_t g_pfnLogAllTilesActivity_Dtor = nullptr;

typedef std::shared_ptr<WindowsInternal::Shell::UnifiedTile::CuratedTileCollections
    ::BaseTileCollectionInitializer>(*Create_StartTileGridCollectionInitializer_t)
    (ABI::Windows::System::IUser*);
EXTERN_C inline __declspec(dllexport) Create_StartTileGridCollectionInitializer_t
    g_pfnCreate_StartTileGridCollectionInitializer = nullptr;

typedef void(__thiscall* Concurrency__details___DefaultTaskHelper___NoCallOnDefaultTask_ErrorImpl_t)();
EXTERN_C inline __declspec(dllexport)
    Concurrency__details___DefaultTaskHelper___NoCallOnDefaultTask_ErrorImpl_t
    g_pfnConcurrency__details___DefaultTaskHelper___NoCallOnDefaultTask_ErrorImpl = nullptr; // noreturn

typedef Concurrency::task_status(__thiscall* Concurrency__details___Task_impl_base___Wait_t)
    (Concurrency::details::_Task_impl_base* _this);
EXTERN_C inline __declspec(dllexport) Concurrency__details___Task_impl_base___Wait_t
    g_pfnConcurrency__details___Task_impl_base___Wait = nullptr;

template <typename TReturnType>
FORCEINLINE Concurrency::task_status WaitTask(const Concurrency::task<TReturnType>& task) {
    // Can't call this normally due to possible ABI differences in PPL internals.
    // task.wait();
    Concurrency::details::_Task_impl_base* impl = task._GetImpl().get();
    if (!impl) {
        g_pfnConcurrency__details___DefaultTaskHelper___NoCallOnDefaultTask_ErrorImpl();
    }
    return g_pfnConcurrency__details___Task_impl_base___Wait(impl);
}

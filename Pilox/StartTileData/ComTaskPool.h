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

namespace Windows::Internal {
    enum class TaskApartment;
    enum class TaskOptions;
    interface IComPoolTask;
}

extern "C" {
    __declspec(dllimport) HRESULT WINAPI SHTaskPoolQueueTask(Windows::Internal::TaskApartment apartment,
        Windows::Internal::TaskOptions options, DWORD context, DWORD startDelayInMs,
        Windows::Internal::IComPoolTask* task, IUnknown** delayedTask);
    __declspec(dllimport) void WINAPI SHTaskPoolAllowThreadReuse();
}

namespace Windows::Internal {

    enum class TaskApartment {
        MTA,
        STA,
        Calling,
        Any,
        Synchronous,
        STAIfSupported,
        SynchronousUnlessInSTA,
    };

    enum class TaskOptions {
        None = 0x0,
        CreateObject = 0x1,
        Ordered = 0x2,
        Marshal = 0x4,
        AffinityHint = 0x8,
        BypassLimits = 0x10,
        Wait = 0x20,
        WaitWithCalls = 0x40,
        SyncNesting = 0x80,
        CancelPending = 0x100,
        NoWait = 0x200,
        PriorityMask = 0xF000,
        BackgroundMode = 0x1000,
        IdlePriority = 0x2000,
        LowestPriority = 0x3000,
        LowerPriority = 0x4000,
        NormalPriority = 0x5000,
        HigherPriority = 0x6000,
        HighestPriority = 0x7000,
        CriticalPriority = 0x8000,
    };

    MIDL_INTERFACE("47cfcc0e-6012-43ca-81a9-ab7bc86ad5d4")
    IComPoolTask : IUnknown {
        virtual void STDMETHODCALLTYPE Run() = 0;
    };

    namespace ComTaskPool {

        using namespace Microsoft::WRL;

        template<typename T>
        class CTaskWrapper final
                : public RuntimeClass<RuntimeClassFlags<ClassicCom>, IComPoolTask>,
                wistd::remove_reference_t<T> {
            using FunctorType = wistd::remove_reference_t<T>;

        public:
            CTaskWrapper(T&& task) : FunctorType(wistd::forward<T>(task)) {}

            void STDMETHODCALLTYPE Run() override {
                FunctorType::operator()();
            }
        };

        template<typename T>
        HRESULT QueueTask(TaskApartment apartment, TaskOptions options, DWORD context, T&& task) {
            ComPtr<IComPoolTask> wrapper = Make<CTaskWrapper<T>>(wistd::forward<T>(task));
            return SHTaskPoolQueueTask(apartment, options, context, 0, wrapper.Get(), nullptr);
        }

        template<typename T>
        HRESULT QueueTask(TaskApartment apartment, TaskOptions options, T&& task) {
            return QueueTask(apartment, options, GetCurrentThreadId(), wistd::forward<T>(task));
        }

        template<typename T>
        HRESULT QueueTask(TaskApartment apartment, T&& task) {
            return QueueTask(apartment, TaskOptions::None, wistd::forward<T>(task));
        }
    }
}

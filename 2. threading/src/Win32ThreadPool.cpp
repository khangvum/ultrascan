/*! \file	    Win32ThreadPool.cpp
    \brief	    Win32 thread pool
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu

  =============================================================
  Revision History
  -------------------------------------------------------------
  
  Version 2026.11.29
      Convert to C++23 modules
      Integrate grep and file usage

  Version 2026.10.23
	  Update to C++23
	  Improve ThreadPool synchronization

  Version 2026.10.22
	  Add singleton pattern to application

  Version 2024.12.03
	  Directory hierarchy cleanup
	  Separated system, constants, and helper utilities

  Version 2024.11.05
	  Classes cleanup

  Version 2024.06.18
	  Add ThreadPool

  Version 2024.04.19
	  Alpha release

  =============================================================

  Copyright Manh Khang Vu

  =============================================================
*/

module;

#ifdef _WIN32
#include <Windows.h>
#endif

module ultrascan.threading;

import std;
using namespace std;

#ifdef _WIN32
namespace ultrascan {
    // Constructor
    Win32ThreadPool::Win32ThreadPool(size_t thread_count) {
        InitializeConditionVariable(&work_available_);
        InitializeConditionVariable(&work_completed_);
        if (thread_count == 0) {
            SYSTEM_INFO system_info{};
            GetSystemInfo(&system_info);
            thread_count = system_info.dwNumberOfProcessors;
        }
        thread_count = max<size_t>(1, thread_count);
        workers_.reserve(thread_count);
        for (size_t index{}; index < thread_count; ++index) {
            // Each worker waits for queued tasks and runs independently
            HANDLE worker{ CreateThread(nullptr, 0, worker_entry, this, 0, nullptr) };
            if (!worker) {
                stop_workers();
                throw runtime_error("Unable to create a Win32 worker thread.");
            }
            workers_.emplace_back(worker);
        }
    }

    // Destructor
    Win32ThreadPool::~Win32ThreadPool() {
        stop_workers();
    }

    void Win32ThreadPool::submit(function<void()> task) {
        if (!task) {
            throw invalid_argument("Cannot submit an empty task.");
        }
        {
            lock_guard lock{ critical_section_ };
            if (stopping_) {
                throw logic_error("Cannot submit work to a stopped thread pool.");
            }
            tasks_.push(move(task));
        }
        // Wake one worker so it can process the newly queued task
        WakeConditionVariable(&work_available_);
    }

    void Win32ThreadPool::wait() {
        unique_lock lock{ critical_section_ };
        while (!(tasks_.empty() && active_tasks_ == 0)) {
            // The condition variable call releases the lock while waiting
            SleepConditionVariableCS(
                &work_completed_,
                critical_section_.native_handle(),
                INFINITE
            );
        }
        if (error_) {
            // Report worker failures on the thread that called wait()
            rethrow_exception(exchange(error_, nullptr));
        }
    }

    unsigned long __stdcall Win32ThreadPool::worker_entry(void* context) {
        static_cast<Win32ThreadPool*>(context)->worker();
        return 0;
    }

    void Win32ThreadPool::stop_workers() {
        {
            lock_guard lock{ critical_section_ };
            stopping_ = true;
        }
        // Wake sleeping workers so every thread can observe the stop request
        WakeAllConditionVariable(&work_available_);
        for (HANDLE worker : workers_) {
            WaitForSingleObject(worker, INFINITE);
            CloseHandle(worker);
        }
        workers_.clear();
    }

    void Win32ThreadPool::worker() {
        while (true) {
            function<void()> task;
            {
                unique_lock lock{ critical_section_ };
                while (!stopping_ && tasks_.empty()) {
                    SleepConditionVariableCS(
                        &work_available_,
                        critical_section_.native_handle(),
                        INFINITE
                    );
                }
                if (stopping_ && tasks_.empty()) {
                    return;
                }
                task = move(tasks_.front());
                tasks_.pop();
                ++active_tasks_;
            }

            exception_ptr error;
            try {
                task();
            }
            catch (...) {
                // An exception must not escape a native thread entry point
                error = current_exception();
            }

            {
                lock_guard lock{ critical_section_ };
                --active_tasks_;
                if (error && !error_) {
                    error_ = error;
                }
            }
            // Wake wait() after this task finishes or fails
            WakeAllConditionVariable(&work_completed_);
        }
    }

    unique_ptr<ThreadPool> make_win32_thread_pool() {
        return make_unique<Win32ThreadPool>();
    }
}	// End of namespace ultrascan
#else
namespace ultrascan {
    unique_ptr<ThreadPool> make_win32_thread_pool() {
        return make_cpp20_thread_pool();
    }
}	// End of namespace ultrascan
#endif

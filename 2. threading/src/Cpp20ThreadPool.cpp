/*! \file	    Cpp20ThreadPool.cpp
	\brief	    C++20 thread pool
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

module ultrascan.threading;

import std;
using namespace std;

namespace ultrascan {
	// Constructor
	Cpp20ThreadPool::Cpp20ThreadPool(size_t thread_count) {
		thread_count = max<size_t>(1, thread_count);
		workers_.reserve(thread_count);
		try {
			for (size_t index{}; index < thread_count; ++index) {
				// Each jthread starts processing tasks from the shared queue
				workers_.emplace_back([this] { worker(); });
			}
		}
		catch (...) {
			// Stop workers that were created before construction failed
			stop_workers();
			throw;
		}
	}

	// Destructor
	Cpp20ThreadPool::~Cpp20ThreadPool() {
		stop_workers();
	}

	void Cpp20ThreadPool::submit(function<void()> task) {
		if (!task) {
			throw invalid_argument("Cannot submit an empty task.");
		}

		{
			lock_guard lock{ mutex_ };
			if (stopping_) {
				throw logic_error("Cannot submit work to a stopped thread pool.");
			}
			tasks_.push(move(task));
		}

		// Wake one worker so it can process the newly queued task
		work_available_.notify_one();
	}

	void Cpp20ThreadPool::wait() {
		unique_lock lock{ mutex_ };
		work_completed_.wait(lock, [this] {
			return tasks_.empty() && active_tasks_ == 0;
			});
		if (error_) {
			// Report worker failures on the thread that called wait()
			rethrow_exception(exchange(error_, nullptr));
		}
	}

	void Cpp20ThreadPool::stop_workers() {
		{
			lock_guard lock{ mutex_ };
			stopping_ = true;
		}
		// Wake all waiting workers so they can observe the stop request
		work_available_.notify_all();
	}

	void Cpp20ThreadPool::worker() {
		while (true) {
			function<void()> task;
			{
				unique_lock lock{ mutex_ };
				work_available_.wait(lock, [this] {
					return stopping_ || !tasks_.empty();
					});
				if (stopping_ && tasks_.empty()) {
					return;
				}
				task = move(tasks_.front());
				tasks_.pop();
				++active_tasks_;
			}

			// Keep exceptions inside the worker and transfer them to wait()
			exception_ptr error;
			try {
				task();
			}
			catch (...) {
				error = current_exception();
			}

			{
				lock_guard lock{ mutex_ };
				--active_tasks_;
				if (error && !error_) {
					error_ = error;
				}
			}
			// Wake wait() after this task finishes or fails
			work_completed_.notify_all();
		}
	}

	unique_ptr<ThreadPool> make_cpp20_thread_pool() {
		return make_unique<Cpp20ThreadPool>();
	}
}	// End of namespace ultrascan

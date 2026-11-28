/*! \file	    Win32ThreadPool.ixx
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
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

export module ultrascan.threading:win32_thread_pool;

import std;
import :thread_pool;
import :critical_section;

#ifdef _WIN32
export namespace ultrascan {
	/*! \class Win32ThreadPool
		\brief Thread pool implemented with Win32 worker threads
	*/
	class Win32ThreadPool final : public ThreadPool {
		CriticalSection critical_section_;
		CONDITION_VARIABLE work_available_{};
		CONDITION_VARIABLE work_completed_{};
		std::queue<std::function<void()>> tasks_;
		std::vector<HANDLE> workers_;
		std::size_t active_tasks_{};
		bool stopping_{};
		std::exception_ptr error_;

		/*! \brief	Entry point used by CreateThread
			\param	context Pointer to the owning Win32 thread pool
			\return	The worker thread exit code
		*/
		static unsigned long __stdcall worker_entry(void* context);

		/*! \brief Signals Win32 workers to finish queued tasks and exit
		*/
		void stop_workers();

		/*! \brief Processes queued tasks on a Win32 worker thread
		*/
		void worker();
	public:
		/*! \brief Constructs a Win32 thread pool
			\param thread_count Number of worker threads to create, or zero for the processor count
		*/
		explicit Win32ThreadPool(std::size_t thread_count = 0);

		/*! \brief Stops and closes all Win32 worker threads
		*/
		~Win32ThreadPool() override;

		/*! \brief Adds a task to the Win32 worker queue
			\param task The task to execute
		*/
		void submit(std::function<void()> task) override;

		/*! \brief Waits for queued Win32 tasks and rethrows worker errors
		*/
		void wait() override;
	};
}	// End of namespace ultrascan
#endif

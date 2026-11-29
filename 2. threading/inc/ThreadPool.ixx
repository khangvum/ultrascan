/*! \file	    ThreadPool.ixx
	\brief	    ThreadPool interface and factories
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

export module ultrascan.threading:thread_pool;

import std;

export namespace ultrascan {
	/*! \class	    ThreadPool
		\brief	    ThreadPool base class to manage a pool of threads
	*/
	class ThreadPool {
	public:
		virtual ~ThreadPool() = default;

		/*! \brief Adds a task to the thread pool queue
			\param task The task to execute
		*/
		virtual void submit(std::function<void()> task) = 0;

		/*! \brief Waits until all queued tasks have completed
			\throws The first exception that escaped from a task, if any
		*/
		virtual void wait() = 0;
	};

	/*! \brief	Creates a thread pool implemented with C++20 threads
		\return	A C++20 thread pool
	*/
	std::unique_ptr<ThreadPool> make_cpp20_thread_pool();

	/*! \brief	Creates a thread pool implemented with Win32 threads
		\return	A Win32 thread pool
	*/
	std::unique_ptr<ThreadPool> make_win32_thread_pool();

	/*! \brief Creates the thread pool appropriate for the current platform
		\return A platform-specific thread pool
	*/
	std::unique_ptr<ThreadPool> make_platform_thread_pool();
}	// End of namespace ultrascan

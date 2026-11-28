/*! \file	    Cpp20ThreadPool.ixx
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

export module ultrascan.threading:cpp20_thread_pool;

import :thread_pool;
import std;

export namespace ultrascan {
	/*! \class Cpp20ThreadPool
		\brief Thread pool implemented with C++20 jthreads
	*/
	class Cpp20ThreadPool final : public ThreadPool {
		std::mutex mutex_;
		std::condition_variable work_available_;
		std::condition_variable work_completed_;
		std::queue<std::function<void()>> tasks_;
		std::size_t active_tasks_{};
		bool stopping_{};
		std::exception_ptr error_;
		std::vector<std::jthread> workers_;

		/*! \brief Signals the C++20 workers to finish queued tasks and exit
		*/
		void stop_workers();

		/*! \brief Processes queued tasks on a worker thread
		*/
		void worker();
	public:
		/*! \brief Constructs a C++20 thread pool
			\param thread_count Number of worker threads to create
		*/
		explicit Cpp20ThreadPool(std::size_t thread_count = std::thread::hardware_concurrency());

		/*! \brief Stops and joins all C++20 worker threads
		*/
		~Cpp20ThreadPool() override;

		/*! \brief Adds a task to the C++20 worker queue
			\param task The task to execute
		*/
		void submit(std::function<void()> task) override;

		/*! \brief Waits for queued C++20 tasks and rethrows worker errors
		*/
		void wait() override;
	};
}	// End of namespace ultrascan

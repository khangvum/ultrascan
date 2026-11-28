/*! \file	    Cpp20ThreadPool.ixx
	\brief	    C++20 thread pool
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

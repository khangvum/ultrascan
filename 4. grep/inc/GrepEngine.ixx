/*! \file	    GrepEngine.ixx
	\brief	    GrepEngine class declaration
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

export module ultrascan.grep:grep_engine;

import :grep_results;
import ultrascan.arguments;
import ultrascan.threading;

import std;
using namespace std;

export namespace ultrascan {
	/*! \class	GrepEngine
		\brief	Recursively searches selected files for regular-expression matches
	*/
	class GrepEngine {
		/*! \brief	Checks whether a file has a configured search extension
			\param	file File whose extension is checked
			\return true when the file should be searched
		*/
		bool has_search_extension(const std::filesystem::path& file) const;

		/*! \brief Searches one file and records each regular-expression match
			\param file File to search
		*/
		void search_file(const std::filesystem::path& file);

		const GrepArguments& arguments_;
		ThreadPool& thread_pool_;
		std::mutex output_mutex_;
		std::mutex results_mutex_;
		SearchSummary summary_;
	public:
		/*! \brief Constructs a search engine
			\param arguments Search options and search criteria
			\param thread_pool Thread pool used to scan files concurrently
		*/
		GrepEngine(const GrepArguments& arguments, ThreadPool& thread_pool);

		/*! \brief	Scans the configured folder and returns all matches
			\return The files scanned and matches found
		*/
		SearchSummary run();
	};
}	// End of namespace ultrascan

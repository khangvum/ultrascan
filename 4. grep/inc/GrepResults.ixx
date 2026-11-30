/*! \file	    GrepResults.ixx
	\brief	    Grep search result structures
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

export module ultrascan.grep:grep_results;

import std;
using namespace std;

export namespace ultrascan {
	/*! \struct	LineMatch
		\brief	A line of a file containing one or more regular-expression matches
	*/
	struct LineMatch {
		std::size_t line_number{};
		std::size_t match_count{};
		std::string line;
	};

	/*! \struct	FileMatches
		\brief	The matching lines of one file in line order
	*/
	struct FileMatches {
		std::filesystem::path file;
		std::vector<LineMatch> lines;
	};

	/*! \struct SearchSummary
		\brief	Results collected during a complete search
	*/
	struct SearchSummary {
		std::size_t files_scanned{};
		std::size_t total_matches{};
		std::size_t longest_quoted_path_width{};
		std::vector<FileMatches> files;
	};
}	// End of namespace ultrascan

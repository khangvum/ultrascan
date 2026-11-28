/*! \file	    GrepResults.ixx
	\brief	    Grep search result structures
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

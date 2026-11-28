/*! \file	    grep_report.ixx
	\brief	    Grep mode report
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.grep:grep_report;

import :grep_results;

import std;

export namespace ultrascan {
	/*! \brief	Sorts files containing matches by path
		\param	files Files to sort
	*/
	void sort_files(std::vector<FileMatches>& files);

	/*! \brief	Prints the grouped match report
		\param	summary Search summary whose files have been sorted
	*/
	void print_grep_report(const SearchSummary& summary);

	/*! \brief	Prints search totals and elapsed time
		\param	files_with_matches Number of files containing matches
		\param	total_matches Total number of regular-expression matches
		\param	elapsed Search duration
	*/
	void print_grep_summary(
		std::size_t files_with_matches,
		std::size_t total_matches,
		std::chrono::duration<double> elapsed
	);
}	// End of namespace ultrascan

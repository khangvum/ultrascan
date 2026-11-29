/*! \file	    usage_report.ixx
	\brief	    Usage mode summary report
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

export module ultrascan.usage:usage_report;

import :extension;
import ultrascan.arguments;

import std;

export namespace ultrascan {
	/*	\brief	Calculate the widths of the columns
		\param	const std::deque<Extension>&	- The deque to store the file extensions & their information
				std::streamsize&				- The width of the extension column
				std::streamsize&				- The width of the count column
				std::streamsize&				- The width of the size column
				size_t&							- The total counts
				std::streamsize&				- The total sizes
				size_t&							- The largest count
   */
	void find_maxima(const std::deque<Extension>& ext_deque, std::streamsize& ext_width, std::streamsize& count_width, std::streamsize& size_width, size_t& total_counts, std::streamsize& total_sizes, size_t& largest_count);

	/*	\brief	Print the summary: File extensions, their counts, and sizes
		\param	const std::deque<Extension>&	- The deque to store the file extensions
				const UsageArguments&			- The arguments object
	*/
	void print_usage_summary(const std::deque<Extension>& ext_deque, const UsageArguments& arguments);
}	// End of namespace ultrascan

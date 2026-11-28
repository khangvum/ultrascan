/*! \file	    verbose.ixx
	\brief	    Usage mode verbose report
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

export module ultrascan.usage:verbose;

import :extension;

import std;

export namespace ultrascan {
	/*	\brief	Print the absolute path of the file
		\param	const std::string&	- The path
				std::streamsize		- The width of the count
	*/
	void print_path(const std::string& path, std::streamsize count_width);

	/*	\brief	Print the verbose: File extensions, their counts, sizes, and absolute paths
		\param	const std::deque<Extension>&	- The deque to store the file extensions
				size_t							- The largest file extension count
	*/
	void print_verbose(const std::deque<Extension>& ext_deque, size_t largest_count);
}	// End of namespace ultrascan

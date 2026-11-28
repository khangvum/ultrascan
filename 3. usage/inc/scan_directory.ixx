/*! \file	    scan_directory.ixx
	\brief	    Directory scanning for the usage mode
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

export module ultrascan.usage:scan_directory;

import :extension;
import ultrascan.arguments;

import std;

export namespace ultrascan {
	/*	\brief		Scan through the file directory
		\param		std::deque<Extension>&	- The deque to store the file extensions
				   UsageArguments&			- The arguments object
	*/
	void scan_directory(std::deque<Extension>& ext_deque, const UsageArguments& arguments);

	/*	\brief		Sort the Extension deque based on the arguments
		\param		std::deque<Extension>&	- The deque to store the file extensions
					Arguments&				- The arguments object
	*/
	void sort_deque(std::deque<Extension>& ext_deque, const UsageArguments& arguments);
}	// End of namespace ultrascan

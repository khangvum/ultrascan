/*! \file	    scan_directory.ixx
	\brief	    Directory scanning for the usage mode
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

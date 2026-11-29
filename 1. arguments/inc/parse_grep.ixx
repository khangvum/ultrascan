/*! \file	    parse_grep.ixx
	\brief	    Grep mode argument parser
	\author	    Manh Khang Vu
	\date	    2026-11-27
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

export module ultrascan.arguments:parse_grep;

import :command_line_args;
import :grep_arguments;

export namespace ultrascan {
	/*! \brief	Parses the grep mode arguments
		\param	args Program name, then [-v] folder regex [.ext]*
		\return	The parsed options
		\throws	std::runtime_error on a missing expression or folder
	*/
	GrepArguments parse_grep(const CommandLineArgs& args);
}	// End of namespace ultrascan

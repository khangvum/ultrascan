/*! \file	    parse_mode.ixx
	\brief	    Mode selection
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

export module ultrascan.arguments:parse_mode;

import :command_line_args;
import :mode_arguments;

export namespace ultrascan {
	/*! \brief	Selects the mode from the first argument
		\param	args The full command line
		\return	The mode and its remaining arguments
		\throws	std::runtime_error if the mode is unknown
	*/
	ModeArguments parse_mode(const CommandLineArgs& args);
}	// End of namespace ultrascan

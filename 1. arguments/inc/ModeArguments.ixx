/*! \file	    ModeArguments.ixx
	\brief	    ModeArguments structure declaration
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

export module ultrascan.arguments:mode_arguments;

import :command_line_args;

export namespace ultrascan {
	/*! \brief	The operating modes of the application 
	*/
	enum class Mode { help, usage, grep };

	/*! \struct	ModeArguments
		\brief	The selected mode and the command line that belongs to it
	*/
	struct ModeArguments {
		Mode mode{ Mode::help };
		CommandLineArgs args;	// Program name followed by the mode's own arguments
	};
}	// End of namespace ultrascan

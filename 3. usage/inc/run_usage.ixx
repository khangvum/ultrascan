/*! \file	    run_usage.ixx
	\brief	    Usage mode entry point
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

export module ultrascan.usage:run_usage;

import ultrascan.arguments;

export namespace ultrascan {
	/*! \brief	Runs the usage mode
		\param	args Program name followed by the usage mode arguments
		\return	The exit status
	*/
	int run_usage(const CommandLineArgs& args);
}	// End of namespace ultrascan

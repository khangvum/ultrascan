/*! \file	    GrepArguments.ixx
	\brief	    GrepArguments structure declaration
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

export module ultrascan.arguments:grep_arguments;

import std;

export namespace ultrascan {
	/*! \struct	    GrepArguments
		\brief	    Command line arguments of the grep mode
	*/
	struct GrepArguments {
		bool help{ false };
		bool verbose{ false };
		std::filesystem::path folder;
		std::regex regex;
		std::vector<std::string> extensions;
	};
}	// End of namespace ultrascan

/*! \file	    parse_mode.cpp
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

module ultrascan.arguments;

import std;
using namespace std;

namespace ultrascan {
	ModeArguments parse_mode(const CommandLineArgs& args) {
		ModeArguments result;
		if (args.size() < 2 || args[1] == "--help" || args[1] == "-h") {
			return result;
		}

		if (args[1] == "usage") {
			result.mode = Mode::usage;
		}
		else if (args[1] == "grep") {
			result.mode = Mode::grep;
		}
		else {
			throw runtime_error(format("Unknown mode \"{}\". Run ultrascan --help.", args[1]));
		}

		// Drop the mode so each parser sees the program name followed by its arguments
		result.args = args;
		result.args.erase(begin(result.args) + 1);
		return result;
	}
}	// End of namespace ultrascan

/*! \file	    ultrascan.cpp
    \brief	    UltraScan application: selects and runs a mode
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

#include "makeapp.hpp"
#include <cstdlib>

import ultrascan.app;
import ultrascan.arguments;
import ultrascan.usage;
import ultrascan.grep;
import ultrascan.utilities;

namespace ultrascan {
    /*! \class	    UltraScanApp
        \brief	    UltraScan application class
    */
    MAKEAPP(UltraScanApp) {
        // Parse the command line arguments
        parse_arguments();

        print_title(arguments_.mode == Mode::usage ? "usage"
            : arguments_.mode == Mode::grep ? "grep" : "");

        switch (arguments_.mode) {
        case Mode::usage: return run_usage(arguments_.args);
        case Mode::grep:  return run_grep(arguments_.args);
        case Mode::help:  print_help(); break;
        }

        return EXIT_SUCCESS;
    }

    void UltraScanApp::parse_arguments() {
        arguments_ = parse_mode(args());
    }
}	// End of namespace ultrascan

/*! \file	    ultrascan.cpp
    \brief	    UltraScan application: selects and runs a mode
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu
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

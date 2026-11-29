/*! \file	    ColorPrinter.cpp
    \brief	    ColorPrinter class definition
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

  ============================================================= */

module ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
    ColorPrinter& ColorPrinter::setcolor(Color text, Color background) {
        // The background uses the upper 4 bits of the console attribute
        set_color(static_cast<unsigned short>(
            (static_cast<unsigned>(background) << 4) | static_cast<unsigned>(text)));
        return *this;
    }
}	// End of namespace ultrascan

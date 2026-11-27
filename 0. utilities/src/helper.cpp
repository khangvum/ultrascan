/*! \file	    helper.cpp
	\brief	    Console output helpers
	\author	    Manh Khang Vu
	\date	    2024-12-03
	\copyright	Manh Khang Vu

  =============================================================
  Revision History
  -------------------------------------------------------------

  Version 2026.10.23
	  Updated to C++23
	  Improved ThreadPool synchronization

  Version 2026.10.22
	  Added singleton pattern to application

  Version 2024.12.03
	  Directory hierarchy cleanup
	  Separated system, constants, and helper utilities

  Version 2024.11.05
	  Classes cleanup

  Version 2024.06.18
	  Added ThreadPool

  Version 2024.04.19
	  Alpha release

  =============================================================

  Copyright Manh Khang Vu

  ============================================================= */

module ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
	void print_title() {
		// Save the current color
		save_color();
		atexit(restore_color);

        // Set the codepage for the line drawing characters
        set_codepage();
		atexit(restore_codepage);

		set_color(INVERSE_GREY);
		print(" ultrascan 1.3.1 {}2024-2026, Manh Khang Vu ", copyright);
		set_color(WHITE); print("\n\n");
	}

	void print_header(const string& title) {
		set_color(INVERSE_WHITE); print(" {:<{}}", title, horizontal_width);
		set_color(WHITE); print("\n\n");
	}
}	// End of namespace ultrascan

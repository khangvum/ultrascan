/*! \file	    helper.cpp
	\brief	    Console output helpers
	\author	    Manh Khang Vu
	\date	    2024-12-03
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
    void print_title(string_view mode) {
        ColorPrinter printer;

		// Save the current color
		save_color();
		atexit(restore_color);

        // Set the codepage for the line drawing characters
        set_codepage();
		atexit(restore_codepage);

        printer.setcolor(Color::black, Color::dark_white)
            .print(" ultrascan{}{} 2.0.2 {}2024-2027, Manh Khang Vu ",
                mode.empty() ? "" : " ", mode, copyright);
        printer.setcolor(Color::white).print("\n\n");
	}

	void print_header(const string& title) {
		ColorPrinter printer;
        const size_t title_width{ horizontal_width > 0 ? horizontal_width - 1 : 0 };
        printer.setcolor(Color::black, Color::white).print(" {:<{}} ", title, title_width);
		printer.setcolor(Color::white).print("\n\n");
	}
}	// End of namespace ultrascan

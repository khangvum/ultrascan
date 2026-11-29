/*! \file	    ConsoleApp.cpp
	\brief	    Console singleton application base class definition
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

module;

#include <cstdio>
#include <cstdlib>

module ultrascan.app;

import std;
using namespace std;

namespace ultrascan {
	ConsoleApp* ConsoleApp::this_app_{};

	ConsoleApp::ConsoleApp() {
		if (this_app_) {
			print(stderr, "Error: more than one instance of ConsoleApp.\n");
			exit(EXIT_FAILURE);
		}
		this_app_ = this;
	}

	int ConsoleApp::run(int argc, char* argv[]) {
		// Parse command line arguments
		this_app_->args_.assign(argv, argv + argc);

		// Execute the application
		return this_app_->execute();
	}
}	// End of namespace ultrascan

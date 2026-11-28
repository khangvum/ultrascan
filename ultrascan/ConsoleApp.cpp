/*! \file	    ConsoleApp.cpp
	\brief	    Console singleton application base class definition
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

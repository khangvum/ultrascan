/*! \file	    run_usage.cpp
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

module;

#include <cstdlib>

module ultrascan.usage;

import ultrascan.arguments;
import ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
	int run_usage(const CommandLineArgs& args) {
		ColorPrinter printer;

		// Parse the command line arguments
		const UsageArguments arguments{ parse_usage(args) };

		// If there is a help request, print the help message and exit
		if (arguments.help()) {
			print_usage_help();
			return EXIT_SUCCESS;
		}

		// Else, begin the program by printing the folder path
		printer.setcolor(Color::black, Color::red).print(" Folder: ");
		printer.setcolor(Color::red).print(" {}", arguments.dir_path());
		printer.setcolor(Color::white).print("\n\n");

		// === 1. Start time ===========================================
		auto start{ hour_clock::now() };

		// Scan through the directory and store the extensions' information in a deque
		deque<Extension> ext_deque;
		scan_directory(ext_deque, arguments);

		// === 2. Scan time ============================================
		auto after_scan{ hour_clock::now() };

		// Sort the deque based on -s and -r switches
		sort_deque(ext_deque, arguments);

		// === 3. Sort time ============================================
		auto after_sort{ hour_clock::now() };

		// Print the result to the console
		print_usage_summary(ext_deque, arguments);

		// === 2. Stop time ============================================
		auto stop{ hour_clock::now() };

		// If there is a benchmark request, print the benchmark
		if (arguments.benchmark()) {
			print_interval_times(start, after_scan, after_sort, stop);
		}

		return EXIT_SUCCESS;
	}
}	// End of namespace ultrascan

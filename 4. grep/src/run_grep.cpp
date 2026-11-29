/*! \file	    run_grep.cpp
    \brief	    Grep mode entry point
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

module ultrascan.grep;

import ultrascan.threading;
import ultrascan.arguments;

import std;
using namespace std;

namespace ultrascan {
    int run_grep(const CommandLineArgs& args) {
        // Parse the command line arguments
        const GrepArguments arguments{ parse_grep(args) };

        // If there is a help request, print the help message and exit
        if (arguments.help) {
            print_grep_help();
            return EXIT_SUCCESS;
        }

        // Start the search and measure the elapsed time
        const auto start_time{ chrono::steady_clock::now() };
        auto thread_pool{ make_platform_thread_pool() };
        GrepEngine engine{ arguments, *thread_pool };

        // Run the search and sort the matching files
        SearchSummary summary{ engine.run() };
        sort_files(summary.files);

        // Print the report
        print_grep_report(summary);

        // Calculate the elapsed time
        const auto elapsed{ chrono::duration<double>{
            chrono::steady_clock::now() - start_time
        } };

        // Print the summary
        print_grep_summary(summary.files.size(), summary.total_matches, elapsed);

        return EXIT_SUCCESS;
    }
}	// End of namespace ultrascan

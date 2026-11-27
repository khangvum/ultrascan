/*! \file	    run_grep.cpp
    \brief	    Grep mode entry point
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu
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

        cout.imbue(locale(""));

        // Start the search and measure the elapsed time
        const auto start_time{ chrono::steady_clock::now() };
        auto thread_pool{ make_platform_thread_pool() };
        GrepEngine engine{ arguments, *thread_pool };

        // Run the search and sort the matching files
        SearchSummary summary{ engine.run() };
        sort_files(summary.files);

        // Print the report
        print_grep_report(summary.files);

        // Calculate the elapsed time
        const auto elapsed{ chrono::duration<double>{
            chrono::steady_clock::now() - start_time
        } };

        // Print the summary
        print_grep_summary(summary.files.size(), summary.total_matches, elapsed);

        return EXIT_SUCCESS;
    }
}	// End of namespace ultrascan

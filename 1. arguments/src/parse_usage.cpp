/*! \file	    parse_usage.cpp
	\brief	    Usage mode argument parser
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

module ultrascan.arguments;

import std;
using namespace std;

namespace ultrascan {
	UsageArguments parse_usage(const CommandLineArgs& args) {
		UsageArguments arguments;

		// Parse the arguments
		CommandLineArgs::const_iterator args_it;
		for (args_it = begin(args) + 1; args_it != end(args); ++args_it) {
			if (*args_it == "--help") {
                arguments.help(true);
			}
			else if (regex_match(*args_it, regex("^-[a-z]+$"))) {
				for (const char& c : string(begin(*args_it) + 1, end(*args_it))) {
					switch (c) {
					case 'h': arguments.help(true); break;
					case 'd': arguments.reverse(true); break;
					case 'r': arguments.suppress_recursive(true); break;
					case 's': arguments.sort_by_size(true); break;
					case 'v': arguments.verbose(true); break;
					case 'b': arguments.benchmark(true); break;
					case 'x':
						arguments.regex(true);
						if (++args_it != end(args)) {
							arguments.regex_pattern(*args_it);
							break;
						}
						else {
							print(stderr, "Error: -x switch used without regular expression argument provided.\n");
							exit(EXIT_FAILURE);
						}
					}
				}
			}
			else {
                arguments.dir_path(*(args_it++));
				break;
			}
		}

		if (args_it != end(args) && !arguments.help()) {
			print(stderr, "Error: Too many commandline arguments: {}...\n", *args_it);
			exit(EXIT_FAILURE);
		}
		else if (!filesystem::is_directory(arguments.dir_path())) {
			print(stderr, "Error: The system cannot find the canonical file specified: \"{}\"\n", arguments.dir_path());
			exit(EXIT_FAILURE);
		}

		return arguments;
	}
}	// End of namespace ultrascan

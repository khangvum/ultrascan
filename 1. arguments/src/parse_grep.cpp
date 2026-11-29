/*! \file	    parse_grep.cpp
	\brief	    Grep mode argument parser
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

module ultrascan.arguments;

import std;
using namespace std;

namespace ultrascan {
	GrepArguments parse_grep(const CommandLineArgs& args) {
		GrepArguments arguments;

		// Verbose mode is optional, but must come first
        size_t next{ 1 };
        while (next < args.size()) {
            const string& option{ args[next] };
            if (option == "--help") {
                arguments.help = true;
                return arguments;
            }
            if (option.size() < 2 || option.front() != '-') {
                break;
            }

            for (char option_char : string_view{ option }.substr(1)) {
                switch (option_char) {
                case 'h':
                    arguments.help = true;
                    return arguments;
                case 'v':
                    arguments.verbose = true;
                    break;
                default:
                    throw runtime_error(format("Unknown grep option \"-{}\".", option_char));
                }
            }
            ++next;
        }

        if (next == args.size()) {
            arguments.help = true;
            return arguments;
        }

		// Folder and regex are required in the respective order
		if (args.size() < next + 2 || args[next + 1].empty()) {
			throw runtime_error("No regular expression.");
		}
		arguments.folder = args[next];
		arguments.regex = regex{ args[next + 1] };

		// Check if the folder exists
		if (!filesystem::is_directory(arguments.folder)) {
			throw runtime_error(format("Folder <\"{}\"> doesn't exist.", arguments.folder.string()));
		}

		// The extensions are one optional argument (".cpp.hpp.h", "cpp.hpp.h")
		// Any argument after it is ignored
		if (args.size() > next + 2) {
			const string& extension_list{ args[next + 2] };
			for (size_t pos{}; pos < extension_list.size(); ) {
				while (pos < extension_list.size() && extension_list[pos] == '.') {
					++pos;
				}
				if (pos == extension_list.size()) {
					break;
				}

				const size_t dot{ extension_list.find('.', pos) };
				arguments.extensions.emplace_back("." + extension_list.substr(pos, dot - pos));
				pos = dot == string::npos ? extension_list.size() : dot;
			}
		}

		// If no arguments are provided, the default is .txt
		if (arguments.extensions.empty()) {
			arguments.extensions.emplace_back(".txt");
		}

		return arguments;
	}
}	// End of namespace ultrascan

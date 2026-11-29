/*! \file	    grep_report.cpp
    \brief	    Grep mode report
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

module ultrascan.grep;

import ultrascan.arguments;
import ultrascan.threading;
import ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
    void sort_files(vector<FileMatches>& files) {
        // Lines are already in order within each file, so only files need sorting
        sort(begin(files), end(files), [](const FileMatches& left, const FileMatches& right) {
            // Only need to sort by file, since line numbers are already inserted in ascending order
            return left.file < right.file;
            });
    }

    void print_grep_report(const SearchSummary& summary) {
        ColorPrinter printer;
        horizontal_width = max(string("Grep Report").size(), summary.longest_quoted_path_width);
        print_header("Grep Report");

        for (const FileMatches& file_matches : summary.files) {
            printer.setcolor(Color::green).print("\"{}\"\n", file_matches.file.string());

            for (const LineMatch& line_match : file_matches.lines) {
                printer
                    .setcolor(Color::white).print("[")
                    .setcolor(Color::yellow).print(line_match.line_number);
                if (line_match.match_count > 1) {
                    printer
                        .setcolor(Color::white).print(":")
                        .setcolor(Color::cyan).print(line_match.match_count);
                }
                printer.setcolor(Color::white).print("] {}\n", line_match.line);
            }
            print("\n");
        }
    }

    void print_grep_summary(
        size_t files_with_matches,
        size_t total_matches,
        chrono::duration<double> elapsed
    ) {
        ColorPrinter printer;
        printer.setcolor(Color::white).print("Files with matches = ");
        printer.setcolor(Color::green).print("{}\n", files_with_matches);
        printer.setcolor(Color::white).print("Total number of matches = ");
        printer.setcolor(Color::green).print("{}\n", total_matches);
        printer.setcolor(Color::white).print("Scan Completed in ");
        printer.setcolor(Color::cyan).print("{}s\n", elapsed.count());
    }
}	// End of namespace ultrascan

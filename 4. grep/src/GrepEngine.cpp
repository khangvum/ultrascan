/*! \file	    GrepEngine.cpp
    \brief	    GrepEngine class implementation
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
    GrepEngine::GrepEngine(const GrepArguments& arguments, ThreadPool& thread_pool)
        : arguments_{ arguments }, thread_pool_{ thread_pool } {}

    SearchSummary GrepEngine::run() {
        error_code error;
        filesystem::recursive_directory_iterator files{
            arguments_.folder,
            filesystem::directory_options::skip_permission_denied,
            error
        };

        // Stop if the folder cannot be enumerated
        if (error) {
            throw runtime_error("Unable to enumerate the search folder.");
        }

        bool has_scanned_directory{};
        ColorPrinter printer;
        while (files != filesystem::recursive_directory_iterator{}) {
            const auto& entry{ *files };

            // Check if the entry is a directory or a regular file
            const bool is_directory{
                entry.symlink_status(error).type() == filesystem::file_type::directory
            };

            // Skip directories and files that cannot be accessed
            if (error) {
                error.clear();
            }
            else if (is_directory) {
                if (arguments_.verbose) {
                    lock_guard lock{ output_mutex_ };
                    if (has_scanned_directory) {
                        printer.setcolor(Color::white).print("\n");
                    }
                    printer.setcolor(Color::cyan).print("Scanning: ");
                    printer.setcolor(Color::white).print("\"{}\"\n", entry.path().string());
                    has_scanned_directory = true;
                }
            }
            else if (entry.is_regular_file(error)) {
                if (has_search_extension(entry.path())) {
                    // Submit each file independently so workers can scan files concurrently
                    ++summary_.files_scanned;
                    thread_pool_.submit([this, file = entry.path()] {
                        search_file(file);
                        });
                }
            }

            error.clear();
            files.increment(error);
            if (error) {
                // Stop after an iterator error to avoid continuing from an unspecified state
                break;
            }
        }

        // Wait until every submitted file task has completed before returning results
        thread_pool_.wait();

        if (arguments_.verbose) {
            printer.setcolor(Color::white).print("\n");
        }

        return move(summary_);
    }

    bool GrepEngine::has_search_extension(const filesystem::path& file) const {
        const string extension{ file.extension().string() };
        return ranges::find(arguments_.extensions, extension) != end(arguments_.extensions);
    }

    void GrepEngine::search_file(const filesystem::path& file) {
        ColorPrinter printer;

        if (arguments_.verbose) {
            lock_guard lock{ output_mutex_ };
            printer.setcolor(Color::yellow).print("Grepping: ");
            printer.setcolor(Color::white).print("\"{}\"\n", file.string());
        }

        ifstream input{ file };
        if (!input) {
            return;
        }

        string line;
        vector<LineMatch> file_lines;
        size_t file_total{};
        size_t line_number{ 1 };
        // Read each line and count every regex match
        while (getline(input, line)) {
            size_t occurrence{};
            for (sregex_iterator match{ begin(line), end(line), arguments_.regex }, end;
                match != end;
                ++match) {
                if (match->length() == 0) {
                    continue;
                }
                ++occurrence;
            }
            if (occurrence > 0) {
                file_total += occurrence;
                file_lines.emplace_back(line_number, occurrence, line);
                if (arguments_.verbose) {
                    lock_guard lock{ output_mutex_ };
                    printer
                        .setcolor(Color::green).print("Matched {}: ", occurrence)
                        .setcolor(Color::white).print("\"{}\" ", file.string())
                        .setcolor(Color::white).print("[")
                        .setcolor(Color::yellow).print("{}", line_number)
                        .setcolor(Color::white).print("] {}\n", line);
                }
            }
            ++line_number;
        }

        if (!file_lines.empty()) {
            // Merge one completed file at a time to minimize contention on shared results
            lock_guard lock{ results_mutex_ };
            summary_.total_matches += file_total;
            summary_.longest_quoted_path_width = max(
                summary_.longest_quoted_path_width,
                file.string().size() + 2
            );
            summary_.files.emplace_back(file, move(file_lines));
        }
    }
}	// End of namespace ultrascan

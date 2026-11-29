/*! \file	    scan_directory.cpp
	\brief	    Directory scanning for the usage mode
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

module ultrascan.usage;

import ultrascan.arguments;
import ultrascan.threading;

import std;
using namespace std;

namespace ultrascan {
    void scan_directory(deque<Extension>& ext_deque, const UsageArguments& arguments) {
        // Create a map to store the extensions and their information
        map<string, ExtensionInfo> ext_map;

        // Create the regex pattern
        regex regex_pattern(arguments.regex_pattern());

        // Directory tasks aggregate locally, then merge once to avoid locking per file.
        mutex mtx;

        // The pool is declared after everything its tasks use, so it is destroyed (joined) first
        function<void(const filesystem::path&)> scan;
        const unique_ptr<ThreadPool> pool{ make_platform_thread_pool() };

        // Lambda function to scan through the directory
        scan = [&](const filesystem::path& dir) {
            map<string, ExtensionInfo> local_map;
            error_code iterator_error;
            filesystem::directory_iterator entries{
                dir, filesystem::directory_options::skip_permission_denied, iterator_error
            };

            while (!iterator_error && entries != filesystem::directory_iterator{}) {
                const auto& entry{ *entries };
                error_code entry_error;
                const bool directory{ entry.is_directory(entry_error) };
                if (!entry_error && directory && !arguments.suppress_recursive()) {
                    pool->submit([&scan, path = entry.path()] {
                        // A directory that fails is skipped without stopping the whole scan
                        try {
                            scan(path);
                        }
                        catch (const exception&) {}
                        });
                }
                else if (!entry_error && entry.is_regular_file(entry_error)) {
                    const string ext{ entry.path().extension().string() };
                    if (!arguments.regex() || regex_match(ext, regex_pattern)) {
                        error_code size_error;
                        const auto size{ entry.file_size(size_error) };
                        if (!size_error) {
                            auto& info{ local_map[ext] };
                            info.add_count(1);
                            info.add_size(static_cast<streamsize>(size));
                            if (arguments.verbose())
                                info.add_path(entry.path().string());
                        }
                    }
                }

                entries.increment(iterator_error);
            }

            if (!local_map.empty()) {
                lock_guard<mutex> lock(mtx);
                for (auto& [extension, info] : local_map) {
                    auto& total{ ext_map[extension] };
                    total.add_count(info.count());
                    total.add_size(info.size());
                    if (arguments.verbose()) {
                        for (const auto& path : info.paths())
                            total.add_path(path);
                    }
                }
            }
        };

        // Load the extensions into the map
        scan(arguments.dir_path());

        // Wait for all threads to finish
        pool->wait();

        // Load the deque from the map for sorting purposes
        for (const auto& ext : ext_map)
            ext_deque.emplace_back(ext.first, ext.second);
    }

    void sort_deque(deque<Extension>& ext_deque, const UsageArguments& arguments) {
        if (arguments.sort_by_size()) {
            sort(begin(ext_deque), end(ext_deque), [](const Extension& lhs, const Extension& rhs) {
                return lhs.info().size() < rhs.info().size();
                });
        }

        if (arguments.reverse())
            reverse(begin(ext_deque), end(ext_deque));
    }
}	// End of namespace ultrascan

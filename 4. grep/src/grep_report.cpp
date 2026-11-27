/*! \file	    grep_report.cpp
    \brief	    Grep mode report
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu
*/

module ultrascan.grep;

import ultrascan.arguments;
import ultrascan.threading;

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

    void print_grep_report(const vector<FileMatches>& files) {
        cout << "Grep Report:\n\n";

        for (const FileMatches& file_matches : files) {
            cout << "\"" << file_matches.file.string() << "\"\n";
            for (const LineMatch& line_match : file_matches.lines) {
                cout << "[" << line_match.line_number;
                if (line_match.match_count > 1) {
                    cout << ":" << line_match.match_count;
                }
                cout << "] " << line_match.line << "\n";
            }
            cout << "\n";
        }
    }

    void print_grep_summary(
        size_t files_with_matches,
        size_t total_matches,
        chrono::duration<double> elapsed
    ) {
        cout << "Files with matches = " << files_with_matches << "\n";
        cout << "Total number of matches = " << total_matches << "\n";
        cout << "Scan Completed in " << elapsed.count() << "s\n";
    }
}	// End of namespace ultrascan

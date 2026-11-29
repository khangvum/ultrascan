/*! \file	    help.cpp
    \brief	    Help messages
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu
*/

module ultrascan.arguments;

import std;
using namespace std;

namespace ultrascan {
    void print_help() {
        print("\tUsage: ultrascan <mode> [arguments]\n"
            "\tmodes:\n"
            "\t\tusage\tlist file usage grouped by extension\n"
            "\t\tgrep\tsearch files for a regular expression\n\n"
            "\tRun \"ultrascan usage -h\" or \"ultrascan grep\" for the mode's arguments\n\n");
    }

    void print_usage_help() {
        print("\tUsage: ultrascan usage [--help] [-hdrsvb(x regex)] [folder]\n"
            "\tswitches:\n"
            "\t\th\thelp\n"
            "\t\td\treverse the order of listing\n"
            "\t\tr\tsuppress recursion\n"
            "\t\ts\tsort by file sizes\n"
            "\t\tv\tverbose\n"
            "\t\tb\tbenchmark\n"
            "\t\tx\tfilter with a regular expression\n\n"
            "\tfolder\n"
            "\t\tstarting folder or current folder if not specified\n\n");
    }

    void print_grep_help() {
        print("\tUsage: ultrascan grep [--help] [-hv] <folder> <regex> [extensions]\n"
            "\tswitches:\n"
            "\t\t\th\thelp\n"
            "\t\t\tv\tverbose: show scanned directories, files, and matches\n\n"
            "\tfolder\n"
            "\t\t\tdirectory to search recursively\n"
            "\tregex\n"
            "\t\t\tregular expression to match against file contents\n"
            "\textensions\n"
            "\t\t\toptional dot-separated list, for example .cpp.hpp\n"
            "\t\t\tdefaults to .txt when omitted\n\n");
    }
}	// End of namespace ultrascan

/*! \file	    usage_report.cpp
	\brief	    Usage mode summary report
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
import ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
	void find_maxima(const deque<Extension>& ext_deque, streamsize& ext_width, streamsize& count_width, streamsize& size_width, size_t& total_counts, streamsize& total_sizes, size_t& largest_count) {
		for (const auto& ext : ext_deque) {
			if (ext.extension().size() > static_cast<size_t>(ext_width))
				ext_width = ext.extension().size();
			total_counts += static_cast<streamsize>(ext.info().count());
			total_sizes += ext.info().size();

			if (ext.info().count() > largest_count)
				largest_count = ext.info().count();
		}

		ext_width = max(ext_width, static_cast<streamsize>(string("Extension").size())) + 1;
		count_width = static_cast<streamsize>(format_number(total_counts).size() + 5);
		size_width = static_cast<streamsize>(max(format_number(total_sizes).size(), static_cast<size_t>(string("Size").size())) + 5);
	}

	void print_usage_summary(const deque<Extension>& ext_deque, const UsageArguments& arguments) {
		ColorPrinter printer;
		// Calculate the widths of the columns, the total counts & sizes
		// and fin the largest count
		streamsize ext_width{}, count_width{}, size_width{};
		size_t total_counts{};
		streamsize total_sizes{};

		size_t largest_count{};

		find_maxima(ext_deque, ext_width, count_width, size_width, total_counts, total_sizes, largest_count);
		string horizontal_line{ string(ext_width, dash) + cross + string(count_width, dash) + cross + string(size_width, dash) };
		horizontal_width = horizontal_line.size();

		// If there is a verbose request, print the file directories
		if (arguments.verbose() && !ext_deque.empty()) {
			print_verbose(ext_deque, largest_count);
		}

		// Print the header
		print_header("Summary");
		print(" {:>{}}{}{:>{}}{}{:>{}}\n", "Extension", ext_width, bar, "#", count_width, bar, "Size", size_width);
		print(" {}\n", horizontal_line);

		// Print the extensions' information
		for (const auto& ext : ext_deque) {
			printer.setcolor(Color::cyan).print(" {:>{}}", ext.extension(), ext_width);
			printer.setcolor(Color::white).print("{}", bar);
			printer.setcolor(Color::cyan).print("{:>{}}", format_number(ext.info().count()), count_width);
			printer.setcolor(Color::white).print("{}", bar);
			printer.setcolor(Color::cyan).print("{:>{}}", format_number(ext.info().size()), size_width);
            printer.setcolor(Color::white).print("\n");
        }

		// Print the total
		print(" {}\n", horizontal_line);
		printer.setcolor(Color::green).print(" {:>{}}", format_number(ext_deque.size()), ext_width);
		printer.setcolor(Color::white).print("{}", bar);
		printer.setcolor(Color::green).print("{:>{}}", format_number(total_counts), count_width);
		printer.setcolor(Color::white).print("{}", bar);
		printer.setcolor(Color::green).print("{:>{}}", format_number(total_sizes), size_width);
        printer.setcolor(Color::white).print("\n\n");
    }
}	// End of namespace ultrascan

/*! \file	    benchmark.cpp
	\brief	    Usage mode benchmark report
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

module ultrascan.usage;

import ultrascan.arguments;
import ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
	long long elapsed_time{};

	void print_time(const string& title, hour_clock::duration time) {
		ColorPrinter printer;
		auto nano_seconds{ chrono::duration_cast<chrono::nanoseconds>(time).count() };
		print(" {:>{}}: ", title, 12);
		printer.setcolor(Color::yellow).print("{:>{}}", format_number(nano_seconds), format_number(elapsed_time).size());
		printer.setcolor(Color::white).print(" ns -> ");
		printer.setcolor(Color::yellow).print("{:>{}}", format_number(nano_seconds / 1.0E9, 2), format_number(elapsed_time / 1.0E9, 2).size());
		printer.setcolor(Color::white).print(" s.\n");
	}

	void print_interval_times(hour_clock::time_point start, hour_clock::time_point after_scan, hour_clock::time_point after_sort, hour_clock::time_point stop) {
		print_header("Benchmark");

		elapsed_time = chrono::duration_cast<chrono::nanoseconds>(stop - start).count();
		print_time("Elapsed time", stop - start);
		print_time("Scan time", after_scan - start);
		print_time("Sort time", after_sort - after_scan);
		print_time("Report time", stop - after_sort);
	}
}	// End of namespace ultrascan

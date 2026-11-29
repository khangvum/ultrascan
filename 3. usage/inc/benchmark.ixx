/*! \file	    benchmark.ixx
	\brief	    Usage mode benchmark report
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

export module ultrascan.usage:benchmark;

import std;

export namespace ultrascan {
	using hour_clock = std::chrono::high_resolution_clock;

	extern long long elapsed_time;

	/*	\brief		Print the time
		\param		const std::string& title	- The title
					hour_clock::duration		- The time duration
	*/
	void print_time(const std::string& title, hour_clock::duration time);

	/*	\brief		Print the interval time
		\param		hour_clock::time_point	- The start time
					hour_clock::time_point	- The time after scanning
					hour_clock::time_point	- The time after sorting
					hour_clock::time_point	- The stop time
	 */
	void print_interval_times(hour_clock::time_point start, hour_clock::time_point after_scan, hour_clock::time_point after_sort, hour_clock::time_point stop);
}	// End of namespace ultrascan

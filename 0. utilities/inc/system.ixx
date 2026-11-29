/*! \file	    system.ixx
	\brief	    Console system utilities
	\author	    Manh Khang Vu
	\date	    2024-12-03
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

  ============================================================= */

export module ultrascan.utilities:system;

import std;

export namespace ultrascan {
	extern std::size_t horizontal_width;

	// === 1. Color functions ======================================
	/*	\brief		Save the current color of the console
	*/
	void save_color();

	/*	\brief		Set the color of the console
		\param		unsigned short - The attribute of the color (use ColorPrinter)
	*/
	void set_color(unsigned short attribute);

	/*	\brief		Restore the color of the console
	*/
	void restore_color();

	// === 2. Codepage functions ===================================
	/*	\brief		Switch to the codepage of the line drawing characters (Windows only)
	*/
	void set_codepage();

	/*	\brief		Restore the original codepage after executing the program
	*/
	void restore_codepage();
}	// End of namespace ultrascan

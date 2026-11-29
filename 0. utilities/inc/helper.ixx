/*! \file	    helper.ixx
    \brief	    Console output helpers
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

export module ultrascan.utilities:helper;

import std;

export namespace ultrascan {
    /*	\brief		Print the title of the program
    */
    void print_title(std::string_view mode = {});

    /*	\brief		Print the header of each section
        \param		const std::string& - Title
    */
    void print_header(const std::string& title);

    /*	\brief		Format a number
        \param		typename T	- The number to be formatted
                    int			- The precision (Optional)
        \return		std::string	- The formatted number
    */
    template <typename T>
    std::string format_number(T number, int precision = 0) {
        std::ostringstream os;
        (void)os.imbue(std::locale(""));

        if (precision == 0)
            os << number;
        else
            os << std::fixed << std::setprecision(precision) << number;

        return os.str();
    }
}	// End of namespace ultrascan

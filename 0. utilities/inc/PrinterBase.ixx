/*! \file	    PrinterBase.ixx
	\brief	    PrinterBase
	\author	    Manh Khang Vu
	\date	    2026-11-27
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

export module ultrascan.utilities:printer_base;

import std;

export namespace ultrascan {
	/*! \class	PrinterBase
		\brief	Adds chainable printing to a derived printer (CRTP)
	*/
	template <typename Derived>
	class PrinterBase {
	public:
		/*! \brief	Prints formatted text
			\return	The derived printer, so calls can be chained
		*/
		template <typename... Args>
		Derived& print(std::format_string<Args...> format, Args&&... args) {
			std::print(format, std::forward<Args>(args)...);
			return static_cast<Derived&>(*this);
		}

		/*! \brief	Prints a single value
			\return	The derived printer, so calls can be chained
		*/
		template <typename T>
			requires std::is_arithmetic_v<std::remove_cvref_t<T>>
		Derived& print(T value) {
			std::print("{}", value);
			return static_cast<Derived&>(*this);
		}
	};
}	// End of namespace ultrascan

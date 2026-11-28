/*! \file	    Extension.ixx
	\brief	    Extension class declaration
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

export module ultrascan.usage:extension;

import std;

import :extension_info;

export namespace ultrascan {
	class Extension {
		std::string extension_;
		ExtensionInfo info_;
	public:
		// Constructor
		Extension(const std::string& extension = "", const ExtensionInfo& info = {}) : extension_{ extension }, info_{ info } {}

		// Accessors
		inline std::string extension() const { return extension_; }
		inline ExtensionInfo info() const { return info_; }
	};
}	// End of namespace ultrascan

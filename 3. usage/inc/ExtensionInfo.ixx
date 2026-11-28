/*! \file	    ExtensionInfo.ixx
	\brief	    ExtensionInfo class declaration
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

export module ultrascan.usage:extension_info;

import std;

export namespace ultrascan {
	class ExtensionInfo {
		size_t count_;
		std::streamsize size_;
		std::vector<std::string> paths_;
	public:
		// Constructor
		ExtensionInfo(size_t count = 0, std::streamsize size = 0, std::vector<std::string> paths = {}) : count_(count), size_(size), paths_(paths) {}

		// Accessors
		constexpr inline size_t count() const { return count_; }
		constexpr inline std::streamsize size() const { return size_; }
		inline std::vector<std::string> paths() const { return paths_; }

		// Mutators
		constexpr inline void add_count(size_t count) { count_ += count; }
		constexpr inline void add_size(std::streamsize size) { size_ += size; }
		inline void add_path(const std::string& path) { paths_.emplace_back(path); }
	};
}	// End of namespace ultrascan

/*! \file	    Extension.ixx
	\brief	    Extension class declaration
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

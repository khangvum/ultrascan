/*! \file	    UsageArguments.ixx
	\brief	    UsageArguments class declaration
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:usage_arguments;

import std;

/*! \def ULTRASCAN_PROPERTY(type, name)
	\brief Declares a private member name_, along with a public accessor and mutator
*/
#define ULTRASCAN_PROPERTY(type, name) \
private: \
	type name##_{}; \
public: \
	constexpr inline type const& name() const { return name##_; } \
	constexpr inline void name(type value) { name##_ = std::move(value); }

export namespace ultrascan {
	/*! \class	    Arguments
		\brief	    Command line arguments of the usage mode
	*/
	class UsageArguments {
		ULTRASCAN_PROPERTY(bool, help)
		ULTRASCAN_PROPERTY(bool, reverse)
		ULTRASCAN_PROPERTY(bool, suppress_recursive)
		ULTRASCAN_PROPERTY(bool, sort_by_size)
		ULTRASCAN_PROPERTY(bool, verbose)
		ULTRASCAN_PROPERTY(bool, benchmark)
		ULTRASCAN_PROPERTY(bool, regex)
		ULTRASCAN_PROPERTY(std::string, regex_pattern)
		ULTRASCAN_PROPERTY(std::string, dir_path)
	public:
		// Constructor
		UsageArguments() : dir_path_{ std::filesystem::current_path().string() } {}
	};
}	// End of namespace ultrascan

// Keep the helper macro from leaking into other headers
#undef ULTRASCAN_PROPERTY

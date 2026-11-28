/*! \file	    GrepArguments.ixx
	\brief	    GrepArguments structure declaration
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:grep_arguments;

import std;

export namespace ultrascan {
	/*! \struct	    GrepArguments
		\brief	    Command line arguments of the grep mode
	*/
	struct GrepArguments {
		bool help{ false };
		bool verbose{ false };
		std::filesystem::path folder;
		std::regex regex;
		std::vector<std::string> extensions;
	};
}	// End of namespace ultrascan

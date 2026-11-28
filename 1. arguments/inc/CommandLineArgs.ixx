/*! \file	    CommandLineArgs.ixx
	\brief	    Command line container alias
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:command_line_args;

import std;

export namespace ultrascan {
	using CommandLineArgs = std::deque<std::string>;
}	// End of namespace ultrascan

/*! \file	    parse_mode.ixx
	\brief	    Mode selection
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:parse_mode;

import :command_line_args;
import :mode_arguments;

export namespace ultrascan {
	/*! \brief	Selects the mode from the first argument
		\param	args The full command line
		\return	The mode and its remaining arguments
		\throws	std::runtime_error if the mode is unknown
	*/
	ModeArguments parse_mode(const CommandLineArgs& args);
}	// End of namespace ultrascan

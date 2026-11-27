/*! \file	    parse_grep.ixx
	\brief	    Grep mode argument parser
	\author	    Manh Khang Vu
	\date	    2026-11-27
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:parse_grep;

import :command_line_args;
import :grep_arguments;

export namespace ultrascan {
	/*! \brief	Parses the grep mode arguments
		\param	args Program name, then [-v] folder regex [.ext]*
		\return	The parsed options
		\throws	std::runtime_error on a missing expression or folder
	*/
	GrepArguments parse_grep(const CommandLineArgs& args);
}	// End of namespace ultrascan

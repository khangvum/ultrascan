/*! \file	    parse_usage.ixx
	\brief	    Usage mode argument parser
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:parse_usage;

import :command_line_args;
import :usage_arguments;

export namespace ultrascan {
	/*! \brief	Parses the usage mode arguments, exiting on invalid input
		\param	args Program name followed by the usage mode arguments
		\return	The parsed options
	*/
	UsageArguments parse_usage(const CommandLineArgs& args);
}	// End of namespace ultrascan

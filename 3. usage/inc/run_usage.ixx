/*! \file	    run_usage.ixx
	\brief	    Usage mode entry point
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.usage:run_usage;

import ultrascan.arguments;

export namespace ultrascan {
	/*! \brief	Runs the usage mode
		\param	args Program name followed by the usage mode arguments
		\return	The exit status
	*/
	int run_usage(const CommandLineArgs& args);
}	// End of namespace ultrascan

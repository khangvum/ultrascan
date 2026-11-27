/*! \file	    run_grep.ixx
	\brief	    Grep mode entry point
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.grep:run_grep;

import ultrascan.arguments;

export namespace ultrascan {
	/*! \brief	Runs the grep mode
		\param	args Program name followed by the grep mode arguments
		\return	The exit status
	*/
	int run_grep(const CommandLineArgs& args);
}	// End of namespace ultrascan

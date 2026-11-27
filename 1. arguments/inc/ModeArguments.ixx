/*! \file	    ModeArguments.ixx
	\brief	    ModeArguments structure declaration
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:mode_arguments;

import :command_line_args;

export namespace ultrascan {
	/*! \brief	The operating modes of the application 
	*/
	enum class Mode { help, usage, grep };

	/*! \struct	ModeArguments
		\brief	The selected mode and the command line that belongs to it
	*/
	struct ModeArguments {
		Mode mode{ Mode::help };
		CommandLineArgs args;	// Program name followed by the mode's own arguments
	};
}	// End of namespace ultrascan

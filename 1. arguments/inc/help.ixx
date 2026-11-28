/*! \file	    help.ixx
	\brief	    Help messages
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.arguments:help;

export namespace ultrascan {
	/*! \brief	Prints the list of modes 
	*/
	void print_help();

	/*! \brief	Prints the usage mode help 
	*/
	void print_usage_help();

	/*! \brief	Prints the grep mode help 
	*/
	void print_grep_help();
}	// End of namespace ultrascan

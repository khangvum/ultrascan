/*! \file	    ConsoleApp.ixx
	\brief	    ultrascan.app module: console singleton application base class
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

export module ultrascan.app;

import ultrascan.arguments;

export namespace ultrascan {
	/*! \class	    ConsoleApp
		\brief	    Base class for console singleton applications
	*/
	class ConsoleApp {
		static ConsoleApp* this_app_;

		CommandLineArgs args_;
	protected:
		// Constructor
		ConsoleApp();

		// Accessors
		inline const CommandLineArgs& args() const { return args_; }

		// Methods
		/*! \brief  Executes the application
			\return An integer representing the exit status of the application
		*/
		virtual int execute() = 0;

		/*!	\brief	Parses the command line arguments
		*/
		virtual void parse_arguments() = 0;
	public:
		/*! \brief	Passes the command line to the application and executes it
			\return	The exit status of the application
		*/
		static int run(int argc, char* argv[]);
	};
}	// End of namespace ultrascan

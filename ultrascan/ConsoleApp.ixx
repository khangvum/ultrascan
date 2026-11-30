/*! \file	    ConsoleApp.ixx
	\brief	    ultrascan.app module: console singleton application base class
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu

  =============================================================
  Revision History
  -------------------------------------------------------------
  
  Version 2026.11.29
      Convert to C++23 modules
      Integrate grep and file usage

  Version 2026.10.23
	  Update to C++23
	  Improve ThreadPool synchronization

  Version 2026.10.22
	  Add singleton pattern to application

  Version 2024.12.03
	  Directory hierarchy cleanup
	  Separated system, constants, and helper utilities

  Version 2024.11.05
	  Classes cleanup

  Version 2024.06.18
	  Add ThreadPool

  Version 2024.04.19
	  Alpha release

  =============================================================

  Copyright Manh Khang Vu

  =============================================================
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

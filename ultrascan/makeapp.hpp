#pragma once
/*! \file	    makeapp.hpp
	\brief	    MAKEAPP macro (modules cannot export macros)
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

/*! \def	    MAKEAPP(name)
	\brief	    Macro to define a console application class
	\param	    name - The name of the application class
*/
#define MAKEAPP(name)							\
class name : public ConsoleApp				\
{											\
	ModeArguments arguments_;				\
	int execute() override;					\
	void parse_arguments() override;		\
} name##_g;									\
int name::execute()

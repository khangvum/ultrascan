#pragma once
/*! \file	    makeapp.hpp
	\brief	    MAKEAPP macro (modules cannot export macros)
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

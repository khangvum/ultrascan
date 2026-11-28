/*! \file	    CriticalSection.cpp
	\brief	    Win32 critical section wrapper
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

module;

#ifdef _WIN32
#include <Windows.h>
#endif

module ultrascan.threading;

import std;
using namespace std;

#ifdef _WIN32
namespace ultrascan {
	CriticalSection::CriticalSection() {
		// Initialize the native lock before it is used by the thread pool
		InitializeCriticalSection(&critical_section_);
	}

	CriticalSection::~CriticalSection() {
		// Release the native lock after all users have stopped
		DeleteCriticalSection(&critical_section_);
	}

	void CriticalSection::lock() {
		EnterCriticalSection(&critical_section_);
	}

	void CriticalSection::unlock() {
		LeaveCriticalSection(&critical_section_);
	}

	CRITICAL_SECTION* CriticalSection::native_handle() {
		return &critical_section_;
	}
}	// End of namespace ultrascan
#endif

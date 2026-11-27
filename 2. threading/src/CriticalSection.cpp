/*! \file	    CriticalSection.cpp
	\brief	    Win32 critical section wrapper
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

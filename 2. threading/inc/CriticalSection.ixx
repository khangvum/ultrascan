/*! \file	    CriticalSection.ixx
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
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

export module ultrascan.threading:critical_section;

#ifdef _WIN32
export namespace ultrascan {
	/*! \class CriticalSection
		\brief RAII wrapper around a native Win32 critical section
	*/
	class CriticalSection {
		CRITICAL_SECTION critical_section_{};
	public:
		/*! \brief Initializes the critical section
		*/
		CriticalSection();

		/*! \brief Releases the critical section
		*/
		~CriticalSection();

		CriticalSection(const CriticalSection&) = delete;
		CriticalSection& operator=(const CriticalSection&) = delete;

		/*! \brief Enters the critical section
		*/
		void lock();

		/*! \brief Leaves the critical section
		*/
		void unlock();

		/*! \brief Returns the native critical-section handle
			\return Pointer to the wrapped Win32 critical section
		*/
		CRITICAL_SECTION* native_handle();
	};
}	// End of namespace ultrascan
#endif

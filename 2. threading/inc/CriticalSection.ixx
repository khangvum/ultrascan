/*! \file	    CriticalSection.ixx
	\brief	    Win32 critical section wrapper
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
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

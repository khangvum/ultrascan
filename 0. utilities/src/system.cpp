/*! \file	    system.cpp
    \brief	    Console system utilities
    \author	    Manh Khang Vu
    \date	    2024-12-03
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

  ============================================================= */

module;

#if defined(_WIN32)
#include <Windows.h>
#else
#include <unistd.h>
#endif

module ultrascan.utilities;

import std;
using namespace std;

namespace ultrascan {
    size_t horizontal_width{};

#if defined(_WIN32)
    namespace {
        CONSOLE_SCREEN_BUFFER_INFO csbi{};
        const UINT codepage{ GetConsoleOutputCP() };
    }

    // === 1. Color functions ======================================
    void save_color() { GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi); }

    void set_color(unsigned short attribute) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attribute); }

    void restore_color() { set_color(csbi.wAttributes); }

    // === 2. Codepage functions ===================================
    void set_codepage() { SetConsoleOutputCP(850); }

    void restore_codepage() { SetConsoleOutputCP(codepage); }
#else
    namespace {
        // Skip escape sequences when output is redirected to a file or pipe
        bool is_terminal() { return isatty(STDOUT_FILENO) != 0; }

        // Win32 orders the color bits blue-green-red, ANSI orders them red-green-blue
        int ansi_index(int bits) { return ((bits & 4) ? 1 : 0) | (bits & 2) | ((bits & 1) ? 4 : 0); }
    }

    // === 1. Color functions ======================================
    void save_color() {}

    void set_color(unsigned short attribute) {
        if (!is_terminal()) {
            return;
        }

        const int foreground{ ((attribute & 0x08) ? 90 : 30) + ansi_index(attribute & 0x07) };
        print("\x1b[0;{}", foreground);
        if (attribute & 0xF0) {
            print(";{}", ((attribute & 0x80) ? 100 : 40) + ansi_index((attribute >> 4) & 0x07));
        }
        print("m");
    }

    void restore_color() {
        if (is_terminal()) {
            print("\x1b[0m");
        }
    }

    // === 2. Codepage functions ===================================
    void set_codepage() {}

    void restore_codepage() {}
#endif
}	// End of namespace ultrascan

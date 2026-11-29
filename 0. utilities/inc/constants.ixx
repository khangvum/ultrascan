/*! \file	    constants.ixx
	\brief	    Useful constants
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

//#if defined(_WIN32)
//#include <Windows.h>
//#endif
//
//namespace ultrascan {
//	// === 1. Color constants ======================================
//	//constexpr WORD GREY{ FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED };
//	constexpr WORD WHITE{ FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY }; // FOREGROUND_INTENSITY | GREY
//	constexpr WORD YELLOW{ FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY };
//	constexpr WORD CYAN{ FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY };
//	constexpr WORD GREEN{ FOREGROUND_GREEN | FOREGROUND_INTENSITY };
//	constexpr WORD RED{ FOREGROUND_RED | FOREGROUND_INTENSITY };
//	constexpr WORD INVERSE_WHITE{ BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY };
//	constexpr WORD INVERSE_GREY{ BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED };
//	constexpr WORD INVERSE_RED{ BACKGROUND_RED | BACKGROUND_INTENSITY };
//
//	// === 2. Character constants in the codepage 850 ==============
//	constexpr char copyright{ '\xB8' };
//	constexpr char dash{ '\xC4' };
//	constexpr char cross{ '\xC5' };
//	constexpr char bar{ '\xB3' };
//	constexpr char downward_T{ '\xC2' };
//}	// End of namespace ultrascan

export module ultrascan.utilities:constants;

export namespace ultrascan {
    // === 1. Color constants ======================================
    /*  \brief      Color constants enumeration
    */
    enum class Color {
        black = 0b0000,
        dark_blue = 0b0001,
        dark_green = 0b0010,
        dark_aqua = 0b0011,
        dark_cyan = 0b0011,
        dark_red = 0b0100,
        dark_magenta = 0b0101,
        dark_yellow = 0b0110,
        dark_white = 0b0111,
        gray = 0b1000,
        blue = 0b1001,
        green = 0b1010,
        aqua = 0b1011,
        cyan = 0b1011,
        red = 0b1100,
        magenta = 0b1101,
        yellow = 0b1110,
        white = 0b1111,
    };

    // === 2. Character constants ==================================
#if defined(_WIN32)
    // Codepage 850
    constexpr const char* copyright{ "\xB8" };
    constexpr char dash{ '\xC4' };
    constexpr char cross{ '\xC5' };
    constexpr char bar{ '\xB3' };
    constexpr char downward_T{ '\xC2' };
#else
    constexpr const char* copyright{ "(c)" };
    constexpr char dash{ '-' };
    constexpr char cross{ '+' };
    constexpr char bar{ '|' };
    constexpr char downward_T{ '+' };
#endif
}	// End of namespace ultrascan

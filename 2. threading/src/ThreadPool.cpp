/*! \file	    ThreadPool.cpp
    \brief	    ThreadPool interface and factories (grep mode)
    \author	    Manh Khang Vu
    \date	    2026-11-26
    \copyright	Manh Khang Vu
*/

module ultrascan.threading;

import std;
using namespace std;

namespace ultrascan {
    std::unique_ptr<ThreadPool> make_platform_thread_pool() {
#ifdef _WIN32
        return make_win32_thread_pool();
#else
        return make_cpp20_thread_pool();
#endif
    }
}	// End of namespace ultrascan

/*! \file	    main.cpp
	\brief	    Program entry point
	\author	    Manh Khang Vu
	\date	    2026-11-26
	\copyright	Manh Khang Vu
*/

#if defined(_DEBUG) && defined(_WIN32)
#include <crtdbg.h>
#endif

#include <cstdio>
#include <cstdlib>

import ultrascan.app;

import std;
using namespace std;

int main(int argc, char* argv[]) try {
	// Install CRT memory system
#if defined(_DEBUG) && defined(_WIN32)
	int dbgFlags{ _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG) };
	dbgFlags |= _CRTDBG_CHECK_ALWAYS_DF;
	dbgFlags |= _CRTDBG_DELAY_FREE_MEM_DF;
	dbgFlags |= _CRTDBG_LEAK_CHECK_DF;
	_CrtSetDbgFlag(dbgFlags);
	_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);
#endif

	set_terminate([]() {
		print(stderr, "Unknown exception: terminating\n");
		exit(EXIT_FAILURE);
		});

	return ultrascan::ConsoleApp::run(argc, argv);
}
catch (char const* msg) {
	print(stderr, "Error (main) caught exception string: {}\n", msg);
	return EXIT_FAILURE;
}
catch (const logic_error& e) {
	print(stderr, "Error (main) caught logic_error: {}\n", e.what());
	return EXIT_FAILURE;
}
catch (const runtime_error& e) {
	print(stderr, "Error: {}\n", e.what());
	return EXIT_FAILURE;
}
catch (const exception& e) {
	print(stderr, "Error (main) caught exception: {}\n", e.what());
	return EXIT_FAILURE;
}
catch (...) {
	print(stderr, "Unknown exception: terminating\n");
	return EXIT_FAILURE;
}

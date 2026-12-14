// Function: je_crt_006b3492
// Address:  0x006b3492 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:25:55.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b3492
/*
 * Notes:
 * CrtCleanExit implements the MSVC 7.1 static C runtime _cexit() entry point (from crt0dat.c), called by the PE CRT startup stub (WinMainCRTStartup) during normal process teardown when CRT cleanup should run without immediately terminating the OS process.
 * 
 * Parameters:
 * - None (__cdecl, 0 parameters, void return).
 * 
 * Callee:
 * - CrtDoExit (CRT internal doexit(int code, int quick, int retcaller), __cdecl, 3 stack parameters):
 *   - nExitCode = 0: Exit status code passed to termination routines.
 *   - bQuickExit = 0: Full termination mode — runs registered atexit() handlers, C++ static destructors, and pre-terminator/terminator tables, and flushes stdio buffers.
 *   - bReturnToCaller = 1: Instructs doexit() to return to the caller rather than calling ExitProcess().
 * 
 * Algorithm & side effects:
 * Delegates directly to CrtDoExit(0, 0, 1). All side effects (running atexit callbacks, flushing streams, executing CRT terminators, and releasing CRT locks) occur inside CrtDoExit.
 * 
 * Compiler codegen notes:
 * With /O2 /Oy under MSVC 7.1, the wrapper emits three compact 2-byte `push imm8` instructions (1, 0, 0), a direct __cdecl call, `add esp, 0xC`, and `ret` with no frame pointer or callee-saved register saves (6 instructions, 15 bytes).
 */

#include "je_common.h"

extern "C" void __cdecl CrtDoExit(int32_t nExitCode, int32_t bQuickExit, int32_t bReturnToCaller);

void __cdecl CrtCleanExit() {
    CrtDoExit(0, 0, 1);
}

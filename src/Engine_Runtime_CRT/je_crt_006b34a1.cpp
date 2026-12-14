// Function: je_crt_006b34a1
// Address:  0x006b34a1 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:25:43.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b34a1
/*
 * Notes:
 * Function Role & Subsystem:
 * CrtQuickCleanupExit (MSVC 7.1 static CRT `_c_exit` in Engine_Runtime_CRT.cpp) performs quick C runtime termination cleanup without terminating the host process, returning control to the caller.
 * 
 * Calling Convention & Layout:
 * Standard `__cdecl` free function taking zero parameters, returning `void`, and allocating no local stack frame.
 * 
 * Algorithm, Side Effects & Invariants:
 * Invokes the internal CRT shutdown dispatcher `CrtDoExit(0, 1, 1)` (`doexit(int code, int quick, int retcaller)`) with:
 * - `nExitCode = 0`: exit status code (unused when returning to caller).
 * - `bQuick = 1`: skips registered `atexit`/`_onexit` user handlers and C++ static destructors, running only quick CRT pre-terminator hooks.
 * - `bReturnToCaller = 1`: returns to the caller instead of calling Win32 `ExitProcess`.
 * Used during CRT startup/error paths or DLL/runtime teardown when quick cleanup is required before returning.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pushes the three right-to-left integer immediates (`push 0x1; push 0x1; push 0x0`), calls `CrtDoExit`, cleans the 12-byte `__cdecl` argument frame (`add esp, 0xC`), and returns via `ret`. Because the callee takes more stack arguments than the caller, sibling tail-call optimization is not applied.
 */

extern "C" void __cdecl CrtDoExit(int nExitCode, int bQuick, int bReturnToCaller);

extern "C" void __cdecl CrtQuickCleanupExit(void) {
    CrtDoExit(0, 1, 1);
}

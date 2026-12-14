// Function: je_crt_00409de0
// Address:  0x00409de0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:23.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00409de0
/*
 * Notes:
 * SetAppShutdownMode (11 bytes) is a __cdecl application-lifecycle helper in Jade Empire that transitions the global engine run-mode state variable to value `2`.
 * 
 * Globals and state:
 * - `g_nAppRunMode` (`int`, global data symbol): tracks the top-level main-loop execution state (for example, active vs. transitioning/exiting).
 * 
 * Algorithm and side effects:
 * - Unconditionally assigns `g_nAppRunMode = 2` (`mov DWORD PTR ds:<addr>, 0x2`) and returns immediately (`ret`). No parameters are read and no registers are clobbered.
 * 
 * Edge cases and codegen details:
 * - Compiled by MSVC 7.1 `/O2` as a two-instruction leaf `__cdecl` routine: a 10-byte absolute memory-immediate `mov` followed by a 1-byte `ret`. Safe to invoke from any main-thread event handler or shutdown callback.
 */

extern int g_nAppRunMode;

void __cdecl SetAppShutdownMode() {
    g_nAppRunMode = 2;
}

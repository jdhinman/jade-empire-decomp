// Function: je_crt_006dff90
// Address:  0x006dff90 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:37.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dff90
/*
 * Notes:
 * InitCameraMidDistance (0x006dff90, 11 B) is a CRT dynamic initializer stub that assigns the default float constant `12.6f` (`0x4149999a`) to a global engine tuning parameter at startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table alongside 0x006dff60 (`0x0079e178`) and 0x006dff80 (`0x0079e180`), initializing the middle float parameter at VA 0x0079e17c before `WinMain`.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `float g_fCameraMidDistance` at VA 0x0079e17c (`0x4149999a` = `12.6f`).
 * 
 * Algorithm & Side Effects:
 * 1. Writes the IEEE-754 single-precision bit pattern `0x4149999a` (`12.6f`) directly into `[0x0079e17c]`.
 * 2. Returns immediately to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` materializes the constant float store as a single 10-byte `mov DWORD PTR ds:[addr], 0x4149999a` followed by `ret`.
 */

float g_fCameraMidDistance;

void InitCameraMidDistance() {
    g_fCameraMidDistance = 12.6f;
}

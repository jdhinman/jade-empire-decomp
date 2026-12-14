// Function: je_crt_006dff80
// Address:  0x006dff80 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:36.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dff80
/*
 * Notes:
 * InitCameraMaxDistance (0x006dff80, 11 B) is a CRT dynamic initializer stub that assigns the default float value `24.0f` (`0x41c00000`) to a global engine tuning parameter at startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table alongside 0x006dff60 (`+0x79e178`) and 0x006dff90 (`+0x79e17c`), initializing the third adjacent float parameter at VA 0x0079e180 before `WinMain`.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `float g_fCameraMaxDistance` at VA 0x0079e180 (`0x41c00000` = `24.0f`).
 * 
 * Algorithm & Side Effects:
 * 1. Writes the IEEE-754 float bit pattern `0x41c00000` (`24.0f`) directly to `[0x0079e180]`.
 * 2. Returns immediately to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits `mov DWORD PTR ds:[addr], 0x41c00000; ret` (11 bytes total) without touching the x87 stack.
 */

float g_fCameraMaxDistance;

void InitCameraMaxDistance() {
    g_fCameraMaxDistance = 24.0f;
}

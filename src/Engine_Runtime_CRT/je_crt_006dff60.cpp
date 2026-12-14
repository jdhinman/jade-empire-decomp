// Function: je_crt_006dff60
// Address:  0x006dff60 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:35.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dff60
/*
 * Notes:
 * InitCameraMinDistance (0x006dff60, 11 B) is a CRT dynamic initializer stub that assigns the default float value `24.0f` (`0x41c00000`) to a global engine tuning parameter at startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table alongside its sibling globals at 0x006dff70–0x006dff90 and executed by `_initterm` prior to `WinMain`.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `float g_fCameraMinDistance` at VA 0x0079e178 (`0x41c00000` = `24.0f`).
 * 
 * Algorithm & Side Effects:
 * 1. Stores the IEEE-754 single-precision bit pattern `0x41c00000` (`24.0f`) directly into `[0x0079e178]`.
 * 2. Returns immediately to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` materializes constant float stores as a single 10-byte `mov DWORD PTR ds:[addr], 0x41c00000` followed by `ret`, avoiding x87 FPU traffic entirely.
 */

float g_fCameraMinDistance;

void InitCameraMinDistance() {
    g_fCameraMinDistance = 24.0f;
}

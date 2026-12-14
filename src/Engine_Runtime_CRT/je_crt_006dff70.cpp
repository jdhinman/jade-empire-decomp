// Function: je_crt_006dff70
// Address:  0x006dff70 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:36.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dff70
/*
 * Notes:
 * InitRenderDebugMode (0x006dff70, 11 B) is a CRT dynamic initializer stub that zero-initializes a global 32-bit engine state/tuning variable at process startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table alongside its sibling globals at 0x006dff60–0x006dff90 and invoked by `_initterm` before `WinMain`.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `g_nRenderDebugMode` at VA 0x0079e23c (`0x00000000`).
 * 
 * Algorithm & Side Effects:
 * 1. Stores immediate `0` directly into `[0x0079e23c]`.
 * 2. Returns immediately to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a single 10-byte `mov DWORD PTR ds:[addr], 0x0` instruction followed by `ret`, with no stack frame or register modifications.
 */

int g_nRenderDebugMode;

void InitRenderDebugMode() {
    g_nRenderDebugMode = 0;
}

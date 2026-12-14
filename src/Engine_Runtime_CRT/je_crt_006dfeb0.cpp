// Function: je_crt_006dfeb0
// Address:  0x006dfeb0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:40.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfeb0
/*
 * Notes:
 * InitHalfScreenHeight (0x006dfeb0, 13 B) is a CRT dynamic initializer stub that computes half of the default screen height (480 >> 1 = 240) at process startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table as the direct twin of 0x006dfea0 and executed by `_initterm` before `WinMain`. Derives the initial vertical screen center coordinate from the default viewport height global (`0x1e0` = 480).
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Reads global `int g_nDefaultScreenHeight` at VA 0x0075b3b4 (initialized to `0x1e0` = 480).
 * - Writes global `int g_nHalfScreenHeight` at VA 0x0079bdd0.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_nDefaultScreenHeight` into `eax`.
 * 2. Performs a signed arithmetic right shift by 1 (`sar eax, 1`).
 * 3. Stores the result into `g_nHalfScreenHeight` and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits `mov eax, [addr]; sar eax, 1; mov [addr], eax; ret` (4 instructions, 13 bytes), identical in codegen to 0x006dfea0.
 */

extern int g_nDefaultScreenHeight;
int g_nHalfScreenHeight;

void InitHalfScreenHeight() {
    g_nHalfScreenHeight = g_nDefaultScreenHeight >> 1;
}

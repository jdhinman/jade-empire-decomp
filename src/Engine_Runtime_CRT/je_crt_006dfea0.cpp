// Function: je_crt_006dfea0
// Address:  0x006dfea0 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:39.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfea0
/*
 * Notes:
 * InitHalfScreenWidth (0x006dfea0, 13 B) is a CRT dynamic initializer stub that computes half of the default screen width (640 >> 1 = 320) at process startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table alongside its height twin at 0x006dfeb0 and executed by `_initterm` before `WinMain`. Derives the initial horizontal screen center coordinate from the default viewport width global (`0x280` = 640).
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Reads global `int g_nDefaultScreenWidth` at VA 0x0075b3b0 (initialized to `0x280` = 640).
 * - Writes global `int g_nHalfScreenWidth` at VA 0x0079bdd4.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_nDefaultScreenWidth` into `eax`.
 * 2. Performs a signed arithmetic right shift by 1 (`sar eax, 1`).
 * 3. Stores the result into `g_nHalfScreenWidth` and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits `mov eax, [addr]; sar eax, 1; mov [addr], eax; ret` (4 instructions, 13 bytes) for `>> 1` on a signed 32-bit global without emitting division sign-correction (`cdq; sub eax, edx`).
 */

extern int g_nDefaultScreenWidth;
int g_nHalfScreenWidth;

void InitHalfScreenWidth() {
    g_nHalfScreenWidth = g_nDefaultScreenWidth >> 1;
}

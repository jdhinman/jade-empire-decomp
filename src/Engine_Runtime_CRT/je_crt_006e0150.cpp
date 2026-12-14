// Function: je_crt_006e0150
// Address:  0x006e0150 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:11:38.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0150
/*
 * Notes:
 * InitRenderStateSingleton (0x006e0150, 11 B) is a CRT dynamic initializer stub that populates a global renderer singleton pointer from a factory/getter call at startup.
 * 
 * Subsystem & Role:
 * Registered in the `.CRT$XCU` static initializer table and invoked by `_initterm` prior to `WinMain`. Calls the zero-argument helper at 0x0062f7e0 and stores the returned 32-bit pointer into the global at VA 0x007ee0e4.
 * 
 * Parameters & Key Offsets:
 * - Takes no parameters (`void ()`).
 * - Writes global `g_pRenderStateSingleton` at VA 0x007ee0e4.
 * 
 * Algorithm & Side Effects:
 * 1. Invokes 0x0062f7e0 (`GetRenderStateSingleton`).
 * 2. Stores `eax` directly into `[0x007ee0e4]`.
 * 3. Returns to `_initterm`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a 3-instruction dynamic initializer (`call`, `mov [addr], eax`, `ret`) with zero stack frame overhead and no `atexit` registration.
 */

extern "C" void* GetRenderStateSingleton();
void* g_pRenderStateSingleton;

void InitRenderStateSingleton() {
    g_pRenderStateSingleton = GetRenderStateSingleton();
}

// Function: je_res_005f5800
// Address:  0x005f5800 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:27.856Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5800
/*
 * Notes:
 * Subsystem & Role:
 * Renderer/scripting global statistics reset helper ResetRenderDebugStats in Resource_Scripting.cpp. Clears five global 32-bit state/counter variables (at 0x0076EC64, 0x0079E280, 0x0079E284, 0x0079E288, and 0x0079E27C) to zero in a single pass.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return.
 * - Global counters cleared: g_nRenderDebugFlag (0x0076EC64) and four contiguous renderer counters around 0x0079E27C..0x0079E288.
 * 
 * Algorithm & Side Effects:
 * 1. Zeroes EAX once via xor eax, eax.
 * 2. Stores 0 into all five global dwords and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 shares the single xor eax, eax across all five global mov stores, matching all 7 instructions identically.
 */

extern uint32_t g_nRenderDebugFlag;
extern uint32_t g_nRenderStatCounterA;
extern uint32_t g_nRenderStatCounterB;
extern uint32_t g_nRenderStatCounterC;
extern uint32_t g_nRenderStatCounterD;

void __cdecl ResetRenderDebugStats() {
    g_nRenderDebugFlag = 0;
    g_nRenderStatCounterA = 0;
    g_nRenderStatCounterB = 0;
    g_nRenderStatCounterC = 0;
    g_nRenderStatCounterD = 0;
}

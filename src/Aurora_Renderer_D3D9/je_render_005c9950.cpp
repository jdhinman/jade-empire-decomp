// Function: je_render_005c9950
// Address:  0x005c9950 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:35.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9950
/*
 * Notes:
 * Global renderer state helper `MarkRendererStateDirty` (VA `0x005c9950`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Takes no arguments (`void __cdecl MarkRendererStateDirty(void)`), returns `void`, and uses no stack frame or callee-saved registers.
 * 
 * Algorithm and side effects:
 * 1. Reads the global dirty-state byte flag `g_bRendererStateDirty` (`0x0076f870`).
 * 2. If `g_bRendererStateDirty == 0`, loads `1` into `al`, sets `g_bRendererFeatureEnabled` (`0x0075d3b8`) to `1`, sets `g_bRendererStateDirty` to `1`, and returns.
 * 3. Otherwise (already non-zero), writes `1` directly to `g_bRendererStateDirty` and returns without touching `g_bRendererFeatureEnabled`.
 * 
 * Edge cases and codegen notes:
 * - Effectively latches `g_bRendererFeatureEnabled = 1` on the first transition of `g_bRendererStateDirty` from `0` to `1` while keeping subsequent calls idempotent on the dirty flag.
 * - MSVC 7.1 `/O2 /Oy` tail-duplicates the final store `g_bRendererStateDirty = 1` into both branches (`mov al, 1; mov [flag1], al; mov [flag2], al; ret` vs `mov BYTE PTR [flag2], 1; ret`), matching 8/8 instructions exactly with `stack_delta == 0`.
 */

#include "je_common.h"

extern uint8_t g_bRendererStateDirty;
extern uint8_t g_bRendererFeatureEnabled;

void __cdecl MarkRendererStateDirty() {
    if (!g_bRendererStateDirty) {
        g_bRendererFeatureEnabled = 1;
    }
    g_bRendererStateDirty = 1;
}

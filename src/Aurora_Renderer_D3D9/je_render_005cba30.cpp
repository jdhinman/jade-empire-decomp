// Function: je_render_005cba30
// Address:  0x005cba30 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:37.134Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cba30
/*
 * Notes:
 * Global renderer slot lookup predicate `IsRenderSlotAllocated` (VA `0x005cba30`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__cdecl` (`[esp+0x4]` = `int nSlotIndex`), returning `bool` (`al` = `1` if allocated, `0` otherwise) with zero stack frame and no callee-saved registers.
 * 
 * Algorithm and side effects:
 * 1. Loads `nSlotIndex` into `eax` and performs a signed comparison against `g_nRenderSlotCount` (`0x0076fae8`).
 * 2. If `nSlotIndex >= g_nRenderSlotCount`, jumps directly to the `false` path (`xor al, al; ret`).
 * 3. Otherwise, loads the global slot pointer array `g_ppRenderSlotTable` (`0x0076fae4`) into `ecx` and checks whether `g_ppRenderSlotTable[nSlotIndex]` is non-null.
 * 4. Returns `1` (`mov al, 1; ret`) when non-null, or `0` (`xor al, al; ret`) when null.
 * 
 * Edge cases and codegen notes:
 * - Performs only an upper-bound signed check (`nSlotIndex < g_nRenderSlotCount`); callers must ensure `nSlotIndex >= 0`.
 * - Pure read-only predicate with no side effects; compiles cleanly under MSVC 7.1 `/O2 /Oy` with 10/10 exact instruction parity and `stack_delta == 0`.
 */

#include "je_common.h"

extern void** g_ppRenderSlotTable;
extern int g_nRenderSlotCount;

bool __cdecl IsRenderSlotAllocated(int nSlotIndex) {
    if (nSlotIndex < g_nRenderSlotCount && g_ppRenderSlotTable[nSlotIndex] != 0) {
        return true;
    }
    return false;
}

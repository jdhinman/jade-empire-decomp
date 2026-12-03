// Function: je_render_0059cf40
// Address:  0x0059cf40 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:07.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cf40
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl global counter decrement helper (VA 0x0059CF40, 8 bytes, 2 instructions, 0 stack arguments). Decrements a 32-bit global integer (g_nRefCount at ds:<addr>) by 1 (--g_nRefCount) and returns immediately. No struct offsets or local stack variables are used (stack_delta: 0), and there are no callees or intra-function branches. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope with /G7 Pentium 4 tuning fallback), --g_nRefCount lowers to `sub DWORD PTR ds:<addr>, 0x1` followed by `ret` rather than `dec`, avoiding partial-flags stalls. Edge cases: performs an unchecked, non-atomic 32-bit decrement with no zero-clamp, underflow guard, or destructor callback.
 */

#include "je_common.h"

extern int32_t g_nRefCount;

void __cdecl sub_0059cf40() {
    --g_nRefCount;
}

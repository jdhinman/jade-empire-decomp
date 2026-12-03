// Function: je_render_005996d0
// Address:  0x005996d0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:27.009Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005996d0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper function (VA 0x005996D0, 8 bytes, called by je_render_005d5250) that increments a global 32-bit renderer counter (`g_nRenderCounter`) by 1 and returns with no stack arguments or return value. No struct offsets are accessed because the counter resides in static/global data (`ds:<addr>`). ABI/codegen rationale: under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc`), a `void __cdecl` pre-increment (`++g_nRenderCounter;` or `+= 1`) on a non-volatile 32-bit global lowers directly to a single memory-operand `add DWORD PTR ds:<addr>, 0x1` followed by `ret`, whereas returning the incremented value or marking the global `volatile` forces a 3-instruction `mov eax, ds:<addr> / inc eax / mov ds:<addr>, eax` sequence. Edge cases: the increment is not thread-safe (no `lock` prefix) and wraps silently modulo 2^32 on overflow.
 */

#include "je_common.h"

extern int32_t g_nRenderCounter;

void __cdecl sub_005996d0() {
    ++g_nRenderCounter;
}

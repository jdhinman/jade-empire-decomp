// Function: je_render_00627860
// Address:  0x00627860 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:12:22.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627860
/*
 * Notes:
 * Purpose: per-call accumulator update on a renderer object in Aurora_Renderer_D3D9.cpp. Takes a renderer object (esi) plus two ints (a=edi delta, b=unused/forwarded). Calls the heavier je_render_00628490 with the same three args for side effects, then checks the object's flag at +0x7c: if nonzero, adds a to the running count at +0x78; if zero, clears the count to 0. Likely tracks byte/index counts for a D3D9 render batch or vertex buffer, resetting when the object is inactive. Calling convention __stdcall (callee cleans 12 bytes). The third int parameter is unused in this function body except being forwarded, an MSVC idiom that keeps the wrapper's signature aligned with the callee's. Struct offsets +0x78/+0x7c are the only fields touched; the rest of the object is opaque. /G7 Pentium 4 tuning is required for the direct cmp [mem],0; je codegen (default /G6 emits mov+test).
 */

#include "je_common.h"

struct RenderObj {
    char _pad[0x78];
    int m_count;   // +0x78
    int m_flag;    // +0x7c
};

extern void __stdcall je_render_00628490(RenderObj* obj, int a, int b);

void __stdcall je_render_00627860(RenderObj* obj, int a, int b) {
    je_render_00628490(obj, a, b);
    if (obj->m_flag != 0) {
        obj->m_count += a;
    } else {
        obj->m_count = 0;
    }
}

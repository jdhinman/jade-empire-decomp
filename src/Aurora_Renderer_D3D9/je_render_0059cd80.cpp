// Function: je_render_0059cd80
// Address:  0x0059cd80 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:47.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cd80
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

extern uint8_t g_meta_059cd80[8];

struct V_059cd80 {
    void* vptr;
    void sub_59cd80();
};

void V_059cd80::sub_59cd80()
{
    vptr = (void*)&g_meta_059cd80;
}

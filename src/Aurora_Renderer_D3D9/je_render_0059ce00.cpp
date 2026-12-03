// Function: je_render_0059ce00
// Address:  0x0059ce00 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:49.904Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ce00
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

extern uint8_t g_meta_059ce00[8];

struct V_059ce00 {
    void* vptr;
    void sub_59ce00();
};

void V_059ce00::sub_59ce00()
{
    vptr = (void*)&g_meta_059ce00;
}

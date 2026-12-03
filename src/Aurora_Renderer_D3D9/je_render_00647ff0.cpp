// Function: je_render_00647ff0
// Address:  0x00647ff0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:23.349Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647ff0
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

extern uint8_t g_meta_0647ff0[8];

struct V_0647ff0 {
    void* vptr;
    void sub_647ff0();
};

void V_0647ff0::sub_647ff0()
{
    vptr = (void*)&g_meta_0647ff0;
}

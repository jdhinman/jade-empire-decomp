// Function: je_render_005e7fa0
// Address:  0x005e7fa0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:04.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7fa0
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

extern uint8_t g_meta_05e7fa0[8];

struct V_05e7fa0 {
    void* vptr;
    void sub_5e7fa0();
};

void V_05e7fa0::sub_5e7fa0()
{
    vptr = (void*)&g_meta_05e7fa0;
}

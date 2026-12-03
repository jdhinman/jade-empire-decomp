// Function: je_res_00657f00
// Address:  0x00657f00 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:16.781Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657f00
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. Thunk family documents the game-object save-state layout offset by offset for modders.
 */

#include "je_common.h"

extern uint8_t g_meta_0657f00[8];

struct V_0657f00 {
    void* vptr;
    void sub_657f00();
};

void V_0657f00::sub_657f00()
{
    vptr = (void*)&g_meta_0657f00;
}

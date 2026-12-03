// Function: je_render_00602ac0
// Address:  0x00602ac0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:16.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602ac0
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

extern float g_f_0602ac0;

float sub_602ac0()
{
    return g_f_0602ac0;
}

// Function: je_render_00632f10
// Address:  0x00632f10 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:20.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632f10
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

struct F_0632f10 {
    uint8_t raw[0x4000];
    float sub_632f10();
};

float F_0632f10::sub_632f10()
{
    return *(const float *)(raw + 0x84);
}

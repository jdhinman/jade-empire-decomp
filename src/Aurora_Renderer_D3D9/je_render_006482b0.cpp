// Function: je_render_006482b0
// Address:  0x006482b0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:24.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006482b0
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

struct F_06482b0 {
    uint8_t raw[0x4000];
    float sub_6482b0();
};

float F_06482b0::sub_6482b0()
{
    return *(const float *)(raw + 0x2b8);
}

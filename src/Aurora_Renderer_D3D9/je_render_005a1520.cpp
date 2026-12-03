// Function: je_render_005a1520
// Address:  0x005a1520 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:52.979Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1520
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

struct F_05a1520 {
    uint8_t raw[0x4000];
    float sub_5a1520();
};

float F_05a1520::sub_5a1520()
{
    return *(const float *)(raw + 0x1f8);
}

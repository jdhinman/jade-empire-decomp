// Function: je_render_00599320
// Address:  0x00599320 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:43.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599320
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

struct BY_0599320 {
    uint8_t raw[0x4000];
    uint8_t sub_599320();
};

uint8_t BY_0599320::sub_599320()
{
    return raw[0xb1];
}

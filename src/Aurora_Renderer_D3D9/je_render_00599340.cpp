// Function: je_render_00599340
// Address:  0x00599340 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:44.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599340
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

struct BY_0599340 {
    uint8_t raw[0x4000];
    uint8_t sub_599340();
};

uint8_t BY_0599340::sub_599340()
{
    return raw[0xb4];
}

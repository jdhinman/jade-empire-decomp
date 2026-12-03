// Function: je_render_00599190
// Address:  0x00599190 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:42.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599190
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

struct O_0599190 {
    uint8_t raw[0x4000];
    uint32_t sub_599190();
};

uint32_t O_0599190::sub_599190()
{
    return *(const uint32_t *)(raw + 0xbc);
}

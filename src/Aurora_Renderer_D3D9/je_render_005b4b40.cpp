// Function: je_render_005b4b40
// Address:  0x005b4b40 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:56.372Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4b40
/*
 * Notes:
 * Byte/dword accessor thunk matching VC7.1 /O2 codegen exactly. Hook this single-instruction observer to intercept all readers of the field; value semantics pass-through, engine single-threaded so readers rely on update ordering. The contiguous accessor family maps the renderer object layout offset-by-offset for modders.
 */

#include "je_common.h"

struct O_05b4b40 {
    uint8_t raw[0x4000];
    uint32_t sub_5b4b40();
};

uint32_t O_05b4b40::sub_5b4b40()
{
    return *(const uint32_t *)(raw + 0x234);
}

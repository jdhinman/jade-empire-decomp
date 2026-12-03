// Function: je_render_00602af0
// Address:  0x00602af0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:17.884Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602af0
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

struct O_0602af0 {
    uint8_t raw[0x4000];
    uint32_t sub_602af0();
};

uint32_t O_0602af0::sub_602af0()
{
    return *(const uint32_t *)(raw + 0x26c);
}

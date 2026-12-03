// Function: je_render_005ff260
// Address:  0x005ff260 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:52:13.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff260
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. This thunk family documents the renderer state layout offset by offset for modders.
 */

#include "je_common.h"

struct O_05ff260 {
    uint8_t raw[0x4000];
    uint32_t sub_5ff260();
};

uint32_t O_05ff260::sub_5ff260()
{
    return *(const uint32_t *)(raw + 0xac);
}

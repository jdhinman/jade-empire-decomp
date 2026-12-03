// Function: je_render_005d4bc0
// Address:  0x005d4bc0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:56.131Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4bc0
/*
 * Notes:
 * Byte flag getter in the D3D9 renderer region; identical shape to the other byte getters. Hook point for observing the associated render state byte without touching writers.
 */

#include "je_common.h"

extern uint8_t g_flag_5d4bc0;

uint8_t sub_5d4bc0()
{
    return g_flag_5d4bc0;
}

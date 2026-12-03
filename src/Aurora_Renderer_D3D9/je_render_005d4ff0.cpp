// Function: je_render_005d4ff0
// Address:  0x005d4ff0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:57.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4ff0
/*
 * Notes:
 * Byte flag getter, sibling of 0x005d4bc0; one-instruction observer thunk over a renderer state byte. Group with its siblings when auditing which render flags gate present/resize paths.
 */

#include "je_common.h"

extern uint8_t g_flag_5d4ff0;

uint8_t sub_5d4ff0()
{
    return g_flag_5d4ff0;
}

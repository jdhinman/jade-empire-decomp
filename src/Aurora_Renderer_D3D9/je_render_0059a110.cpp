// Function: je_render_0059a110
// Address:  0x0059a110 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:53.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a110
/*
 * Notes:
 * Byte-sized flag/state getter in the renderer module. Returned raw in AL with no zero-extension, so callers consume it as uint8_t/BOOL-bytewise; hooking this thunk intercepts all readers. Pair with the sibling byte getter at 0x005d4bc0/0x005d4ff0 for related state bytes.
 */

#include "je_common.h"

extern uint8_t g_flag_59a110;

uint8_t sub_59a110()
{
    return g_flag_59a110;
}

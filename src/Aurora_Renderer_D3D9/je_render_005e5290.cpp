// Function: je_render_005e5290
// Address:  0x005e5290 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:05.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5290
/*
 * Notes:
 * Static-address getter analogous to 0x005996b0 in a different TU region: returns link-time address of a static renderer structure. Stable process-lifetime pointer; hook to redirect callers to replacement structures during modding.
 */

#include "je_common.h"

extern uint8_t g_buf_5e5290;

uint32_t sub_5e5290()
{
    return (uint32_t)&g_buf_5e5290;
}

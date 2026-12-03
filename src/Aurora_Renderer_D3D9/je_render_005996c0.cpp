// Function: je_render_005996c0
// Address:  0x005996c0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:52.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005996c0
/*
 * Notes:
 * Global dword getter for the D3D9 renderer module (device state, adapter id, or frame flag style). Single-instruction load-and-return; no caching elsewhere — readers must go through this thunk so mods can hook it to intercept every read of the underlying variable.
 */

#include "je_common.h"

extern uint32_t g_val_5996c0;

uint32_t sub_5996c0()
{
    return g_val_5996c0;
}

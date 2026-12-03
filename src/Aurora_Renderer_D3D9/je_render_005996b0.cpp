// Function: je_render_005996b0
// Address:  0x005996b0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:50.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005996b0
/*
 * Notes:
 * Static-address getter: hands callers the fixed link-time address of a renderer-side static object/buffer (no indirection, no relocation at runtime). Callers treat the result as a stable pointer valid for process lifetime. Mods cannot relocate the target object without patching this thunk; it is the canonical way BioWare exposed embedded singletons to hot code paths.
 */

#include "je_common.h"

extern uint8_t g_buf_5996b0;

uint32_t sub_5996b0()
{
    return (uint32_t)&g_buf_5996b0;
}

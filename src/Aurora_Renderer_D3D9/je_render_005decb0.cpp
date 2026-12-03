// Function: je_render_005decb0
// Address:  0x005decb0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:34:59.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005decb0
/*
 * Notes:
 * Resource-id/config getter returning constant 1001 (0x3e9) — Odyssey pattern where per-class getters hand back fixed numeric identifiers (dialog/resource/anim event ids) so callers stay inlined away. Value is a compile-time constant: to retune, patch the immediate here or the enum it aliases.
 */

#include "je_common.h"

uint32_t sub_5decb0()
{
    return 1001;
}

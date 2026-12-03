// Function: je_render_005dee40
// Address:  0x005dee40 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:02.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dee40
/*
 * Notes:
 * Constant getter for id 1008 (0x3f0); skips 0x3ee/0x3ef — the enum has gaps, so the family is a sparse subset of one id space (renderer-related feature ids). Single mov immediate; canonical VC7.1 accessor-for-constant pattern.
 */

#include "je_common.h"

uint32_t sub_5dee40()
{
    return 1008;
}

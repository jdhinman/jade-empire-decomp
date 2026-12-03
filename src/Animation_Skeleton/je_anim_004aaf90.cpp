// Function: je_anim_004aaf90
// Address:  0x004aaf90 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:47.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf90
/*
 * Notes:
 * Float global getter (animation scale/rate constant). Returned on the x87 stack per VC7.1 float ABI; no conversion happens here. Hook to retune the global without touching call sites.
 */

#include "je_common.h"

extern float g_animScale_aaf90;

float sub_004aaf90()
{
    return g_animScale_aaf90;
}

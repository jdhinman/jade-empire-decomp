// Function: je_anim_004aafa0
// Address:  0x004aafa0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:48.490Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aafa0
/*
 * Notes:
 * Address-of getter for the +0x1C8 embedded member (per-track/keyframe container style) of the animation object. Pointer-stable; hook redirects the whole subsystem rooted at that member.
 */

#include "je_common.h"

struct A_4aafa0 {
    uint8_t raw[0x2000];
    uint32_t sub_4aafa0();
};

uint32_t A_4aafa0::sub_4aafa0()
{
    return (uint32_t)(raw + 0x1c8);
}

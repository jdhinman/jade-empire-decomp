// Function: je_anim_004aaff0
// Address:  0x004aaff0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:52.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaff0
/*
 * Notes:
 * Address-of getter at +0x234 of the animation object.
 */

#include "je_common.h"

struct A_4aaff0 {
    uint8_t raw[0x2000];
    uint32_t sub_4aaff0();
};

uint32_t A_4aaff0::sub_4aaff0()
{
    return (uint32_t)(raw + 0x234);
}

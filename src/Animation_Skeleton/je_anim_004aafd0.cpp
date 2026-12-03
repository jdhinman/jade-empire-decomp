// Function: je_anim_004aafd0
// Address:  0x004aafd0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:51.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aafd0
/*
 * Notes:
 * Address-of getter at +0x2A0 within the animation object payload map; complements +0x1C8/+0x1D8/+0x440 in outlining the layout.
 */

#include "je_common.h"

struct A_4aafd0 {
    uint8_t raw[0x2000];
    uint32_t sub_4aafd0();
};

uint32_t A_4aafd0::sub_4aafd0()
{
    return (uint32_t)(raw + 0x2a0);
}

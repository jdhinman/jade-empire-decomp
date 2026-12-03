// Function: je_anim_004aafb0
// Address:  0x004aafb0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:49.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aafb0
/*
 * Notes:
 * Address-of getter for +0x1D8, adjacent container to +0x1C8; the pair partitions the anim object payload regions.
 */

#include "je_common.h"

struct A_4aafb0 {
    uint8_t raw[0x2000];
    uint32_t sub_4aafb0();
};

uint32_t A_4aafb0::sub_4aafb0()
{
    return (uint32_t)(raw + 0x1d8);
}

// Function: je_anim_004aafc0
// Address:  0x004aafc0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:50.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aafc0
/*
 * Notes:
 * Address-of getter for the far +0x440 embedded block (event/attachment list region) of the same animation object.
 */

#include "je_common.h"

struct A_4aafc0 {
    uint8_t raw[0x2000];
    uint32_t sub_4aafc0();
};

uint32_t A_4aafc0::sub_4aafc0()
{
    return (uint32_t)(raw + 0x440);
}

// Function: je_game_00681740
// Address:  0x00681740 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:31.498Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681740
/*
 * Notes:
 * Address-of getter for the +0x164 embedded member of the game object; matched VC7.1 lea/ret exactly. Hook to redirect the subsystem rooted at that member.
 */

#include "je_common.h"

struct A_0681740 {
    uint8_t raw[0x4000];
    uint32_t sub_681740();
};

uint32_t A_0681740::sub_681740()
{
    return (uint32_t)(raw + 0x164);
}

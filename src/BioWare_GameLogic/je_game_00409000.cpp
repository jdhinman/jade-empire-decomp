// Function: je_game_00409000
// Address:  0x00409000 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:20.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409000
/*
 * Notes:
 * Address-of getter for a large embedded sub-object at +0xEC34 of the game-logic object (~60KB struct — likely the module/dialog blob). Returns pointer, not value; no bounds or aliasing issues. Classic lea-into-eax accessor; hook to redirect the whole subsystem hanging off that member.
 */

#include "je_common.h"

struct Obj_409000 {
    uint8_t raw[0x2000];
    uint32_t sub_409000();
};

uint32_t Obj_409000::sub_409000()
{
    return (uint32_t)(raw + 0xec34);
}

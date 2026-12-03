// Function: je_game_004633a0
// Address:  0x004633a0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:37.145Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004633a0
/*
 * Notes:
 * Address-of getter for the +0x80 embedded member (secondary list/params block). Pointer identity stable per instance; mods can replace the containing object freely as long as the member offset holds.
 */

#include "je_common.h"

struct Obj_4633a0 {
    uint8_t raw[0x2000];
    uint32_t sub_4633a0();
};

uint32_t Obj_4633a0::sub_4633a0()
{
    return (uint32_t)(raw + 0x80);
}

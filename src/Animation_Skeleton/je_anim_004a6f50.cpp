// Function: je_anim_004a6f50
// Address:  0x004a6f50 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:47.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a6f50
/*
 * Notes:
 * Address-of getter for the skeleton/anim payload at +0x108 of the animation object. Pointer-returning thunk used by iterate-then-descent loops; hook to swap the payload container wholesale.
 */

#include "je_common.h"

struct Obj_4a6f50 {
    uint8_t raw[0x2000];
    uint32_t sub_4a6f50();
};

uint32_t Obj_4a6f50::sub_4a6f50()
{
    return (uint32_t)(raw + 0x108);
}

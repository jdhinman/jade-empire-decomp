// Function: je_crt_0045bf00
// Address:  0x0045bf00 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:32.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf00
/*
 * Notes:
 * Reads the +0x88 dword of the same field trio block; middle field of the state triple outlined by sibling getters.
 */

#include "je_common.h"

struct Obj_45bf00 {
    uint8_t raw[0x2000];
    uint32_t sub_45bf00();
};

uint32_t Obj_45bf00::sub_45bf00()
{
    return *(uint32_t*)(raw + 0x88);
}

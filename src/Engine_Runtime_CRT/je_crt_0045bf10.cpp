// Function: je_crt_0045bf10
// Address:  0x0045bf10 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:33.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf10
/*
 * Notes:
 * Reads +0x8c, third field of the outlined dword triple; together the three getters map offsets 0x84-0x8c of the class.
 */

#include "je_common.h"

struct Obj_45bf10 {
    uint8_t raw[0x2000];
    uint32_t sub_45bf10();
};

uint32_t Obj_45bf10::sub_45bf10()
{
    return *(uint32_t*)(raw + 0x8c);
}

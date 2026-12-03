// Function: je_crt_0045bef0
// Address:  0x0045bef0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:31.370Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bef0
/*
 * Notes:
 * Reads the object dword at +0x84 (one of the contiguous trio +0x84/+0x88/+0x8c — a coordinate/size/state triple belonging to this class layout block). Read-only observer; hookable per-field without touching writers.
 */

#include "je_common.h"

struct Obj_45bef0 {
    uint8_t raw[0x2000];
    uint32_t sub_45bef0();
};

uint32_t Obj_45bef0::sub_45bef0()
{
    return *(uint32_t*)(raw + 0x84);
}

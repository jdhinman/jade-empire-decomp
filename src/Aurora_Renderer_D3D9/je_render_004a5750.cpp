// Function: je_render_004a5750
// Address:  0x004a5750 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:43.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5750
/*
 * Notes:
 * 64-bit pair getter (timestamp/handle+sequence/position-ext style) returning the qword stored at +0x8 of the renderer object. Decomp note: writing it as two 32-bit members combined via shifts/or spills registers; a single 64-bit aligned lvalue load is the matching idiom in VC7.1.
 */

#include "je_common.h"

struct PairLoad_4a5750 {
    uint8_t pad00[0x8];
    uint64_t pair;
    uint64_t sub_004a5750();
};

uint64_t PairLoad_4a5750::sub_004a5750()
{
    return *(const uint64_t *)(((char *)this) + 0x8);
}

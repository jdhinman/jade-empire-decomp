// Function: je_anim_004aaf60
// Address:  0x004aaf60 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:46.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf60
/*
 * Notes:
 * Returns (flags@+0x4 & 1) as 0/1 (full 32-bit AND, not byte bitfield — the flag block is dword-sized). Bit 0 of the animation-object state word; sibling bits are read by other accessors. Cheap hookable predicate for enabling/disabling behaviours by forcing the returned bit.
 */

#include "je_common.h"

struct F_aaf60 {
    uint8_t raw[8];
    uint32_t sub_004aaf60();
};

uint32_t F_aaf60::sub_004aaf60()
{
    return *(const uint32_t *)(raw + 0x4) & 0x1;
}

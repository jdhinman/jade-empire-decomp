// Function: je_game_004c6330
// Address:  0x004c6330 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:58.034Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6330
/*
 * Notes:
 * Float field getter (x87 ST(0)) for the +0x380 float of a large game object — duration/range/parameter style value; hook to clamp or rescale reads.
 */

#include "je_common.h"

struct F6330 {
    uint8_t raw[0x384];
    float sub_004c6330();
};

float F6330::sub_004c6330()
{
    return *(const float *)(raw + 0x380);
}

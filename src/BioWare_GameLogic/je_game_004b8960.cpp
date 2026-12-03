// Function: je_game_004b8960
// Address:  0x004b8960 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:56.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8960
/*
 * Notes:
 * Reads the +0x798 dword of a large game object (~1.9KB+ class); per-instance cached value with a single-instruction observer thunk.
 */

#include "je_common.h"

struct G_4b8960 {
    uint8_t raw[0x798+4];
    uint32_t sub_4b8960();
};

uint32_t G_4b8960::sub_4b8960()
{
    return *(const uint32_t *)(raw + 0x798);
}

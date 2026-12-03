// Function: je_game_004adf30
// Address:  0x004adf30 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:55.695Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adf30
/*
 * Notes:
 * Reads the +0x188 dword (id/state field) of the game object; read-only accessor outlining the class layout at that offset.
 */

#include "je_common.h"

struct G_4adf30 {
    uint8_t raw[0x188+4];
    uint32_t sub_4adf30();
};

uint32_t G_4adf30::sub_4adf30()
{
    return *(const uint32_t *)(raw + 0x188);
}

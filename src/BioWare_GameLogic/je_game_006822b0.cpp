// Function: je_game_006822b0
// Address:  0x006822b0 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:25.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006822b0
/*
 * Notes:
 * Game-logic module dword global accessor; single mov-return. Common VC7.1 pattern exposing a file-static to sibling TUs through a linkable thunk; hook point for read-side observation.
 */

#include "je_common.h"

extern uint32_t g_gameVal_6822b0;

uint32_t sub_006822b0()
{
    return g_gameVal_6822b0;
}

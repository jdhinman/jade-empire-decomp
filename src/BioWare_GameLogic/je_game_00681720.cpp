// Function: je_game_00681720
// Address:  0x00681720 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:19.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681720
/*
 * Notes:
 * Small VC7.1 accessor thunk matched exactly. Hook the single-instruction entry to intercept every reader of the underlying field/global without touching call sites; pass-through value semantics, single-threaded engine ordering. Thunk family documents the game-object save-state layout offset by offset for modders.
 */

#include "je_common.h"

struct A_0681720 {
    uint8_t raw[0x4000];
    uint32_t sub_681720();
};

uint32_t A_0681720::sub_681720()
{
    return (uint32_t)(raw + 0x168);
}

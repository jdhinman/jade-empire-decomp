// Function: je_game_004ace10
// Address:  0x004ace10 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:54.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ace10
/*
 * Notes:
 * Constructor-shape vtable pin for a game-logic class; anchors class↔vtable mapping. Construction/reset only.
 */

#include "je_common.h"

extern uint8_t g_meta_ace10[8];

struct V_ace10 {
    void* vptr;
    void sub_004ace10();
};

void V_ace10::sub_004ace10()
{
    vptr = (void*)&g_meta_ace10;
}

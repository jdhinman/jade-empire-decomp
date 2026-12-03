// Function: je_game_004543a0
// Address:  0x004543a0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:23.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004543a0
/*
 * Notes:
 * Constructor-shape vtable assignment for a game-logic class; pins the dynamic dispatch table at [this+0]. Reverting a live object to this vtable downgrades it to base behaviour — useful re-init trick, dangerous on derived instances.
 */

#include "je_common.h"

extern uint8_t g_meta_4543a0[8];

struct Vptr_4543a0 {
    void* vptr;
    void sub_4543a0();
};

void Vptr_4543a0::sub_4543a0()
{
    vptr = (void*)&g_meta_4543a0;
}

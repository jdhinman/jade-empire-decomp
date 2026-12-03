// Function: je_game_00408b60
// Address:  0x00408b60 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:34.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408b60
/*
 * Notes:
 * Constructor-shape thunk assigning this class vtable pointer from a link-time static. Same semantics as je_ai_004010a0 for a game-logic class: construction/reset of dynamic dispatch; safe to call only during construction/reset, otherwise it clobbers a derived-class vptr.
 */

#include "je_common.h"

extern uint8_t g_meta_408b60[8];

struct VptrHolder {
    void* vptr;
    void sub_408b60();
};

void VptrHolder::sub_408b60()
{
    vptr = (void*)&g_meta_408b60;
}

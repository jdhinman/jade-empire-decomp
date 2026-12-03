// Function: je_game_00408cd0
// Address:  0x00408cd0 (7 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:37:36.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408cd0
/*
 * Notes:
 * Third constructor-shape vptr setter captured this pass (game-logic TU). Together these three pin down which static vtables belong to which classes at 0x4010a0/0x408b60/0x408cd0 — useful anchors when reconstructing class hierarchies.
 */

#include "je_common.h"

extern uint8_t g_meta_408cd0[8];

struct VptrHolder {
    void* vptr;
    void sub_408cd0();
};

void VptrHolder::sub_408cd0()
{
    vptr = (void*)&g_meta_408cd0;
}

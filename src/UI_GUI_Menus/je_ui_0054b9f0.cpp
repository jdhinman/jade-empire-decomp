// Function: je_ui_0054b9f0
// Address:  0x0054b9f0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:09:31.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054b9f0
/*
 * Notes:
 * UI menu helper in UI_GUI_Menus.cpp: clears the 'selected/disabled' bit (0x04) at this+0x49, then delegates to an embedded subobject at this+0x2e8 through virtual slot 6 (vtable+0x18) with code 0x2f. The subobject is laid out at offset 0x2e8 of the menu object, so the tail call reuses the caller's incoming stack slot for the argument. Modders can hook the subobject's vtable entry at +0x18 to intercept the 0x2f command, or toggle the 0x04 flag at +0x49 to change menu state without touching the delegation. The unused dummy parameter exists only to give the compiler an [esp+4] slot for the tail-call argument; do not remove it or the tail call collapses to push+call+ret.
 */

#include "je_common.h"

struct Sub {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6(int);
};

struct C {
    char pad[0x49];
    unsigned char flags;
    char pad2[0x2e8 - 0x4a];
    Sub sub;
    void je_ui_0054b9f0(int dummy);
};

void C::je_ui_0054b9f0(int dummy) {
    (void)dummy;
    flags &= 0xfb;
    sub.m6(0x2f);
}

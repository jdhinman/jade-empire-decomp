// Function: je_ui_0054b9d0
// Address:  0x0054b9d0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:08:27.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054b9d0
/*
 * Notes:
 * Purpose: UI menu helper invoked during menu state transitions. Clears a flag bit (bit 2, 0xFB mask) on the menu object at offset +0x49, then delegates to the embedded sub-component at +0x2e8 via its vtable slot 6, passing the constant 0x2e (46) as an argument. The delegation is a tail call, so the function never returns on its own; the callee's return value propagates to the caller. Edge cases/invariants: the incoming integer argument is unused and overwritten before the tail call, so callers may pass anything; the function assumes this+0x2e8 holds a valid object with a vtable containing at least 7 slots. Compiler quirk: MSVC 7.1 only emits the tail-call form (mov [esp+4],imm; jmp) when the caller has a stack argument slot to reuse; declaring the function with no stack args produces push+call+ret instead, which does not match.
 */

#include "je_common.h"

struct Sub {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual int m6(int);
};

struct C {
    char pad[0x49];
    unsigned char flags;
    char pad2[0x2e8 - 0x4a];
    Sub sub;
    int je_ui_0054b9d0(int x);
};

int C::je_ui_0054b9d0(int x) {
    flags &= 0xfb;
    return sub.m6(0x2e);
}

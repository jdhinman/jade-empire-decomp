// Function: je_ui_0054bbd0
// Address:  0x0054bbd0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:10:25.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054bbd0
/*
 * Notes:
 * Purpose: small UI menu command helper in UI_GUI_Menus.cpp that acts as a sentinel dispatcher. Inputs: ECX = owning menu/UI object (this), stack arg0 = unused dummy int (provides the [esp+4] slot), stack arg1 = command code. Outputs: none directly; on sentinel commands -1 or -3 it tail-calls the embedded sub-object at this+0x2e8 via its seventh virtual method (vtable+0x18) passing (0xd, 1), reusing the caller frame so the sub-object's return becomes this function's return; for any other command it returns immediately without touching the sub-object. Invariants: the sub-object is embedded inline at fixed offset +0x2e8 of the parent, so its layout and the 0x2e8 padding before it must be preserved; vtable slot 6 (0x18) is the invoked entry. Edge cases: only exact values -1 and -3 trigger the call; -2, 0, 1, 3 etc. fall through to the plain ret 0x8, leaving parent and sub-object state untouched. Engine role: routes a couple of special menu command codes to a shared sub-handler, likely close/cancel or reset-style actions, centralizing them through one virtual entry instead of duplicating logic. Modding hooks: hook or replace vtable slot 6 of the embedded object to intercept both sentinel commands, or patch the two cmp immediates (-1/-3) to remap which command codes are treated as sentinels; the constant args (0xd,1) are also patchable in the mov immediates. Compiler quirk worth remembering: to obtain the mov [esp+4],imm + jmp tail-call idiom under MSVC 7.1, the function must declare an otherwise unused first int parameter so the compiler reuses its stack slot instead of emitting push+call+ret.
 */

#include "je_common.h"

struct Sub {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6(int, int);
};

struct C {
    char pad[0x2e8];
    Sub sub;
    void je_ui_0054bbd0(int dummy, int command);
};

void C::je_ui_0054bbd0(int dummy, int command) {
    (void)dummy;
    if (command == -1 || command == -3) {
        sub.m6(0xd, 1);
    }
}

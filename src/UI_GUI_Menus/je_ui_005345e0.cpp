// Function: je_ui_005345e0
// Address:  0x005345e0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:06:38.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005345e0
/*
 * Notes:
 * je_ui_005345e0 (sub_005345e0, UI_GUI_Menus.cpp, 27 B) is a tiny thiscall helper on a UI menu object. It clears flag bit 2 (0xFB mask) at offset +0x49 of the outer object, then tail-calls virtual method slot 6 (vtable offset 0x18) of an embedded sub-object located at +0xa00, passing the constant 0x2f (47). The embedded object's first dword is its vtable pointer; the call is a non-returning tail jump, so the callee's return value propagates to the caller. Modding: to change the menu state/command dispatched, edit the 0x2f constant or the bit cleared; the virtual slot index (6) and embedded offset (0xa00) must be preserved to hit the same handler. No stack frame, no CRT, frameless.
 */

#include "je_common.h"

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Call(int);
};

struct Outer {
    char pad[0x49];
    unsigned char byte49;
    char pad2[0xa00 - 0x4a];
    Inner inner;
    int je_ui_005345e0(int);
};

int Outer::je_ui_005345e0(int) {
    byte49 &= 0xfb;
    return inner.Call(0x2f);
}

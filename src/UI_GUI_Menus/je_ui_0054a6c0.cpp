// Function: je_ui_0054a6c0
// Address:  0x0054a6c0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:06:39.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a6c0
/*
 * Notes:
 * Purpose: UI menu helper (UI_GUI_Menus.cpp) that dispatches a menu-state transition. Takes this (UI menu object) plus two int params (arg0, arg1). When arg1 is 1 or anything other than 3, it does nothing and returns arg1 in EAX. When arg1==3, it forwards to an embedded sub-component located at this+0x4b8 (likely a menu controller/panel), calling its 7th virtual (slot index 6) with arguments (25, 1), i.e. a fixed menu command id 0x19 and a mode/flag 1. The forwarded call is a tail call, so the outer function inherits the callee return value. Invariants: the subobject at +0x4b8 must have a vtable with at least 7 entries; arg0 is unused by this wrapper (passed in but ignored). Modders hooking menu transitions should intercept at the callee (slot 6 of the +0x4b8 object) rather than here, since this function is only a thin guard/dispatcher. Edge cases: arg1 values 0,2,4+ are no-ops; only 3 triggers dispatch.
 */

#include "je_common.h"

struct SubObj {
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual int g(int, int);
};

struct C {
    char pad[0x4b8];
    SubObj sub;
    void je_ui_0054a6c0(int arg0, int arg1);
};

void C::je_ui_0054a6c0(int arg0, int arg1) {
    if (arg1 == 1) return;
    if (arg1 != 3) return;
    sub.g(0x19, 1);
}

// Function: je_ui_0054a6f0
// Address:  0x0054a6f0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:10:40.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a6f0
/*
 * Notes:
 * Tiny UI menu helper (je_ui_0054a6f0, 48 B, frameless, 2 stack args, __thiscall). Dispatches to an inner sub-object's virtual method (slot 6) only when the incoming command code is -1 or -3 (sentinel/refresh values), rewriting the command to 0xd (13) and a flag to 1. Otherwise returns immediately, leaving the caller's result register untouched. Useful for modders hooking menu command routing: intercept before the inner vcall or add new sentinel codes. Inner object lives at offset 0x4b8 inside the parent menu container; vtable slot 6 is the real handler.
 */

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
    void je_ui_0054a6f0(int arg0, int arg1);
};

void C::je_ui_0054a6f0(int arg0, int arg1) {
    if (arg1 == -1) return;
    if (arg1 != -3) return;
    sub.g(0xd, 1);
}

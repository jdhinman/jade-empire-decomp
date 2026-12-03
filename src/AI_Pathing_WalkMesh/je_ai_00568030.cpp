// Function: je_ai_00568030
// Address:  0x00568030 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T22:41:02.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00568030
/*
 * Notes:
 * sub_00568030 in AI_Pathing_WalkMesh.cpp is a thin dispatcher: it receives a Container* in ECX and an ignored int on the stack, reads the vtable pointer at offset 0x4b4, advances this to that embedded Obj, and tail-calls vtable slot 6 with constant 13. No frame, no locals, no EBP; it reuses the caller argument slot. Semantically it dispatches operation index 6 on a nested object with fixed parameter 13, likely a walkmesh/pathing state transition or query. Modders should treat offset 0x4b4 as a subobject with its own vtable and preserve the constant 13 and slot index.
 */

struct Obj {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6(int);
};
struct Container {
    unsigned char pad[0x4b4];
    Obj obj;
    void foo(int x);
};

void Container::foo(int x) {
    obj.m6(0xd);
}

// Function: je_render_0059ecc0
// Address:  0x0059ecc0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:29:02.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ecc0
/*
 * Notes:
 * Tiny dispatch helper on an Aurora renderer interface. The object's first dword is its virtual function table pointer; this helper calls slot 23 with the constant bitmask 0x100000, so it is a one-line forwarding/notification shim rather than real logic. Calling convention is __thiscall: this arrives in ECX, there are no stack arguments and the callee cleans nothing (plain ret). No locals, no saved registers, no frame. The neighbouring function at 0x59ecd0 has the same shape with slot 22 (0x58) and 0x80000, so this looks like a family of per-feature flag setters on the same interface. To reproduce: declare the interface with exactly 23 virtuals before the target slot, keep the call inside a non-virtual member so the compiler performs an indirect vtable call with the implicit this, and pass an int literal so it is a push immediate. The class needs no data members; the vptr at offset 0 is enough for the [ecx] load.
 */

// Virtual interface reached through the first dword of the object. Only the
// slot used here is named; the preceding entries exist to fix its byte offset
// (slot 23 -> 0x5c) and carry no behaviour this translation unit relies on.

struct CRenderer {
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void SetFlag(int flag);
    void Trigger();
};

void CRenderer::Trigger() {
    SetFlag(0x100000);
}

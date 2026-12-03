// Function: je_render_00630730
// Address:  0x00630730 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:40.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630730
/*
 * Notes:
 * Purpose: Non-virtual __thiscall wrapper method on the Direct3D 9 renderer class (Aurora_Renderer_D3D9.cpp) that delegates directly to virtual method slot 48 (vtable byte offset 0xC0). Struct offsets: offset 0x00 holds the primary vtable pointer (__vftable); vtable + 0xC0 (48 * 4 bytes on 32-bit x86) stores the target virtual function pointer. ABI & codegen rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oy), invoking a virtual member function in tail position inside a non-virtual __thiscall method with zero stack arguments and no local unwind/destructors triggers tail-call optimization. The compiler keeps ECX intact as `this`, dereferences [ECX] into EAX, and emits `jmp DWORD PTR [eax+0xc0]` instead of `call` + `ret`, producing an 8-byte, 2-instruction thunk with 0 stack delta. Edge cases: Assumes a valid non-null `this` pointer with an initialized vtable of at least 49 slots; return-value handling (void vs scalar in EAX) is indistinguishable at this instruction level because the callee returns directly to the caller.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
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
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();

    void sub_00630730();
};

void CAuroraRendererD3D9::sub_00630730() {
    vfn48();
}

// Function: je_render_0059ead0
// Address:  0x0059ead0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:38.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ead0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall non-virtual wrapper method (sub_0059ead0, 8 bytes, 0 stack args, ret). Reads the vtable pointer at object offset +0x00 (`mov eax, [ecx]`), pushes the constant 32-bit flag/parameter `8` onto the stack (`push 0x8`), and dispatches to virtual method slot 23 at vtable offset +0x5c (`call [eax+0x5c]`) while preserving `this` in ECX. Because the virtual callee uses __thiscall callee-cleanup (`ret 4`) while sub_0059ead0 takes zero stack arguments (`ret`), MSVC .NET 2003 cannot tail-call optimize into a `jmp` and emits `call` followed by `ret`. Assumes `this` is non-null and has an initialized vtable; no local variables or SEH/GS frames are needed.
 */

#include "je_common.h"

struct RendererObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c(int32_t value);

    void sub_0059ead0();
};

void RendererObject::sub_0059ead0() {
    vfn_5c(8);
}

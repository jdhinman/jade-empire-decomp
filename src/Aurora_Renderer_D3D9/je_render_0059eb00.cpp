// Function: je_render_0059eb00
// Address:  0x0059eb00 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:27.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eb00
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp non-virtual __thiscall wrapper method (VA 0x0059EB00, 8 bytes, 0 stack args, plain ret) on the D3D9 renderer object. Purpose: dispatches a fixed constant flag/mode/size parameter 0x10 (16) to the renderer's own 23rd virtual function (index 22, vtable byte offset +0x58) while forwarding `this` unchanged in ECX. Struct offsets: offset +0x00 holds the primary vtable pointer (`eax = [ecx]`), and vtable slot +0x58 accepts one 32-bit stack argument via __thiscall (`push 0x10; call DWORD PTR [eax+0x58]`). ABI/codegen rationale: MSVC .NET 2003 cannot tail-call-optimize a __thiscall virtual call that pushes a stack argument when the caller itself takes zero stack arguments (the callee cleans the 4-byte stack arg via `ret 4`, so `jmp` would misalign the return address), producing the exact 4-instruction sequence ending in `ret`. Edge cases: assumes `this` (ECX) is non-null and its vtable contains a valid slot at +0x58; no SEH frame or stack cookie is emitted because there are no local objects or buffers.
 */

#include "je_common.h"

struct AuroraD3D9Renderer {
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
    virtual void vfn_58(uint32_t arg);

    void sub_0059eb00();
};

void AuroraD3D9Renderer::sub_0059eb00() {
    vfn_58(0x10);
}

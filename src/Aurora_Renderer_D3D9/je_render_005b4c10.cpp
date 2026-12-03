// Function: je_render_005b4c10
// Address:  0x005b4c10 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:14.427Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4c10
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall wrapper method (VA 0x005B4C10, 8 bytes, 0 stack arguments, plain ret). Purpose: forwards a zero-argument renderer interface call on `this` (passed in ECX) to virtual slot 23 (vtable byte offset +0x5C from the vptr at object offset +0x00) with constant argument 4. Struct layout & offsets: +0x00 holds the primary virtual method table pointer (`vptr`), and vtable[23] at +0x5C is a __thiscall virtual method accepting a single 32-bit integer/enum parameter (`push 0x4`). ABI & codegen rationale: MSVC 7.1 (/O2 /Ob2 /Oy) preserves `this` in ECX for the virtual dispatch, loads vptr via `mov eax, [ecx]`, pushes immediate 4 onto the stack, and emits an indirect `call [eax+0x5c]` rather than a tail-call jump because the callee consumes 4 bytes of stack arguments (`ret 4`) while `sub_005b4c10` takes none (`ret`). Edge cases: assumes `this` and its vptr at +0x00 are non-null and valid; no SEH frame or stack cookie is generated.
 */

#include "je_common.h"

struct RendererInterface {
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
    virtual void vfn_5c(int32_t mode);

    void sub_005b4c10();
};

void RendererInterface::sub_005b4c10() {
    vfn_5c(4);
}

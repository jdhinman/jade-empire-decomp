// Function: je_render_0059eaf0
// Address:  0x0059eaf0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:26.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eaf0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall wrapper method (VA 0x0059EAF0, 8 bytes, plain ret) on CAuroraRendererD3D9. Purpose: forwards the constant 0x10 (16, typically a dirty-state bitmask or mode flag) to a virtual member function on the same renderer instance. Struct and vtable layout: offset +0x00 of `this` (passed in ECX) stores the primary vtable pointer (`__vfptr`), and slot 23 at vtable byte offset +0x5C (23 * 4) is a virtual `__thiscall` method taking one 32-bit stack argument. ABI and codegen rationale: under MSVC .NET 2003 (/O2 /Ob2 /Oy /GS), calling a 1-arg `__thiscall` virtual method from a 0-arg `__thiscall` wrapper prevents tail-call `jmp` conversion because the callee cleans 4 stack bytes (`ret 4`), so the compiler emits `mov eax, [ecx]; push 0x10; call [eax+0x5c]; ret` with no stack frame or `/GS` cookie. Edge cases: `ECX` is dereferenced unconditionally without a null check, so callers must pass a valid initialized renderer object whose vtable slot +0x5C is populated.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void SetDirtyFlag(uint32_t mask);

    void sub_0059eaf0();
};

void CAuroraRendererD3D9::sub_0059eaf0() {
    SetDirtyFlag(0x10);
}

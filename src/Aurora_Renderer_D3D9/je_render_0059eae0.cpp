// Function: je_render_0059eae0
// Address:  0x0059eae0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:24.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eae0
/*
 * Notes:
 * Purpose: Helper member function in Aurora_Renderer_D3D9.cpp (0x0059eae0, 8 bytes) that delegates to virtual slot 22 on the renderer instance with constant argument 8 (likely a render state, flush/reset flag, or stage/mode selector). Struct layout and offsets: offset +0x00 holds the object's vtable pointer (`vftable`), and vtable offset +0x58 (88 bytes, zero-based virtual slot 22) holds the target `__thiscall` virtual method taking one 32-bit argument. ABI and codegen rationale: MSVC .NET 2003 (`cl.exe` /O2) compiles a non-static member call `VFunc22(8)` using `__thiscall` (implicit `this` passed in `ECX`, callee cleans the single 4-byte stack argument `0x8`). Because the callee pops 4 bytes (`ret 4`) while `sub_0059eae0` takes 0 stack arguments (`ret`), the compiler cannot emit a tail-call `jmp` and instead emits `mov eax, DWORD PTR [ecx]`, `push 0x8`, `call DWORD PTR [eax+0x58]`, `ret`. Edge cases: assumes `this` (`ECX`) and its vtable pointer at `+0x00` are non-null and initialized; `VFunc22` is called directly via virtual dispatch without null-checking `this`.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    virtual void VFunc0() {}
    virtual void VFunc1() {}
    virtual void VFunc2() {}
    virtual void VFunc3() {}
    virtual void VFunc4() {}
    virtual void VFunc5() {}
    virtual void VFunc6() {}
    virtual void VFunc7() {}
    virtual void VFunc8() {}
    virtual void VFunc9() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22(uint32_t value);

    void sub_0059eae0();
};

void CAuroraRendererD3D9::sub_0059eae0() {
    VFunc22(8);
}

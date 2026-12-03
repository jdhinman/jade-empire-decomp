// Function: je_render_0059eb40
// Address:  0x0059eb40 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:13.535Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eb40
/*
 * Notes:
 * Purpose: Thin __thiscall wrapper method on the Aurora D3D9 renderer class (`CAuroraRendererD3D9` in `Aurora_Renderer_D3D9.cpp`, VA `0x0059eb40`, 8 bytes) that invokes virtual method slot 24 with constant flag/mode argument `8` (`0x8`).
 * 
 * Struct & VTable Layout: Offset `0x00` of `this` (`ECX`) holds the class vtable pointer (`__vftable`). Slot index 24 sits at vtable byte offset `0x60` (`24 * 4` on 32-bit x86).
 * 
 * ABI & Codegen Rationale: Both `sub_0059eb40` and the target virtual method use the MSVC `__thiscall` convention (`this` passed in `ECX`, callee cleans stack arguments). Because `sub_0059eb40` takes 0 stack arguments while the virtual call passes 1 stack argument (`push 0x8`), MSVC cannot perform tail-call (`jmp`) optimization—replacing `call` with `jmp` would misalign the return address relative to the pushed argument—so it emits `mov eax, DWORD PTR [ecx]`, `push 0x8`, `call DWORD PTR [eax+0x60]`, and `ret`.
 * 
 * Edge Cases: Assumes `ECX` points to a valid object with an initialized vtable containing at least 25 entries; passing a null or uninitialized `this` pointer dereferences `[ecx]` and faults immediately.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void OnStateChange(int flags);

    void sub_0059eb40();
};

void CAuroraRendererD3D9::sub_0059eb40() {
    OnStateChange(8);
}

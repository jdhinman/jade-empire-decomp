// Function: je_render_005b4c20
// Address:  0x005b4c20 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:40.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4c20
/*
 * Notes:
 * Purpose: Member wrapper function of CAuroraRendererD3D9 in Aurora_Renderer_D3D9.cpp that forwards a constant argument of 4 to virtual method slot 22 (vtable byte offset 0x58) on the same `this` pointer. From this 8-byte wrapper alone, the exact semantic identity of slot 22 is inferred only as a renderer state, flag, or mode dispatch taking a small integer constant. Struct & Vtable Offsets: Offset 0x00 (`[ecx]`) is the object's vtable pointer (`vptr`); vtable entry `[vptr + 0x58]` (slot 22 on 32-bit x86) is a `__thiscall` virtual function taking one 32-bit stack argument (`int32_t`). ABI & Codegen Rationale: Under MSVC .NET 2003 (`cl.exe 13.10.3077`) with `/O2 /Oy`, `this` enters in `ecx` and stays in `ecx` across `mov eax, [ecx]`, `push 4`, and `call DWORD PTR [eax+0x58]`. Because the virtual callee cleans up its 4-byte stack parameter (`ret 4`) whereas `sub_005b4c20` takes zero stack parameters (`ret`), MSVC emits `call` followed by `ret` instead of a tail `jmp`, with no frame pointer or `/GS` cookie. Edge Cases: Assumes `this` and its vtable pointer are valid and non-null; if the underlying virtual method returns a scalar in `eax`, callers cannot observe a difference in `sub_005b4c20` unless they inspect `eax`.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22(int32_t arg);
    void sub_005b4c20();
};

void CAuroraRendererD3D9::sub_005b4c20() {
    vfunc22(4);
}

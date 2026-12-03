// Function: je_crt_00432110
// Address:  0x00432110 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:41:42.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00432110
/*
 * Notes:
 * Purpose: Bounds-checked __thiscall getter returning a float value from a 28-byte (0x1C) element array, defaulting to 0.0f when index is out of range.
 * 
 * Struct & VTable Layout:
 * - this+0x00: vtable pointer; virtual int GetCount() is at slot 7 (+0x1C) taking no arguments and returning int in EAX.
 * - this+0x4C: OuterObj* outer.
 * - OuterObj+0x48: MidObj* mid.
 * - MidObj+0x04: TargetObj* target.
 * - TargetObj+0x3C: Elem* items, where sizeof(Elem) == 28 (0x1C, compiled as (index * 8 - index) * 4) and the returned float resides at Elem+0x0C.
 * 
 * ABI & Codegen Rationale:
 * - Standard __thiscall with one 4-byte stack argument (int index at [esp+0x10] after prologue pushes) and callee cleanup (ret 0x4), returning float in ST(0).
 * - Initializing `float result = 0.0f;` before `if (index >= 0 && index < GetCount())` and assigning `result = target->items[index].value;` causes MSVC .NET 2003 (/O2 /Oy) to allocate a 4-byte stack temporary via `push ecx`, zero-initialize `[esp+0x8]` before the `jl` check, and emit two separate x87 return epilogues (`fld DWORD PTR [edx+ecx*4+0xc]` and `fld DWORD PTR [esp+0x8]`).
 * - The ternary `(outer && outer->mid) ? outer->mid->target : 0` reproduces the exact short-circuit null-check chain culminating in `xor esi, esi`.
 * 
 * Edge Cases:
 * - Negative indices short-circuit via `jl` without invoking the virtual GetCount() call. Indices >= GetCount() branch via `jge` to return 0.0f. When index is in bounds, non-null outer and outer->mid are expected before dereferencing target+0x3C.
 */

#include "je_common.h"

struct Elem {
    uint32_t u0;
    uint32_t u4;
    uint32_t u8;
    float value;
    uint32_t u10;
    uint32_t u14;
    uint32_t u18;
};

struct TargetObj {
    uint8_t pad0[0x3c];
    Elem* items;
};

struct MidObj {
    uint32_t pad0;
    TargetObj* target;
};

struct OuterObj {
    uint8_t pad0[0x48];
    MidObj* mid;
};

class MyClass {
public:
    uint8_t pad4[0x48];
    OuterObj* outer;

    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void vf4() {}
    virtual void vf5() {}
    virtual void vf6() {}
    virtual int GetCount() { return 0; }

    float sub_00432110(int index);
};

float MyClass::sub_00432110(int index) {
    float result = 0.0f;
    if (index >= 0 && index < GetCount()) {
        TargetObj* target = (outer && outer->mid) ? outer->mid->target : 0;
        result = target->items[index].value;
    }
    return result;
}

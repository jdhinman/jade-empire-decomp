// Function: je_render_0059f520
// Address:  0x0059f520 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:09.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f520
/*
 * Notes:
 * Purpose: In Aurora_Renderer_D3D9.cpp, sub_0059f520 (je_render_0059f520) lazily ensures a renderer sub-object pointer at this+0x70 (m_pObj) exists and conditionally updates a float field at m_pObj+0x10. Struct offsets: this+0x00 holds the vftable pointer (slot 9 at +0x24 is a virtual bool initializer taking two 32-bit arguments a and b), this+0x70 holds SubObj* m_pObj, and SubObj+0x10 holds float field_10. ABI and codegen rationale: This is a __thiscall method (this passed in ecx and preserved in esi, 3 stack parameters cleaned via ret 0xc). Writing an explicit if (m_pObj == 0) / else branch causes MSVC .NET 2003 (/O2) to emit test ecx, ecx; jne to the else path, preserving m_pObj in ecx for [ecx+0x10] on the fast path while reloading [esi+0x70] into eax after the virtual call on the slow path. The comparison c >= 0.0f emits fld/fcomp 0.0f/fnstsw ax/test ah, 0x1/jne, followed by a GPR copy from [esp+0x10]. Edge cases: If m_pObj is null and v9(a, b) returns false, the function returns without writing field_10; if c < 0.0f or NaN (C0=1), field_10 is left unmodified.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad[0x10];
    float field_10;
};

class Renderer {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual bool v9(uint32_t a, uint32_t b) { return false; }

    uint8_t pad[0x6C];
    SubObj* m_pObj;

    void sub_0059f520(uint32_t a, uint32_t b, float c);
};

void Renderer::sub_0059f520(uint32_t a, uint32_t b, float c) {
    if (m_pObj == 0) {
        if (v9(a, b)) {
            if (c >= 0.0f) {
                m_pObj->field_10 = c;
            }
        }
    } else {
        if (c >= 0.0f) {
            m_pObj->field_10 = c;
        }
    }
}

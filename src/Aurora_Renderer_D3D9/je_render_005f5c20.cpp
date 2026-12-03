// Function: je_render_005f5c20
// Address:  0x005f5c20 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:12.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5c20
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl helper (VA 0x005F5C20, 81 bytes, 0 callee-popped args) wrapping a render object virtual dispatch with pre/post state checks. When global flag g_bRendererActive is zero, the function returns immediately without incrementing g_nCallCounter or dereferencing obj. Otherwise it increments g_nCallCounter (compiled to `add ds:<addr>, 1` under /G7 Pentium 4 tuning), caches obj->m_pState (at RenderObj+0x04) in a local pointer kept in ESI across calls, and invokes je_render_005c88f0(0) whenever the signed 16-bit field RenderState+0xEE is < 1, both before calling RenderObj vtable slot +0xDC (index 55 via ECX=EDI) and afterward via __cdecl sibling-call optimization (`mov [esp+4], 0; jmp je_render_005c88f0`) after popping EDI/ESI. Assumes obj and obj->m_pState are non-null when g_bRendererActive != 0.
 */

#include "je_common.h"

struct RenderState {
    uint8_t m_pad00[0xee];
    int16_t m_nCount;
};

struct RenderObj {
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
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();

    RenderState *m_pState;
};

extern int32_t g_bRendererActive;
extern int32_t g_nCallCounter;
extern void je_render_005c88f0(int32_t arg);

void __cdecl sub_005f5c20(RenderObj *obj) {
    if (g_bRendererActive == 0) {
        return;
    }
    g_nCallCounter++;
    RenderState *state = obj->m_pState;
    if (state->m_nCount < 1) {
        je_render_005c88f0(0);
    }
    obj->vfn_dc();
    if (state->m_nCount < 1) {
        je_render_005c88f0(0);
    }
}

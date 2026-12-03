// Function: je_render_005f5980
// Address:  0x005f5980 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:58.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f5980
/*
 * Notes:
 * Purpose: sub_005f5980 (Aurora_Renderer_D3D9.cpp, 78 bytes) validates renderer readiness via je_render_0061d300() and queries a target interface virtual method at vtable offset +0x1c. When both checks succeed, it records the second argument in a global variable (g_param), sets a renderer state global (g_state1) to 3, invokes je_render_005cbb20() and je_render_005c9ac0(3), then sets g_state1 to 2 and clears g_state2 to 0.
 * 
 * Struct Offsets & Vtable: Parameter 1 (pTarget at [esp+0x4]) points to an object with a vtable pointer at +0x00; slot 7 at vtable offset +0x1c (28 bytes) is a zero-arg __thiscall method returning bool in AL.
 * 
 * ABI & Codegen: Uses __cdecl (plain ret) with two 32-bit stack arguments ([esp+0x4], [esp+0x8]). je_render_0061d300() and je_render_005cbb20() take no arguments, and je_render_005c9ac0(3) is __cdecl with caller-cleaned stack (add esp, 0x4). Sequential early-return ifs produce identical branch layout and register reuse (mov ecx, [esp+0x8]).
 * 
 * Edge Cases: Returns immediately without side effects if je_render_0061d300() returns 0 or if pTarget->v7() returns false; pTarget is assumed non-null whenever je_render_0061d300() succeeds.
 */

#include "je_common.h"

struct IRenderTarget {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual bool v7() { return false; }
};

extern int __cdecl je_render_0061d300();
extern void __cdecl je_render_005cbb20();
extern void __cdecl je_render_005c9ac0(int mode);

uint32_t g_param;
uint32_t g_state1;
uint32_t g_state2;

void __cdecl sub_005f5980(IRenderTarget* pTarget, uint32_t param) {
    if (!je_render_0061d300()) {
        return;
    }
    if (!pTarget->v7()) {
        return;
    }
    g_param = param;
    g_state1 = 3;
    je_render_005cbb20();
    je_render_005c9ac0(3);
    g_state1 = 2;
    g_state2 = 0;
}

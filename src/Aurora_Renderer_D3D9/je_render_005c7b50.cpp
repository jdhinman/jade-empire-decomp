// Function: je_render_005c7b50
// Address:  0x005c7b50 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:01.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7b50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp helper (VA 0x005C7B50, 84 bytes, 26 instructions) implemented as CAuroraRendererD3D9::sub_005c7b50() with 0 stack arguments (implicit __thiscall, plain ret; ECX is unused on entry and overwritten in the first case). Purpose: switches on a global uint32_t selector across cases 0..3, loads one of four global COM/D3D9 interface pointers, and invokes its zero-argument __stdcall virtual method at vtable offset +0x44 (slot 17, pushing the object pointer on the stack with callee cleanup and returning EAX). MSVC 2003 /O2 lowers the dense 0..3 switch to an unsigned bounds check (cmp eax, 3; ja) plus jump table dispatch and alternates ECX/EDX across the four case blocks. Edge cases: selector values > 3 (or negative treated as unsigned) fall through to default and return 0; valid cases 0..3 dereference the global interface pointer unconditionally without null checks.
 */

#include "je_common.h"

struct D3DResourceLike {
    virtual uint32_t __stdcall vfn_00() = 0;
    virtual uint32_t __stdcall vfn_04() = 0;
    virtual uint32_t __stdcall vfn_08() = 0;
    virtual uint32_t __stdcall vfn_0c() = 0;
    virtual uint32_t __stdcall vfn_10() = 0;
    virtual uint32_t __stdcall vfn_14() = 0;
    virtual uint32_t __stdcall vfn_18() = 0;
    virtual uint32_t __stdcall vfn_1c() = 0;
    virtual uint32_t __stdcall vfn_20() = 0;
    virtual uint32_t __stdcall vfn_24() = 0;
    virtual uint32_t __stdcall vfn_28() = 0;
    virtual uint32_t __stdcall vfn_2c() = 0;
    virtual uint32_t __stdcall vfn_30() = 0;
    virtual uint32_t __stdcall vfn_34() = 0;
    virtual uint32_t __stdcall vfn_38() = 0;
    virtual uint32_t __stdcall vfn_3c() = 0;
    virtual uint32_t __stdcall vfn_40() = 0;
    virtual uint32_t __stdcall vfn_44() = 0;
};

extern uint32_t g_nActiveSlot;
extern D3DResourceLike *g_pSlot0;
extern D3DResourceLike *g_pSlot1;
extern D3DResourceLike *g_pSlot2;
extern D3DResourceLike *g_pSlot3;

struct CAuroraRendererD3D9 {
    uint32_t sub_005c7b50();
};

uint32_t CAuroraRendererD3D9::sub_005c7b50() {
    switch (g_nActiveSlot) {
    case 0:
        return g_pSlot0->vfn_44();
    case 1:
        return g_pSlot1->vfn_44();
    case 2:
        return g_pSlot2->vfn_44();
    case 3:
        return g_pSlot3->vfn_44();
    default:
        return 0;
    }
}

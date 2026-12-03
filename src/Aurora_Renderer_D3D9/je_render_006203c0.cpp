// Function: je_render_006203c0
// Address:  0x006203c0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:33:53.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006203c0
/*
 * Notes:
 * Purpose: Type-dispatched renderer operation in Aurora_Renderer_D3D9.cpp (je_render_006203c0 / sub_006203c0). The method inspects a 32-bit type or state identifier at offset 0x00 of the receiver object (CAuroraRendererD3D9::m_typeId) and dispatches across five runtime-initialized global identifiers (g_typeId0 through g_typeId4).
 * 
 * Struct Offsets & Callees:
 * - this+0x00 (uint32_t m_typeId): Type/class discriminator read once into eax at function entry.
 * - Branch 0 (g_typeId0): calls __thiscall resolver je_render_0059d160(arg), then invokes __thiscall je_render_0061df60() on the returned CRenderTarget*.
 * - Branch 1 (g_typeId1): calls je_render_0059d150(arg), then je_render_0061df60().
 * - Branch 2 (g_typeId2): calls je_render_0059d010(arg), then je_render_0061df60().
 * - Branch 3 (g_typeId3): calls je_render_0059d100(arg), then je_render_0061df60().
 * - Branch 4 (g_typeId4): calls je_render_0059d0e0(arg), then invokes the specialized __thiscall je_render_0061dfd0() on the returned target.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope). As a 1-argument __thiscall member function, this arrives in ecx and arg at [esp+0x4], with callee cleanup (ret 0x4). Because no writes or calls occur along the comparison spine, the compiler caches [ecx] in eax across all five cmp/jne checks, reuses ecx directly as this for each resolver call, alternates eax/edx when pushing [esp+0x4], moves the returned object pointer into ecx for the chained call, and tail-duplicates ret 0x4 at the end of every branch.
 * 
 * Edge Cases & Modding Notes: If m_typeId matches none of the five globals, the function silently returns without invoking any callee. None of the five branches null-checks the pointer returned by the resolver before calling je_render_0061df60 or je_render_0061dfd0, so any custom renderer hook intercepting those resolvers must guarantee a non-null target pointer.
 */

#include "je_common.h"

extern uint32_t g_typeId0;
extern uint32_t g_typeId1;
extern uint32_t g_typeId2;
extern uint32_t g_typeId3;
extern uint32_t g_typeId4;

struct CRenderTarget {
    void Apply();
    void ApplySpecial();
};

struct CAuroraRendererD3D9 {
    uint32_t m_typeId;

    CRenderTarget* Resolve0(void* arg);
    CRenderTarget* Resolve1(void* arg);
    CRenderTarget* Resolve2(void* arg);
    CRenderTarget* Resolve3(void* arg);
    CRenderTarget* Resolve4(void* arg);

    void sub_006203c0(void* arg);
};

void CAuroraRendererD3D9::sub_006203c0(void* arg) {
    if (m_typeId == g_typeId0) {
        Resolve0(arg)->Apply();
    } else if (m_typeId == g_typeId1) {
        Resolve1(arg)->Apply();
    } else if (m_typeId == g_typeId2) {
        Resolve2(arg)->Apply();
    } else if (m_typeId == g_typeId3) {
        Resolve3(arg)->Apply();
    } else if (m_typeId == g_typeId4) {
        Resolve4(arg)->ApplySpecial();
    }
}

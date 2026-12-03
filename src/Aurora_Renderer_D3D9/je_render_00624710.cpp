// Function: je_render_00624710
// Address:  0x00624710 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:16.746Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00624710
/*
 * Notes:
 * Purpose: je_render_00624710 (sub_00624710 in Aurora_Renderer_D3D9.cpp) is a runtime type-dispatch helper on a D3D9 renderer/manager object. It reads the object's leading 32-bit type identifier and routes the single parameter to one of five specialized __thiscall lookup/accessor methods (je_render_0059d160, je_render_0059d150, je_render_0059d010, je_render_0059d100, je_render_0059d0e0), then invokes a zero-argument __thiscall method on the returned resource pointer (je_render_00620770 for the second type ID and je_render_00620450 for the other four).
 * 
 * Struct offsets & globals: Offset +0x00 of `this` (AuroraRendererD3D9::m_typeId, uint32_t) is loaded once into eax and compared against five external 32-bit global type identifiers (g_typeId0..g_typeId4).
 * 
 * ABI & codegen rationale: Declared as a non-static C++ member function returning void with one pointer-sized parameter, giving MSVC .NET 2003 __thiscall (`this` in ecx, arg at [esp+0x4], callee-cleanup `ret 0x4`). Under /O2 /Ob2 /Oi /Oy /GS /EHsc, the five-way `if / else if` cascade hoists `[ecx]` into eax once, alternates eax/edx reloads of `[esp+0x4]` across branches, forwards each getter's eax return value into ecx for the chained member call, and emits per-branch `ret 0x4` epilogues without tail-jump overhead.
 * 
 * Edge cases: Unrecognized type IDs fall through the final `jne` directly to `ret 0x4` as a no-op. Returned resource pointers are not null-checked before the chained call, so hooks or modded resource types matching any of the five globals must guarantee a non-null RenderResource instance.
 */

#include "je_common.h"

extern uint32_t g_typeId0;
extern uint32_t g_typeId1;
extern uint32_t g_typeId2;
extern uint32_t g_typeId3;
extern uint32_t g_typeId4;

struct RenderResource {
    void Apply();
    void ApplyAlt();
};

struct AuroraRendererD3D9 {
    uint32_t m_typeId;

    RenderResource* GetResource0(void* arg);
    RenderResource* GetResource1(void* arg);
    RenderResource* GetResource2(void* arg);
    RenderResource* GetResource3(void* arg);
    RenderResource* GetResource4(void* arg);

    void sub_00624710(void* arg);
};

void AuroraRendererD3D9::sub_00624710(void* arg) {
    if (m_typeId == g_typeId0) {
        GetResource0(arg)->Apply();
    } else if (m_typeId == g_typeId1) {
        GetResource1(arg)->ApplyAlt();
    } else if (m_typeId == g_typeId2) {
        GetResource2(arg)->Apply();
    } else if (m_typeId == g_typeId3) {
        GetResource3(arg)->Apply();
    } else if (m_typeId == g_typeId4) {
        GetResource4(arg)->Apply();
    }
}

// Function: je_render_005e8850
// Address:  0x005e8850 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:30.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8850
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp renderer cleanup/invalidation routine (VA 0x005E8850, 91 bytes, plain ret). First, it iterates over an array of 12-byte (0x0C) BioWare CExoArrayList<T> containers (+0x00 T* element, +0x04 int32_t num, +0x08 int32_t array_size). MSVC 7.1 (/O2) strength-reduces the outer loop by loading &g_aResourceLists[0].num into EDI, reading element at [edi-0x4], advancing EDI by 0x0C per list, and comparing against the end address; for each non-empty list it calls virtual method index 5 (vtable offset +0x14, __thiscall, 0 stack args) on each element pointer. Second, it iterates a standalone CExoArrayList<RenderPass*> global, calling a direct non-virtual __thiscall method on each element pointer. Both inner loops use signed int32 comparisons (jle/jl), so empty or negative-count lists are safely skipped, and MSVC emits 16-byte loop-header alignment padding (lea ecx, [ecx+0x0] and jmp over lea esp, [esp+0x0]).
 */

#include "je_common.h"

struct RenderResource {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void ReleaseDeviceObjects();
};

struct RenderPass {
    void Reset();
};

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;
};

extern CExoArrayList<RenderResource*> g_aResourceLists[4];
extern CExoArrayList<RenderPass*> g_aRenderPasses;

struct CAuroraRendererD3D9 {
    void sub_005e8850();
};

void CAuroraRendererD3D9::sub_005e8850() {
    for (int32_t i = 0; i < 4; ++i) {
        for (int32_t j = 0; j < g_aResourceLists[i].num; ++j) {
            g_aResourceLists[i].element[j]->ReleaseDeviceObjects();
        }
    }
    for (int32_t k = 0; k < g_aRenderPasses.num; ++k) {
        g_aRenderPasses.element[k]->Reset();
    }
}

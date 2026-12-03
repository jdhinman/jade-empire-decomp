// Function: je_render_00614140
// Address:  0x00614140 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:56:02.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614140
/*
 * Notes:
 * Purpose: CAuroraRenderPass::sub_00614140 (Aurora_Renderer_D3D9.cpp, 91 B) resets the pass state via vtable+0x8, binds a RenderSceneData descriptor, zeroes tracking fields, and submits all elements from two consecutive 12-byte dynamic arrays through vtable+0xc.
 * 
 * Struct offsets:
 * - CAuroraRenderPass (this): +0x00 vtable, +0x04 m_pScene (RenderSceneData*), +0x08 m_nField08, +0x0c m_pSubData (&pScene->sub_data at pScene+0x48c), +0x14 m_nField14, +0x20 m_nField20.
 * - RenderSceneData: +0x408 lists[0] (element ptr at +0x408, signed int32_t num at +0x40c, array_size at +0x410), +0x414 lists[1] (stride 0xc), +0x48c sub_data.
 * 
 * ABI & codegen rationale: Uses implicit __thiscall (this in ECX, 1 stack argument, ret 0x4). Scheduling m_pSubData = &pScene->sub_data before m_pScene and zeroing +0x14, +0x20, +0x08 lets MSVC 7.1 compute lea ecx,[eax+0x48c], store it, and reuse ecx via xor ecx,ecx for the zero stores. The 2-iteration loop over lists[2] strength-reduces to ebx = pScene+0x40c stepping by 0xc with ebp=2 down-counter.
 * 
 * Edge cases: pScene is assumed non-null (unconditional dereference). Signed comparison (jle/jl) on num safely skips empty or negative counts without reading element.
 */

#include "je_common.h"

struct RenderArrayList {
    void** element;
    int32_t num;
    int32_t array_size;
};

struct RenderSceneData {
    uint8_t pad00[0x408];
    RenderArrayList lists[2];
    uint8_t pad420[0x6c];
    uint32_t sub_data;
};

class CAuroraRenderPass {
public:
    virtual void VFunc0() {}
    virtual void VFunc4() {}
    virtual void Reset() {}
    virtual void ProcessItem(void* item) {}

    void sub_00614140(RenderSceneData* pScene);

    RenderSceneData* m_pScene;
    uint32_t m_nField08;
    uint32_t* m_pSubData;
    uint32_t m_nPad10;
    uint32_t m_nField14;
    uint32_t m_nPad18[2];
    uint32_t m_nField20;
};

void CAuroraRenderPass::sub_00614140(RenderSceneData* pScene) {
    Reset();
    m_pSubData = &pScene->sub_data;
    m_pScene = pScene;
    m_nField14 = 0;
    m_nField20 = 0;
    m_nField08 = 0;

    for (int32_t i = 0; i < 2; ++i) {
        for (int32_t j = 0; j < pScene->lists[i].num; ++j) {
            ProcessItem(pScene->lists[i].element[j]);
        }
    }
}

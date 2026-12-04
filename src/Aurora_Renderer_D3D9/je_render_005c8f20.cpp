// Function: je_render_005c8f20
// Address:  0x005c8f20 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:35:22.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8f20
/*
 * Notes:
 * Purpose: Counterpart to ReleaseRenderStageResources (sub_005cbb20) in Aurora_Renderer_D3D9.cpp that increments a global stage reference counter and dispatches a COM/stdcall virtual call at vtable slot +0x10 on the active render-stage resource (stages 0..3).
 * Inputs & State: Plain __cdecl free function taking no arguments (ret). Reads global integer g_nRenderStage (0..3) and increments separate global integer g_nStageRefCount (compiled to add DWORD PTR ds:<addr>, 1). Dispatches through a 4-entry jump table over g_pStageRes0..g_pStageRes3.
 * Behavior: Increments g_nStageRefCount and, when g_nRenderStage is in 0..3, loads the corresponding global interface pointer and invokes virtual slot +0x10 (__stdcall, pushing the interface pointer as this). Out-of-range stage values return immediately.
 * Modding Relevance: Paired with ReleaseRenderStageResources for managing D3D9 render-stage object acquisition/activation across the four renderer stages; useful when hooking device-lost recovery, custom shader stages, or post-process render targets in Jade Empire.
 */

#include "je_common.h"

struct IStageResource {
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual void v0c() = 0;
    virtual unsigned long __stdcall OnAcquire() = 0; // +0x10
};

extern int g_nRenderStage;
extern int g_nStageRefCount;
extern IStageResource* g_pStageRes0;
extern IStageResource* g_pStageRes1;
extern IStageResource* g_pStageRes2;
extern IStageResource* g_pStageRes3;

void AcquireRenderStageResources() {
    g_nStageRefCount++;
    switch (g_nRenderStage) {
    case 0:
        g_pStageRes0->OnAcquire();
        break;
    case 1:
        g_pStageRes1->OnAcquire();
        break;
    case 2:
        g_pStageRes2->OnAcquire();
        break;
    case 3:
        g_pStageRes3->OnAcquire();
        break;
    }
}

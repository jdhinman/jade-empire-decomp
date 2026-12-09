// Function: je_render_005cb7e0
// Address:  0x005cb7e0 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:10:59.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cb7e0
/*
 * Notes:
 * ReleaseRenderTargetResources (0x005cb7e0, 196 bytes) tears down Direct3D render-target and post-processing COM surfaces in Jade Empire's rendering subsystem (typically called on device lost or renderer shutdown).
 * 
 * Parameters & Key Offsets:
 * - Void free function taking no parameters and returning void.
 * - Operates on ten global Direct3D IUnknown-derived COM pointers (virtual slot 2, +0x08, `__stdcall Release()`):
 *   - Three independently null-checked primary surfaces: g_pDepthSurface (0x0076f8e4), g_pColorSurface (0x0076f8ec), g_pStencilSurface (0x0076f8f4).
 *   - Seven grouped post-process surfaces: g_pPostProcessSurface0..6 (0x0076f8c0, 0x0076f8c4, 0x0076f8c8, 0x0076f8cc, 0x0076f8d0, 0x0076f8d4, 0x0076f8d8).
 * - Invokes ShutdownRenderPipelineState (0x005c89b0) between the two release groups.
 * 
 * Algorithm & Side Effects:
 * 1. For each of the three primary surfaces, if non-null calls `Release()` and clears the global pointer to null.
 * 2. Calls `ShutdownRenderPipelineState()` to release auxiliary pipeline allocations.
 * 3. If `g_pPostProcessSurface0` is non-null, releases and nulls all seven post-process surfaces in order: 0, 1, 2, 6, 5, 4, 3 (assuming all seven are allocated atomically as a set).
 * 
 * Codegen Notes:
 * Keeping `xor esi, esi` in a callee-saved zero register lets MSVC 7.1 compare `cmp eax, esi` and interleave `mov g_pPrev, esi` with loading the next COM pointer `mov eax, g_pNext` across all 63 instructions.
 */

#include "je_common.h"

struct IUnknownRef {
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release(); // +0x08
};

extern IUnknownRef* g_pDepthSurface;
extern IUnknownRef* g_pColorSurface;
extern IUnknownRef* g_pStencilSurface;

extern IUnknownRef* g_pPostProcessSurface0;
extern IUnknownRef* g_pPostProcessSurface1;
extern IUnknownRef* g_pPostProcessSurface2;
extern IUnknownRef* g_pPostProcessSurface3;
extern IUnknownRef* g_pPostProcessSurface4;
extern IUnknownRef* g_pPostProcessSurface5;
extern IUnknownRef* g_pPostProcessSurface6;

extern void ShutdownRenderPipelineState();

void ReleaseRenderTargetResources() {
    if (g_pDepthSurface != 0) {
        g_pDepthSurface->Release();
        g_pDepthSurface = 0;
    }
    if (g_pColorSurface != 0) {
        g_pColorSurface->Release();
        g_pColorSurface = 0;
    }
    if (g_pStencilSurface != 0) {
        g_pStencilSurface->Release();
        g_pStencilSurface = 0;
    }

    ShutdownRenderPipelineState();

    if (g_pPostProcessSurface0 != 0) {
        g_pPostProcessSurface0->Release();
        g_pPostProcessSurface0 = 0;
        g_pPostProcessSurface1->Release();
        g_pPostProcessSurface1 = 0;
        g_pPostProcessSurface2->Release();
        g_pPostProcessSurface2 = 0;
        g_pPostProcessSurface6->Release();
        g_pPostProcessSurface6 = 0;
        g_pPostProcessSurface5->Release();
        g_pPostProcessSurface5 = 0;
        g_pPostProcessSurface4->Release();
        g_pPostProcessSurface4 = 0;
        g_pPostProcessSurface3->Release();
        g_pPostProcessSurface3 = 0;
    }
}

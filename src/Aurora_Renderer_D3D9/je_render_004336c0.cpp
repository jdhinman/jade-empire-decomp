// Function: je_render_004336c0
// Address:  0x004336c0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:41:35.757Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004336c0
/*
 * Notes:
 * Role & Subsystem:
 * Render-pass dispatch method (`CAuroraRendererContext::ExecuteRenderPass`) in `Aurora_Renderer_D3D9.cpp` that conditionally runs an auxiliary/overlay render layer based on a global engine configuration query and unconditionally dispatches the primary scene pass.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to `CAuroraRendererContext`.
 * - `g_pAuroraRenderConfig` (`0x0076C924`): global singleton pointer queried via `IsFeatureEnabled()` (`0x004092A0`).
 * - `this + 0x08`: `m_pOverlayLayer` (`CAuroraRenderLayer*`), invoked via `Render()` (`0x0044A8D0`) when the global query returns non-zero.
 * - `this + 0x10`: `m_pMainPass` (`CAuroraScenePass*`), invoked unconditionally via tail-call `Render()` (`0x004478B0`).
 * 
 * Algorithm & Side Effects:
 * Saves `this` in `ESI`, loads the global config pointer from `0x0076C924` into `ECX`, and calls `IsFeatureEnabled()` (`0x004092A0`). If the return value in `EAX` is non-zero, loads `m_pOverlayLayer` from `[esi + 0x08]` into `ECX` and invokes `Render()` (`0x0044A8D0`). Regardless of whether the conditional pass ran, loads `m_pMainPass` from `[esi + 0x10]` into `ECX`, restores `ESI`, and transfers control directly to `CAuroraScenePass::Render()` (`0x004478B0`) via tail jump.
 * 
 * Edge Cases & Invariants:
 * Assumes `g_pAuroraRenderConfig` (`0x0076C924`), `m_pMainPass` (`this + 0x10`), and (when enabled) `m_pOverlayLayer` (`this + 0x08`) are all non-null initialized pointers.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `this` is preserved in `ESI` across the two calls, `test eax, eax; je` skips the conditional `m_pOverlayLayer->Render()` block, and the final void `__thiscall` with zero stack arguments is tail-call optimized (`pop esi; jmp <rel>`) with zero local stack frame.
 */

#include "je_common.h"

class CAuroraRenderConfig {
public:
    int32_t IsFeatureEnabled();
};

extern CAuroraRenderConfig* g_pAuroraRenderConfig;

class CAuroraRenderLayer {
public:
    void Render();
};

class CAuroraScenePass {
public:
    void Render();
};

class CAuroraRendererContext {
public:
    unsigned char m_aHeader[0x8];
    CAuroraRenderLayer* m_pOverlayLayer;
    uint32_t m_nReserved;
    CAuroraScenePass* m_pMainPass;

    void ExecuteRenderPass();
};

void CAuroraRendererContext::ExecuteRenderPass() {
    if (g_pAuroraRenderConfig->IsFeatureEnabled()) {
        m_pOverlayLayer->Render();
    }
    m_pMainPass->Render();
}

// Function: je_render_005e70a0
// Address:  0x005e70a0 (448 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:38:36.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e70a0
/*
 * Notes:
 * `CAuroraRendererD3D9::RenderSceneFrame` (VA `0x005e70a0`, 448 bytes, `Aurora_Renderer_D3D9.cpp`) orchestrates the full per-frame 3D scene and post-processing render pipeline for the Direct3D 9 Aurora renderer.
 * 
 * ### Struct Layout & Key Fields
 * - `this+0x10`: `CPostProcessController m_PostProcessController` — embedded polymorphic subobject whose virtual method at vtable `+0x08` (`IsAlternateModeActive`) selects between post-process bitmasks `0x8C` and `0x8D`.
 * - `this+0x2C`, `+0x30`, `+0x34`: `m_pRenderTarget0`, `m_pRenderTarget1`, `m_pRenderTarget2` — refcounted offscreen surface pointers bound prior to post-process resolution.
 * - `this+0x48`: `SRenderPassParams m_aPassParams[5]` (stride `0x0C` bytes: `+0x48`, `+0x54`, `+0x60`, `+0x6C`, `+0x78`) — per-pass configuration blocks passed to `SetupSceneViewport` (vtable `+0x138`) and `ApplyRenderPassState` (vtable `+0x140`, indices `0`–`4`).
 * 
 * ### Pipeline & Side Effects
 * 1. Configures pass 0 (`SetupSceneViewport` + `ApplyRenderPassState(0, &m_aPassParams[0])`) inside a profiling bracket (`SetRenderProfileActive`), then conditionally invokes `RenderOpaqueGeometry` (vtable `+0x118`) when `g_bRenderPrimaryScene` (`0x75ed38`) is non-zero.
 * 2. Applies passes 1 and 2 and runs `RenderLightingPass` (vtable `+0x164`). If `g_bDeferTranslucentPass` (`0x79e23c`) is zero, `RenderTranslucentGeometry` (vtable `+0x124`) runs here; otherwise it is deferred until after the initial post-process resolve.
 * 3. Applies pass 3, binds the three offscreen targets (`SetPostProcessTarget0..2`), invokes `FlushRenderStageHook`, resolves targets (`ResolvePostProcessTargets`, vtable `+0x15c`), executes post-process pass `0x100`, and resets post-process state.
 * 4. Applies pass 4, runs deferred translucency if enabled, renders effects (`RenderEffectsPass`, vtable `+0x128`), restores scene state (vtable `+0x144`), and runs post-process pass `0x12`.
 * 5. Inline-disables D3D9 fog (`D3DRS_FOGENABLE` via `g_nFogEnableState` at `0x708cd8`, guarded against `0x7FFFFFFF`) through `g_pDx9Context->m_pDevice->SetRenderState` (`IDirect3DDevice9` vtable `+0xE4`), validates the HRESULT via `Dx9CheckResult` (`..\commoninclude\Lti\Dx9_State.h:111`), and clears `g_aRenderStateCache[state]`.
 * 6. Renders UI (`RenderInterfacePass`, vtable `+0x120`), computes final post-process flags (`0x8C` or `0x8D`, OR'd with `0x20` while clearing one-shot `g_bForcePostProcessFlush` at `0x79e12c`), runs `ExecutePostProcessPass` and `ResetPostProcessState`, and tail-calls `FinishFrame` (vtable `+0x5c`).
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy`: `&m_aPassParams[0]` is CSE-cached in `edi`, consecutive `__cdecl` stack cleanups are batched (`add esp, 0x10` / `0x08`), `IDirect3DDevice9::SetRenderState` uses `__stdcall` callee cleanup, and `FinishFrame` compiles to a direct tail jump (`jmp DWORD PTR [edx+0x5c]`).
 */

struct SRenderPassParams {
    unsigned int m_nData0;
    unsigned int m_nData1;
    unsigned int m_nData2;
};

struct IDirect3DDevice9 {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual long __stdcall SetRenderState(unsigned int uState, unsigned int uValue) = 0;
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5E8];
    IDirect3DDevice9* m_pDevice;
};

struct CPostProcessController {
    virtual void Slot00();
    virtual void Slot01();
    virtual bool IsAlternateModeActive();
};

struct CPostProcessSurface;

extern "C" {
    void SetRenderProfileActive(bool bActive);
    void SetPostProcessTarget0(CPostProcessSurface* pSurface);
    void SetPostProcessTarget1(CPostProcessSurface* pSurface);
    void SetPostProcessTarget2(CPostProcessSurface* pSurface);
    void FlushRenderStageHook();
    void ExecutePostProcessPass(unsigned int uFlags);
    void ResetPostProcessState();
    bool Dx9CheckResult(long hr, const char* pszFile, int nLine);
}

extern int g_bRenderPrimaryScene;
extern int g_bDeferTranslucentPass;
extern bool g_bForcePostProcessFlush;
extern unsigned int g_nFogEnableState;
extern CDx9RenderContext* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];

class CAuroraRendererD3D9 {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void FinishFrame() = 0;               // +0x5c
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot3A() = 0;
    virtual void Slot3B() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot3D() = 0;
    virtual void Slot3E() = 0;
    virtual void Slot3F() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void RenderOpaqueGeometry() = 0;      // +0x118
    virtual void Slot47() = 0;
    virtual void RenderInterfacePass() = 0;       // +0x120
    virtual void RenderTranslucentGeometry() = 0; // +0x124
    virtual void RenderEffectsPass() = 0;         // +0x128
    virtual void Slot4B() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot4D() = 0;
    virtual void SetupSceneViewport(SRenderPassParams* pParams) = 0; // +0x138
    virtual void Slot4F() = 0;
    virtual void ApplyRenderPassState(int nPass, SRenderPassParams* pParams) = 0; // +0x140
    virtual void RestoreSceneRenderState() = 0;   // +0x144
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void ResolvePostProcessTargets() = 0; // +0x15c
    virtual void Slot58() = 0;
    virtual void RenderLightingPass() = 0;        // +0x164

    void RenderSceneFrame();

    unsigned char m_pad04[0x0C];
    CPostProcessController m_PostProcessController; // +0x10
    unsigned char m_pad14[0x18];
    CPostProcessSurface* m_pRenderTarget0;          // +0x2c
    CPostProcessSurface* m_pRenderTarget1;          // +0x30
    CPostProcessSurface* m_pRenderTarget2;          // +0x34
    unsigned char m_pad38[0x10];
    SRenderPassParams m_aPassParams[5];             // +0x48
};

void CAuroraRendererD3D9::RenderSceneFrame() {
    SetRenderProfileActive(true);
    SetupSceneViewport(&m_aPassParams[0]);
    ApplyRenderPassState(0, &m_aPassParams[0]);
    SetRenderProfileActive(false);

    if (g_bRenderPrimaryScene) {
        RenderOpaqueGeometry();
    }

    SetRenderProfileActive(true);
    ApplyRenderPassState(1, &m_aPassParams[1]);
    ApplyRenderPassState(2, &m_aPassParams[2]);
    RenderLightingPass();

    if (!g_bDeferTranslucentPass) {
        RenderTranslucentGeometry();
    }

    ApplyRenderPassState(3, &m_aPassParams[3]);
    SetRenderProfileActive(false);

    SetPostProcessTarget0(m_pRenderTarget0);
    SetPostProcessTarget1(m_pRenderTarget1);
    SetPostProcessTarget2(m_pRenderTarget2);
    FlushRenderStageHook();

    ResolvePostProcessTargets();
    ExecutePostProcessPass(0x100);
    ResetPostProcessState();

    SetRenderProfileActive(true);
    ApplyRenderPassState(4, &m_aPassParams[4]);
    SetRenderProfileActive(false);

    if (g_bDeferTranslucentPass) {
        RenderTranslucentGeometry();
    }

    RenderEffectsPass();
    RestoreSceneRenderState();
    ExecutePostProcessPass(0x12);

    unsigned int uFogState = g_nFogEnableState;
    if (uFogState != 0x7FFFFFFF) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(uFogState, 0);
        Dx9CheckResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[uFogState] = 0;
    }

    RenderInterfacePass();

    unsigned int uFlags = 0x8C;
    if (m_PostProcessController.IsAlternateModeActive()) {
        uFlags = 0x8D;
    }
    if (g_bForcePostProcessFlush) {
        uFlags |= 0x20;
        g_bForcePostProcessFlush = false;
    }

    ExecutePostProcessPass(uFlags);
    ResetPostProcessState();
    FinishFrame();
}

// Function: je_render_00632310
// Address:  0x00632310 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:45:48.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632310
/*
 * Notes:
 * Resets core Direct3D 9 render states and Aurora LTI pipeline state caches to their default rendering configuration (`ResetDefaultRenderStates`).
 * 
 * Subsystem & Globals:
 * - Part of the Direct3D 9 renderer state layer (`Aurora_Renderer_D3D9.cpp` / `..\commoninclude\Lti\Dx9_State.h`, line 111).
 * - `g_pDx9Context` (`0x0076ea40`) points to the active D3D9 render context, holding `IDirect3DDevice9* m_pDevice` at offset `+0x5e8`.
 * - `g_aRenderStateCache` (`0x0076ccb8`) mirrors the last value written for each `D3DRENDERSTATETYPE` index (`state * 4`).
 * - `g_nAlphaTestRenderState` (`0x00708cd4`, value `15` / `D3DRS_ALPHATESTENABLE`) and `g_nLightingRenderState` (`0x00708ce4`, value `137` / `D3DRS_LIGHTING`) map engine state IDs to D3D9 render state enums, using `0x7fffffff` (`D3DRS_FORCE_DWORD`) as an unsupported-state sentinel.
 * 
 * Algorithm & Side Effects:
 * 1. Enables depth writes (`D3DRS_ZWRITEENABLE` = 14, value 1) via `IDirect3DDevice9::SetRenderState` (vtable offset `+0xe4`), checks the returned `HRESULT` with `CheckDx9HResult`, and updates `g_aRenderStateCache[14] = 1`.
 * 2. Resets blend mode (`0x005c7a80(0, 1)`), pass configuration (`0x005d2b70(33, 0, 0, 0, 0, 0)`), cull/state flag (`0x005c8840(1)`), and depth/stencil mode (`0x005c88f0(2)`).
 * 3. Guards each table-mapped render state against `0x7fffffff` before forwarding `1` to `SetRenderState`, verifying the `HRESULT`, and caching the written value.
 * 
 * Compiler Codegen Notes:
 * - Reusing a single `uint32_t state` local across the two sentinel-guarded blocks causes MSVC 7.1 to allocate `esi` directly before each `cmp esi, 0x7fffffff`, avoiding scratch-to-callee-saved copies inside the branch.
 * - Binding the `SetRenderState` return value to a local `long hr` prevents MSVC from hoisting `push 0x6f` and `push szFile` ahead of the virtual call.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual long __stdcall Method00() = 0;
    virtual long __stdcall Method01() = 0;
    virtual long __stdcall Method02() = 0;
    virtual long __stdcall Method03() = 0;
    virtual long __stdcall Method04() = 0;
    virtual long __stdcall Method05() = 0;
    virtual long __stdcall Method06() = 0;
    virtual long __stdcall Method07() = 0;
    virtual long __stdcall Method08() = 0;
    virtual long __stdcall Method09() = 0;
    virtual long __stdcall Method10() = 0;
    virtual long __stdcall Method11() = 0;
    virtual long __stdcall Method12() = 0;
    virtual long __stdcall Method13() = 0;
    virtual long __stdcall Method14() = 0;
    virtual long __stdcall Method15() = 0;
    virtual long __stdcall Method16() = 0;
    virtual long __stdcall Method17() = 0;
    virtual long __stdcall Method18() = 0;
    virtual long __stdcall Method19() = 0;
    virtual long __stdcall Method20() = 0;
    virtual long __stdcall Method21() = 0;
    virtual long __stdcall Method22() = 0;
    virtual long __stdcall Method23() = 0;
    virtual long __stdcall Method24() = 0;
    virtual long __stdcall Method25() = 0;
    virtual long __stdcall Method26() = 0;
    virtual long __stdcall Method27() = 0;
    virtual long __stdcall Method28() = 0;
    virtual long __stdcall Method29() = 0;
    virtual long __stdcall Method30() = 0;
    virtual long __stdcall Method31() = 0;
    virtual long __stdcall Method32() = 0;
    virtual long __stdcall Method33() = 0;
    virtual long __stdcall Method34() = 0;
    virtual long __stdcall Method35() = 0;
    virtual long __stdcall Method36() = 0;
    virtual long __stdcall Method37() = 0;
    virtual long __stdcall Method38() = 0;
    virtual long __stdcall Method39() = 0;
    virtual long __stdcall Method40() = 0;
    virtual long __stdcall Method41() = 0;
    virtual long __stdcall Method42() = 0;
    virtual long __stdcall Method43() = 0;
    virtual long __stdcall Method44() = 0;
    virtual long __stdcall Method45() = 0;
    virtual long __stdcall Method46() = 0;
    virtual long __stdcall Method47() = 0;
    virtual long __stdcall Method48() = 0;
    virtual long __stdcall Method49() = 0;
    virtual long __stdcall Method50() = 0;
    virtual long __stdcall Method51() = 0;
    virtual long __stdcall Method52() = 0;
    virtual long __stdcall Method53() = 0;
    virtual long __stdcall Method54() = 0;
    virtual long __stdcall Method55() = 0;
    virtual long __stdcall Method56() = 0;
    virtual long __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
};

struct CDx9RenderContext {
    uint8_t m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9RenderContext* g_pDx9Context;
extern uint32_t g_aRenderStateCache[256];
extern uint32_t g_nAlphaTestRenderState;
extern uint32_t g_nLightingRenderState;

extern "C" {
    void CheckDx9HResult(long hr, const char* szFile, int nLine);
    void SetRenderBlendMode(uint32_t nMode, uint32_t nEnable);
    void SetRenderPassConfig(uint32_t nPassType, uint32_t nArg1, uint32_t nArg2, uint32_t nArg3, uint32_t nArg4, uint32_t nArg5);
    void SetRenderCullState(uint32_t nState);
    void SetRenderDepthFunc(uint32_t nFunc);
}

static inline void ApplyDx9RenderState(uint32_t state, uint32_t value) {
    if (state != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(state, value);
        CheckDx9HResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[state] = value;
    }
}

void ResetDefaultRenderStates() {
    ApplyDx9RenderState(14, 1);
    SetRenderBlendMode(0, 1);
    SetRenderPassConfig(33, 0, 0, 0, 0, 0);
    SetRenderCullState(1);
    SetRenderDepthFunc(2);

    uint32_t state = g_nAlphaTestRenderState;
    if (state != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(state, 1);
        CheckDx9HResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[state] = 1;
    }

    state = g_nLightingRenderState;
    if (state != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(state, 1);
        CheckDx9HResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[state] = 1;
    }
}

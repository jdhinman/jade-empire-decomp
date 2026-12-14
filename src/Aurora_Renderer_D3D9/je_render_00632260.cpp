// Function: je_render_00632260
// Address:  0x00632260 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:54:05.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00632260
/*
 * Notes:
 * Subsystem: Direct3D 9 Rendering / Lti Render Pipeline Reset (`ResetDx9RenderPipeline`).
 * 
 * Role:
 * Resets core Direct3D 9 fixed-function render states back to engine defaults after a custom rendering pass. Disables lighting and alpha testing when their mapped render-state indices are valid (not `0x7fffffff`), updates the shadow render-state cache, sets clockwise backface culling (`2`) and depth buffering (`1`), and restores the default texture-stage blend configuration (`0x21`).
 * 
 * Parameters & Key Offsets:
 * - Takes no arguments (`__cdecl void()`, plain `ret`).
 * - Globals:
 *   - `g_nLightingStateIndex` (`0x708ce4`, value `0x89` = `D3DRS_LIGHTING`).
 *   - `g_nAlphaTestStateIndex` (`0x708cd4`, value `0x0f` = `D3DRS_ALPHATESTENABLE`).
 *   - `g_pDx9Context` (`0x76ea40`): `+0x5e8` = `IDirect3DDevice9*` (vtable `+0xe4` = `SetRenderState`).
 *   - `g_aRenderStateCache` (`0x76ccb8`): shadow table updated at `g_aRenderStateCache[nState] = 0`.
 * - Helper callees: `CheckDx9Error` (`0x596e00`, `"..\\commoninclude\\Lti\\Dx9_State.h":111`), `SetCullModeState(2)` (`0x5c8840`), `SetDepthEnableState(1)` (`0x5c88f0`), `SetTextureStageBlend(0x21, 1, 0, 0, 0, 0)` (`0x5d2b70`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nStateA = g_nLightingStateIndex`; if `!= 0x7fffffff`, calls `SetRenderState(nStateA, 0)`, checks `HRESULT`, and zeroes `g_aRenderStateCache[nStateA]`.
 * 2. Repeats the same sequence for `nStateB = g_nAlphaTestStateIndex`.
 * 3. Invokes `SetCullModeState(2)`, `SetDepthEnableState(1)`, and `SetTextureStageBlend(0x21, 1, 0, 0, 0, 0)`.
 * 
 * Edge Cases & Codegen:
 * - Safely skips unsupported render states marked with the `0x7fffffff` sentinel.
 * - Caching each global state index in a local variable lets MSVC 7.1 `/O2` hold it in `ESI` across `SetRenderState` and `CheckDx9Error` into the shadow-table store.
 */

struct IDirect3DDevice9 {
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad30(); virtual void Pad31();
    virtual void Pad32(); virtual void Pad33(); virtual void Pad34(); virtual void Pad35();
    virtual void Pad36(); virtual void Pad37(); virtual void Pad38(); virtual void Pad39();
    virtual void Pad40(); virtual void Pad41(); virtual void Pad42(); virtual void Pad43();
    virtual void Pad44(); virtual void Pad45(); virtual void Pad46(); virtual void Pad47();
    virtual void Pad48(); virtual void Pad49(); virtual void Pad50(); virtual void Pad51();
    virtual void Pad52(); virtual void Pad53(); virtual void Pad54(); virtual void Pad55();
    virtual void Pad56();
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0;
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9Context;
extern unsigned long g_aRenderStateCache[256];
extern unsigned long g_nLightingStateIndex;
extern unsigned long g_nAlphaTestStateIndex;

extern void __cdecl CheckDx9Error(long hr, const char* szFile, int nLine);
extern void __cdecl SetCullModeState(int nMode);
extern void __cdecl SetDepthEnableState(int bEnable);
extern void __cdecl SetTextureStageBlend(int nOp, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5);

static inline void SetDx9RenderStateChecked(unsigned long nState, unsigned long nValue) {
    unsigned long nCached = nState;
    if (nCached != 0x7fffffff) {
        long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(nCached, nValue);
        CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[nCached] = nValue;
    }
}

void __cdecl ResetDx9RenderPipeline() {
    unsigned long nStateA = g_nLightingStateIndex;
    if (nStateA != 0x7fffffff) {
        long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(nStateA, 0);
        CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[nStateA] = 0;
    }
    unsigned long nStateB = g_nAlphaTestStateIndex;
    if (nStateB != 0x7fffffff) {
        long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(nStateB, 0);
        CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
        g_aRenderStateCache[nStateB] = 0;
    }
    SetCullModeState(2);
    SetDepthEnableState(1);
    SetTextureStageBlend(0x21, 1, 0, 0, 0, 0);
}

// Function: je_render_0067f280
// Address:  0x0067f280 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:12:23.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067f280
/*
 * Notes:
 * Subsystem: Direct3D 9 Rendering / Lti State Management (`CRenderOverlayPass::EndPass`).
 * 
 * Role:
 * Tears down a Direct3D 9 overlay render pass by restoring default culling and depth-buffering render states on the global DX9 device, updating the cached render-state shadow table, clearing the pass active flag, and freeing the temporary mesh/buffer resource owned by the pass.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CRenderOverlayPass*`):
 *   - `+0x2c`: `int m_bActive` — cleared to `0` unconditionally.
 *   - `+0x30`: `CRenderMeshResource* m_pResource` — heap-allocated resource destroyed via non-virtual destructor + `operator delete` if non-null, then nulled.
 * - Global `g_pDx9Context` (`0x76ea40`):
 *   - `+0x5e8`: `IDirect3DDevice9* m_pD3DDevice` (vtable `+0xe4` = slot 57 `SetRenderState`).
 * - Global `g_aRenderStateCache` (`0x76ccb8`): shadow table updated at indices `22` (`0x76cd10`) and `7` (`0x76ccd4`).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes `IDirect3DDevice9::SetRenderState(D3DRS_CULLMODE /* 22 * /, D3DCULL_CW /* 2 * /)`, validates the returned `HRESULT` through the DX9 error checker with `"../commoninclude\\Lti\\Dx9_State.h"` line `111`, and writes `2` to `g_aRenderStateCache[22]`.
 * 2. Invokes `IDirect3DDevice9::SetRenderState(D3DRS_ZENABLE /* 7 * /, D3DZB_TRUE /* 1 * /)`, validates the `HRESULT` at the same header/line, and writes `1` to `g_aRenderStateCache[7]`.
 * 3. Clears `m_bActive` to `0`, conditionally invokes `delete m_pResource` when non-null, and sets `m_pResource = 0`.
 * 
 * Edge Cases & Codegen:
 * - Safely handles a null `m_pResource` pointer by skipping destructor and deallocation calls.
 * - MSVC 7.1 `/O2` inlines both `SetDx9RenderState` helper calls, hoists `m_pResource` into `edi` before clearing `m_bActive`, and schedules the shadow-table stores adjacent to the `add esp, 0xc` stack cleanup.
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

extern void __cdecl CheckDx9Error(long hr, const char* szFile, int nLine);

static inline void SetDx9RenderState(unsigned long nState, unsigned long nValue) {
    long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(nState, nValue);
    CheckDx9Error(hr, "../commoninclude\\Lti\\Dx9_State.h", 111);
    g_aRenderStateCache[nState] = nValue;
}

class CRenderMeshResource {
public:
    ~CRenderMeshResource();
};

class CRenderOverlayPass {
public:
    unsigned char m_pad00[0x2c];
    int m_bActive;
    CRenderMeshResource* m_pResource;

    void EndPass();
};

void CRenderOverlayPass::EndPass() {
    SetDx9RenderState(22, 2);
    SetDx9RenderState(7, 1);

    this->m_bActive = 0;
    if (this->m_pResource != 0) {
        delete this->m_pResource;
    }
    this->m_pResource = 0;
}

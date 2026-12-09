// Function: je_render_005e9ad0
// Address:  0x005e9ad0 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:08:27.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9ad0
/*
 * Notes:
 * Resets the Direct3D stencil write mask to `0xff`, clears the stencil buffer to `0`, and—when stencil shadow volumes are enabled—collects shadow casters and renders their shadow volumes inside a begin/end shadow pass.
 * 
 * Subsystem & Role:
 * Part of the Aurora Direct3D 9 shadow-volume renderer (`CAurRenderDx::ClearStencilAndRenderShadows`, `aurrenderdx.cpp`). Prepares a clean stencil buffer every frame before executing the shadow-volume rendering pass.
 * 
 * Parameters & Globals:
 * - `this`: `CAurRenderDx*` with virtual `CollectShadowCasters(CShadowCasterList*)` at vtable `+0x160`.
 * - Globals:
 *   - `g_pRenderContext` (`0x76ea40`) -> `IDirect3DDevice9* m_pDevice` (`+0x5e8`, `SetRenderState` at vtable `+0xe4`)
 *   - `g_pD3DDevice` (`0x76f4f8`, `Clear` at vtable `+0xac`)
 *   - `g_nClearColor` (`0x76f880`), `g_nClearStencilValue` (`0x76f884`), `g_nCachedStencilMask` (`0x76cda4`)
 *   - `g_bEnableShadowVolumes` (`0x75ed34`), `g_shadowCasterList` (`0x79e87c` data, `0x79e880` count).
 * 
 * Algorithm & Side Effects:
 * 1. Sets `g_nClearStencilValue = 0`, calls `SetRenderState(D3DRS_STENCILWRITEMASK=0x3b, 0xff)`, validates HRESULT (`Dx9_State.h:0x6f`), and updates `g_nCachedStencilMask = 0xff`.
 * 2. Calls `g_pD3DDevice->Clear(0, NULL, D3DCLEAR_STENCIL=4, g_nClearColor, 1.0f, g_nClearStencilValue)` and validates HRESULT (`aurrenderdx.cpp:0x59`).
 * 3. If `g_bEnableShadowVolumes != 0`, invokes `CollectShadowCasters(&g_shadowCasterList)`, `BeginShadowPass()` (`0x632260`), renders each caster via `RenderShadowVolume()` (`0x63cc20`), and tail-calls `EndShadowPass()` (`0x632310`).
 * 
 * Edge Cases & Invariants:
 * - When `g_bEnableShadowVolumes == 0`, clears the stencil buffer and returns immediately without collecting or drawing shadow casters.
 * 
 * Compiler Codegen:
 * MSVC 7.1 converts `EndShadowPass()` into a sibling tail jump (`pop esi; jmp 0x632310`) and reuses `esi` for the shadow-caster loop index once `this` is no longer needed.
 */

struct ID3DDevice9Stub {
    virtual long __stdcall V00() = 0; virtual long __stdcall V04() = 0; virtual long __stdcall V08() = 0; virtual long __stdcall V0C() = 0;
    virtual long __stdcall V10() = 0; virtual long __stdcall V14() = 0; virtual long __stdcall V18() = 0; virtual long __stdcall V1C() = 0;
    virtual long __stdcall V20() = 0; virtual long __stdcall V24() = 0; virtual long __stdcall V28() = 0; virtual long __stdcall V2C() = 0;
    virtual long __stdcall V30() = 0; virtual long __stdcall V34() = 0; virtual long __stdcall V38() = 0; virtual long __stdcall V3C() = 0;
    virtual long __stdcall V40() = 0; virtual long __stdcall V44() = 0; virtual long __stdcall V48() = 0; virtual long __stdcall V4C() = 0;
    virtual long __stdcall V50() = 0; virtual long __stdcall V54() = 0; virtual long __stdcall V58() = 0; virtual long __stdcall V5C() = 0;
    virtual long __stdcall V60() = 0; virtual long __stdcall V64() = 0; virtual long __stdcall V68() = 0; virtual long __stdcall V6C() = 0;
    virtual long __stdcall V70() = 0; virtual long __stdcall V74() = 0; virtual long __stdcall V78() = 0; virtual long __stdcall V7C() = 0;
    virtual long __stdcall V80() = 0; virtual long __stdcall V84() = 0; virtual long __stdcall V88() = 0; virtual long __stdcall V8C() = 0;
    virtual long __stdcall V90() = 0; virtual long __stdcall V94() = 0; virtual long __stdcall V98() = 0; virtual long __stdcall V9C() = 0;
    virtual long __stdcall VA0() = 0; virtual long __stdcall VA4() = 0; virtual long __stdcall VA8() = 0;
    virtual long __stdcall Clear(unsigned int nCount, const void* pRects, unsigned int nFlags, unsigned int nColor, float fZ, unsigned int nStencil) = 0;
    virtual long __stdcall VB0() = 0; virtual long __stdcall VB4() = 0; virtual long __stdcall VB8() = 0; virtual long __stdcall VBC() = 0;
    virtual long __stdcall VC0() = 0; virtual long __stdcall VC4() = 0; virtual long __stdcall VC8() = 0; virtual long __stdcall VCC() = 0;
    virtual long __stdcall VD0() = 0; virtual long __stdcall VD4() = 0; virtual long __stdcall VD8() = 0; virtual long __stdcall VDC() = 0;
    virtual long __stdcall VE0() = 0;
    virtual long __stdcall SetRenderState(unsigned int nState, unsigned int nValue) = 0;
};

struct CRenderDeviceContext {
    unsigned char m_pad00[0x5e8];
    ID3DDevice9Stub* m_pDevice;
};

class CShadowCasterNode {
public:
    void RenderShadowVolume();
};

struct CShadowCasterList {
    CShadowCasterNode** m_pData;
    int m_nCount;
};

extern CRenderDeviceContext* g_pRenderContext;
extern ID3DDevice9Stub* g_pD3DDevice;
extern unsigned int g_nClearColor;
extern unsigned int g_nClearStencilValue;
extern unsigned int g_nCachedStencilMask;
extern int g_bEnableShadowVolumes;
extern CShadowCasterList g_shadowCasterList;

extern "C" {
    void CheckD3DResult(long hr, const char* szFile, int nLine);
    void BeginShadowPass();
    void EndShadowPass();
}

class CAurRenderDx {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual void VC0() = 0; virtual void VC4() = 0; virtual void VC8() = 0; virtual void VCC() = 0;
    virtual void VD0() = 0; virtual void VD4() = 0; virtual void VD8() = 0; virtual void VDC() = 0;
    virtual void VE0() = 0; virtual void VE4() = 0; virtual void VE8() = 0; virtual void VEC() = 0;
    virtual void VF0() = 0; virtual void VF4() = 0; virtual void VF8() = 0; virtual void VFC() = 0;
    virtual void V100() = 0; virtual void V104() = 0; virtual void V108() = 0; virtual void V10C() = 0;
    virtual void V110() = 0; virtual void V114() = 0; virtual void V118() = 0; virtual void V11C() = 0;
    virtual void V120() = 0; virtual void V124() = 0; virtual void V128() = 0; virtual void V12C() = 0;
    virtual void V130() = 0; virtual void V134() = 0; virtual void V138() = 0; virtual void V13C() = 0;
    virtual void V140() = 0; virtual void V144() = 0; virtual void V148() = 0; virtual void V14C() = 0;
    virtual void V150() = 0; virtual void V154() = 0; virtual void V158() = 0; virtual void V15C() = 0;
    virtual void CollectShadowCasters(CShadowCasterList* pList) = 0;

    void ClearStencilAndRenderShadows();
};

void CAurRenderDx::ClearStencilAndRenderShadows() {
    g_nClearStencilValue = 0;
    long hr = g_pRenderContext->m_pDevice->SetRenderState(0x3b, 0xff);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_nCachedStencilMask = 0xff;

    hr = g_pD3DDevice->Clear(0, 0, 4, g_nClearColor, 1.0f, g_nClearStencilValue);
    CheckD3DResult(hr, "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x59);

    if (g_bEnableShadowVolumes) {
        CollectShadowCasters(&g_shadowCasterList);
        BeginShadowPass();
        for (int i = 0; i < g_shadowCasterList.m_nCount; ++i) {
            g_shadowCasterList.m_pData[i]->RenderShadowVolume();
        }
        EndShadowPass();
    }
}

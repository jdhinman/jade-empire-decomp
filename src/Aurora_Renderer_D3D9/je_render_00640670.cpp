// Function: je_render_00640670
// Address:  0x00640670 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:02:39.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00640670
/*
 * Notes:
 * RestoreSavedRenderStates (0x00640670) unbinds the active pixel shader and restores eleven previously snapshotted Direct3D 9 render states on the passed device, updating the global cull-mode state cache via the inline helper from ..\commoninclude\Lti\Dx9_State.h.
 * 
 * Parameters (cdecl):
 * - pDevice ([esp+4]): IDirect3DDevice9* Direct3D 9 device pointer on which states are restored.
 * 
 * Key Structure Offsets & Globals:
 * - IDirect3DDevice9 vtable + 0xE4: HRESULT __stdcall SetRenderState(uint32_t nState, uint32_t nValue).
 * - IDirect3DDevice9 vtable + 0x1AC: HRESULT __stdcall SetPixelShader(void* pShader).
 * - g_pDx9Renderer (0x0076EA40): CDx9Renderer* holding IDirect3DDevice9* m_pD3DDevice at +0x5E8.
 * - g_nCachedCullMode (0x0076CD10): extern uint32_t cached D3DRS_CULLMODE state maintained by Dx9_State.h.
 * - g_SavedStates (0x007EE1F8..0x007EE224): static SSavedRenderStates snapshot struct containing saved values for D3DRS_ALPHABLENDENABLE (0x1B), D3DRS_SRCBLEND (0x13), D3DRS_DESTBLEND (0x14), D3DRS_ALPHATESTENABLE (0x0F), D3DRS_ALPHAREF (0x18), D3DRS_ALPHAFUNC (0x19), D3DRS_FILLMODE (0x08), D3DRS_CULLMODE (0x16), D3DRS_ZENABLE (0x07), D3DRS_STENCILENABLE (0x34), and D3DRS_LIGHTING (0x89).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `pDevice->SetPixelShader(0)`.
 * 2. Restores alpha blend, alpha test, and fill mode render states directly via `pDevice->SetRenderState`.
 * 3. Restores D3DRS_CULLMODE (0x16) via the inline `SetCachedCullMode` helper: invokes `g_pDx9Renderer->m_pD3DDevice->SetRenderState(0x16, nCullMode)`, validates the HRESULT with `CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F)`, and updates `g_nCachedCullMode`.
 * 4. Restores Z-enable (0x07), stencil-enable (0x34), and lighting (0x89) on `pDevice`.
 * 
 * Compiler Codegen Notes:
 * Declaring `g_SavedStates` `static` and `g_nCachedCullMode` `extern` reproduces the exact instruction schedule around L62..L68: MSVC loads `g_SavedStates.m_nZEnable` before writing `g_nCachedCullMode = edi`, and writes `g_nCachedCullMode` before reloading the COM vtable pointer `[esi]` for `SetRenderState(0x07, ...)`.
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual int32_t __stdcall V00(); virtual int32_t __stdcall V01();
    virtual int32_t __stdcall V02(); virtual int32_t __stdcall V03();
    virtual int32_t __stdcall V04(); virtual int32_t __stdcall V05();
    virtual int32_t __stdcall V06(); virtual int32_t __stdcall V07();
    virtual int32_t __stdcall V08(); virtual int32_t __stdcall V09();
    virtual int32_t __stdcall V10(); virtual int32_t __stdcall V11();
    virtual int32_t __stdcall V12(); virtual int32_t __stdcall V13();
    virtual int32_t __stdcall V14(); virtual int32_t __stdcall V15();
    virtual int32_t __stdcall V16(); virtual int32_t __stdcall V17();
    virtual int32_t __stdcall V18(); virtual int32_t __stdcall V19();
    virtual int32_t __stdcall V20(); virtual int32_t __stdcall V21();
    virtual int32_t __stdcall V22(); virtual int32_t __stdcall V23();
    virtual int32_t __stdcall V24(); virtual int32_t __stdcall V25();
    virtual int32_t __stdcall V26(); virtual int32_t __stdcall V27();
    virtual int32_t __stdcall V28(); virtual int32_t __stdcall V29();
    virtual int32_t __stdcall V30(); virtual int32_t __stdcall V31();
    virtual int32_t __stdcall V32(); virtual int32_t __stdcall V33();
    virtual int32_t __stdcall V34(); virtual int32_t __stdcall V35();
    virtual int32_t __stdcall V36(); virtual int32_t __stdcall V37();
    virtual int32_t __stdcall V38(); virtual int32_t __stdcall V39();
    virtual int32_t __stdcall V40(); virtual int32_t __stdcall V41();
    virtual int32_t __stdcall V42(); virtual int32_t __stdcall V43();
    virtual int32_t __stdcall V44(); virtual int32_t __stdcall V45();
    virtual int32_t __stdcall V46(); virtual int32_t __stdcall V47();
    virtual int32_t __stdcall V48(); virtual int32_t __stdcall V49();
    virtual int32_t __stdcall V50(); virtual int32_t __stdcall V51();
    virtual int32_t __stdcall V52(); virtual int32_t __stdcall V53();
    virtual int32_t __stdcall V54(); virtual int32_t __stdcall V55();
    virtual int32_t __stdcall V56();
    virtual int32_t __stdcall SetRenderState(uint32_t nState, uint32_t nValue);
    virtual int32_t __stdcall V58(); virtual int32_t __stdcall V59();
    virtual int32_t __stdcall V60(); virtual int32_t __stdcall V61();
    virtual int32_t __stdcall V62(); virtual int32_t __stdcall V63();
    virtual int32_t __stdcall V64(); virtual int32_t __stdcall V65();
    virtual int32_t __stdcall V66(); virtual int32_t __stdcall V67();
    virtual int32_t __stdcall V68(); virtual int32_t __stdcall V69();
    virtual int32_t __stdcall V70(); virtual int32_t __stdcall V71();
    virtual int32_t __stdcall V72(); virtual int32_t __stdcall V73();
    virtual int32_t __stdcall V74(); virtual int32_t __stdcall V75();
    virtual int32_t __stdcall V76(); virtual int32_t __stdcall V77();
    virtual int32_t __stdcall V78(); virtual int32_t __stdcall V79();
    virtual int32_t __stdcall V80(); virtual int32_t __stdcall V81();
    virtual int32_t __stdcall V82(); virtual int32_t __stdcall V83();
    virtual int32_t __stdcall V84(); virtual int32_t __stdcall V85();
    virtual int32_t __stdcall V86(); virtual int32_t __stdcall V87();
    virtual int32_t __stdcall V88(); virtual int32_t __stdcall V89();
    virtual int32_t __stdcall V90(); virtual int32_t __stdcall V91();
    virtual int32_t __stdcall V92(); virtual int32_t __stdcall V93();
    virtual int32_t __stdcall V94(); virtual int32_t __stdcall V95();
    virtual int32_t __stdcall V96(); virtual int32_t __stdcall V97();
    virtual int32_t __stdcall V98(); virtual int32_t __stdcall V99();
    virtual int32_t __stdcall V100(); virtual int32_t __stdcall V101();
    virtual int32_t __stdcall V102(); virtual int32_t __stdcall V103();
    virtual int32_t __stdcall V104(); virtual int32_t __stdcall V105();
    virtual int32_t __stdcall V106();
    virtual int32_t __stdcall SetPixelShader(void* pShader);
};

class CDx9Renderer {
public:
    uint8_t m_pad00[0x5E8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9Renderer* g_pDx9Renderer;
extern uint32_t g_nCachedCullMode;

struct SSavedRenderStates {
    uint32_t m_nAlphaBlendEnable;
    uint32_t m_nSrcBlend;
    uint32_t m_nDestBlend;
    uint32_t m_nAlphaTestEnable;
    uint32_t m_nAlphaRef;
    uint32_t m_nAlphaFunc;
    uint32_t m_nFillMode;
    uint32_t m_nCullMode;
    uint32_t m_nZEnable;
    uint32_t m_nStencilEnable;
    uint32_t m_nPad28;
    uint32_t m_nLighting;
};

static SSavedRenderStates g_SavedStates;

extern "C" void CheckD3DResult(int32_t hr, const char* szFile, int32_t nLine);

static __forceinline void SetCachedCullMode(uint32_t nCullMode) {
    int32_t hr = g_pDx9Renderer->m_pD3DDevice->SetRenderState(0x16, nCullMode);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F);
    g_nCachedCullMode = nCullMode;
}

void RestoreSavedRenderStates(IDirect3DDevice9* pDevice) {
    pDevice->SetPixelShader(0);
    pDevice->SetRenderState(0x1B, g_SavedStates.m_nAlphaBlendEnable);
    pDevice->SetRenderState(0x13, g_SavedStates.m_nSrcBlend);
    pDevice->SetRenderState(0x14, g_SavedStates.m_nDestBlend);
    pDevice->SetRenderState(0x0F, g_SavedStates.m_nAlphaTestEnable);
    pDevice->SetRenderState(0x18, g_SavedStates.m_nAlphaRef);
    pDevice->SetRenderState(0x19, g_SavedStates.m_nAlphaFunc);
    pDevice->SetRenderState(0x08, g_SavedStates.m_nFillMode);
    SetCachedCullMode(g_SavedStates.m_nCullMode);
    pDevice->SetRenderState(0x07, g_SavedStates.m_nZEnable);
    pDevice->SetRenderState(0x34, g_SavedStates.m_nStencilEnable);
    pDevice->SetRenderState(0x89, g_SavedStates.m_nLighting);
}

// Function: je_render_005da410
// Address:  0x005da410 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:33.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da410
/*
 * Notes:
 * EndOverlayPassAndRestoreStates (0x005da410, 157 bytes) switches the active matrix stack mode to pop the projection/overlay matrix, restores the matrix mode to 2, and re-enables two Direct3D 9 render states (lighting 0x89 and Z-enable 0x07) while updating the DX9 state shadow cache.
 * 
 * Parameters & Key Globals:
 * - Takes no arguments (__cdecl void).
 * - g_nMatrixMode (0x0075d3c8): Matrix stack mode selector set to 0 before PopMatrixStack() (0x005cbb20) and restored to 2 afterward.
 * - g_nLightingStateId (0x00708ce4, default 0x89) and g_nZEnableStateId (0x00708cfc, default 0x07): Mapped D3DRENDERSTATETYPE IDs (0x7fffffff if unsupported).
 * - g_pRenderContext (0x0076ea40): Holds IDirect3DDevice9* at +0x5e8.
 * - g_aRenderStateCache (0x0076ccb8): Shadow array updated to 1 for each restored state.
 * 
 * Algorithm & Side Effects:
 * 1. Sets g_nMatrixMode = 0, calls PopMatrixStack(), and sets g_nMatrixMode = 2.
 * 2. For each of g_nLightingStateId and g_nZEnableStateId, if not equal to 0x7fffffff, calls IDirect3DDevice9::SetRenderState(state, 1) (vtable +0xe4, __stdcall), validates HRESULT via CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111) (0x00596e00), and sets g_aRenderStateCache[state] = 1.
 * 
 * Compiler & Codegen Notes:
 * - Saves only esi with zero stack frame; MSVC schedules the g_nMatrixMode = 2 store between the cmp esi, 0x7fffffff and je branch.
 */

#include "je_common.h"

class ID3DDevice9 {
public:
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08(); virtual void __stdcall V0C();
    virtual void __stdcall V10(); virtual void __stdcall V14(); virtual void __stdcall V18(); virtual void __stdcall V1C();
    virtual void __stdcall V20(); virtual void __stdcall V24(); virtual void __stdcall V28(); virtual void __stdcall V2C();
    virtual void __stdcall V30(); virtual void __stdcall V34(); virtual void __stdcall V38(); virtual void __stdcall V3C();
    virtual void __stdcall V40(); virtual void __stdcall V44(); virtual void __stdcall V48(); virtual void __stdcall V4C();
    virtual void __stdcall V50(); virtual void __stdcall V54(); virtual void __stdcall V58(); virtual void __stdcall V5C();
    virtual void __stdcall V60(); virtual void __stdcall V64(); virtual void __stdcall V68(); virtual void __stdcall V6C();
    virtual void __stdcall V70(); virtual void __stdcall V74(); virtual void __stdcall V78(); virtual void __stdcall V7C();
    virtual void __stdcall V80(); virtual void __stdcall V84(); virtual void __stdcall V88(); virtual void __stdcall V8C();
    virtual void __stdcall V90(); virtual void __stdcall V94(); virtual void __stdcall V98(); virtual void __stdcall V9C();
    virtual void __stdcall VA0(); virtual void __stdcall VA4(); virtual void __stdcall VA8(); virtual void __stdcall VAC();
    virtual void __stdcall VB0(); virtual void __stdcall VB4(); virtual void __stdcall VB8(); virtual void __stdcall VBC();
    virtual void __stdcall VC0(); virtual void __stdcall VC4(); virtual void __stdcall VC8(); virtual void __stdcall VCC();
    virtual void __stdcall VD0(); virtual void __stdcall VD4(); virtual void __stdcall VD8(); virtual void __stdcall VDC();
    virtual void __stdcall VE0();
    virtual long __stdcall SetRenderState(int nState, int nValue);
};

struct CRenderContext {
    unsigned char m_pad00[0x5E8];
    ID3DDevice9* m_pD3DDevice;
};

extern int g_nMatrixMode;
extern int g_nLightingStateId;
extern int g_nZEnableStateId;
extern CRenderContext* g_pRenderContext;
extern int g_aRenderStateCache[256];

extern void __cdecl PopMatrixStack();
extern void __cdecl CheckDx9Result(long hr, const char* szFile, int nLine);

void __cdecl EndOverlayPassAndRestoreStates() {
    g_nMatrixMode = 0;
    PopMatrixStack();
    g_nMatrixMode = 2;

    int nState1 = g_nLightingStateId;
    if (nState1 != 0x7fffffff) {
        long hr = g_pRenderContext->m_pD3DDevice->SetRenderState(nState1, 1);
        CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState1] = 1;
    }

    int nState2 = g_nZEnableStateId;
    if (nState2 != 0x7fffffff) {
        long hr = g_pRenderContext->m_pD3DDevice->SetRenderState(nState2, 1);
        CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState2] = 1;
    }
}

// Function: je_render_005e9b90
// Address:  0x005e9b90 (491 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:56:23.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9b90
/*
 * Notes:
 * Executes an untextured, unlit shadow-rendering pass over the global shadow drawable list (g_ppShadowList / g_nShadowCount at 0x0079e900 / 0x0079e904), temporarily disabling alpha blending, 2D texturing, and lighting via the Aurora Direct3D 9 GL-to-D3D render-state translation layer (Dx9_State.h) and restoring all three states afterward.
 * 
 * Globals & Interfaces:
 * - g_aGLToD3DState (0x00708cd0): lookup table mapping Aurora GL-style capability indices (0 = alpha blend [D3DRS_ALPHABLENDENABLE = 0x1B], 4 = texture2D [sentinel 0x7FFFFFFF], 5 = lighting [D3DRS_LIGHTING = 0x89]) to Direct3D 9 render state IDs.
 * - g_pRenderer (0x0076ea40): CD3D9Renderer* holding IDirect3DDevice9* m_pD3DDevice at +0x5E8 (SetRenderState at vtable+0xE4).
 * - g_pD3DDevice (0x0076f4f8): IDirect3DDevice9* used directly for SetTexture (vtable+0x104) when state index 4 maps to the 0x7FFFFFFF sentinel.
 * - g_nActiveTexStage (0x0076f88c): active texture stage index unbound and disabled via SetTextureStageEnabled (0x005c8f80).
 * - g_aRenderStateCache (0x0076ccb8): shadow cache array updated with each applied render state value.
 * 
 * Algorithm & Side Effects:
 * - Disables states 0, 4 (falling back to SetTexture(stage, 0) + SetTextureStageEnabled(stage, 0) for sentinel 0x7FFFFFFF), and 5, validating every SetRenderState HRESULT via CheckD3DResult (0x00596e00) with "..\\commoninclude\\Lti\\Dx9_State.h" line 0x6F.
 * - Iterates g_ppShadowList[0..g_nShadowCount-1], calling virtual RenderShadow(0) (vtable+0xA0) on each non-hidden (m_bHidden at +0xA0 == 0) object.
 * - Restores states 0, 4, and 5 to 1 via SetD3DRenderState.
 * 
 * Compiler Codegen Notes:
 * - Indexing g_aGLToD3DState[nIdx] inside inline SetD3DRenderState(int nIdx, unsigned int nVal) allows MSVC 7.1 to load each mapped state directly into esi without an intermediate ecx copy, matching all 133 instructions and zero local stack frame.
 */

struct IDirect3DDevice9 {
    virtual long __stdcall VFunc00() = 0; virtual long __stdcall VFunc01() = 0;
    virtual long __stdcall VFunc02() = 0; virtual long __stdcall VFunc03() = 0;
    virtual long __stdcall VFunc04() = 0; virtual long __stdcall VFunc05() = 0;
    virtual long __stdcall VFunc06() = 0; virtual long __stdcall VFunc07() = 0;
    virtual long __stdcall VFunc08() = 0; virtual long __stdcall VFunc09() = 0;
    virtual long __stdcall VFunc10() = 0; virtual long __stdcall VFunc11() = 0;
    virtual long __stdcall VFunc12() = 0; virtual long __stdcall VFunc13() = 0;
    virtual long __stdcall VFunc14() = 0; virtual long __stdcall VFunc15() = 0;
    virtual long __stdcall VFunc16() = 0; virtual long __stdcall VFunc17() = 0;
    virtual long __stdcall VFunc18() = 0; virtual long __stdcall VFunc19() = 0;
    virtual long __stdcall VFunc20() = 0; virtual long __stdcall VFunc21() = 0;
    virtual long __stdcall VFunc22() = 0; virtual long __stdcall VFunc23() = 0;
    virtual long __stdcall VFunc24() = 0; virtual long __stdcall VFunc25() = 0;
    virtual long __stdcall VFunc26() = 0; virtual long __stdcall VFunc27() = 0;
    virtual long __stdcall VFunc28() = 0; virtual long __stdcall VFunc29() = 0;
    virtual long __stdcall VFunc30() = 0; virtual long __stdcall VFunc31() = 0;
    virtual long __stdcall VFunc32() = 0; virtual long __stdcall VFunc33() = 0;
    virtual long __stdcall VFunc34() = 0; virtual long __stdcall VFunc35() = 0;
    virtual long __stdcall VFunc36() = 0; virtual long __stdcall VFunc37() = 0;
    virtual long __stdcall VFunc38() = 0; virtual long __stdcall VFunc39() = 0;
    virtual long __stdcall VFunc40() = 0; virtual long __stdcall VFunc41() = 0;
    virtual long __stdcall VFunc42() = 0; virtual long __stdcall VFunc43() = 0;
    virtual long __stdcall VFunc44() = 0; virtual long __stdcall VFunc45() = 0;
    virtual long __stdcall VFunc46() = 0; virtual long __stdcall VFunc47() = 0;
    virtual long __stdcall VFunc48() = 0; virtual long __stdcall VFunc49() = 0;
    virtual long __stdcall VFunc50() = 0; virtual long __stdcall VFunc51() = 0;
    virtual long __stdcall VFunc52() = 0; virtual long __stdcall VFunc53() = 0;
    virtual long __stdcall VFunc54() = 0; virtual long __stdcall VFunc55() = 0;
    virtual long __stdcall VFunc56() = 0;
    virtual long __stdcall SetRenderState(int nState, unsigned int nValue) = 0; // +0xE4
    virtual long __stdcall VFunc58() = 0; virtual long __stdcall VFunc59() = 0;
    virtual long __stdcall VFunc60() = 0; virtual long __stdcall VFunc61() = 0;
    virtual long __stdcall VFunc62() = 0; virtual long __stdcall VFunc63() = 0;
    virtual long __stdcall VFunc64() = 0;
    virtual long __stdcall SetTexture(unsigned int nStage, void* pTexture) = 0; // +0x104
};

struct CD3D9Renderer {
    unsigned char m_pad00[0x5E8];
    IDirect3DDevice9* m_pD3DDevice; // +0x5E8
};

struct CShadowDrawable {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void RenderShadow(int nPass); // +0xA0

    unsigned char m_pad04[0x9C];
    unsigned char m_bHidden; // +0xA0
};

extern CD3D9Renderer* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern unsigned int g_nActiveTexStage;
extern int g_aGLToD3DState[16];
extern unsigned int g_aRenderStateCache[256];
extern CShadowDrawable** g_ppShadowList;
extern int g_nShadowCount;

extern "C" {
    void CheckD3DResult(long hr, const char* szFile, int nLine);
    void SetTextureStageEnabled(unsigned int nStage, int bEnabled);
}

inline void SetD3DRenderState(int nIdx, unsigned int nVal) {
    int nState = g_aGLToD3DState[nIdx];
    if (nState != 0x7fffffff) {
        long hr = g_pRenderer->m_pD3DDevice->SetRenderState(nState, nVal);
        CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nVal;
    }
}

void RenderUntexturedShadowPass() {
    SetD3DRenderState(0, 0);

    int nTexState = g_aGLToD3DState[4];
    if (nTexState == 0x7fffffff) {
        g_pD3DDevice->SetTexture(g_nActiveTexStage, 0);
        SetTextureStageEnabled(g_nActiveTexStage, 0);
    } else {
        long hr = g_pRenderer->m_pD3DDevice->SetRenderState(nTexState, 0);
        CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nTexState] = 0;
    }

    SetD3DRenderState(5, 0);

    for (int i = 0; i < g_nShadowCount; ++i) {
        CShadowDrawable* pObj = g_ppShadowList[i];
        if (!pObj->m_bHidden) {
            pObj->RenderShadow(0);
        }
    }

    SetD3DRenderState(0, 1);
    SetD3DRenderState(4, 1);
    SetD3DRenderState(5, 1);
}

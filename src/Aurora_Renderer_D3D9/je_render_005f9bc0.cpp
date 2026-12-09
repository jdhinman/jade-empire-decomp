// Function: je_render_005f9bc0
// Address:  0x005f9bc0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:59:07.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9bc0
/*
 * Notes:
 * RestoreShadowPassRenderStates resets Direct3D 9 blend mode, color-write mask, texture factor, and cached render states upon exiting a shadow rendering pass.
 * 
 * It first calls SetBlendMode(0, 2) and then updates D3D render state 0xa8 (D3DRS_COLORWRITEENABLE) to 0x0f (all RGBA channels enabled) via the inlined Dx9_State.h line 0x6f helper: calling IDirect3DDevice9::SetRenderState on g_pDx9Context->m_pStateDevice (+0x5e8, COM slot 57 at vtable +0xe4), checking the returned HRESULT with CheckD3DResult, and updating g_aRenderStateCache[state]. Next, if g_nOptionalCullState is not the sentinel value 0x7fffffff, it clears that render state to 0 through the same helper. It then recomputes and applies the default texture factor via SetTextureFactor(ComputeColorValue(&g_fDefaultAmbient, &g_fShadowFactor)), and finishes by setting render state 0x3b (59) to 0.
 */

class ID3DStateDevice {
public:
    virtual void __stdcall V0(); virtual void __stdcall V1(); virtual void __stdcall V2(); virtual void __stdcall V3();
    virtual void __stdcall V4(); virtual void __stdcall V5(); virtual void __stdcall V6(); virtual void __stdcall V7();
    virtual void __stdcall V8(); virtual void __stdcall V9(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22(); virtual void __stdcall V23();
    virtual void __stdcall V24(); virtual void __stdcall V25(); virtual void __stdcall V26(); virtual void __stdcall V27();
    virtual void __stdcall V28(); virtual void __stdcall V29(); virtual void __stdcall V30(); virtual void __stdcall V31();
    virtual void __stdcall V32(); virtual void __stdcall V33(); virtual void __stdcall V34(); virtual void __stdcall V35();
    virtual void __stdcall V36(); virtual void __stdcall V37(); virtual void __stdcall V38(); virtual void __stdcall V39();
    virtual void __stdcall V40(); virtual void __stdcall V41(); virtual void __stdcall V42(); virtual void __stdcall V43();
    virtual void __stdcall V44(); virtual void __stdcall V45(); virtual void __stdcall V46(); virtual void __stdcall V47();
    virtual void __stdcall V48(); virtual void __stdcall V49(); virtual void __stdcall V50(); virtual void __stdcall V51();
    virtual void __stdcall V52(); virtual void __stdcall V53(); virtual void __stdcall V54(); virtual void __stdcall V55();
    virtual void __stdcall V56();
    virtual int __stdcall SetRenderState(int nState, unsigned int nValue);
};

struct SDx9Context {
    unsigned char m_pad00[0x5e8];
    ID3DStateDevice* m_pStateDevice;
};

extern SDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];
extern int g_nOptionalCullState;
extern float g_fDefaultAmbient;
extern float g_fShadowFactor;

extern void SetBlendMode(int nModeA, int nModeB);
extern void CheckD3DResult(int nHr, const char* pFile, int nLine);
extern int ComputeColorValue(const float* pBase, const float* pScale);
extern void SetTextureFactor(int nColor);

inline void SetDx9RenderState(int nState, unsigned int nValue) {
    int nHr = g_pDx9Context->m_pStateDevice->SetRenderState(nState, nValue);
    CheckD3DResult(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

void RestoreShadowPassRenderStates() {
    SetBlendMode(0, 2);
    SetDx9RenderState(0xa8, 0xf);

    int nState = g_nOptionalCullState;
    if (nState != 0x7fffffff) {
        SetDx9RenderState(nState, 0);
    }

    SetTextureFactor(ComputeColorValue(&g_fDefaultAmbient, &g_fShadowFactor));
    SetDx9RenderState(0x3b, 0);
}

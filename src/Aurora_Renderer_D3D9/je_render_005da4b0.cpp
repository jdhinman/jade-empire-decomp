// Function: je_render_005da4b0
// Address:  0x005da4b0 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:07:37.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da4b0
/*
 * Notes:
 * BeginOverlayRenderStates configures the Direct3D 9 render state block for 2D/overlay rendering by disabling lighting and depth testing, enabling alpha blending, and selecting blend mode (0, 1).
 * 
 * It reads three global D3D render-state enum slots (g_nLightingState = 0x89, g_nZEnableState = 0x07, g_nAlphaBlendState = 0x1b) and, whenever each slot does not hold the unsupported sentinel 0x7fffffff, applies the corresponding value (0, 0, and 1 respectively) via the inlined Dx9_State.h line 0x6f helper: invoking IDirect3DDevice9::SetRenderState (COM slot 57 at vtable +0xe4) on g_pDx9Context->m_pStateDevice (+0x5e8), checking the returned HRESULT through CheckD3DResult, and caching the written value in g_aRenderStateCache[nState]. Finally, it calls SetBlendMode(0, 1) to configure source/destination alpha blend factors.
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
extern int g_nLightingState;
extern int g_nZEnableState;
extern int g_nAlphaBlendState;

extern void CheckD3DResult(int nHr, const char* pFile, int nLine);
extern void SetBlendMode(int nModeA, int nModeB);

inline void SetDx9RenderState(int nState, unsigned int nValue) {
    int nHr = g_pDx9Context->m_pStateDevice->SetRenderState(nState, nValue);
    CheckD3DResult(nHr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

void BeginOverlayRenderStates() {
    int nState = g_nLightingState;
    if (nState != 0x7fffffff) {
        SetDx9RenderState(nState, 0);
    }

    nState = g_nZEnableState;
    if (nState != 0x7fffffff) {
        SetDx9RenderState(nState, 0);
    }

    nState = g_nAlphaBlendState;
    if (nState != 0x7fffffff) {
        SetDx9RenderState(nState, 1);
    }

    SetBlendMode(0, 1);
}

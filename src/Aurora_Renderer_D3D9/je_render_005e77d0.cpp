// Function: je_render_005e77d0
// Address:  0x005e77d0 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:03:05.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e77d0
/*
 * Notes:
 * ResetRenderStatesAfterPass restores baseline Direct3D 9 render states, clears texture stages 0 through 3, flushes pending batches, and resets shader/bucket globals at the end of a render pass. Parameters: none (__cdecl). It sets g_fGlobalAlphaScale (0x75f32c) to 1.0f and invokes an inlined SetCachedRenderState helper (checking sentinel 0x7fffffff, calling IDirect3DDevice9::SetRenderState at vtable +0xe4 via g_pDx9Context->m_pDevice at +0x5e8, validating HRESULT at ..\commoninclude\Lti\Dx9_State.h line 0x6f, and updating g_aRenderStateCache at 0x76ccb8) for four state globals (0x708cf8=0, 0x708ce4=0, 0x708cfc=1, 0x708cd8=0). It resets texture stages 1, 0, 3, 2 (0x5c88f0), calls FlushPendingBatches (0x5e4fa0), clears g_nActivePassMode (0x76f88c), sets state 0x708ce0=1, unbinds shaders via SetActiveShaders(0, 0) (0x5ca110), zeroes g_nCurrentBucket (0x79e880), and tail-calls FinalizeRenderPass (0x6351b0).
 */

struct IDirect3DDevice9 {
    virtual int __stdcall VFunc00() = 0; virtual int __stdcall VFunc04() = 0; virtual int __stdcall VFunc08() = 0; virtual int __stdcall VFunc0C() = 0;
    virtual int __stdcall VFunc10() = 0; virtual int __stdcall VFunc14() = 0; virtual int __stdcall VFunc18() = 0; virtual int __stdcall VFunc1C() = 0;
    virtual int __stdcall VFunc20() = 0; virtual int __stdcall VFunc24() = 0; virtual int __stdcall VFunc28() = 0; virtual int __stdcall VFunc2C() = 0;
    virtual int __stdcall VFunc30() = 0; virtual int __stdcall VFunc34() = 0; virtual int __stdcall VFunc38() = 0; virtual int __stdcall VFunc3C() = 0;
    virtual int __stdcall VFunc40() = 0; virtual int __stdcall VFunc44() = 0; virtual int __stdcall VFunc48() = 0; virtual int __stdcall VFunc4C() = 0;
    virtual int __stdcall VFunc50() = 0; virtual int __stdcall VFunc54() = 0; virtual int __stdcall VFunc58() = 0; virtual int __stdcall VFunc5C() = 0;
    virtual int __stdcall VFunc60() = 0; virtual int __stdcall VFunc64() = 0; virtual int __stdcall VFunc68() = 0; virtual int __stdcall VFunc6C() = 0;
    virtual int __stdcall VFunc70() = 0; virtual int __stdcall VFunc74() = 0; virtual int __stdcall VFunc78() = 0; virtual int __stdcall VFunc7C() = 0;
    virtual int __stdcall VFunc80() = 0; virtual int __stdcall VFunc84() = 0; virtual int __stdcall VFunc88() = 0; virtual int __stdcall VFunc8C() = 0;
    virtual int __stdcall VFunc90() = 0; virtual int __stdcall VFunc94() = 0; virtual int __stdcall VFunc98() = 0; virtual int __stdcall VFunc9C() = 0;
    virtual int __stdcall VFuncA0() = 0; virtual int __stdcall VFuncA4() = 0; virtual int __stdcall VFuncA8() = 0; virtual int __stdcall VFuncAC() = 0;
    virtual int __stdcall VFuncB0() = 0; virtual int __stdcall VFuncB4() = 0; virtual int __stdcall VFuncB8() = 0; virtual int __stdcall VFuncBC() = 0;
    virtual int __stdcall VFuncC0() = 0; virtual int __stdcall VFuncC4() = 0; virtual int __stdcall VFuncC8() = 0; virtual int __stdcall VFuncCC() = 0;
    virtual int __stdcall VFuncD0() = 0; virtual int __stdcall VFuncD4() = 0; virtual int __stdcall VFuncD8() = 0; virtual int __stdcall VFuncDC() = 0;
    virtual int __stdcall VFuncE0() = 0;
    virtual int __stdcall SetRenderState(unsigned int State, unsigned int Value) = 0;
};

struct CDx9Context {
    unsigned int m_pad00[378];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];
extern float g_fGlobalAlphaScale;
extern const unsigned int g_aRenderStateMap[32];
extern unsigned int g_nActivePassMode;
extern unsigned int g_nCurrentBucket;

void __cdecl CheckD3DResult(int hr, const char* pFile, int nLine);
void __cdecl ResetTextureStage(int nStage);
void __cdecl FlushPendingBatches();
void __cdecl SetActiveShaders(int nVertexShader, int nPixelShader);
void __cdecl FinalizeRenderPass();

inline void SetCachedRenderState(int nStateIdx, unsigned int nValue) {
    unsigned int nD3DState = g_aRenderStateMap[nStateIdx];
    if (nD3DState != 0x7fffffff) {
        int hr = g_pDx9Context->m_pDevice->SetRenderState(nD3DState, nValue);
        CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nD3DState] = nValue;
    }
}

void __cdecl ResetRenderStatesAfterPass() {
    g_fGlobalAlphaScale = 1.0f;
    SetCachedRenderState(8, 0);
    SetCachedRenderState(3, 0);
    SetCachedRenderState(9, 1);
    SetCachedRenderState(0, 0);
    ResetTextureStage(1);
    ResetTextureStage(0);
    ResetTextureStage(3);
    ResetTextureStage(2);
    FlushPendingBatches();
    g_nActivePassMode = 0;
    SetCachedRenderState(2, 1);
    SetActiveShaders(0, 0);
    g_nCurrentBucket = 0;
    FinalizeRenderPass();
}

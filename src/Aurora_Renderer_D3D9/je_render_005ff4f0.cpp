// Function: je_render_005ff4f0
// Address:  0x005ff4f0 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:35:32.490Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff4f0
/*
 * Notes:
 * InitDisplayDevice performs top-level Direct3D 9 display initialization for the Jade Empire Aurora renderer. It uses the __stdcall convention with nine stack arguments (ret 0x24), taking the target HWND, adapter index, viewport width, viewport height, display depth byte, and four configuration parameters, returning 1 on success or 0 on device creation failure.
 * 
 * At entry, it resets the active shader ID g_wCurrentShaderId to 0xffff and, if g_bShaderCacheReady is set, clears the flag and invokes ShutdownShaderCache(). It then calls CreateD3DDevice(hWnd); if the returned status is negative, it calls ShutdownD3D() and returns 0.
 * 
 * On success, it publishes g_pD3DInstance to g_pActiveD3D, initializes the D3D state manager with g_pD3DContext->m_pDevice (+0x5e8), calls ResetRenderStages(0), and reveals the window via USER32.dll!ShowWindow(hWnd, 1). Next, it loads g_nDefaultCullMode into a local and applies D3DRS_CULLMODE (0x16) via the inlined Dx9_State.h SetD3DRenderState helper (COM slot 57 at +0xe4, followed by CheckD3DResult at line 0x6f and caching into g_aRenderStateCache[0x16]). Finally, it configures SetViewport(0, 0, nWidth, nHeight), initializes vertex shaders, conditionally initializes post-processing when HasPostProcessSupport() returns non-zero, zero-extends bDepthBits into g_wDisplayDepth, and returns 1. Caching nVal before SetD3DRenderState binds it directly into esi under MSVC 7.1 (/O2), matching all 59 instructions identically.
 */

struct IDirect3DDevice9 {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56();
    virtual long __stdcall SetRenderState(unsigned int nState, unsigned int nValue);
};

struct CD3DContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern unsigned short g_wCurrentShaderId;
extern int g_bShaderCacheReady;
extern void* g_pD3DInstance;
extern CD3DContext* g_pD3DContext;
extern void* g_pActiveD3D;
extern unsigned int g_nDefaultCullMode;
extern unsigned int g_aRenderStateCache[256];
extern unsigned short g_wDisplayDepth;

extern "C" {
void ShutdownShaderCache();
int CreateD3DDevice(void* hWnd);
void ShutdownD3D();
void InitStateManager(IDirect3DDevice9* pDevice);
void ResetRenderStages(int nMode);
void CheckD3DResult(long hr, const char* szFile, int nLine);
void SetViewport(int nX, int nY, int nWidth, int nHeight);
void InitVertexShaders();
int HasPostProcessSupport();
void InitPostProcess();
__declspec(dllimport) int __stdcall ShowWindow(void* hWnd, int nCmdShow);
}

static inline void SetD3DRenderState(unsigned int nState, unsigned int nValue) {
    long hr = g_pD3DContext->m_pDevice->SetRenderState(nState, nValue);
    CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

int __stdcall InitDisplayDevice(
    void* hWnd,
    int nAdapter,
    int nWidth,
    int nHeight,
    unsigned char bDepthBits,
    int nArg6,
    int nArg7,
    int nArg8,
    int nArg9) {
    g_wCurrentShaderId = 0xffff;
    if (g_bShaderCacheReady) {
        g_bShaderCacheReady = 0;
        ShutdownShaderCache();
    }

    if (CreateD3DDevice(hWnd) < 0) {
        ShutdownD3D();
        return 0;
    }

    g_pActiveD3D = g_pD3DInstance;
    InitStateManager(g_pD3DContext->m_pDevice);
    ResetRenderStages(0);
    ShowWindow(hWnd, 1);
    unsigned int nVal = g_nDefaultCullMode;
    SetD3DRenderState(0x16, nVal);
    SetViewport(0, 0, nWidth, nHeight);
    InitVertexShaders();
    if (HasPostProcessSupport()) {
        InitPostProcess();
    }
    g_wDisplayDepth = bDepthBits;
    return 1;
}

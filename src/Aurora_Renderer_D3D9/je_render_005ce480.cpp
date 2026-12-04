// Function: je_render_005ce480
// Address:  0x005ce480 (1391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T22:16:15.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ce480
/*
 * Notes:
 * D3D9 fullscreen post-processing dispatcher `RenderPostProcessEffects(unsigned int nEffectFlags)` (0x005ce480, 1,391 bytes) in Aurora_Renderer_D3D9.cpp, called at the end of scene rendering by 0x005e70a0. Early-outs if `g_bPostFxEnabled` (0x75ec20) or `g_pBackBufferCopyTex` (0x76f8e4) is null. Acquires the swapchain backbuffer (`GetBackBuffer`), probes and releases the active render target (`GetRenderTarget`/`Release`), reads the current `D3DVIEWPORT9`, retrieves level 0 of `g_pBackBufferCopyTex`, and constructs a unit orthographic matrix via `D3DXMatrixOrthoOffCenterLH(-1, 1, -1, 1, -1, 1)`. Pushes all three OpenGL-style Aurora matrix stacks (0=Projection loaded with `matOrtho`, 1=ModelView identity, 2=Texture identity via 0x005c8f20), resets texture stage matrices (0x005c8be0), sets quad color to opaque white (0x0063e660), disables fog/alpha-test/Z-enable/lighting/Z-write through the cached `Dx9_State.h` wrapper (line 0x6f, cache base 0x76ccb8), and configures clamp/linear sampler states on stage 0 (0x005c77c0). Dispatches up to seven bitflag-gated fullscreen passes, refreshing `g_pBackBufferCopyTex` from the backbuffer via `IDirect3DDevice9::StretchRect` before each pass: bit 0x10 motion blur/trails (init 0x005ce030 + render 0x005cdfc0), bit 0x01 bloom (0x005ccd20), bit 0x02 depth blur (0x005cc100), bit 0x20 backbuffer snapshot only, bit 0x100 distortion/refraction receiving saved modelview and projection stack indices (0x005cdb30), bit 0x08 color filter (0x005cd710), and bit 0x80 debug cyan clear (0xff00ffff). Releases both surfaces, restores alpha blending (0x005c7a80) and cached render states, and pops all three matrix stacks (0x005cbb20). Essential reference for Jade Empire post-FX, bloom, and focus-trail mods.
 */

struct D3DMATRIX {
    float m[16];
};

struct D3DVIEWPORT9 {
    unsigned long X, Y, Width, Height;
    float MinZ, MaxZ;
};

struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release(); // +0x08
};

struct IDirect3DTexture9 {
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17();
    virtual long __stdcall GetSurfaceLevel(unsigned int Level, IDirect3DSurface9** ppSurfaceLevel); // +0x48
};

struct IDirect3DDevice9 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual long __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, unsigned int Type, IDirect3DSurface9** ppBackBuffer); // +0x48
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33();
    virtual long __stdcall StretchRect(IDirect3DSurface9* pSrc, const void* pSrcRect, IDirect3DSurface9* pDst, const void* pDstRect, unsigned int Filter); // +0x88
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual long __stdcall GetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9** ppRenderTarget); // +0x98
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual long __stdcall Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil); // +0xac
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual long __stdcall GetViewport(D3DVIEWPORT9* pViewport); // +0xc0
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual long __stdcall SetRenderState(unsigned int State, unsigned long Value); // +0xe4
};

struct CRenderContext {
    unsigned char m_pad[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CColor4 {
    void Set(float r, float g, float b, float a);
};

extern "C" {
D3DMATRIX* __stdcall D3DXMatrixOrthoOffCenterLH(D3DMATRIX* pOut, float l, float r, float b, float t, float zn, float zf);
int GetMatrixStackTop();
void PushMatrixStack();
void PopMatrixStack();
void LoadMatrixStack(const D3DMATRIX* pMat);
void LoadIdentityMatrix();
void ResetTextureMatrices();
void CheckDxResult(long hr, const char* szFile, int nLine);
void SetSamplerStateCached(unsigned int nStage, unsigned int nType, unsigned int nVal);
void InitMotionBlurPass(IDirect3DTexture9* pSrc, IDirect3DTexture9* pHistory);
void RenderMotionBlurPass(IDirect3DTexture9* pSrc, IDirect3DTexture9* pHistory);
void RenderBloomPass(IDirect3DTexture9* pSrc);
void RenderDepthBlurPass(IDirect3DTexture9* pSrc);
void RenderDistortionPass(IDirect3DTexture9* pSrc, int nModelView, int nProjection);
void RenderColorFilterPass(IDirect3DTexture9* pSrc);
void SetAlphaBlendState(int nSrc, int nDst);
}

extern int g_bPostFxEnabled;
extern IDirect3DTexture9* g_pBackBufferCopyTex;
extern IDirect3DTexture9* g_pHistoryCopyTex;
extern IDirect3DDevice9* g_pD3DDevice;
extern CRenderContext* g_pRenderContext;
extern CColor4 g_CurrentColor;
extern int g_nMatrixMode;
extern unsigned long g_aRenderStateCache[256];
extern int g_bMotionBlurEnabled;
extern unsigned char g_bMotionBlurActive;
extern int g_bMotionBlurSkipInit;
extern unsigned char g_bMotionBlurInitialized;
extern unsigned char g_bBloomSkipCopy;
extern unsigned char g_bDepthBlurActive;
extern unsigned char g_bDistortionActive;
extern unsigned char g_bColorFilterActive;
extern unsigned char g_bDebugClearActive;

inline void SetRenderStateCached(unsigned int state, unsigned long value) {
    long hr = g_pRenderContext->m_pDevice->SetRenderState(state, value);
    CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[state] = value;
}

void RenderPostProcessEffects(unsigned int nEffectFlags) {
    if (!g_bPostFxEnabled || !g_pBackBufferCopyTex) {
        return;
    }

    IDirect3DSurface9* pCopySurf;
    IDirect3DSurface9* pBackBuffer;
    IDirect3DSurface9* pRenderTarget;
    D3DVIEWPORT9 viewport;
    D3DMATRIX matOrtho;

    g_pD3DDevice->GetBackBuffer(0, 0, 0, &pBackBuffer);
    g_pD3DDevice->GetRenderTarget(0, &pRenderTarget);
    g_pD3DDevice->GetViewport(&viewport);
    pRenderTarget->Release();
    g_pBackBufferCopyTex->GetSurfaceLevel(0, &pCopySurf);

    D3DXMatrixOrthoOffCenterLH(&matOrtho, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);

    g_nMatrixMode = 0;
    int nSavedProj = GetMatrixStackTop();
    PushMatrixStack();
    LoadMatrixStack(&matOrtho);

    g_nMatrixMode = 1;
    int nSavedView = GetMatrixStackTop();
    PushMatrixStack();
    LoadIdentityMatrix();

    g_nMatrixMode = 2;
    PushMatrixStack();
    LoadIdentityMatrix();

    ResetTextureMatrices();
    g_CurrentColor.Set(1.0f, 1.0f, 1.0f, 1.0f);

    SetRenderStateCached(0x1c, 0);
    SetRenderStateCached(0x0f, 0);
    SetRenderStateCached(0x07, 0);
    SetRenderStateCached(0x89, 0);
    SetRenderStateCached(0x0e, 0);

    SetSamplerStateCached(0, 1, 3);
    SetSamplerStateCached(0, 2, 3);
    SetSamplerStateCached(0, 5, 2);
    SetSamplerStateCached(0, 6, 2);
    SetSamplerStateCached(0, 7, 2);

    if (g_bMotionBlurEnabled && g_bMotionBlurActive && (nEffectFlags & 0x10)) {
        if (!g_bMotionBlurSkipInit && !g_bMotionBlurInitialized) {
            g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
            InitMotionBlurPass(g_pBackBufferCopyTex, g_pHistoryCopyTex);
        }
        g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
        SetSamplerStateCached(0, 1, 3);
        SetSamplerStateCached(0, 2, 3);
        RenderMotionBlurPass(g_pBackBufferCopyTex, g_pHistoryCopyTex);
        g_bMotionBlurInitialized = 0;
    }

    if (nEffectFlags & 0x01) {
        if (!g_bBloomSkipCopy) {
            g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
        }
        RenderBloomPass(g_pBackBufferCopyTex);
    }

    if ((nEffectFlags & 0x02) && g_bDepthBlurActive) {
        g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
        RenderDepthBlurPass(g_pBackBufferCopyTex);
    }

    if (nEffectFlags & 0x20) {
        g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
    }

    if (g_bDistortionActive && (nEffectFlags & 0x100)) {
        g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
        RenderDistortionPass(g_pBackBufferCopyTex, nSavedView, nSavedProj);
    }

    if (g_bColorFilterActive && (nEffectFlags & 0x08)) {
        g_pD3DDevice->StretchRect(pBackBuffer, 0, pCopySurf, 0, 0);
        RenderColorFilterPass(g_pBackBufferCopyTex);
    }

    if (g_bDebugClearActive && (nEffectFlags & 0x80)) {
        g_bDebugClearActive = 0;
        g_pD3DDevice->Clear(0, 0, 1, 0xff00ffff, 0.0f, 0);
    }

    pCopySurf->Release();
    pBackBuffer->Release();

    SetAlphaBlendState(0, 1);

    SetRenderStateCached(0x8d, 0);
    SetRenderStateCached(0x94, 0);
    SetRenderStateCached(0x0f, 1);
    SetRenderStateCached(0x07, 1);
    SetRenderStateCached(0x89, 1);
    SetRenderStateCached(0x0e, 1);

    g_nMatrixMode = 0;
    PopMatrixStack();
    g_nMatrixMode = 1;
    PopMatrixStack();
    g_nMatrixMode = 2;
    PopMatrixStack();
}

// Function: je_render_005cdb30
// Address:  0x005cdb30 (1167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:49.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cdb30
/*
 * Notes:
 * sub_005cdb30 (Aurora_Renderer_D3D9.cpp) implements a two-pass fullscreen Direct3D 9 post-processing/blur composite effect taking a source IDirect3DTexture9* via __cdecl ([esp+0x2c] after 0x20 local frame plus saved edi/esi). It first checks a render guard (je_render_00597fd0) and returns early if inactive. Otherwise it saves the current render target (IDirect3DDevice9::GetRenderTarget, vtable +0x98) and depth-stencil surface (GetDepthStencilSurface, +0xa0), and acquires level-0 surfaces from pSrcTex and a global temporary render-target texture via IDirect3DTexture9::GetSurfaceLevel (+0x48). Pass 1 disables alpha blending (D3DRS_ALPHABLENDENABLE = 0x1b via an inline cached SetRenderState helper reading CRenderer::m_pDevice at offset +0x5e8 and calling CheckHR with line 0x6f), binds pSrcTex to stage 0, redirects rendering to the temporary surface with NULL depth-stencil and NULL pixel shader (+0x1ac), configures linear filtering (D3DSAMP_MAGFILTER=5, D3DSAMP_MINFILTER=6 -> D3DTEXF_LINEAR=2 via inline cached SetSamplerState checking line 0x8b), and draws a fullscreen triangle fan (primitive type 6) directly through concrete global CImmDraw (devirtualized Begin/TexCoord/Vertex/End calls). Pass 2 restores the original render target and depth-stencil surface, binds the blur pixel shader, enables alpha blending (0x1b = 1) and blend mode helpers (je_render_005c7a80, je_render_00598f70), clamps stage-0 UVs (D3DSAMP_ADDRESSU=1, ADDRESSV=2 -> D3DTADDRESS_CLAMP=3), binds the temporary texture, invokes PrepareSecondPass, and draws a second fullscreen triangle fan through the global CImmDraw* pointer (dispatching Color +0x8 with 0x80ffffff, TexCoord +0x0 with +0.0025f texel offset, and Vertex +0x4 virtually). ABI/codegen notes: function-scope x/y pack at -0x20/-0x1c below the four surface pointers (-0x18..-0x0c); adding double 0.0 to the Pass 1 float ternary promotes through x87 fld DWORD PTR 1.0f/0.0f and fstp DWORD PTR (folding away the addition), which also drops loop-local u/v reference counts so they pack at -0x08/-0x04 above pSrcSurf and aligns Loop 2 with MSVC's jmp + lea ecx,[ecx+0x0]. Finally, texture stages 0 and 1 and the pixel shader are cleared to NULL, and all four COM surface references are unconditionally released (assuming non-NULL returns from D3D9).
 */

#include "je_common.h"

struct IDirect3DSurface9 {
    virtual int32_t __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
};

struct IDirect3DTexture9 {
    virtual void __stdcall _v00() = 0;
    virtual void __stdcall _v01() = 0;
    virtual void __stdcall _v02() = 0;
    virtual void __stdcall _v03() = 0;
    virtual void __stdcall _v04() = 0;
    virtual void __stdcall _v05() = 0;
    virtual void __stdcall _v06() = 0;
    virtual void __stdcall _v07() = 0;
    virtual void __stdcall _v08() = 0;
    virtual void __stdcall _v09() = 0;
    virtual void __stdcall _v10() = 0;
    virtual void __stdcall _v11() = 0;
    virtual void __stdcall _v12() = 0;
    virtual void __stdcall _v13() = 0;
    virtual void __stdcall _v14() = 0;
    virtual void __stdcall _v15() = 0;
    virtual void __stdcall _v16() = 0;
    virtual void __stdcall _v17() = 0;
    virtual int32_t __stdcall GetSurfaceLevel(uint32_t level, IDirect3DSurface9** ppSurfaceLevel) = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall _v00() = 0;
    virtual void __stdcall _v01() = 0;
    virtual void __stdcall _v02() = 0;
    virtual void __stdcall _v03() = 0;
    virtual void __stdcall _v04() = 0;
    virtual void __stdcall _v05() = 0;
    virtual void __stdcall _v06() = 0;
    virtual void __stdcall _v07() = 0;
    virtual void __stdcall _v08() = 0;
    virtual void __stdcall _v09() = 0;
    virtual void __stdcall _v10() = 0;
    virtual void __stdcall _v11() = 0;
    virtual void __stdcall _v12() = 0;
    virtual void __stdcall _v13() = 0;
    virtual void __stdcall _v14() = 0;
    virtual void __stdcall _v15() = 0;
    virtual void __stdcall _v16() = 0;
    virtual void __stdcall _v17() = 0;
    virtual void __stdcall _v18() = 0;
    virtual void __stdcall _v19() = 0;
    virtual void __stdcall _v20() = 0;
    virtual void __stdcall _v21() = 0;
    virtual void __stdcall _v22() = 0;
    virtual void __stdcall _v23() = 0;
    virtual void __stdcall _v24() = 0;
    virtual void __stdcall _v25() = 0;
    virtual void __stdcall _v26() = 0;
    virtual void __stdcall _v27() = 0;
    virtual void __stdcall _v28() = 0;
    virtual void __stdcall _v29() = 0;
    virtual void __stdcall _v30() = 0;
    virtual void __stdcall _v31() = 0;
    virtual void __stdcall _v32() = 0;
    virtual void __stdcall _v33() = 0;
    virtual void __stdcall _v34() = 0;
    virtual void __stdcall _v35() = 0;
    virtual void __stdcall _v36() = 0;
    virtual int32_t __stdcall SetRenderTarget(uint32_t idx, IDirect3DSurface9* pRT) = 0;
    virtual int32_t __stdcall GetRenderTarget(uint32_t idx, IDirect3DSurface9** ppRT) = 0;
    virtual int32_t __stdcall SetDepthStencilSurface(IDirect3DSurface9* pDS) = 0;
    virtual int32_t __stdcall GetDepthStencilSurface(IDirect3DSurface9** ppDS) = 0;
    virtual void __stdcall _v41() = 0;
    virtual void __stdcall _v42() = 0;
    virtual void __stdcall _v43() = 0;
    virtual void __stdcall _v44() = 0;
    virtual void __stdcall _v45() = 0;
    virtual void __stdcall _v46() = 0;
    virtual void __stdcall _v47() = 0;
    virtual void __stdcall _v48() = 0;
    virtual void __stdcall _v49() = 0;
    virtual void __stdcall _v50() = 0;
    virtual void __stdcall _v51() = 0;
    virtual void __stdcall _v52() = 0;
    virtual void __stdcall _v53() = 0;
    virtual void __stdcall _v54() = 0;
    virtual void __stdcall _v55() = 0;
    virtual void __stdcall _v56() = 0;
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
    virtual void __stdcall _v58() = 0;
    virtual void __stdcall _v59() = 0;
    virtual void __stdcall _v60() = 0;
    virtual void __stdcall _v61() = 0;
    virtual void __stdcall _v62() = 0;
    virtual void __stdcall _v63() = 0;
    virtual void __stdcall _v64() = 0;
    virtual int32_t __stdcall SetTexture(uint32_t stage, IDirect3DTexture9* pTex) = 0;
    virtual void __stdcall _v66() = 0;
    virtual void __stdcall _v67() = 0;
    virtual void __stdcall _v68() = 0;
    virtual int32_t __stdcall SetSamplerState(uint32_t stage, uint32_t type, uint32_t value) = 0;
    virtual void __stdcall _v70() = 0;
    virtual void __stdcall _v71() = 0;
    virtual void __stdcall _v72() = 0;
    virtual void __stdcall _v73() = 0;
    virtual void __stdcall _v74() = 0;
    virtual void __stdcall _v75() = 0;
    virtual void __stdcall _v76() = 0;
    virtual void __stdcall _v77() = 0;
    virtual void __stdcall _v78() = 0;
    virtual void __stdcall _v79() = 0;
    virtual void __stdcall _v80() = 0;
    virtual void __stdcall _v81() = 0;
    virtual void __stdcall _v82() = 0;
    virtual void __stdcall _v83() = 0;
    virtual void __stdcall _v84() = 0;
    virtual void __stdcall _v85() = 0;
    virtual void __stdcall _v86() = 0;
    virtual void __stdcall _v87() = 0;
    virtual void __stdcall _v88() = 0;
    virtual void __stdcall _v89() = 0;
    virtual void __stdcall _v90() = 0;
    virtual void __stdcall _v91() = 0;
    virtual void __stdcall _v92() = 0;
    virtual void __stdcall _v93() = 0;
    virtual void __stdcall _v94() = 0;
    virtual void __stdcall _v95() = 0;
    virtual void __stdcall _v96() = 0;
    virtual void __stdcall _v97() = 0;
    virtual void __stdcall _v98() = 0;
    virtual void __stdcall _v99() = 0;
    virtual void __stdcall _v100() = 0;
    virtual void __stdcall _v101() = 0;
    virtual void __stdcall _v102() = 0;
    virtual void __stdcall _v103() = 0;
    virtual void __stdcall _v104() = 0;
    virtual void __stdcall _v105() = 0;
    virtual void __stdcall _v106() = 0;
    virtual int32_t __stdcall SetPixelShader(void* pShader) = 0;
};

struct CRenderer {
    uint8_t m_pad[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CShaderHelper {
    void Apply();
};

struct CImmDraw {
    virtual void TexCoord(int stage, float u, float v);
    virtual void Vertex(int stream, float x, float y, float z, float w);
    virtual void Color(int stream, uint32_t argb);
    void Begin(int primType);
    void End(int count);
};

extern CRenderer* g_pRenderer;
extern IDirect3DDevice9* g_pDevice;
extern IDirect3DTexture9* g_pTempTex;
extern void* g_pBlurPixelShader;
extern CShaderHelper* g_pShaderHelper;
extern CImmDraw g_immDraw;
extern CImmDraw* g_pImmDraw;
extern void* g_pActivePass;
extern int g_passTag;
extern uint32_t g_renderStateCache[256];
extern uint32_t g_samplerStateCache[8][16];
extern uint32_t g_blendStateA;
extern uint32_t g_blendStateB;
extern char g_guardA[];
extern char g_guardB[];

extern "C" int __cdecl CheckRenderGuard(const char* a, const char* b, int c, int d, int e);
extern "C" void __cdecl CheckHR(int32_t hr, const char* file, int line);
extern "C" void __cdecl SetBlendModeA(int a, int b);
extern "C" void __cdecl SetBlendModeB(int a, int b);
extern "C" void __cdecl PrepareSecondPass();

static inline void SetCachedRenderState(uint32_t state, uint32_t value) {
    int32_t hr = g_pRenderer->m_pDevice->SetRenderState(state, value);
    CheckHR(hr, "Aurora_Renderer_D3D9.cpp", 0x6f);
    g_renderStateCache[state] = value;
}

static inline void SetCachedSamplerState(uint32_t stage, uint32_t type, uint32_t value) {
    int32_t hr = g_pRenderer->m_pDevice->SetSamplerState(stage, type, value);
    CheckHR(hr, "Aurora_Renderer_D3D9.cpp", 0x8b);
    g_samplerStateCache[stage][type] = value;
}

void __cdecl sub_005cdb30(IDirect3DTexture9* pSrcTex) {
    if (!CheckRenderGuard(g_guardA, g_guardB, 1, 0, 1)) {
        return;
    }

    IDirect3DSurface9* pOldDS = 0;
    IDirect3DSurface9* pOldRT = 0;
    IDirect3DSurface9* pSrcSurf = 0;
    IDirect3DSurface9* pDstSurf = 0;
    float x, y;

    g_pDevice->GetRenderTarget(0, &pOldRT);
    g_pDevice->GetDepthStencilSurface(&pOldDS);
    pSrcTex->GetSurfaceLevel(0, &pSrcSurf);
    g_pTempTex->GetSurfaceLevel(0, &pDstSurf);

    SetCachedRenderState(0x1b, 0);
    g_pDevice->SetTexture(0, pSrcTex);
    g_pDevice->SetRenderTarget(0, pDstSurf);
    g_pDevice->SetDepthStencilSurface(0);
    g_pDevice->SetPixelShader(0);
    g_pShaderHelper->Apply();

    SetCachedSamplerState(0, 5, 2);
    SetCachedSamplerState(0, 6, 2);

    g_immDraw.Begin(6);
    for (int i = 0; i < 4; ++i) {
        float u = (float)(((i == 0 || i == 1) ? 0.0f : 1.0f) + 0.0);
        float v = (float)(((i == 0 || i == 3) ? 0.0f : 1.0f) + 0.0);
        x = (i == 0 || i == 1) ? -1.0f : 1.0f;
        y = (i == 0 || i == 3) ? 1.0f : -1.0f;
        g_immDraw.TexCoord(1, u, v);
        g_immDraw.Vertex(0, x, y, 0.0f, 1.0f);
    }
    g_immDraw.End(-1);

    g_pDevice->SetRenderTarget(0, pOldRT);
    g_pDevice->SetDepthStencilSurface(pOldDS);
    g_pDevice->SetPixelShader(g_pBlurPixelShader);
    SetCachedRenderState(0x1b, 1);

    SetBlendModeA(0, 1);
    g_blendStateA = 0;
    SetBlendModeB(0, 0);
    g_blendStateB = 0;

    SetCachedSamplerState(0, 1, 3);
    SetCachedSamplerState(0, 2, 3);
    g_pDevice->SetTexture(0, g_pTempTex);
    g_pShaderHelper->Apply();
    g_pActivePass = &g_passTag;
    PrepareSecondPass();

    g_pImmDraw->Begin(6);
    for (int i = 0; i < 4; ++i) {
        float u = ((i == 0 || i == 1) ? 0.0f : 1.0f) + 0.0025f;
        float v = ((i == 0 || i == 3) ? 0.0f : 1.0f) + 0.0025f;
        x = (i == 0 || i == 1) ? -1.0f : 1.0f;
        y = (i == 0 || i == 3) ? 1.0f : -1.0f;
        g_pImmDraw->Color(2, 0x80ffffff);
        g_pImmDraw->TexCoord(1, u, v);
        g_pImmDraw->Vertex(0, x, y, 0.0f, 1.0f);
    }
    g_pImmDraw->End(-1);

    g_pDevice->SetTexture(0, 0);
    g_pDevice->SetTexture(1, 0);
    g_pDevice->SetPixelShader(0);

    pSrcSurf->Release();
    pOldRT->Release();
    pOldDS->Release();
    pDstSurf->Release();
}

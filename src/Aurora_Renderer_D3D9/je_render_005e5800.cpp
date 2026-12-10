// Function: je_render_005e5800
// Address:  0x005e5800 (2963 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:46:57.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5800
/*
 * Notes:
 * CAurScene::RenderShadowOverlay (Aurora_Renderer_D3D9.cpp, .\aurscene.cpp) renders the screen-space stencil shadow overlay quad for a given light and optionally executes a multi-tap D3D9 soft-shadow blur pass.
 * 
 * Parameters & Key Offsets:
 * - this (CAurScene*): +0x28c m_pShadowConfig -> +0x18 m_fShadowAlpha (shadow opacity scalar).
 * - pLight (CAurShadowLight*): +0x5c/+0x60/+0x64 float RGB shadow tint color.
 * - fMinX, fMinY, fMaxX, fMaxY: screen-space bounds; nStencilPlane: 1-based stencil bit plane (tested via mask 1 << (nStencilPlane - 1)).
 * - CLtiDx9Context: +0x458 m_nVendorId (0x1002 = ATI hardware check), +0x5e8 m_pDevice (IDirect3DDevice9*).
 * 
 * Algorithm & Side Effects:
 * 1. Flushes pending render queues if g_bFlushPending is set.
 * 2. When g_bSoftShadows is active, saves the active D3D9 viewport, render target, and depth-stencil surface, fetches level 0 of g_pShadowMaskTexture, and on non-ATI GPUs (m_nVendorId != 0x1002) copies depth-stencil via StretchRect into g_pSoftShadowDepthSurface.
 * 3. Configures stencil test (func=3, ref=1<<(nStencilPlane-1), write mask=0), disables Z-enable, enables alpha blending, pushes projection/modelview/texture matrices (setting ortho 0..fMaxX, 0..fMaxY), lazily allocates a 64-byte static quad vertex buffer (FVF 0x42, usage 0x11) with C++ SEH static-init guard, packs ARGB color from shadow alpha and light RGB * 255.0f, writes the 4 quad vertices, and draws the shadow mask.
 * 4. For soft shadows, redirects output back to the saved render target/depth-stencil, binds g_pShadowMaskTexture across stages 0..3, activates shader 0xf010 and vertex shader mode 0x26, uploads pixel shader constants c0=(0.35,0.35,0.35,0.35) and c1=(R,G,B,1.0), and emits 2 immediate-mode triangles (6 vertices) sampling 4 diagonal 2-texel offsets (+/- 2/viewport.Width) per vertex, then unbinds stages 0..3 and releases all COM surface references.
 * 5. Pops all 3 matrix stacks and restores Z-enable, alpha blend, and stencil render states.
 * 
 * Modding Hooks & Compiler Notes:
 * - Adjusting the 0.35f pixel-shader weights in c0 or the 2-texel blur offset controls soft-shadow penumbra softness and intensity; disabling the vendor != 0x1002 StretchRect branch alters non-ATI depth-copy behavior.
 * - Compiled under MSVC 7.1 /O2 /G7 /EHsc: uses inline P4 fnstcw/fldcw/fistp float-to-int color packing, C++ static local SEH guard for s_pQuadVB, and a DX_CHECK HRESULT wrapper preserving call-before-push argument ordering.
 */

struct D3DVIEWPORT9 {
    unsigned long X;
    unsigned long Y;
    unsigned long Width;
    unsigned long Height;
    float MinZ;
    float MaxZ;
};

struct IDirect3DSurface9 {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirect3DTexture9 {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall Pad03() = 0; virtual void __stdcall Pad04() = 0; virtual void __stdcall Pad05() = 0; virtual void __stdcall Pad06() = 0; virtual void __stdcall Pad07() = 0; virtual void __stdcall Pad08() = 0; virtual void __stdcall Pad09() = 0; virtual void __stdcall Pad0A() = 0;
    virtual void __stdcall Pad0B() = 0; virtual void __stdcall Pad0C() = 0; virtual void __stdcall Pad0D() = 0; virtual void __stdcall Pad0E() = 0; virtual void __stdcall Pad0F() = 0; virtual void __stdcall Pad10() = 0; virtual void __stdcall Pad11() = 0;
    virtual long __stdcall GetSurfaceLevel(unsigned int Level, IDirect3DSurface9** ppSurfaceLevel) = 0; // +0x48
};

struct IDirect3DDevice9 {
    virtual void __stdcall Pad00() = 0; virtual void __stdcall Pad01() = 0; virtual void __stdcall Pad02() = 0; virtual void __stdcall Pad03() = 0; virtual void __stdcall Pad04() = 0; virtual void __stdcall Pad05() = 0; virtual void __stdcall Pad06() = 0; virtual void __stdcall Pad07() = 0;
    virtual void __stdcall Pad08() = 0; virtual void __stdcall Pad09() = 0; virtual void __stdcall Pad0A() = 0; virtual void __stdcall Pad0B() = 0; virtual void __stdcall Pad0C() = 0; virtual void __stdcall Pad0D() = 0; virtual void __stdcall Pad0E() = 0; virtual void __stdcall Pad0F() = 0;
    virtual void __stdcall Pad10() = 0; virtual void __stdcall Pad11() = 0; virtual void __stdcall Pad12() = 0; virtual void __stdcall Pad13() = 0; virtual void __stdcall Pad14() = 0; virtual void __stdcall Pad15() = 0; virtual void __stdcall Pad16() = 0; virtual void __stdcall Pad17() = 0;
    virtual void __stdcall Pad18() = 0; virtual void __stdcall Pad19() = 0; virtual void __stdcall Pad1A() = 0; virtual void __stdcall Pad1B() = 0; virtual void __stdcall Pad1C() = 0; virtual void __stdcall Pad1D() = 0; virtual void __stdcall Pad1E() = 0; virtual void __stdcall Pad1F() = 0;
    virtual void __stdcall Pad20() = 0; virtual void __stdcall Pad21() = 0;
    virtual long __stdcall StretchRect(IDirect3DSurface9* pSrc, const void* pSrcRect, IDirect3DSurface9* pDst, const void* pDstRect, int Filter) = 0; // +0x88
    virtual void __stdcall Pad23() = 0; virtual void __stdcall Pad24() = 0;
    virtual long __stdcall SetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9* pRenderTarget) = 0; // +0x94
    virtual long __stdcall GetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) = 0; // +0x98
    virtual long __stdcall SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) = 0; // +0x9c
    virtual long __stdcall GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) = 0; // +0xa0
    virtual void __stdcall Pad29() = 0; virtual void __stdcall Pad2A() = 0;
    virtual long __stdcall Clear(unsigned long Count, const void* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil) = 0; // +0xac
    virtual void __stdcall Pad2C() = 0; virtual void __stdcall Pad2D() = 0; virtual void __stdcall Pad2E() = 0;
    virtual long __stdcall SetViewport(const D3DVIEWPORT9* pViewport) = 0; // +0xbc
    virtual long __stdcall GetViewport(D3DVIEWPORT9* pViewport) = 0; // +0xc0
    virtual void __stdcall Pad31() = 0; virtual void __stdcall Pad32() = 0; virtual void __stdcall Pad33() = 0; virtual void __stdcall Pad34() = 0; virtual void __stdcall Pad35() = 0; virtual void __stdcall Pad36() = 0; virtual void __stdcall Pad37() = 0; virtual void __stdcall Pad38() = 0;
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0; // +0xe4
    virtual void __stdcall Pad3A() = 0; virtual void __stdcall Pad3B() = 0; virtual void __stdcall Pad3C() = 0; virtual void __stdcall Pad3D() = 0; virtual void __stdcall Pad3E() = 0; virtual void __stdcall Pad3F() = 0; virtual void __stdcall Pad40() = 0;
    virtual long __stdcall SetTexture(unsigned long Stage, IDirect3DTexture9* pTexture) = 0; // +0x104
    virtual void __stdcall Pad42() = 0; virtual void __stdcall Pad43() = 0; virtual void __stdcall Pad44() = 0; virtual void __stdcall Pad45() = 0; virtual void __stdcall Pad46() = 0; virtual void __stdcall Pad47() = 0; virtual void __stdcall Pad48() = 0; virtual void __stdcall Pad49() = 0;
    virtual void __stdcall Pad4A() = 0; virtual void __stdcall Pad4B() = 0; virtual void __stdcall Pad4C() = 0; virtual void __stdcall Pad4D() = 0; virtual void __stdcall Pad4E() = 0; virtual void __stdcall Pad4F() = 0; virtual void __stdcall Pad50() = 0; virtual void __stdcall Pad51() = 0;
    virtual void __stdcall Pad52() = 0; virtual void __stdcall Pad53() = 0; virtual void __stdcall Pad54() = 0; virtual void __stdcall Pad55() = 0; virtual void __stdcall Pad56() = 0; virtual void __stdcall Pad57() = 0; virtual void __stdcall Pad58() = 0; virtual void __stdcall Pad59() = 0;
    virtual void __stdcall Pad5A() = 0; virtual void __stdcall Pad5B() = 0; virtual void __stdcall Pad5C() = 0; virtual void __stdcall Pad5D() = 0; virtual void __stdcall Pad5E() = 0; virtual void __stdcall Pad5F() = 0; virtual void __stdcall Pad60() = 0; virtual void __stdcall Pad61() = 0;
    virtual void __stdcall Pad62() = 0; virtual void __stdcall Pad63() = 0; virtual void __stdcall Pad64() = 0; virtual void __stdcall Pad65() = 0; virtual void __stdcall Pad66() = 0; virtual void __stdcall Pad67() = 0; virtual void __stdcall Pad68() = 0; virtual void __stdcall Pad69() = 0;
    virtual void __stdcall Pad6A() = 0; virtual void __stdcall Pad6B() = 0; virtual void __stdcall Pad6C() = 0;
    virtual long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) = 0; // +0x1b4
};

struct CLtiDx9Context {
    int m_pad000[0x116];
    unsigned long m_nVendorId; // +0x458
    int m_pad45c[0x63];
    IDirect3DDevice9* m_pDevice; // +0x5e8
};

struct CAurColorState {
    void SetColor(float r, float g, float b, float a);
};

struct CAurShadowVertex {
    float x;
    float y;
    float z;
    unsigned long color;
};

struct CAurShadowConfig {
    int m_pad00[6];
    float m_fShadowAlpha; // +0x18
};

struct CAurShadowLight {
    int m_pad00[0x17];
    float m_fColorR; // +0x5c
    float m_fColorG; // +0x60
    float m_fColorB; // +0x64
};

class CAurScene {
public:
    int m_pad000[0xa3];
    CAurShadowConfig* m_pShadowConfig; // +0x28c

    void RenderShadowOverlay(CAurShadowLight* pLight, float fMinX, float fMinY, float fMaxX, float fMaxY, int nStencilPlane);
};

extern unsigned char g_bFlushPending;
extern unsigned char g_bSoftShadows;
extern IDirect3DDevice9* g_pD3DDevice;
extern IDirect3DTexture9* g_pShadowMaskTexture;
extern IDirect3DSurface9* g_pSoftShadowDepthSurface;
extern CLtiDx9Context* g_pLtiContext;
extern unsigned long g_aRenderStateCache[256];
extern unsigned long g_aDx9StateMap[64];
extern int g_nMatrixMode;
extern int g_nScreenWidth;
extern CAurColorState g_ColorState;

void FlushRenderQueue();
void CheckHR(long hr, const char* pszFile, int nLine);
void Lti_LockDevice(int nFlag);
void Lti_UnlockDevice();
void Lti_SetStencilFunc(int nFunc, int nRef, unsigned long nMask);
void Lti_SetStencilOp(int nFail, int nZFail, int nPass);
void Lti_SetBlendFunc(int nSrc, int nDst);
void MatrixPush();
void MatrixPop();
void MatrixOrtho(double left, double right, double bottom, double top, double znear, double zfar);
void MatrixLoadIdentity();
void MatrixFlush(int nMode);
void* CreateVertexBuffer(int nFlags, int nSize, int nFvf, int nUsage, void** ppOut);
void* LockVertexBuffer(void* pVB, int nOffset, int nSize, int nFlags);
void UnlockVertexBuffer(void* pVB);
void DrawVertexBuffer(int nPrimType, void* pVB, int nVertCount);
void SetupSoftShadowClear();
void SetActiveShader(int nShaderId);
void FlushRenderStates();
void SetVertexShaderMode(int nMode, int a1, int a2, int a3, int a4, int a5);
void ImmediateBegin(int nPrimType);
void ImmediateEnd(int nArg);
void ImmTexCoord2f(int nStage, float u, float v);
void ImmVertex4f(int nStream, float x, float y, float z, float w);

#define DX_CHECK(call, file, line) do { long _hr = (call); CheckHR(_hr, file, line); } while (0)

static inline void Dx9_SetRenderStateMapped(int eState, unsigned long nValue) {
    unsigned long nState = g_aDx9StateMap[eState];
    if (nState != 0x7fffffff) {
        DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nState, nValue), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}
static inline void Dx9_SetRenderStateRaw(unsigned long nState, unsigned long nValue) {
    DX_CHECK(g_pLtiContext->m_pDevice->SetRenderState(nState, nValue), "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

void CAurScene::RenderShadowOverlay(CAurShadowLight* pLight, float fMinX, float fMinY, float fMaxX, float fMaxY, int nStencilPlane) {
    if (g_bFlushPending) {
        FlushRenderQueue();
        g_bFlushPending = 0;
    }

    IDirect3DDevice9* pDevice = g_pD3DDevice;
    IDirect3DSurface9* pOldRenderTarget;
    IDirect3DSurface9* pDepthStencil;
    IDirect3DSurface9* pShadowTargetSurface;
    IDirect3DSurface9* pOldDepthStencilCopy = 0;
    D3DVIEWPORT9 viewport;

    if (g_bSoftShadows) {
        pDevice->GetViewport(&viewport);
        pDevice->GetRenderTarget(0, &pOldRenderTarget);
        pDevice->GetDepthStencilSurface(&pDepthStencil);
        g_pShadowMaskTexture->GetSurfaceLevel(0, &pShadowTargetSurface);
        if (g_pLtiContext->m_nVendorId != 0x1002) {
            IDirect3DSurface9* pDummyDS = g_pSoftShadowDepthSurface;
            pDummyDS->AddRef();
            Lti_LockDevice(0);
            DX_CHECK(pDevice->StretchRect(pDepthStencil, 0, pDummyDS, 0, 0), ".\\aurscene.cpp", 0xa63);
            Lti_UnlockDevice();
            IDirect3DSurface9* pPrevDS = pDepthStencil;
            pDepthStencil = pDummyDS;
            pOldDepthStencilCopy = pPrevDS;
        }
    }

    Dx9_SetRenderStateMapped(10, 1);
    Lti_SetStencilFunc(3, 1 << (nStencilPlane - 1), 0xffffffff);
    Lti_SetStencilOp(0, 0, 0);
    Lti_SetBlendFunc(0, 1);
    Dx9_SetRenderStateRaw(0x3b, 0);
    Dx9_SetRenderStateMapped(11, 0);
    Dx9_SetRenderStateMapped(1, 1);

    g_nMatrixMode = 0;
    MatrixPush();
    MatrixOrtho(0.0, fMaxX, 0.0, fMaxY, -1.0, 1.0);
    MatrixFlush(0);

    g_nMatrixMode = 1;
    MatrixPush();
    MatrixLoadIdentity();
    MatrixFlush(1);

    g_nMatrixMode = 2;
    MatrixPush();
    MatrixLoadIdentity();
    MatrixFlush(2);

    static void* s_pQuadVB = CreateVertexBuffer(0, 0x40, 0x42, 0x11, &s_pQuadVB);
    CAurShadowVertex* pVerts = (CAurShadowVertex*)LockVertexBuffer(s_pQuadVB, 0, 0, 0x2000);

    float fR = pLight->m_fColorR;
    float fG = pLight->m_fColorG;
    float fB = pLight->m_fColorB;
    float fA = m_pShadowConfig->m_fShadowAlpha;

    unsigned long nColor = (int)(fA * 255.0f);
    nColor = (nColor << 8) | (int)(fR * 255.0f);
    nColor = (nColor << 8) | (int)(fG * 255.0f);
    nColor = (nColor << 8) | (int)(fB * 255.0f);

    if (g_bSoftShadows) {
        DX_CHECK(pDevice->SetRenderTarget(0, pShadowTargetSurface), ".\\aurscene.cpp", 0xaa3);
        DX_CHECK(pDevice->SetDepthStencilSurface(pDepthStencil), ".\\aurscene.cpp", 0xaa5);
        DX_CHECK(pDevice->SetViewport(&viewport), ".\\aurscene.cpp", 0xaa7);
        SetupSoftShadowClear();
        DX_CHECK(pDevice->Clear(0, 0, 1, 0, 0.0f, 0), ".\\aurscene.cpp", 0xaaa);
    }

    fMinX = -fMinX;
    fMinY = -fMinY;

    pVerts[0].x = -fMinX;
    pVerts[0].y = -fMinY;
    pVerts[0].z = 0.0f;
    pVerts[0].color = nColor;

    pVerts[1].x = fMaxX;
    pVerts[1].y = -fMinY;
    pVerts[1].z = 0.0f;
    pVerts[1].color = nColor;

    pVerts[2].x = -fMinX;
    pVerts[2].y = fMaxY;
    pVerts[2].z = 0.0f;
    pVerts[2].color = nColor;

    pVerts[3].x = fMaxX;
    pVerts[3].y = fMaxY;
    pVerts[3].z = 0.0f;
    pVerts[3].color = nColor;

    UnlockVertexBuffer(s_pQuadVB);
    DrawVertexBuffer(4, s_pQuadVB, 4);

    if (g_bSoftShadows) {
        pDevice->SetRenderState(0xa8, 0xf);
        DX_CHECK(pDevice->SetRenderTarget(0, pOldRenderTarget), ".\\aurscene.cpp", 0xaf5);
        if (pOldDepthStencilCopy) {
            DX_CHECK(pDevice->SetDepthStencilSurface(pOldDepthStencilCopy), ".\\aurscene.cpp", 0xafa);
        }
        pDevice->SetViewport(&viewport);
        SetupSoftShadowClear();

        pDevice->SetTexture(0, g_pShadowMaskTexture);
        pDevice->SetTexture(1, g_pShadowMaskTexture);
        pDevice->SetTexture(2, g_pShadowMaskTexture);
        pDevice->SetTexture(3, g_pShadowMaskTexture);

        SetActiveShader(0xf010);
        g_ColorState.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
        FlushRenderStates();
        SetVertexShaderMode(0x26, 1, 0, 0, 0, 0);
        Dx9_SetRenderStateMapped(10, 0);

        float aWeights[4];
        aWeights[0] = 0.35f;
        aWeights[1] = 0.35f;
        aWeights[2] = 0.35f;
        aWeights[3] = 0.35f;
        g_pD3DDevice->SetPixelShaderConstantF(0, aWeights, 1);

        float aColor[4];
        aColor[0] = fR;
        aColor[1] = fG;
        aColor[2] = fB;
        aColor[3] = 1.0f;
        g_pD3DDevice->SetPixelShaderConstantF(1, aColor, 1);

        ImmediateBegin(3);

        float fInvWidth = 1.0f / (float)viewport.Width;
        float fStep = fInvWidth + fInvWidth;
        float fU0 = (1.0f - fMinX) * 0.5f;
        float fV0 = (1.0f - fMinY) * 0.5f;
        float fU1 = 0.5f * (fMaxX + 1.0f);
        float fV1 = (fMaxY + 1.0f) * 0.5f;
        float fRightX = fInvWidth * (((float)g_nScreenWidth * 0.5f) * (fMaxX + 1.0f));

        ImmTexCoord2f(1, -fStep, (fV1 + fV0) - fStep);
        ImmTexCoord2f(4, fStep, (fV1 + fV0) - fStep);
        ImmTexCoord2f(5, -fStep, fStep + (fV1 + fV0));
        ImmTexCoord2f(6, fStep, fStep + (fV1 + fV0));
        ImmVertex4f(0, -fMinX, -fMinY, 0.0f, 1.0f);

        ImmTexCoord2f(1, (fU1 + fU0) - fStep, (fV1 + fV0) - fStep);
        ImmTexCoord2f(4, fStep + (fU1 + fU0), (fV1 + fV0) - fStep);
        ImmTexCoord2f(5, (fU1 + fU0) - fStep, fStep + (fV1 + fV0));
        ImmTexCoord2f(6, fStep + (fU1 + fU0), fStep + (fV1 + fV0));
        ImmVertex4f(0, fRightX, -fMinY, 0.0f, 1.0f);

        ImmTexCoord2f(1, -fStep, fV0 - fStep);
        ImmTexCoord2f(4, fStep, fV0 - fStep);
        ImmTexCoord2f(5, -fStep, fV0 + fStep);
        ImmTexCoord2f(6, fStep, fV0 + fStep);
        ImmVertex4f(0, -fMinX, fMaxY, 0.0f, 1.0f);

        ImmTexCoord2f(1, -fStep, fV0 - fStep);
        ImmTexCoord2f(4, fStep, fV0 - fStep);
        ImmTexCoord2f(5, -fStep, fV0 + fStep);
        ImmTexCoord2f(6, fStep, fV0 + fStep);
        ImmVertex4f(0, -fMinX, fMaxY, 0.0f, 1.0f);

        ImmTexCoord2f(1, (fU1 + fU0) - fStep, (fV1 + fV0) - fStep);
        ImmTexCoord2f(4, fStep + (fU1 + fU0), (fV1 + fV0) - fStep);
        ImmTexCoord2f(5, (fU1 + fU0) - fStep, fStep + (fV1 + fV0));
        ImmTexCoord2f(6, fStep + (fU1 + fU0), fStep + (fV1 + fV0));
        ImmVertex4f(0, fRightX, -fMinY, 0.0f, 1.0f);

        ImmTexCoord2f(1, (fU1 + fU0) - fStep, fV0 - fStep);
        ImmTexCoord2f(4, fStep + (fU1 + fU0), fV0 - fStep);
        ImmTexCoord2f(5, (fU1 + fU0) - fStep, fV0 + fStep);
        ImmTexCoord2f(6, fStep + (fU1 + fU0), fV0 + fStep);
        ImmVertex4f(0, fRightX, fMaxY, 0.0f, 1.0f);

        ImmediateEnd(-1);
        SetVertexShaderMode(0x26, 0, 0, 0, 0, 0);

        pDevice->SetTexture(0, 0);
        pDevice->SetTexture(1, 0);
        pDevice->SetTexture(2, 0);
        pDevice->SetTexture(3, 0);

        pOldRenderTarget->Release();
        pShadowTargetSurface->Release();
        pDepthStencil->Release();
        if (pOldDepthStencilCopy) {
            pOldDepthStencilCopy->Release();
        }
    }

    g_nMatrixMode = 0;
    MatrixPop();
    MatrixFlush(0);

    g_nMatrixMode = 1;
    MatrixPop();
    MatrixFlush(1);

    g_nMatrixMode = 2;
    MatrixPop();
    MatrixFlush(2);

    Dx9_SetRenderStateMapped(11, 1);
    Dx9_SetRenderStateMapped(1, 0);
    Dx9_SetRenderStateMapped(10, 1);
}

// Function: je_render_005cbef0
// Address:  0x005cbef0 (519 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:16.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cbef0
/*
 * Notes:
 * Purpose: Blits a source IDirect3DTexture9 onto a destination IDirect3DTexture9 render target using a fullscreen 4-vertex triangle fan (D3DPT_TRIANGLEFAN = 6) with Direct3D 9 half-texel UV offset compensation (0.5f / nWidth, 0.5f / nHeight) and clamped texture addressing (D3DTADDRESS_CLAMP = 3) on sampler 0.
 * 
 * ABI & Calling Convention: Uses __cdecl (plain ret) with 5 stack parameters: an unused 4-byte leading parameter at [esp+0x4] (likely a legacy/Xbox device or context pointer omitted in the D3D9 path), pDestTex at [esp+0x8], pSrcTex at [esp+0xc], nWidth at [esp+0x10], and nHeight at [esp+0x14]. MSVC .NET 2003 allocates an 8-byte local frame (sub esp, 0x8) for pSurface and halfTexelX, while coalescing halfTexelY into nHeight's dead parameter slot and the loop's NDC y/x temporaries into pDestTex and nWidth.
 * 
 * SEH & Codegen Rationale: The fs:0x0 exception frame (trylevel 0 around je_render_0063dbd0, reset to -1 after) comes from /EHsc thread-unsafe guard-bit initialization of the function-local static CAuroraShaderState* pointer (test/or guard bit 0x1). Right-to-left evaluation of inline ternary arguments in SetTexCoord(1, u, v) and SetPosition(0, x, y, 0.0f, 1.0f) produces exact x87 fxch/fadd scheduling for UVs and direct IEEE-754 immediate stores (0xbf800000 / 0x3f800000) for clip-space coordinates.
 * 
 * COM & Vtable Offsets: IDirect3DTexture9::GetSurfaceLevel (+0x48), IDirect3DSurface9::Release (+0x08), IDirect3DDevice9::SetRenderTarget (+0x94), Clear (+0xac), SetTexture (+0x104), SetSamplerState (+0x114); CAuroraPrimBuilder::SetTexCoord (+0x00) and SetPosition (+0x04).
 * 
 * Edge Cases & Modding Notes: Passing nWidth == 0 or nHeight == 0 produces +/-Inf UV offsets; pDestTex and g_pD3DDevice must be non-null (no null checks or HRESULT checks). Modders adjusting post-process resolution or downsampling passes can modify the half-texel offset or sampler filter states here without altering the vertex submission order (TL -> BL -> BR -> TR).
 */

#include "je_common.h"

struct IDirect3DSurface9 {
    virtual int __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
};

struct IDirect3DTexture9 {
    virtual int __stdcall QueryInterface(const void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V09() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V11() = 0;
    virtual void __stdcall V12() = 0;
    virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual int __stdcall GetSurfaceLevel(uint32_t level, IDirect3DSurface9** ppSurfaceLevel) = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V01() = 0;
    virtual void __stdcall V02() = 0;
    virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V05() = 0;
    virtual void __stdcall V06() = 0;
    virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V09() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V11() = 0;
    virtual void __stdcall V12() = 0;
    virtual void __stdcall V13() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0;
    virtual void __stdcall V17() = 0;
    virtual void __stdcall V18() = 0;
    virtual void __stdcall V19() = 0;
    virtual void __stdcall V20() = 0;
    virtual void __stdcall V21() = 0;
    virtual void __stdcall V22() = 0;
    virtual void __stdcall V23() = 0;
    virtual void __stdcall V24() = 0;
    virtual void __stdcall V25() = 0;
    virtual void __stdcall V26() = 0;
    virtual void __stdcall V27() = 0;
    virtual void __stdcall V28() = 0;
    virtual void __stdcall V29() = 0;
    virtual void __stdcall V30() = 0;
    virtual void __stdcall V31() = 0;
    virtual void __stdcall V32() = 0;
    virtual void __stdcall V33() = 0;
    virtual void __stdcall V34() = 0;
    virtual void __stdcall V35() = 0;
    virtual void __stdcall V36() = 0;
    virtual int __stdcall SetRenderTarget(uint32_t renderTargetIndex, IDirect3DSurface9* pRenderTarget) = 0;
    virtual void __stdcall V38() = 0;
    virtual void __stdcall V39() = 0;
    virtual void __stdcall V40() = 0;
    virtual void __stdcall V41() = 0;
    virtual void __stdcall V42() = 0;
    virtual int __stdcall Clear(uint32_t count, const void* pRects, uint32_t flags, uint32_t color, float z, uint32_t stencil) = 0;
    virtual void __stdcall V44() = 0;
    virtual void __stdcall V45() = 0;
    virtual void __stdcall V46() = 0;
    virtual void __stdcall V47() = 0;
    virtual void __stdcall V48() = 0;
    virtual void __stdcall V49() = 0;
    virtual void __stdcall V50() = 0;
    virtual void __stdcall V51() = 0;
    virtual void __stdcall V52() = 0;
    virtual void __stdcall V53() = 0;
    virtual void __stdcall V54() = 0;
    virtual void __stdcall V55() = 0;
    virtual void __stdcall V56() = 0;
    virtual void __stdcall V57() = 0;
    virtual void __stdcall V58() = 0;
    virtual void __stdcall V59() = 0;
    virtual void __stdcall V60() = 0;
    virtual void __stdcall V61() = 0;
    virtual void __stdcall V62() = 0;
    virtual void __stdcall V63() = 0;
    virtual void __stdcall V64() = 0;
    virtual int __stdcall SetTexture(uint32_t stage, IDirect3DTexture9* pTexture) = 0;
    virtual void __stdcall V66() = 0;
    virtual void __stdcall V67() = 0;
    virtual void __stdcall V68() = 0;
    virtual int __stdcall SetSamplerState(uint32_t sampler, uint32_t type, uint32_t value) = 0;
};

struct CAuroraShaderState {
    void Apply();
};

struct CAuroraColorState {
    void SetColor(float r, float g, float b, float a);
};

struct CAuroraPrimBuilder {
    virtual void SetTexCoord(int stage, float u, float v) = 0;
    virtual void SetPosition(int index, float x, float y, float z, float w) = 0;
    void Begin(int primType);
    void End(int count);
};

extern CAuroraShaderState* je_render_0063dbd0();
extern void je_render_005c8be0();

extern IDirect3DDevice9* g_pD3DDevice;
extern int g_nShaderMode;
extern CAuroraColorState g_QuadColor;
extern CAuroraColorState* g_pActiveColor;
extern CAuroraPrimBuilder* g_pPrimBuilder;

void sub_005cbef0(void* pUnused, IDirect3DTexture9* pDestTex, IDirect3DTexture9* pSrcTex, int nWidth, int nHeight) {
    static CAuroraShaderState* s_pShader = je_render_0063dbd0();

    IDirect3DSurface9* pSurface;
    pDestTex->GetSurfaceLevel(0, &pSurface);
    g_pD3DDevice->SetRenderTarget(0, pSurface);
    pSurface->Release();
    g_pD3DDevice->Clear(0, 0, 1, 0, 1.0f, 0);
    g_pD3DDevice->SetTexture(0, pSrcTex);
    g_pD3DDevice->SetSamplerState(0, 1, 3);
    g_pD3DDevice->SetSamplerState(0, 2, 3);

    float halfTexelX = 0.5f / nWidth;
    float halfTexelY = 0.5f / nHeight;

    g_nShaderMode = 0;
    s_pShader->Apply();
    g_QuadColor.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    g_pActiveColor = &g_QuadColor;
    je_render_005c8be0();

    g_pPrimBuilder->Begin(6);
    for (int i = 0; i < 4; ++i) {
        g_pPrimBuilder->SetTexCoord(
            1,
            ((i == 0 || i == 1) ? 0.0f : 1.0f) + halfTexelX,
            ((i == 0 || i == 3) ? 0.0f : 1.0f) + halfTexelY);
        g_pPrimBuilder->SetPosition(
            0,
            (i == 0 || i == 1) ? -1.0f : 1.0f,
            (i == 0 || i == 3) ? 1.0f : -1.0f,
            0.0f,
            1.0f);
    }
    g_pPrimBuilder->End(-1);
}

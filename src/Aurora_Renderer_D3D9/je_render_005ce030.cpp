// Function: je_render_005ce030
// Address:  0x005ce030 (1099 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:40.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ce030
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl fullscreen post-processing composite pass (VA 0x005CE030, 1099 bytes, 310 instructions, 2 stack parameters: pTex1 at +0x04 and pTex0 at +0x08). Sets blend mode (2, 3), broadcasts the global float tint intensity (0.75f in .rdata/.data) into a local Vector3 color via chained assignment (color.z = color.y = color.x = g_fBloomIntensity), and flushes pending render state via the global state manager. Binds pTex0 to D3D9 stage 0 (IDirect3DDevice9::SetTexture, vtable +0x104) and pTex1 to stage 1, binds the global LUT/secondary texture object via vtable slot +0xDC on stage 2, and clears stage 3, invalidating g_aBoundTextures[0..2] and configuring sampler states through g_pRenderer->m_pD3DDevice (renderer offset +0x5E8) SetSamplerState (vtable +0x114) with HRESULT validation at source line 0x8B (139) and shadow-cache updates: linear mip/mag filtering (types 7 and 5 = 2) on stages 0..2 plus clamp addressing (types 1 and 2 = 3) on stage 1. Binds the composite pixel shader (SetPixelShader, vtable +0x1AC), uploads the RGB+alpha (1.0f) constant to c0 via SetPixelShaderConstantF (vtable +0x1B4) using a const float& temporary whose stack slot (-0x10) is later shared with the loop's X coordinate ternary temporary to keep the local frame at 0x1C bytes. Flushes render state, selects the fullscreen quad vertex declaration, computes D3D9 half-texel offsets (0.5f / g_nViewportWidth and 0.5f / g_nViewportHeight), and emits a 4-vertex NDC triangle fan (D3DPT_TRIANGLEFAN = 6) with three UV channels (semantics 1, 4, 5) via the immediate builder vtable (+0x00 TexCoord2f, +0x04 Position4f). Finally unbinds the pixel shader and clears texture stages 0..3 and their cache entries; edge cases: assumes non-zero viewport dimensions (no division-by-zero guard) and non-null global device, state manager, LUT texture, and builder pointers.
 */

#include "je_common.h"

struct IDirect3DBaseTexture9;
struct IDirect3DPixelShader9;

struct IDirect3DDevice9 {
    virtual int32_t __stdcall vfn_000() = 0;
    virtual int32_t __stdcall vfn_004() = 0;
    virtual int32_t __stdcall vfn_008() = 0;
    virtual int32_t __stdcall vfn_00c() = 0;
    virtual int32_t __stdcall vfn_010() = 0;
    virtual int32_t __stdcall vfn_014() = 0;
    virtual int32_t __stdcall vfn_018() = 0;
    virtual int32_t __stdcall vfn_01c() = 0;
    virtual int32_t __stdcall vfn_020() = 0;
    virtual int32_t __stdcall vfn_024() = 0;
    virtual int32_t __stdcall vfn_028() = 0;
    virtual int32_t __stdcall vfn_02c() = 0;
    virtual int32_t __stdcall vfn_030() = 0;
    virtual int32_t __stdcall vfn_034() = 0;
    virtual int32_t __stdcall vfn_038() = 0;
    virtual int32_t __stdcall vfn_03c() = 0;
    virtual int32_t __stdcall vfn_040() = 0;
    virtual int32_t __stdcall vfn_044() = 0;
    virtual int32_t __stdcall vfn_048() = 0;
    virtual int32_t __stdcall vfn_04c() = 0;
    virtual int32_t __stdcall vfn_050() = 0;
    virtual int32_t __stdcall vfn_054() = 0;
    virtual int32_t __stdcall vfn_058() = 0;
    virtual int32_t __stdcall vfn_05c() = 0;
    virtual int32_t __stdcall vfn_060() = 0;
    virtual int32_t __stdcall vfn_064() = 0;
    virtual int32_t __stdcall vfn_068() = 0;
    virtual int32_t __stdcall vfn_06c() = 0;
    virtual int32_t __stdcall vfn_070() = 0;
    virtual int32_t __stdcall vfn_074() = 0;
    virtual int32_t __stdcall vfn_078() = 0;
    virtual int32_t __stdcall vfn_07c() = 0;
    virtual int32_t __stdcall vfn_080() = 0;
    virtual int32_t __stdcall vfn_084() = 0;
    virtual int32_t __stdcall vfn_088() = 0;
    virtual int32_t __stdcall vfn_08c() = 0;
    virtual int32_t __stdcall vfn_090() = 0;
    virtual int32_t __stdcall vfn_094() = 0;
    virtual int32_t __stdcall vfn_098() = 0;
    virtual int32_t __stdcall vfn_09c() = 0;
    virtual int32_t __stdcall vfn_0a0() = 0;
    virtual int32_t __stdcall vfn_0a4() = 0;
    virtual int32_t __stdcall vfn_0a8() = 0;
    virtual int32_t __stdcall vfn_0ac() = 0;
    virtual int32_t __stdcall vfn_0b0() = 0;
    virtual int32_t __stdcall vfn_0b4() = 0;
    virtual int32_t __stdcall vfn_0b8() = 0;
    virtual int32_t __stdcall vfn_0bc() = 0;
    virtual int32_t __stdcall vfn_0c0() = 0;
    virtual int32_t __stdcall vfn_0c4() = 0;
    virtual int32_t __stdcall vfn_0c8() = 0;
    virtual int32_t __stdcall vfn_0cc() = 0;
    virtual int32_t __stdcall vfn_0d0() = 0;
    virtual int32_t __stdcall vfn_0d4() = 0;
    virtual int32_t __stdcall vfn_0d8() = 0;
    virtual int32_t __stdcall vfn_0dc() = 0;
    virtual int32_t __stdcall vfn_0e0() = 0;
    virtual int32_t __stdcall vfn_0e4() = 0;
    virtual int32_t __stdcall vfn_0e8() = 0;
    virtual int32_t __stdcall vfn_0ec() = 0;
    virtual int32_t __stdcall vfn_0f0() = 0;
    virtual int32_t __stdcall vfn_0f4() = 0;
    virtual int32_t __stdcall vfn_0f8() = 0;
    virtual int32_t __stdcall vfn_0fc() = 0;
    virtual int32_t __stdcall vfn_100() = 0;
    virtual int32_t __stdcall SetTexture(uint32_t stage, IDirect3DBaseTexture9* pTexture) = 0;
    virtual int32_t __stdcall vfn_108() = 0;
    virtual int32_t __stdcall vfn_10c() = 0;
    virtual int32_t __stdcall vfn_110() = 0;
    virtual int32_t __stdcall SetSamplerState(uint32_t sampler, uint32_t type, uint32_t value) = 0;
    virtual int32_t __stdcall vfn_118() = 0;
    virtual int32_t __stdcall vfn_11c() = 0;
    virtual int32_t __stdcall vfn_120() = 0;
    virtual int32_t __stdcall vfn_124() = 0;
    virtual int32_t __stdcall vfn_128() = 0;
    virtual int32_t __stdcall vfn_12c() = 0;
    virtual int32_t __stdcall vfn_130() = 0;
    virtual int32_t __stdcall vfn_134() = 0;
    virtual int32_t __stdcall vfn_138() = 0;
    virtual int32_t __stdcall vfn_13c() = 0;
    virtual int32_t __stdcall vfn_140() = 0;
    virtual int32_t __stdcall vfn_144() = 0;
    virtual int32_t __stdcall vfn_148() = 0;
    virtual int32_t __stdcall vfn_14c() = 0;
    virtual int32_t __stdcall vfn_150() = 0;
    virtual int32_t __stdcall vfn_154() = 0;
    virtual int32_t __stdcall vfn_158() = 0;
    virtual int32_t __stdcall vfn_15c() = 0;
    virtual int32_t __stdcall vfn_160() = 0;
    virtual int32_t __stdcall vfn_164() = 0;
    virtual int32_t __stdcall vfn_168() = 0;
    virtual int32_t __stdcall vfn_16c() = 0;
    virtual int32_t __stdcall vfn_170() = 0;
    virtual int32_t __stdcall vfn_174() = 0;
    virtual int32_t __stdcall vfn_178() = 0;
    virtual int32_t __stdcall vfn_17c() = 0;
    virtual int32_t __stdcall vfn_180() = 0;
    virtual int32_t __stdcall vfn_184() = 0;
    virtual int32_t __stdcall vfn_188() = 0;
    virtual int32_t __stdcall vfn_18c() = 0;
    virtual int32_t __stdcall vfn_190() = 0;
    virtual int32_t __stdcall vfn_194() = 0;
    virtual int32_t __stdcall vfn_198() = 0;
    virtual int32_t __stdcall vfn_19c() = 0;
    virtual int32_t __stdcall vfn_1a0() = 0;
    virtual int32_t __stdcall vfn_1a4() = 0;
    virtual int32_t __stdcall vfn_1a8() = 0;
    virtual int32_t __stdcall SetPixelShader(IDirect3DPixelShader9* pShader) = 0;
    virtual int32_t __stdcall vfn_1b0() = 0;
    virtual int32_t __stdcall SetPixelShaderConstantF(uint32_t startReg, const float* pConstantData, uint32_t vector4fCount) = 0;
};

struct AuroraRenderer {
    uint8_t pad_000[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

struct AuroraStateManager {
    void FlushRenderState();
};

struct AuroraTextureObj {
    virtual void vfn_000() = 0;
    virtual void vfn_004() = 0;
    virtual void vfn_008() = 0;
    virtual void vfn_00c() = 0;
    virtual void vfn_010() = 0;
    virtual void vfn_014() = 0;
    virtual void vfn_018() = 0;
    virtual void vfn_01c() = 0;
    virtual void vfn_020() = 0;
    virtual void vfn_024() = 0;
    virtual void vfn_028() = 0;
    virtual void vfn_02c() = 0;
    virtual void vfn_030() = 0;
    virtual void vfn_034() = 0;
    virtual void vfn_038() = 0;
    virtual void vfn_03c() = 0;
    virtual void vfn_040() = 0;
    virtual void vfn_044() = 0;
    virtual void vfn_048() = 0;
    virtual void vfn_04c() = 0;
    virtual void vfn_050() = 0;
    virtual void vfn_054() = 0;
    virtual void vfn_058() = 0;
    virtual void vfn_05c() = 0;
    virtual void vfn_060() = 0;
    virtual void vfn_064() = 0;
    virtual void vfn_068() = 0;
    virtual void vfn_06c() = 0;
    virtual void vfn_070() = 0;
    virtual void vfn_074() = 0;
    virtual void vfn_078() = 0;
    virtual void vfn_07c() = 0;
    virtual void vfn_080() = 0;
    virtual void vfn_084() = 0;
    virtual void vfn_088() = 0;
    virtual void vfn_08c() = 0;
    virtual void vfn_090() = 0;
    virtual void vfn_094() = 0;
    virtual void vfn_098() = 0;
    virtual void vfn_09c() = 0;
    virtual void vfn_0a0() = 0;
    virtual void vfn_0a4() = 0;
    virtual void vfn_0a8() = 0;
    virtual void vfn_0ac() = 0;
    virtual void vfn_0b0() = 0;
    virtual void vfn_0b4() = 0;
    virtual void vfn_0b8() = 0;
    virtual void vfn_0bc() = 0;
    virtual void vfn_0c0() = 0;
    virtual void vfn_0c4() = 0;
    virtual void vfn_0c8() = 0;
    virtual void vfn_0cc() = 0;
    virtual void vfn_0d0() = 0;
    virtual void vfn_0d4() = 0;
    virtual void vfn_0d8() = 0;
    virtual void BindTexture() = 0;
};

struct ImmediateBuilder {
    virtual void TexCoord2f(uint32_t semantic, float u, float v) = 0;
    virtual void Position4f(uint32_t semantic, float x, float y, float z, float w) = 0;
    void Begin(uint32_t primType);
    void End(int32_t count);
};

extern void SetBlendMode(int32_t src, int32_t dst);
extern void CheckD3DResult(int32_t hr, const char* szExpr, int32_t line);
extern const float* PackColorConstant(const Vector3& color, const float& alpha);
extern void PrepareQuadState();

extern AuroraRenderer* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern AuroraStateManager* g_pStateManager;
extern AuroraTextureObj* g_pBloomLutTexture;
extern IDirect3DPixelShader9* g_pCompositePixelShader;
extern ImmediateBuilder* g_pImmediateBuilder;
extern const char g_szSetSamplerStateExpr[];
extern uint32_t g_aBoundTextures[4];
extern uint32_t g_aSamplerStates[4][16];
extern uint32_t g_nActiveTextureStage;
extern int32_t g_nViewportWidth;
extern int32_t g_nViewportHeight;
extern void* g_pActiveVertexDecl;
extern uint32_t g_QuadVertexDecl;
extern float g_fBloomIntensity;

static inline void SetSamplerStateCached(uint32_t stage, uint32_t type, uint32_t value) {
    int32_t hr = g_pRenderer->m_pD3DDevice->SetSamplerState(stage, type, value);
    CheckD3DResult(hr, g_szSetSamplerStateExpr, 0x8b);
    g_aSamplerStates[stage][type] = value;
}

void __cdecl sub_005ce030(IDirect3DBaseTexture9* pTex1, IDirect3DBaseTexture9* pTex0) {
    SetBlendMode(2, 3);

    Vector3 color;
    color.z = color.y = color.x = g_fBloomIntensity;

    g_pStateManager->FlushRenderState();

    g_pD3DDevice->SetTexture(0, pTex0);
    g_aBoundTextures[0] = 0;
    SetSamplerStateCached(0, 7, 2);
    SetSamplerStateCached(0, 5, 2);

    g_pD3DDevice->SetTexture(1, pTex1);
    g_aBoundTextures[1] = 0;
    SetSamplerStateCached(1, 7, 2);
    SetSamplerStateCached(1, 5, 2);
    SetSamplerStateCached(1, 1, 3);
    SetSamplerStateCached(1, 2, 3);

    g_nActiveTextureStage = 2;
    g_pBloomLutTexture->BindTexture();
    g_nActiveTextureStage = 0;
    g_aBoundTextures[2] = 0;
    SetSamplerStateCached(2, 7, 2);
    SetSamplerStateCached(2, 5, 2);

    g_pD3DDevice->SetTexture(3, 0);

    g_pD3DDevice->SetPixelShader(g_pCompositePixelShader);

    g_pD3DDevice->SetPixelShaderConstantF(0, PackColorConstant(color, 1.0f), 1);

    g_pStateManager->FlushRenderState();

    g_pActiveVertexDecl = &g_QuadVertexDecl;
    float halfU = 0.5f / (float)g_nViewportWidth;
    float halfV = 0.5f / (float)g_nViewportHeight;
    PrepareQuadState();

    g_pImmediateBuilder->Begin(6);

    for (int32_t i = 0; i < 4; ++i) {
        g_pImmediateBuilder->TexCoord2f(1, ((i == 0 || i == 1) ? 0.0f : 1.0f) + halfU, ((i == 0 || i == 3) ? 0.0f : 1.0f) + halfV);
        g_pImmediateBuilder->TexCoord2f(4, ((i == 0 || i == 1) ? 0.0f : 1.0f) + halfU, ((i == 0 || i == 3) ? 0.0f : 1.0f) + halfV);
        g_pImmediateBuilder->TexCoord2f(5, ((i == 0 || i == 1) ? 0.0f : 1.0f) + halfU, ((i == 0 || i == 3) ? 0.0f : 1.0f) + halfV);
        g_pImmediateBuilder->Position4f(0, (i == 0 || i == 1) ? -1.0f : 1.0f, (i == 0 || i == 3) ? 1.0f : -1.0f, 0.0f, 1.0f);
    }

    g_pImmediateBuilder->End(-1);

    g_pD3DDevice->SetPixelShader(0);

    for (int32_t j = 0; j < 4; ++j) {
        g_pD3DDevice->SetTexture(j, 0);
        g_aBoundTextures[j] = 0;
    }
}

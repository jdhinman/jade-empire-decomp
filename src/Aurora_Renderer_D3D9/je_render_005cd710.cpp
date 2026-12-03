// Function: je_render_005cd710
// Address:  0x005cd710 (1056 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:13:23.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cd710
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl post-processing fullscreen quad pass (VA 0x005CD710, 1056 bytes, 302 instructions) taking a single IDirect3DBaseTexture9* source render-target pointer on the stack ([esp+0x5c] after sub esp,0x48 and 4 saved registers). Sets blend mode (2, 3), flushes render state via g_pStateManager->ApplyState(), binds the source texture to D3D9 stage 0 via IDirect3DDevice9::SetTexture (vtable +0x104), invalidates the stage-0 texture cache, and configures stage-0 ADDRESSU (1) and ADDRESSV (2) sampler states to D3DTADDRESS_CLAMP (3) through the renderer wrapper at [g_pRenderer+0x5e8] (IDirect3DDevice9::SetSamplerState, vtable +0x114), passing each HRESULT to the line-0x8b D3D error checker and updating cached sampler state globals. Populates a 4xVector4 (64-byte) pixel-shader constant block on the stack: c[0] holds Paul Haeberli luminance weights (0.3086f, 0.6094f, 0.0820f, 0.0f), c[1] and c[2] copy color-grading parameter vectors from globals, and c[3] stores (0.0f, 0.0f, g_fParamA - g_fParamB, g_fParamC - g_fParamD). When the feature toggle returns non-zero and the x87 equality check (fucompp/fnstsw/test ah,0x44/jp) succeeds, it selects the lightweight pixel shader (IDirect3DDevice9::SetPixelShader, vtable +0x1ac) and uploads c[0..1] via SetPixelShaderConstantF (vtable +0x1b4); otherwise it sets stage-1 MIPFILTER (7) and MAGFILTER (5) to D3DTEXF_LINEAR (2), binds the lookup texture (vtable +0xdc), selects the full LUT pixel shader, and uploads c[0..2]. After merging both paths, it computes D3D9 half-texel offsets u0 = 0.5f / (float)g_nScreenWidth and v0 = 0.5f / (float)g_nScreenHeight before uploading c[3], sets the vertex format, and emits a 4-vertex D3DPT_TRIANGLEFAN (6) fullscreen quad covering [-1, 1] clip space with texel-aligned stage-1 UVs [u0..u0+1, v0..v0+1] and normalized stage-4 UVs [0..1, 0..1], then unbinds the pixel shader and stage-1 texture. Codegen details: storing SetSamplerState's HRESULT in a local before CheckD3DError prevents right-to-left argument pushes from hoisting above the COM call, and assigning c[3].y before c[3].x matches the exact stack-slot write order.
 */

#include "je_common.h"

struct D3DDevice9 {
    virtual void __stdcall pad_000() = 0;
    virtual void __stdcall pad_001() = 0;
    virtual void __stdcall pad_002() = 0;
    virtual void __stdcall pad_003() = 0;
    virtual void __stdcall pad_004() = 0;
    virtual void __stdcall pad_005() = 0;
    virtual void __stdcall pad_006() = 0;
    virtual void __stdcall pad_007() = 0;
    virtual void __stdcall pad_008() = 0;
    virtual void __stdcall pad_009() = 0;
    virtual void __stdcall pad_010() = 0;
    virtual void __stdcall pad_011() = 0;
    virtual void __stdcall pad_012() = 0;
    virtual void __stdcall pad_013() = 0;
    virtual void __stdcall pad_014() = 0;
    virtual void __stdcall pad_015() = 0;
    virtual void __stdcall pad_016() = 0;
    virtual void __stdcall pad_017() = 0;
    virtual void __stdcall pad_018() = 0;
    virtual void __stdcall pad_019() = 0;
    virtual void __stdcall pad_020() = 0;
    virtual void __stdcall pad_021() = 0;
    virtual void __stdcall pad_022() = 0;
    virtual void __stdcall pad_023() = 0;
    virtual void __stdcall pad_024() = 0;
    virtual void __stdcall pad_025() = 0;
    virtual void __stdcall pad_026() = 0;
    virtual void __stdcall pad_027() = 0;
    virtual void __stdcall pad_028() = 0;
    virtual void __stdcall pad_029() = 0;
    virtual void __stdcall pad_030() = 0;
    virtual void __stdcall pad_031() = 0;
    virtual void __stdcall pad_032() = 0;
    virtual void __stdcall pad_033() = 0;
    virtual void __stdcall pad_034() = 0;
    virtual void __stdcall pad_035() = 0;
    virtual void __stdcall pad_036() = 0;
    virtual void __stdcall pad_037() = 0;
    virtual void __stdcall pad_038() = 0;
    virtual void __stdcall pad_039() = 0;
    virtual void __stdcall pad_040() = 0;
    virtual void __stdcall pad_041() = 0;
    virtual void __stdcall pad_042() = 0;
    virtual void __stdcall pad_043() = 0;
    virtual void __stdcall pad_044() = 0;
    virtual void __stdcall pad_045() = 0;
    virtual void __stdcall pad_046() = 0;
    virtual void __stdcall pad_047() = 0;
    virtual void __stdcall pad_048() = 0;
    virtual void __stdcall pad_049() = 0;
    virtual void __stdcall pad_050() = 0;
    virtual void __stdcall pad_051() = 0;
    virtual void __stdcall pad_052() = 0;
    virtual void __stdcall pad_053() = 0;
    virtual void __stdcall pad_054() = 0;
    virtual void __stdcall pad_055() = 0;
    virtual void __stdcall pad_056() = 0;
    virtual void __stdcall pad_057() = 0;
    virtual void __stdcall pad_058() = 0;
    virtual void __stdcall pad_059() = 0;
    virtual void __stdcall pad_060() = 0;
    virtual void __stdcall pad_061() = 0;
    virtual void __stdcall pad_062() = 0;
    virtual void __stdcall pad_063() = 0;
    virtual void __stdcall pad_064() = 0;
    virtual int32_t __stdcall SetTexture(uint32_t stage, void *pTexture) = 0;
    virtual void __stdcall pad_066() = 0;
    virtual void __stdcall pad_067() = 0;
    virtual void __stdcall pad_068() = 0;
    virtual int32_t __stdcall SetSamplerState(uint32_t sampler, uint32_t type, uint32_t value) = 0;
    virtual void __stdcall pad_070() = 0;
    virtual void __stdcall pad_071() = 0;
    virtual void __stdcall pad_072() = 0;
    virtual void __stdcall pad_073() = 0;
    virtual void __stdcall pad_074() = 0;
    virtual void __stdcall pad_075() = 0;
    virtual void __stdcall pad_076() = 0;
    virtual void __stdcall pad_077() = 0;
    virtual void __stdcall pad_078() = 0;
    virtual void __stdcall pad_079() = 0;
    virtual void __stdcall pad_080() = 0;
    virtual void __stdcall pad_081() = 0;
    virtual void __stdcall pad_082() = 0;
    virtual void __stdcall pad_083() = 0;
    virtual void __stdcall pad_084() = 0;
    virtual void __stdcall pad_085() = 0;
    virtual void __stdcall pad_086() = 0;
    virtual void __stdcall pad_087() = 0;
    virtual void __stdcall pad_088() = 0;
    virtual void __stdcall pad_089() = 0;
    virtual void __stdcall pad_090() = 0;
    virtual void __stdcall pad_091() = 0;
    virtual void __stdcall pad_092() = 0;
    virtual void __stdcall pad_093() = 0;
    virtual void __stdcall pad_094() = 0;
    virtual void __stdcall pad_095() = 0;
    virtual void __stdcall pad_096() = 0;
    virtual void __stdcall pad_097() = 0;
    virtual void __stdcall pad_098() = 0;
    virtual void __stdcall pad_099() = 0;
    virtual void __stdcall pad_100() = 0;
    virtual void __stdcall pad_101() = 0;
    virtual void __stdcall pad_102() = 0;
    virtual void __stdcall pad_103() = 0;
    virtual void __stdcall pad_104() = 0;
    virtual void __stdcall pad_105() = 0;
    virtual void __stdcall pad_106() = 0;
    virtual int32_t __stdcall SetPixelShader(void *pShader) = 0;
    virtual void __stdcall pad_108() = 0;
    virtual int32_t __stdcall SetPixelShaderConstantF(uint32_t startReg, const float *pData, uint32_t count) = 0;
};

struct RendererState {
    uint8_t m_pad[0x5e8];
    D3DDevice9 *m_pDevice;
};

struct StateManager {
    void ApplyState();
};

struct LookupTexture {
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void Bind() = 0;
};

struct ImmediateDraw {
    virtual void SetTexCoord2f(int32_t stage, float u, float v) = 0;
    virtual void SetVertex4f(int32_t stage, float x, float y, float z, float w) = 0;
    void Begin(int32_t primType);
    void End(int32_t count);
};

extern void __cdecl SetBlendMode(int32_t src, int32_t dst);
extern void __cdecl CheckD3DError(int32_t hr, const char *file, int32_t line);
extern int32_t __cdecl IsFeatureEnabled(const char *section, const char *key);
extern void __cdecl ApplyVertexFormat();

extern StateManager *g_pStateManager;
extern D3DDevice9 *g_pD3DDevice;
extern RendererState *g_pRenderer;
extern ImmediateDraw *g_pImmediate;
extern LookupTexture *g_pLookupTex;

extern const char g_szD3DFile[];
extern const char g_szSection[];
extern const char g_szKey[];

extern void *g_pCachedTex0;
extern void *g_pCachedTex1;
extern uint32_t g_dwSamplerAddrU0;
extern uint32_t g_dwSamplerAddrV0;
extern uint32_t g_dwSamplerMip1;
extern uint32_t g_dwSamplerMag1;
extern uint32_t g_dwActiveStage;
extern uint32_t g_dwStageFlag;
extern void *g_pCurrentFormat;
extern uint32_t g_vertexFormatDesc;

extern void *g_pSimplePixelShader;
extern void *g_pLutPixelShader;

extern float g_fParamA;
extern float g_fParamB;
extern float g_fParamC;
extern float g_fParamD;
extern Vector4 g_vConst1;
extern Vector4 g_vConst2;
extern float g_fCompareA;
extern float g_fCompareB;
extern int32_t g_nScreenWidth;
extern int32_t g_nScreenHeight;

static __forceinline void SetSamplerStateChecked(uint32_t stage, uint32_t state, uint32_t val, uint32_t &cache) {
    int32_t hr = g_pRenderer->m_pDevice->SetSamplerState(stage, state, val);
    CheckD3DError(hr, g_szD3DFile, 0x8b);
    cache = val;
}

void __cdecl sub_005cd710(void *pTexture) {
    SetBlendMode(2, 3);
    g_pStateManager->ApplyState();
    g_pD3DDevice->SetTexture(0, pTexture);
    g_pCachedTex0 = 0;

    SetSamplerStateChecked(0, 1, 3, g_dwSamplerAddrU0);
    SetSamplerStateChecked(0, 2, 3, g_dwSamplerAddrV0);

    Vector4 c[4];
    c[0].x = 0.3086f;
    c[0].y = 0.6094f;
    c[0].z = 0.0820f;
    c[0].w = 0.0f;
    c[1] = g_vConst1;
    c[2] = g_vConst2;
    c[3].y = 0.0f;
    c[3].x = 0.0f;
    c[3].z = g_fParamA - g_fParamB;
    c[3].w = g_fParamC - g_fParamD;

    if (IsFeatureEnabled(g_szSection, g_szKey) && g_fCompareA == g_fCompareB) {
        g_pD3DDevice->SetPixelShader(g_pSimplePixelShader);
        g_pD3DDevice->SetPixelShaderConstantF(0, &c[0].x, 1);
        g_pD3DDevice->SetPixelShaderConstantF(1, &c[1].x, 1);
    } else {
        g_dwActiveStage = 1;
        g_dwStageFlag = 0;
        SetSamplerStateChecked(1, 7, 2, g_dwSamplerMip1);
        SetSamplerStateChecked(1, 5, 2, g_dwSamplerMag1);
        g_pLookupTex->Bind();
        g_pCachedTex1 = 0;
        g_pD3DDevice->SetPixelShader(g_pLutPixelShader);
        g_pD3DDevice->SetPixelShaderConstantF(0, &c[0].x, 1);
        g_pD3DDevice->SetPixelShaderConstantF(1, &c[1].x, 1);
        g_pD3DDevice->SetPixelShaderConstantF(2, &c[2].x, 1);
    }

    float u0 = 0.5f / (float)g_nScreenWidth;
    float v0 = 0.5f / (float)g_nScreenHeight;
    g_pD3DDevice->SetPixelShaderConstantF(3, &c[3].x, 1);

    g_pCurrentFormat = &g_vertexFormatDesc;
    ApplyVertexFormat();
    g_pImmediate->Begin(6);

    g_pImmediate->SetTexCoord2f(1, u0, v0);
    g_pImmediate->SetTexCoord2f(4, 0.0f, 0.0f);
    g_pImmediate->SetVertex4f(0, -1.0f, 1.0f, 0.0f, 1.0f);

    g_pImmediate->SetTexCoord2f(1, u0, v0 + 1.0f);
    g_pImmediate->SetTexCoord2f(4, 0.0f, 1.0f);
    g_pImmediate->SetVertex4f(0, -1.0f, -1.0f, 0.0f, 1.0f);

    g_pImmediate->SetTexCoord2f(1, u0 + 1.0f, v0 + 1.0f);
    g_pImmediate->SetTexCoord2f(4, 1.0f, 1.0f);
    g_pImmediate->SetVertex4f(0, 1.0f, -1.0f, 0.0f, 1.0f);

    g_pImmediate->SetTexCoord2f(1, u0 + 1.0f, v0);
    g_pImmediate->SetTexCoord2f(4, 1.0f, 0.0f);
    g_pImmediate->SetVertex4f(0, 1.0f, 1.0f, 0.0f, 1.0f);

    g_pImmediate->End(-1);
    g_pD3DDevice->SetPixelShader(0);
    g_pD3DDevice->SetTexture(1, 0);
    g_pCachedTex1 = 0;
}

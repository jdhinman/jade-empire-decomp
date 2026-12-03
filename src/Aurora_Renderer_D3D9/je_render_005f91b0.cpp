// Function: je_render_005f91b0
// Address:  0x005f91b0 (1085 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:18:12.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f91b0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl shader-driven material/water/bump-mapped mesh render pass (VA 0x005F91B0, 1085 bytes, 1 stack argument `RenderNode *node`, 0x54-byte stack frame). Early-outs immediately when `g_nWaterEffectEnabled == 0`, and falls back to plain geometry rendering `je_render_005f5c20(node)` when `g_pEffectContext == 0`. Otherwise binds the environment/effect texture at `g_pEffectContext+0x28` to texture stage 3 (`je_render_005ca110`), resolves the active `MaterialData*` from `node+0x70` (falling back to `node->m_pMeshPart+0xF4` via `node+0x04`), and queries base and bump texture dimensions via virtual methods `+0x68` (`GetWidth`) and `+0x6C` (`GetHeight`) on `mat+0x3C` and `mat+0x48`.
 * 
 * Key struct layouts & constants: `MeshPart+0xB8` holds render flags tested against bit `0x40` (selects pixel shader pass `0x16` without lightmap vs `0x15` with `node+0x78` lightmap, and selects vertex shader binding via `je_render_0063e500` with secondary bit `0x08`) and `+0xF4` default material. `MaterialData` stores integer blend toggles at `+0x04`/`+0x08`, UV scale float at `+0x14`, RGB tint floats at `+0x24..+0x2C` (remapped via `(c - 0.5f) * 2.0f` emitting `fsub 0.5f; fadd st(0), st`), and texture pointers at `+0x3C`, `+0x44`, `+0x48`. `RenderNode` stores mesh part (`+0x04`), optional alpha controller (`+0x38`, vtable `+0x240` returning float scale), base alpha (`+0x6C`), override material (`+0x70`), vertex-shader height param (`+0x74`), and lightmap (`+0x78`). Sets D3D9 VS constants c14, c16, c15 (`IDirect3DDevice9::SetVertexShaderConstantF`, vtable `+0x178`, `__stdcall`) via an inlined 4-float helper so zero-constant stores schedule between `push 0x10` and `push eax`, sets `g_pRenderer+0x4B8=9` and `+0x4BC=1`, populates 3 PS constant vectors (`SetPixelShaderConstantF`, vtable `+0x1B4`), binds pixel shader pass (`je_render_005d2b70`), optionally tracks bound textures (`je_render_0059ac80`), draws via `je_render_005f5c20`, and restores shader pass, texture coord units 2/1/0 (`je_render_005c88f0`), cached render state (sentinel `0x7FFFFFFF` vs `IDirect3DDevice9::SetRenderState` at vtable `+0xE4` checked at line 0x6F via `je_render_00596e00`), stage 3 texture, and auto-bind flag.
 */

#include "je_common.h"

struct TextureObject {
    virtual void tex_pad_000();
    virtual void tex_pad_001();
    virtual void tex_pad_002();
    virtual void tex_pad_003();
    virtual void tex_pad_004();
    virtual void tex_pad_005();
    virtual void tex_pad_006();
    virtual void tex_pad_007();
    virtual void tex_pad_008();
    virtual void tex_pad_009();
    virtual void tex_pad_00a();
    virtual void tex_pad_00b();
    virtual void tex_pad_00c();
    virtual void tex_pad_00d();
    virtual void tex_pad_00e();
    virtual void tex_pad_00f();
    virtual void tex_pad_010();
    virtual void tex_pad_011();
    virtual void tex_pad_012();
    virtual void tex_pad_013();
    virtual void tex_pad_014();
    virtual void tex_pad_015();
    virtual void tex_pad_016();
    virtual void tex_pad_017();
    virtual void tex_pad_018();
    virtual void tex_pad_019();
    virtual int32_t GetWidth();
    virtual int32_t GetHeight();
};

struct AlphaController {
    virtual void ac_pad_000();
    virtual void ac_pad_001();
    virtual void ac_pad_002();
    virtual void ac_pad_003();
    virtual void ac_pad_004();
    virtual void ac_pad_005();
    virtual void ac_pad_006();
    virtual void ac_pad_007();
    virtual void ac_pad_008();
    virtual void ac_pad_009();
    virtual void ac_pad_00a();
    virtual void ac_pad_00b();
    virtual void ac_pad_00c();
    virtual void ac_pad_00d();
    virtual void ac_pad_00e();
    virtual void ac_pad_00f();
    virtual void ac_pad_010();
    virtual void ac_pad_011();
    virtual void ac_pad_012();
    virtual void ac_pad_013();
    virtual void ac_pad_014();
    virtual void ac_pad_015();
    virtual void ac_pad_016();
    virtual void ac_pad_017();
    virtual void ac_pad_018();
    virtual void ac_pad_019();
    virtual void ac_pad_01a();
    virtual void ac_pad_01b();
    virtual void ac_pad_01c();
    virtual void ac_pad_01d();
    virtual void ac_pad_01e();
    virtual void ac_pad_01f();
    virtual void ac_pad_020();
    virtual void ac_pad_021();
    virtual void ac_pad_022();
    virtual void ac_pad_023();
    virtual void ac_pad_024();
    virtual void ac_pad_025();
    virtual void ac_pad_026();
    virtual void ac_pad_027();
    virtual void ac_pad_028();
    virtual void ac_pad_029();
    virtual void ac_pad_02a();
    virtual void ac_pad_02b();
    virtual void ac_pad_02c();
    virtual void ac_pad_02d();
    virtual void ac_pad_02e();
    virtual void ac_pad_02f();
    virtual void ac_pad_030();
    virtual void ac_pad_031();
    virtual void ac_pad_032();
    virtual void ac_pad_033();
    virtual void ac_pad_034();
    virtual void ac_pad_035();
    virtual void ac_pad_036();
    virtual void ac_pad_037();
    virtual void ac_pad_038();
    virtual void ac_pad_039();
    virtual void ac_pad_03a();
    virtual void ac_pad_03b();
    virtual void ac_pad_03c();
    virtual void ac_pad_03d();
    virtual void ac_pad_03e();
    virtual void ac_pad_03f();
    virtual void ac_pad_040();
    virtual void ac_pad_041();
    virtual void ac_pad_042();
    virtual void ac_pad_043();
    virtual void ac_pad_044();
    virtual void ac_pad_045();
    virtual void ac_pad_046();
    virtual void ac_pad_047();
    virtual void ac_pad_048();
    virtual void ac_pad_049();
    virtual void ac_pad_04a();
    virtual void ac_pad_04b();
    virtual void ac_pad_04c();
    virtual void ac_pad_04d();
    virtual void ac_pad_04e();
    virtual void ac_pad_04f();
    virtual void ac_pad_050();
    virtual void ac_pad_051();
    virtual void ac_pad_052();
    virtual void ac_pad_053();
    virtual void ac_pad_054();
    virtual void ac_pad_055();
    virtual void ac_pad_056();
    virtual void ac_pad_057();
    virtual void ac_pad_058();
    virtual void ac_pad_059();
    virtual void ac_pad_05a();
    virtual void ac_pad_05b();
    virtual void ac_pad_05c();
    virtual void ac_pad_05d();
    virtual void ac_pad_05e();
    virtual void ac_pad_05f();
    virtual void ac_pad_060();
    virtual void ac_pad_061();
    virtual void ac_pad_062();
    virtual void ac_pad_063();
    virtual void ac_pad_064();
    virtual void ac_pad_065();
    virtual void ac_pad_066();
    virtual void ac_pad_067();
    virtual void ac_pad_068();
    virtual void ac_pad_069();
    virtual void ac_pad_06a();
    virtual void ac_pad_06b();
    virtual void ac_pad_06c();
    virtual void ac_pad_06d();
    virtual void ac_pad_06e();
    virtual void ac_pad_06f();
    virtual void ac_pad_070();
    virtual void ac_pad_071();
    virtual void ac_pad_072();
    virtual void ac_pad_073();
    virtual void ac_pad_074();
    virtual void ac_pad_075();
    virtual void ac_pad_076();
    virtual void ac_pad_077();
    virtual void ac_pad_078();
    virtual void ac_pad_079();
    virtual void ac_pad_07a();
    virtual void ac_pad_07b();
    virtual void ac_pad_07c();
    virtual void ac_pad_07d();
    virtual void ac_pad_07e();
    virtual void ac_pad_07f();
    virtual void ac_pad_080();
    virtual void ac_pad_081();
    virtual void ac_pad_082();
    virtual void ac_pad_083();
    virtual void ac_pad_084();
    virtual void ac_pad_085();
    virtual void ac_pad_086();
    virtual void ac_pad_087();
    virtual void ac_pad_088();
    virtual void ac_pad_089();
    virtual void ac_pad_08a();
    virtual void ac_pad_08b();
    virtual void ac_pad_08c();
    virtual void ac_pad_08d();
    virtual void ac_pad_08e();
    virtual void ac_pad_08f();
    virtual float GetAlphaScale();
};

struct D3DDevice {
    virtual void d3d_pad1_000();
    virtual void d3d_pad1_001();
    virtual void d3d_pad1_002();
    virtual void d3d_pad1_003();
    virtual void d3d_pad1_004();
    virtual void d3d_pad1_005();
    virtual void d3d_pad1_006();
    virtual void d3d_pad1_007();
    virtual void d3d_pad1_008();
    virtual void d3d_pad1_009();
    virtual void d3d_pad1_00a();
    virtual void d3d_pad1_00b();
    virtual void d3d_pad1_00c();
    virtual void d3d_pad1_00d();
    virtual void d3d_pad1_00e();
    virtual void d3d_pad1_00f();
    virtual void d3d_pad1_010();
    virtual void d3d_pad1_011();
    virtual void d3d_pad1_012();
    virtual void d3d_pad1_013();
    virtual void d3d_pad1_014();
    virtual void d3d_pad1_015();
    virtual void d3d_pad1_016();
    virtual void d3d_pad1_017();
    virtual void d3d_pad1_018();
    virtual void d3d_pad1_019();
    virtual void d3d_pad1_01a();
    virtual void d3d_pad1_01b();
    virtual void d3d_pad1_01c();
    virtual void d3d_pad1_01d();
    virtual void d3d_pad1_01e();
    virtual void d3d_pad1_01f();
    virtual void d3d_pad1_020();
    virtual void d3d_pad1_021();
    virtual void d3d_pad1_022();
    virtual void d3d_pad1_023();
    virtual void d3d_pad1_024();
    virtual void d3d_pad1_025();
    virtual void d3d_pad1_026();
    virtual void d3d_pad1_027();
    virtual void d3d_pad1_028();
    virtual void d3d_pad1_029();
    virtual void d3d_pad1_02a();
    virtual void d3d_pad1_02b();
    virtual void d3d_pad1_02c();
    virtual void d3d_pad1_02d();
    virtual void d3d_pad1_02e();
    virtual void d3d_pad1_02f();
    virtual void d3d_pad1_030();
    virtual void d3d_pad1_031();
    virtual void d3d_pad1_032();
    virtual void d3d_pad1_033();
    virtual void d3d_pad1_034();
    virtual void d3d_pad1_035();
    virtual void d3d_pad1_036();
    virtual void d3d_pad1_037();
    virtual void d3d_pad1_038();
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value);
    virtual void d3d_pad2_000();
    virtual void d3d_pad2_001();
    virtual void d3d_pad2_002();
    virtual void d3d_pad2_003();
    virtual void d3d_pad2_004();
    virtual void d3d_pad2_005();
    virtual void d3d_pad2_006();
    virtual void d3d_pad2_007();
    virtual void d3d_pad2_008();
    virtual void d3d_pad2_009();
    virtual void d3d_pad2_00a();
    virtual void d3d_pad2_00b();
    virtual void d3d_pad2_00c();
    virtual void d3d_pad2_00d();
    virtual void d3d_pad2_00e();
    virtual void d3d_pad2_00f();
    virtual void d3d_pad2_010();
    virtual void d3d_pad2_011();
    virtual void d3d_pad2_012();
    virtual void d3d_pad2_013();
    virtual void d3d_pad2_014();
    virtual void d3d_pad2_015();
    virtual void d3d_pad2_016();
    virtual void d3d_pad2_017();
    virtual void d3d_pad2_018();
    virtual void d3d_pad2_019();
    virtual void d3d_pad2_01a();
    virtual void d3d_pad2_01b();
    virtual void d3d_pad2_01c();
    virtual void d3d_pad2_01d();
    virtual void d3d_pad2_01e();
    virtual void d3d_pad2_01f();
    virtual void d3d_pad2_020();
    virtual void d3d_pad2_021();
    virtual void d3d_pad2_022();
    virtual void d3d_pad2_023();
    virtual int32_t __stdcall SetVertexShaderConstantF(uint32_t startReg, const float *pData, uint32_t vec4Count);
    virtual void d3d_pad3_000();
    virtual void d3d_pad3_001();
    virtual void d3d_pad3_002();
    virtual void d3d_pad3_003();
    virtual void d3d_pad3_004();
    virtual void d3d_pad3_005();
    virtual void d3d_pad3_006();
    virtual void d3d_pad3_007();
    virtual void d3d_pad3_008();
    virtual void d3d_pad3_009();
    virtual void d3d_pad3_00a();
    virtual void d3d_pad3_00b();
    virtual void d3d_pad3_00c();
    virtual void d3d_pad3_00d();
    virtual int32_t __stdcall SetPixelShaderConstantF(uint32_t startReg, const float *pData, uint32_t vec4Count);
};

struct RendererState {
    uint8_t pad000[0x4b8];
    int32_t m_nPassType;
    int32_t m_nPassActive;
    uint8_t pad4c0[0x5e8 - 0x4c0];
    D3DDevice *m_pDevice;
};

struct EffectContext {
    uint8_t pad00[0x28];
    TextureObject *m_pEnvTexture;
};

struct MaterialData {
    uint8_t pad00[0x04];
    int32_t m_nBlendA;
    int32_t m_nBlendB;
    uint8_t pad0c[0x08];
    float m_fUvScale;
    uint8_t pad18[0x0c];
    float m_fTintR;
    float m_fTintG;
    float m_fTintB;
    uint8_t pad30[0x0c];
    TextureObject *m_pBaseTex;
    uint8_t pad40[0x04];
    TextureObject *m_pDetailTex;
    TextureObject *m_pBumpTex;
};

struct MeshPart {
    uint8_t pad00[0xb8];
    uint32_t m_dwFlags;
    uint8_t padbc[0xf4 - 0xbc];
    MaterialData *m_pDefaultMaterial;
};

struct RenderNode {
    uint8_t pad00[0x04];
    MeshPart *m_pMeshPart;
    uint8_t pad08[0x30];
    AlphaController *m_pAlphaController;
    uint8_t pad3c[0x30];
    float m_fAlpha;
    MaterialData *m_pOverrideMaterial;
    float m_fHeightParam;
    TextureObject *m_pLightmapTex;
};

struct VertexShader {
    void Bind();
};

extern int32_t g_nWaterEffectEnabled;
extern EffectContext *g_pEffectContext;
extern uint32_t g_dwTrackedRenderState;
extern uint8_t g_bSpecialRenderState;
extern RendererState *g_pRenderer;
extern const char g_szD3DCheckSource[];
extern uint32_t g_aRenderStateCache[256];
extern VertexShader *g_pShaderStandard;
extern VertexShader *g_pShaderAltA;
extern VertexShader *g_pShaderAltB;
extern uint32_t g_nActiveTexUnit;
extern D3DDevice *g_pD3DDevice;
extern uint8_t g_bAllowAutoBind;
extern uint8_t g_bTrackBoundTextures;

extern void RenderMeshGeometry(RenderNode *node);
extern void BindTextureStage(int32_t stage, TextureObject *tex);
extern void CheckD3DResult(int32_t hr, const char *msg, int32_t line);
extern void EnableTexCoordGen(int32_t param);
extern void DisableTexCoordGen(int32_t param);
extern void SetupPixelShaderPass(int32_t shaderId, int32_t enable, TextureObject *t0, TextureObject *t1, TextureObject *t2, TextureObject *t3);
extern void TrackBoundTexture(TextureObject *tex);

#define SetCachedRenderState(stateExpr, valExpr) do { \
    uint32_t rsState = (stateExpr); \
    uint32_t rsVal = (valExpr); \
    if (rsState == 0x7fffffff) { \
        g_bSpecialRenderState = (uint8_t)rsVal; \
    } else { \
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(rsState, rsVal); \
        CheckD3DResult(hr, g_szD3DCheckSource, 0x6f); \
        g_aRenderStateCache[rsState] = rsVal; \
    } \
} while (0)


static inline void SetVSConst4(uint32_t reg, float x, float y, float z, float w) {
    float v[4] = { x, y, z, w };
    g_pD3DDevice->SetVertexShaderConstantF(reg, v, 1);
}

void sub_005f91b0(RenderNode *node) {
    if (g_nWaterEffectEnabled == 0) {
        return;
    }
    if (g_pEffectContext == 0) {
        RenderMeshGeometry(node);
        return;
    }

    MeshPart *mesh = node->m_pMeshPart;
    BindTextureStage(3, g_pEffectContext->m_pEnvTexture);

    MaterialData *mat = node->m_pOverrideMaterial;
    if (mat == 0) {
        mat = mesh->m_pDefaultMaterial;
    }

    float baseWidth = (float)mat->m_pBaseTex->GetWidth();
    float baseHeight = (float)mat->m_pBaseTex->GetHeight();
    float bumpWidth = (float)mat->m_pBumpTex->GetWidth();
    float bumpHeight = (float)mat->m_pBumpTex->GetHeight();

    SetCachedRenderState(g_dwTrackedRenderState, 1);

    if ((mesh->m_dwFlags & 0x40) == 0) {
        g_pShaderStandard->Bind();
        g_nActiveTexUnit = 1;
        EnableTexCoordGen(0);
    } else if ((mesh->m_dwFlags & 0x8) == 0) {
        g_pShaderAltB->Bind();
    } else {
        g_pShaderAltA->Bind();
    }

    SetVSConst4(0xe, 0.0f, 0.0f, node->m_fHeightParam, 0.0f);
    SetVSConst4(0x10, (mat->m_fUvScale / bumpWidth) * baseWidth, (mat->m_fUvScale / bumpHeight) * baseHeight, 0.0f, 0.0f);
    SetVSConst4(0xf, 1.0f, 1.0f, 1.0f, 0.0f);

    g_pRenderer->m_nPassType = 9;
    g_pRenderer->m_nPassActive = 1;

    g_nActiveTexUnit = 2;
    EnableTexCoordGen(0);

    float alpha = node->m_fAlpha;
    if (node->m_pAlphaController != 0) {
        alpha *= node->m_pAlphaController->GetAlphaScale();
    }

    float psConst[12] = {
        1.0f, 1.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f
    };
    g_bAllowAutoBind = 0;

    psConst[2] = (float)mat->m_nBlendA;
    psConst[3] = (float)mat->m_nBlendB;
    psConst[4] = (mat->m_fTintR - 0.5f) * 2.0f;
    psConst[5] = (mat->m_fTintG - 0.5f) * 2.0f;
    psConst[6] = (mat->m_fTintB - 0.5f) * 2.0f;
    psConst[10] = 1.0f - psConst[2];
    psConst[11] = 1.0f - psConst[3];
    psConst[7] = alpha;

    int32_t shaderId;
    if ((mesh->m_dwFlags & 0x40) != 0) {
        shaderId = 0x16;
        SetupPixelShaderPass(shaderId, 1, mat->m_pBaseTex, 0, mat->m_pDetailTex, mat->m_pBumpTex);
        if (g_bTrackBoundTextures != 0) {
            TrackBoundTexture(mat->m_pBaseTex);
            TrackBoundTexture(mat->m_pDetailTex);
            TrackBoundTexture(mat->m_pBumpTex);
        }
    } else {
        shaderId = 0x15;
        SetupPixelShaderPass(shaderId, 1, mat->m_pBaseTex, node->m_pLightmapTex, mat->m_pDetailTex, mat->m_pBumpTex);
        if (g_bTrackBoundTextures != 0) {
            TrackBoundTexture(mat->m_pBaseTex);
            TrackBoundTexture(node->m_pLightmapTex);
            TrackBoundTexture(mat->m_pDetailTex);
            TrackBoundTexture(mat->m_pBumpTex);
        }
    }

    g_pD3DDevice->SetPixelShaderConstantF(0, psConst, 3);
    RenderMeshGeometry(node);
    SetupPixelShaderPass(shaderId, 0, 0, 0, 0, 0);

    g_nActiveTexUnit = 2;
    DisableTexCoordGen(0);
    g_nActiveTexUnit = 1;
    DisableTexCoordGen(0);
    g_nActiveTexUnit = 0;

    SetCachedRenderState(g_dwTrackedRenderState, 0);
    BindTextureStage(3, 0);
    g_bAllowAutoBind = 1;
}

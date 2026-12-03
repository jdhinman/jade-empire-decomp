// Function: je_render_005f6b20
// Address:  0x005f6b20 (607 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:35.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f6b20
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl D3D9 shader-pass render helper (VA 0x005F6B20, 607 bytes, 174 instructions, 1 stack argument `RenderNode *node`). Purpose: Renders a special material/water-style node by selecting one of three vertex/pixel shader programs, uploading three vertex shader float4 constants and two pixel shader float4 constants, configuring multi-stage texture bindings, issuing the mesh draw helpers, and restoring render states.
 * 
 * Struct layouts and offsets:
 * - RenderNode: vtable slot +0x6C (`IsSpecialMode()` returning nonzero when special shader path is active); +0x04 `ModelDesc *m_pDesc`; +0x38 `ParentNode *m_pParent` (optional parent with vtable slot +0x240 `GetAlpha()` returning float); +0x6C `float m_fAlpha`; +0x70 `MaterialParams *m_pParams` (nullable override); +0x74 `float m_fField74` (uploaded to VS c14.z); +0x78 `void *m_pTexture78` (bound as stage texture slot 1 when flag 0x40 is clear).
 * - ModelDesc: +0xB8 `uint32_t m_nFlags` (bit 0x40 selects alternate shader program and stage mode 0x1E vs 0x1D, passing null instead of `node->m_pTexture78`); +0xF4 `MaterialParams *m_pDefaultParams` (fallback when `node->m_pParams == nullptr`).
 * - MaterialParams: +0x0C `float m_fField0C` (PS c1.w = `1.0f - m_fField0C`); +0x10 `float m_fField10` (VS c14.w); +0x18 `float m_fField18` (broadcast to PS c1.xyz); +0x24 `Vector3 m_vColor` (mapped from [0,1] to [-1,1] via `(c - 0.5f) * 2.0f` into PS c0.xyz); +0x3C `void *m_pTexture3C` and +0x4C `void *m_pTexture4C`.
 * - RendererState: +0x440 `RenderClock *m_pClock` (`+0x04 float m_fTime` uploaded to VS c13.w); +0x470 `void *m_pEnvTexture` (passed as the fourth texture argument to `je_render_005d2b70`).
 * - IDirect3DDevice9: COM __stdcall vtable slots +0x178 (`SetVertexShaderConstantF`) and +0x1B4 (`SetPixelShaderConstantF`).
 * 
 * ABI and codegen rationale: Despite the heuristic hint, `[esp+0x24]` load with plain `ret` and no initial `ecx` read confirms `__cdecl` with one pointer argument. Using an inlined `SetVSConst4f(reg, x, y, z, w)` helper causes MSVC 2003 (`/O2 /Ob2 /Oy`) to coalesce all three 16-byte stack buffers into a single `sub esp, 0x10` frame and schedule the constant zero stores into the `SetVertexShaderConstantF` push sequence while evaluating `w` and `z` right-to-left. Testing `!(desc->m_nFlags & 0x40)` first yields the exact `mov bl, 0x40` CSE and `je` fallthrough to the alternate shader, while copying `params->m_fField18` through a local float reproduces the x87 `fld/fst/fst/fstp` broadcast into `g_vPSConst1[0..2]`.
 * 
 * Edge cases: Handles null `node->m_pParams` by falling back to `node->m_pDesc->m_pDefaultParams`, handles null `node->m_pParent` by skipping the parent alpha multiplication, and always restores stages 6, 7, 8 via `je_render_005c88f0` and unbinds the active `stageMode` (0x1D or 0x1E) via `je_render_005d2b70(stageMode, 0, 0, 0, 0, 0)`.
 */

#include "je_common.h"

struct D3D9Device {
    virtual void d3d_000();
    virtual void d3d_001();
    virtual void d3d_002();
    virtual void d3d_003();
    virtual void d3d_004();
    virtual void d3d_005();
    virtual void d3d_006();
    virtual void d3d_007();
    virtual void d3d_008();
    virtual void d3d_009();
    virtual void d3d_010();
    virtual void d3d_011();
    virtual void d3d_012();
    virtual void d3d_013();
    virtual void d3d_014();
    virtual void d3d_015();
    virtual void d3d_016();
    virtual void d3d_017();
    virtual void d3d_018();
    virtual void d3d_019();
    virtual void d3d_020();
    virtual void d3d_021();
    virtual void d3d_022();
    virtual void d3d_023();
    virtual void d3d_024();
    virtual void d3d_025();
    virtual void d3d_026();
    virtual void d3d_027();
    virtual void d3d_028();
    virtual void d3d_029();
    virtual void d3d_030();
    virtual void d3d_031();
    virtual void d3d_032();
    virtual void d3d_033();
    virtual void d3d_034();
    virtual void d3d_035();
    virtual void d3d_036();
    virtual void d3d_037();
    virtual void d3d_038();
    virtual void d3d_039();
    virtual void d3d_040();
    virtual void d3d_041();
    virtual void d3d_042();
    virtual void d3d_043();
    virtual void d3d_044();
    virtual void d3d_045();
    virtual void d3d_046();
    virtual void d3d_047();
    virtual void d3d_048();
    virtual void d3d_049();
    virtual void d3d_050();
    virtual void d3d_051();
    virtual void d3d_052();
    virtual void d3d_053();
    virtual void d3d_054();
    virtual void d3d_055();
    virtual void d3d_056();
    virtual void d3d_057();
    virtual void d3d_058();
    virtual void d3d_059();
    virtual void d3d_060();
    virtual void d3d_061();
    virtual void d3d_062();
    virtual void d3d_063();
    virtual void d3d_064();
    virtual void d3d_065();
    virtual void d3d_066();
    virtual void d3d_067();
    virtual void d3d_068();
    virtual void d3d_069();
    virtual void d3d_070();
    virtual void d3d_071();
    virtual void d3d_072();
    virtual void d3d_073();
    virtual void d3d_074();
    virtual void d3d_075();
    virtual void d3d_076();
    virtual void d3d_077();
    virtual void d3d_078();
    virtual void d3d_079();
    virtual void d3d_080();
    virtual void d3d_081();
    virtual void d3d_082();
    virtual void d3d_083();
    virtual void d3d_084();
    virtual void d3d_085();
    virtual void d3d_086();
    virtual void d3d_087();
    virtual void d3d_088();
    virtual void d3d_089();
    virtual void d3d_090();
    virtual void d3d_091();
    virtual void d3d_092();
    virtual void d3d_093();
    virtual int32_t __stdcall SetVertexShaderConstantF(uint32_t startRegister, const float *pConstantData, uint32_t vector4fCount);
    virtual void d3db_000();
    virtual void d3db_001();
    virtual void d3db_002();
    virtual void d3db_003();
    virtual void d3db_004();
    virtual void d3db_005();
    virtual void d3db_006();
    virtual void d3db_007();
    virtual void d3db_008();
    virtual void d3db_009();
    virtual void d3db_010();
    virtual void d3db_011();
    virtual void d3db_012();
    virtual void d3db_013();
    virtual int32_t __stdcall SetPixelShaderConstantF(uint32_t startRegister, const float *pConstantData, uint32_t vector4fCount);
};

struct RenderClock {
    uint32_t m_nPad00;
    float m_fTime;
};

struct RendererState {
    uint8_t m_pad000[0x440];
    RenderClock *m_pClock;
    uint8_t m_pad444[0x470 - 0x444];
    void *m_pEnvTexture;
};

struct ShaderProgram {
    void Bind();
};

struct MaterialParams {
    uint8_t m_pad00[0x0c];
    float m_fField0C;
    float m_fField10;
    uint32_t m_nPad14;
    float m_fField18;
    uint8_t m_pad1c[0x08];
    Vector3 m_vColor;
    uint8_t m_pad30[0x0c];
    void *m_pTexture3C;
    uint8_t m_pad40[0x0c];
    void *m_pTexture4C;
};

struct ModelDesc {
    uint8_t m_pad00[0xb8];
    uint32_t m_nFlags;
    uint8_t m_padbc[0xf4 - 0xbc];
    MaterialParams *m_pDefaultParams;
};

struct ParentNode {
    virtual void pfn_000();
    virtual void pfn_001();
    virtual void pfn_002();
    virtual void pfn_003();
    virtual void pfn_004();
    virtual void pfn_005();
    virtual void pfn_006();
    virtual void pfn_007();
    virtual void pfn_008();
    virtual void pfn_009();
    virtual void pfn_010();
    virtual void pfn_011();
    virtual void pfn_012();
    virtual void pfn_013();
    virtual void pfn_014();
    virtual void pfn_015();
    virtual void pfn_016();
    virtual void pfn_017();
    virtual void pfn_018();
    virtual void pfn_019();
    virtual void pfn_020();
    virtual void pfn_021();
    virtual void pfn_022();
    virtual void pfn_023();
    virtual void pfn_024();
    virtual void pfn_025();
    virtual void pfn_026();
    virtual void pfn_027();
    virtual void pfn_028();
    virtual void pfn_029();
    virtual void pfn_030();
    virtual void pfn_031();
    virtual void pfn_032();
    virtual void pfn_033();
    virtual void pfn_034();
    virtual void pfn_035();
    virtual void pfn_036();
    virtual void pfn_037();
    virtual void pfn_038();
    virtual void pfn_039();
    virtual void pfn_040();
    virtual void pfn_041();
    virtual void pfn_042();
    virtual void pfn_043();
    virtual void pfn_044();
    virtual void pfn_045();
    virtual void pfn_046();
    virtual void pfn_047();
    virtual void pfn_048();
    virtual void pfn_049();
    virtual void pfn_050();
    virtual void pfn_051();
    virtual void pfn_052();
    virtual void pfn_053();
    virtual void pfn_054();
    virtual void pfn_055();
    virtual void pfn_056();
    virtual void pfn_057();
    virtual void pfn_058();
    virtual void pfn_059();
    virtual void pfn_060();
    virtual void pfn_061();
    virtual void pfn_062();
    virtual void pfn_063();
    virtual void pfn_064();
    virtual void pfn_065();
    virtual void pfn_066();
    virtual void pfn_067();
    virtual void pfn_068();
    virtual void pfn_069();
    virtual void pfn_070();
    virtual void pfn_071();
    virtual void pfn_072();
    virtual void pfn_073();
    virtual void pfn_074();
    virtual void pfn_075();
    virtual void pfn_076();
    virtual void pfn_077();
    virtual void pfn_078();
    virtual void pfn_079();
    virtual void pfn_080();
    virtual void pfn_081();
    virtual void pfn_082();
    virtual void pfn_083();
    virtual void pfn_084();
    virtual void pfn_085();
    virtual void pfn_086();
    virtual void pfn_087();
    virtual void pfn_088();
    virtual void pfn_089();
    virtual void pfn_090();
    virtual void pfn_091();
    virtual void pfn_092();
    virtual void pfn_093();
    virtual void pfn_094();
    virtual void pfn_095();
    virtual void pfn_096();
    virtual void pfn_097();
    virtual void pfn_098();
    virtual void pfn_099();
    virtual void pfn_100();
    virtual void pfn_101();
    virtual void pfn_102();
    virtual void pfn_103();
    virtual void pfn_104();
    virtual void pfn_105();
    virtual void pfn_106();
    virtual void pfn_107();
    virtual void pfn_108();
    virtual void pfn_109();
    virtual void pfn_110();
    virtual void pfn_111();
    virtual void pfn_112();
    virtual void pfn_113();
    virtual void pfn_114();
    virtual void pfn_115();
    virtual void pfn_116();
    virtual void pfn_117();
    virtual void pfn_118();
    virtual void pfn_119();
    virtual void pfn_120();
    virtual void pfn_121();
    virtual void pfn_122();
    virtual void pfn_123();
    virtual void pfn_124();
    virtual void pfn_125();
    virtual void pfn_126();
    virtual void pfn_127();
    virtual void pfn_128();
    virtual void pfn_129();
    virtual void pfn_130();
    virtual void pfn_131();
    virtual void pfn_132();
    virtual void pfn_133();
    virtual void pfn_134();
    virtual void pfn_135();
    virtual void pfn_136();
    virtual void pfn_137();
    virtual void pfn_138();
    virtual void pfn_139();
    virtual void pfn_140();
    virtual void pfn_141();
    virtual void pfn_142();
    virtual void pfn_143();
    virtual float GetAlpha();
};

struct RenderNode {
    virtual void nfn_000();
    virtual void nfn_001();
    virtual void nfn_002();
    virtual void nfn_003();
    virtual void nfn_004();
    virtual void nfn_005();
    virtual void nfn_006();
    virtual void nfn_007();
    virtual void nfn_008();
    virtual void nfn_009();
    virtual void nfn_010();
    virtual void nfn_011();
    virtual void nfn_012();
    virtual void nfn_013();
    virtual void nfn_014();
    virtual void nfn_015();
    virtual void nfn_016();
    virtual void nfn_017();
    virtual void nfn_018();
    virtual void nfn_019();
    virtual void nfn_020();
    virtual void nfn_021();
    virtual void nfn_022();
    virtual void nfn_023();
    virtual void nfn_024();
    virtual void nfn_025();
    virtual void nfn_026();
    virtual int32_t IsSpecialMode();

    ModelDesc *m_pDesc;
    uint8_t m_pad08[0x30];
    ParentNode *m_pParent;
    uint8_t m_pad3c[0x30];
    float m_fAlpha;
    MaterialParams *m_pParams;
    float m_fField74;
    void *m_pTexture78;
};

extern uint8_t g_bShaderOverrideFlag;
extern ShaderProgram *g_pShaderSpecial;
extern ShaderProgram *g_pShaderDefault;
extern ShaderProgram *g_pShaderAlt;
extern D3D9Device *g_pD3DDevice;
extern RendererState *g_pRenderer;
extern float g_vPSConst0[4];
extern float g_vPSConst1[4];

extern void __cdecl je_render_005c8840(int32_t stage);
extern void __cdecl je_render_005c7a80(int32_t a, int32_t b);
extern void __cdecl je_render_005d2b70(int32_t mode, int32_t enable, void *t0, void *t1, void *t2, void *t3);
extern void __cdecl je_render_005c8b80(int32_t arg);
extern void __cdecl je_render_005f5c20(RenderNode *node);
extern void __cdecl je_render_005e4fa0();
extern void __cdecl je_render_005c88f0(int32_t stage);

static inline void SetVSConst4f(uint32_t reg, float x, float y, float z, float w) {
    float c[4] = { x, y, z, w };
    g_pD3DDevice->SetVertexShaderConstantF(reg, c, 1);
}

void __cdecl sub_005f6b20(RenderNode *node) {
    MaterialParams *params = node->m_pParams;
    ModelDesc *desc = node->m_pDesc;
    if (!params) {
        params = desc->m_pDefaultParams;
    }

    if (node->IsSpecialMode() && !g_bShaderOverrideFlag) {
        g_pShaderSpecial->Bind();
    } else if (!(desc->m_nFlags & 0x40)) {
        g_pShaderDefault->Bind();
    } else {
        g_pShaderAlt->Bind();
    }

    SetVSConst4f(0x10, 0.0f, 2.0f, 3.0f, 1.0f);
    SetVSConst4f(0x0d, 0.0f, 0.0f, 0.0f, g_pRenderer->m_pClock->m_fTime);
    SetVSConst4f(0x0e, 0.0f, 0.0f, node->m_fField74, params->m_fField10);

    je_render_005c8840(6);
    je_render_005c8840(7);
    je_render_005c8840(8);

    float alpha = node->m_fAlpha;
    if (node->m_pParent) {
        alpha *= node->m_pParent->GetAlpha();
    }

    g_vPSConst0[0] = (params->m_vColor.x - 0.5f) * 2.0f;
    g_vPSConst0[1] = (params->m_vColor.y - 0.5f) * 2.0f;
    g_vPSConst0[2] = (params->m_vColor.z - 0.5f) * 2.0f;
    g_vPSConst0[3] = alpha;

    float f = params->m_fField18;
    g_vPSConst1[0] = f;
    g_vPSConst1[1] = f;
    g_vPSConst1[2] = f;
    g_vPSConst1[3] = 1.0f - params->m_fField0C;

    je_render_005c7a80(0, 1);

    int32_t stageMode;
    if (desc->m_nFlags & 0x40) {
        stageMode = 0x1e;
        je_render_005d2b70(stageMode, 1, params->m_pTexture3C, 0, params->m_pTexture4C, g_pRenderer->m_pEnvTexture);
    } else {
        stageMode = 0x1d;
        je_render_005d2b70(stageMode, 1, params->m_pTexture3C, node->m_pTexture78, params->m_pTexture4C, g_pRenderer->m_pEnvTexture);
    }

    g_pD3DDevice->SetPixelShaderConstantF(0, g_vPSConst0, 1);
    g_pD3DDevice->SetPixelShaderConstantF(1, g_vPSConst1, 1);

    je_render_005c8b80(4);
    je_render_005f5c20(node);
    je_render_005e4fa0();
    je_render_005d2b70(stageMode, 0, 0, 0, 0, 0);
    je_render_005c88f0(6);
    je_render_005c88f0(7);
    je_render_005c88f0(8);
}

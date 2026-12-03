// Function: je_render_005f62b0
// Address:  0x005f62b0 (599 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:13:22.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f62b0
/*
 * Notes:
 * Purpose: Renders a shader-driven mesh item in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp) by enabling a cached render state, binding one of two vertex shaders based on mesh flag bit 0x40 (e.g., skinned vs. rigid or environment-mapped variant), uploading vertex shader constants c14 and c17 and pixel shader constants c0-c1, activating pixel shader pass 0x1f or 0x20 via je_render_005d2b70, invoking the core draw routine je_render_005f5c20, and restoring shader/render state on exit.
 * 
 * Struct layouts & offsets:
 * - RenderItem (arg0): +0x04 m_pMesh, +0x38 m_pOwner (vtable +0x240 virtual float GetAlpha()), +0x6c m_fAlpha, +0x70 m_pMaterial (falls back to m_pMesh->m_pDefaultMaterial at +0xf4 if NULL), +0x74 m_fShaderParam (uploaded to VS c14.x), +0x78 m_pExtraTex (passed as 4th texture when flag 0x40 is clear).
 * - RenderMesh: +0xb8 m_nFlags (bit 0x40 selects vertex shader B and PS pass 0x20 instead of shader A and PS pass 0x1f), +0xf4 m_pDefaultMaterial.
 * - Material: +0x0c m_fTransparency (c0.w = 1.0f - transparency), +0x18 m_fIntensity (broadcast to c0.xyz), +0x24/+0x28/+0x2c m_fTintR/G/B (remapped from [0,1] to [-1,1] via (v - 0.5f) * 2.0f into c1.xyz), +0x3c/+0x40/+0x50 texture pointers passed to je_render_005d2b70.
 * - AuroraRenderer: +0x4b8 m_nShaderType (set to 0x10), +0x4bc m_nShaderActive (set to 1), +0x5e8 m_pDevice (IDirect3DDevice9* with SetRenderState at +0xe4, SetVertexShaderConstantF at +0x178, SetPixelShaderConstantF at +0x1b4).
 * 
 * ABI & codegen rationale: Although heuristics suggested __thiscall, the function is __cdecl taking one RenderItem* stack parameter ([esp+0x44], whose stack slot is reused by MSVC 7.1 to spill m_pMesh) with a 0x38-byte local frame (alpha, extraTex, float vsConst[4], float psConst[8]). Reading g_nSpecialRenderState into a local before the 0x7fffffff sentinel check keeps the state index in ebp/esi across SetRenderState and error checker je_render_00596e00 (line 0x6f). Using a brace initializer for vsConst[4], chained assignment psConst[0] = psConst[1] = psConst[2] = mat->m_fIntensity, and ordering the pixel shader branch as ((mesh->m_nFlags & 0x40) == 0) reproduces all 166 instructions exactly.
 * 
 * Edge cases: If item->m_pMaterial is null, the mesh default material (+0xf4) is used. If item->m_pOwner (+0x38) is non-null, item->m_fAlpha is multiplied by m_pOwner->GetAlpha(). When g_nSpecialRenderState equals 0x7fffffff (D3DRS_FORCE_DWORD sentinel), D3D SetRenderState is bypassed and an emulated boolean flag is toggled instead. Global g_bAllowTextureState is cleared while configuring pixel shader stages and restored to 1 immediately before je_render_005f5c20.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void __stdcall V00() = 0; virtual void __stdcall V01() = 0; virtual void __stdcall V02() = 0; virtual void __stdcall V03() = 0;
    virtual void __stdcall V04() = 0; virtual void __stdcall V05() = 0; virtual void __stdcall V06() = 0; virtual void __stdcall V07() = 0;
    virtual void __stdcall V08() = 0; virtual void __stdcall V09() = 0; virtual void __stdcall V10() = 0; virtual void __stdcall V11() = 0;
    virtual void __stdcall V12() = 0; virtual void __stdcall V13() = 0; virtual void __stdcall V14() = 0; virtual void __stdcall V15() = 0;
    virtual void __stdcall V16() = 0; virtual void __stdcall V17() = 0; virtual void __stdcall V18() = 0; virtual void __stdcall V19() = 0;
    virtual void __stdcall V20() = 0; virtual void __stdcall V21() = 0; virtual void __stdcall V22() = 0; virtual void __stdcall V23() = 0;
    virtual void __stdcall V24() = 0; virtual void __stdcall V25() = 0; virtual void __stdcall V26() = 0; virtual void __stdcall V27() = 0;
    virtual void __stdcall V28() = 0; virtual void __stdcall V29() = 0; virtual void __stdcall V30() = 0; virtual void __stdcall V31() = 0;
    virtual void __stdcall V32() = 0; virtual void __stdcall V33() = 0; virtual void __stdcall V34() = 0; virtual void __stdcall V35() = 0;
    virtual void __stdcall V36() = 0; virtual void __stdcall V37() = 0; virtual void __stdcall V38() = 0; virtual void __stdcall V39() = 0;
    virtual void __stdcall V40() = 0; virtual void __stdcall V41() = 0; virtual void __stdcall V42() = 0; virtual void __stdcall V43() = 0;
    virtual void __stdcall V44() = 0; virtual void __stdcall V45() = 0; virtual void __stdcall V46() = 0; virtual void __stdcall V47() = 0;
    virtual void __stdcall V48() = 0; virtual void __stdcall V49() = 0; virtual void __stdcall V50() = 0; virtual void __stdcall V51() = 0;
    virtual void __stdcall V52() = 0; virtual void __stdcall V53() = 0; virtual void __stdcall V54() = 0; virtual void __stdcall V55() = 0;
    virtual void __stdcall V56() = 0;
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
    virtual void __stdcall V58() = 0; virtual void __stdcall V59() = 0;
    virtual void __stdcall V60() = 0; virtual void __stdcall V61() = 0; virtual void __stdcall V62() = 0; virtual void __stdcall V63() = 0;
    virtual void __stdcall V64() = 0; virtual void __stdcall V65() = 0; virtual void __stdcall V66() = 0; virtual void __stdcall V67() = 0;
    virtual void __stdcall V68() = 0; virtual void __stdcall V69() = 0; virtual void __stdcall V70() = 0; virtual void __stdcall V71() = 0;
    virtual void __stdcall V72() = 0; virtual void __stdcall V73() = 0; virtual void __stdcall V74() = 0; virtual void __stdcall V75() = 0;
    virtual void __stdcall V76() = 0; virtual void __stdcall V77() = 0; virtual void __stdcall V78() = 0; virtual void __stdcall V79() = 0;
    virtual void __stdcall V80() = 0; virtual void __stdcall V81() = 0; virtual void __stdcall V82() = 0; virtual void __stdcall V83() = 0;
    virtual void __stdcall V84() = 0; virtual void __stdcall V85() = 0; virtual void __stdcall V86() = 0; virtual void __stdcall V87() = 0;
    virtual void __stdcall V88() = 0; virtual void __stdcall V89() = 0; virtual void __stdcall V90() = 0; virtual void __stdcall V91() = 0;
    virtual void __stdcall V92() = 0; virtual void __stdcall V93() = 0;
    virtual int32_t __stdcall SetVertexShaderConstantF(uint32_t startReg, const float* data, uint32_t count) = 0;
    virtual void __stdcall V95() = 0;
    virtual void __stdcall V96() = 0; virtual void __stdcall V97() = 0; virtual void __stdcall V98() = 0; virtual void __stdcall V99() = 0;
    virtual void __stdcall V100() = 0; virtual void __stdcall V101() = 0; virtual void __stdcall V102() = 0; virtual void __stdcall V103() = 0;
    virtual void __stdcall V104() = 0; virtual void __stdcall V105() = 0; virtual void __stdcall V106() = 0; virtual void __stdcall V107() = 0;
    virtual void __stdcall V108() = 0;
    virtual int32_t __stdcall SetPixelShaderConstantF(uint32_t startReg, const float* data, uint32_t count) = 0;
};

struct RenderOwner {
    virtual void F000() = 0; virtual void F001() = 0; virtual void F002() = 0; virtual void F003() = 0;
    virtual void F004() = 0; virtual void F005() = 0; virtual void F006() = 0; virtual void F007() = 0;
    virtual void F008() = 0; virtual void F009() = 0; virtual void F010() = 0; virtual void F011() = 0;
    virtual void F012() = 0; virtual void F013() = 0; virtual void F014() = 0; virtual void F015() = 0;
    virtual void F016() = 0; virtual void F017() = 0; virtual void F018() = 0; virtual void F019() = 0;
    virtual void F020() = 0; virtual void F021() = 0; virtual void F022() = 0; virtual void F023() = 0;
    virtual void F024() = 0; virtual void F025() = 0; virtual void F026() = 0; virtual void F027() = 0;
    virtual void F028() = 0; virtual void F029() = 0; virtual void F030() = 0; virtual void F031() = 0;
    virtual void F032() = 0; virtual void F033() = 0; virtual void F034() = 0; virtual void F035() = 0;
    virtual void F036() = 0; virtual void F037() = 0; virtual void F038() = 0; virtual void F039() = 0;
    virtual void F040() = 0; virtual void F041() = 0; virtual void F042() = 0; virtual void F043() = 0;
    virtual void F044() = 0; virtual void F045() = 0; virtual void F046() = 0; virtual void F047() = 0;
    virtual void F048() = 0; virtual void F049() = 0; virtual void F050() = 0; virtual void F051() = 0;
    virtual void F052() = 0; virtual void F053() = 0; virtual void F054() = 0; virtual void F055() = 0;
    virtual void F056() = 0; virtual void F057() = 0; virtual void F058() = 0; virtual void F059() = 0;
    virtual void F060() = 0; virtual void F061() = 0; virtual void F062() = 0; virtual void F063() = 0;
    virtual void F064() = 0; virtual void F065() = 0; virtual void F066() = 0; virtual void F067() = 0;
    virtual void F068() = 0; virtual void F069() = 0; virtual void F070() = 0; virtual void F071() = 0;
    virtual void F072() = 0; virtual void F073() = 0; virtual void F074() = 0; virtual void F075() = 0;
    virtual void F076() = 0; virtual void F077() = 0; virtual void F078() = 0; virtual void F079() = 0;
    virtual void F080() = 0; virtual void F081() = 0; virtual void F082() = 0; virtual void F083() = 0;
    virtual void F084() = 0; virtual void F085() = 0; virtual void F086() = 0; virtual void F087() = 0;
    virtual void F088() = 0; virtual void F089() = 0; virtual void F090() = 0; virtual void F091() = 0;
    virtual void F092() = 0; virtual void F093() = 0; virtual void F094() = 0; virtual void F095() = 0;
    virtual void F096() = 0; virtual void F097() = 0; virtual void F098() = 0; virtual void F099() = 0;
    virtual void F100() = 0; virtual void F101() = 0; virtual void F102() = 0; virtual void F103() = 0;
    virtual void F104() = 0; virtual void F105() = 0; virtual void F106() = 0; virtual void F107() = 0;
    virtual void F108() = 0; virtual void F109() = 0; virtual void F110() = 0; virtual void F111() = 0;
    virtual void F112() = 0; virtual void F113() = 0; virtual void F114() = 0; virtual void F115() = 0;
    virtual void F116() = 0; virtual void F117() = 0; virtual void F118() = 0; virtual void F119() = 0;
    virtual void F120() = 0; virtual void F121() = 0; virtual void F122() = 0; virtual void F123() = 0;
    virtual void F124() = 0; virtual void F125() = 0; virtual void F126() = 0; virtual void F127() = 0;
    virtual void F128() = 0; virtual void F129() = 0; virtual void F130() = 0; virtual void F131() = 0;
    virtual void F132() = 0; virtual void F133() = 0; virtual void F134() = 0; virtual void F135() = 0;
    virtual void F136() = 0; virtual void F137() = 0; virtual void F138() = 0; virtual void F139() = 0;
    virtual void F140() = 0; virtual void F141() = 0; virtual void F142() = 0; virtual void F143() = 0;
    virtual float GetAlpha() = 0;
};

struct Material {
    uint8_t pad00[0x0c];
    float m_fTransparency;
    uint8_t pad10[0x08];
    float m_fIntensity;
    uint8_t pad1c[0x08];
    float m_fTintR;
    float m_fTintG;
    float m_fTintB;
    uint8_t pad30[0x0c];
    void* m_pTex0;
    void* m_pTex1;
    uint8_t pad44[0x0c];
    void* m_pTex2;
};

struct RenderMesh {
    uint8_t pad00[0xb8];
    uint32_t m_nFlags;
    uint8_t padbc[0x38];
    Material* m_pDefaultMaterial;
};

struct RenderItem {
    uint32_t m_nField00;
    RenderMesh* m_pMesh;
    uint8_t pad08[0x30];
    RenderOwner* m_pOwner;
    uint8_t pad3c[0x30];
    float m_fAlpha;
    Material* m_pMaterial;
    float m_fShaderParam;
    void* m_pExtraTex;
};

struct AuroraRenderer {
    uint8_t pad000[0x4b8];
    uint32_t m_nShaderType;
    uint32_t m_nShaderActive;
    uint8_t pad4c0[0x128];
    IDirect3DDevice9* m_pDevice;
};

struct VertexShader {
    void Bind();
};

extern uint32_t g_nSpecialRenderState;
extern uint8_t g_bSpecialRenderStateFlag;
extern uint32_t g_aRenderStateCache[];
extern AuroraRenderer* g_pRenderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern VertexShader* g_pVertexShaderA;
extern VertexShader* g_pVertexShaderB;
extern uint8_t g_bAllowTextureState;

extern void __cdecl je_render_00596e00(int32_t hr, const char* file, int32_t line);
extern void __cdecl je_render_005d2b70(int32_t psId, int32_t enable, void* t0, void* t1, void* t2, void* t3);
extern void __cdecl je_render_005f5c20(RenderItem* item);

void __cdecl sub_005f62b0(RenderItem* item) {
    Material* mat = item->m_pMaterial;
    RenderMesh* mesh = item->m_pMesh;
    if (!mat) {
        mat = mesh->m_pDefaultMaterial;
    }
    void* extraTex = item->m_pExtraTex;

    uint32_t state = g_nSpecialRenderState;
    if (state == 0x7fffffff) {
        g_bSpecialRenderStateFlag = 1;
    } else {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(state, 1);
        je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x6f);
        g_aRenderStateCache[state] = 1;
    }

    VertexShader* shader = g_pVertexShaderA;
    if ((mesh->m_nFlags & 0x40) != 0) {
        shader = g_pVertexShaderB;
    }
    shader->Bind();
    g_pRenderer->m_nShaderActive = 1;

    float vsConst[4] = { item->m_fShaderParam, 0.0f, 0.0f, 0.0f };
    g_pD3DDevice->SetVertexShaderConstantF(0xe, vsConst, 1);

    vsConst[0] = 0.0f;
    vsConst[1] = 2.0f;
    vsConst[2] = 0.0f;
    vsConst[3] = 1.0f;
    g_pD3DDevice->SetVertexShaderConstantF(0x11, vsConst, 1);

    g_pRenderer->m_nShaderType = 0x10;

    float alpha = item->m_fAlpha;
    if (item->m_pOwner != 0) {
        alpha *= item->m_pOwner->GetAlpha();
    }

    float psConst[8];
    psConst[0] = psConst[1] = psConst[2] = mat->m_fIntensity;
    psConst[3] = 1.0f - mat->m_fTransparency;
    psConst[4] = (mat->m_fTintR - 0.5f) * 2.0f;
    psConst[5] = (mat->m_fTintG - 0.5f) * 2.0f;
    psConst[6] = (mat->m_fTintB - 0.5f) * 2.0f;
    psConst[7] = alpha;

    g_bAllowTextureState = 0;

    int32_t psId;
    if ((mesh->m_nFlags & 0x40) == 0) {
        psId = 0x1f;
        je_render_005d2b70(psId, 1, mat->m_pTex0, mat->m_pTex1, mat->m_pTex2, extraTex);
    } else {
        psId = 0x20;
        je_render_005d2b70(psId, 1, mat->m_pTex0, mat->m_pTex1, mat->m_pTex2, 0);
    }

    g_pD3DDevice->SetPixelShaderConstantF(0, psConst, 2);

    g_bAllowTextureState = 1;
    je_render_005f5c20(item);

    je_render_005d2b70(psId, 0, 0, 0, 0, 0);

    uint32_t state2 = g_nSpecialRenderState;
    if (state2 == 0x7fffffff) {
        g_bSpecialRenderStateFlag = 0;
    } else {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(state2, 0);
        je_render_00596e00(hr, "Aurora_Renderer_D3D9.cpp", 0x6f);
        g_aRenderStateCache[state2] = 0;
    }
}

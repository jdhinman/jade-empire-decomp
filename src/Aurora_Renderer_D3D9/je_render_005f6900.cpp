// Function: je_render_005f6900
// Address:  0x005f6900 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:10:54.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f6900
/*
 * Notes:
 * Purpose: Renders a special-pass mesh node in the Direct3D 9 Aurora renderer (Aurora_Renderer_D3D9.cpp), configuring vertex/pixel shader constants, render state stack entries, texture stage bindings, and node opacity around the core draw call (je_render_005f5c20).
 * 
 * ABI & Codegen Rationale: Despite automated heuristics suggesting __thiscall, the disassembly reads its sole RenderNode* parameter from [esp+0x1c] (original [esp+0x4] after sub esp,0x10 and two callee-saved pushes) and returns with a plain ret, confirming a __cdecl free/static function taking one pointer argument. All three IDirect3DDevice9::SetVertexShaderConstantF calls (vtable +0x178, index 94) are issued through a small inline helper SetVSConst4(reg, x, y, z, w) that aggregate-initializes a local float[4]. Under MSVC .NET 2003 /O2 /Ob2 /Oy, disjoint inline scopes pack into a single 16-byte stack frame (sub esp, 0x10), right-to-left argument evaluation evaluates the flag420 ternary into x87 ST(0) first, and the scheduler emits mov edx,[eax+0x424]; fstp [esp+0x14]; mov eax,[eax+0x428]; mov [esp+0xc],edx identically to the original binary. The node alpha local reuses the dead argument slot at [esp+0x20] via fst/fmul across the optional owner->GetAlpha() virtual call (vtable +0x240).
 * 
 * Key Struct Offsets:
 * - RenderNode: vfunc +0x6c (special-mode check), +0x04 MeshData* mesh, +0x38 NodeOwner* owner (vfunc +0x240 GetAlpha), +0x6c float alpha, +0x70 MaterialData* material override.
 * - MeshData: +0xb8 uint32_t flags (bit 0x40 selects alternate vertex shader), +0xf4 MaterialData* defaultMaterial.
 * - MaterialData: +0x10 float param10 (uploaded to VS constant c14.x), +0x4c/+0x50 stage 19 parameters.
 * - RendererState: +0x420 uint32_t flag420, +0x424/+0x428 float c17.xy, +0x4b8 uint32_t passMode (13 = 0xd, caches c16 {0,2,3,1}), +0x4bc uint32_t shaderMode (1 normal, 2 special).
 * 
 * Edge Cases: Falls back to mesh->defaultMaterial when node->material is null; skips c16 upload when passMode4B8 is already 13; skips owner alpha multiplication when node->owner is null; symmetrically disables stages 11 and 19 and restores saved render states 6, 7, and 8 via je_render_005c88f0 after drawing.
 */

#include "je_common.h"

struct D3DDevice9 {
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0A() = 0; virtual void Pad0B() = 0;
    virtual void Pad0C() = 0; virtual void Pad0D() = 0; virtual void Pad0E() = 0; virtual void Pad0F() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1A() = 0; virtual void Pad1B() = 0;
    virtual void Pad1C() = 0; virtual void Pad1D() = 0; virtual void Pad1E() = 0; virtual void Pad1F() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad2A() = 0; virtual void Pad2B() = 0;
    virtual void Pad2C() = 0; virtual void Pad2D() = 0; virtual void Pad2E() = 0; virtual void Pad2F() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0;
    virtual void Pad34() = 0; virtual void Pad35() = 0; virtual void Pad36() = 0; virtual void Pad37() = 0;
    virtual void Pad38() = 0; virtual void Pad39() = 0; virtual void Pad3A() = 0; virtual void Pad3B() = 0;
    virtual void Pad3C() = 0; virtual void Pad3D() = 0; virtual void Pad3E() = 0; virtual void Pad3F() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0;
    virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad4A() = 0; virtual void Pad4B() = 0;
    virtual void Pad4C() = 0; virtual void Pad4D() = 0; virtual void Pad4E() = 0; virtual void Pad4F() = 0;
    virtual void Pad50() = 0; virtual void Pad51() = 0; virtual void Pad52() = 0; virtual void Pad53() = 0;
    virtual void Pad54() = 0; virtual void Pad55() = 0; virtual void Pad56() = 0; virtual void Pad57() = 0;
    virtual void Pad58() = 0; virtual void Pad59() = 0; virtual void Pad5A() = 0; virtual void Pad5B() = 0;
    virtual void Pad5C() = 0; virtual void Pad5D() = 0;
    virtual int __stdcall SetVertexShaderConstantF(uint32_t startReg, const float* pData, uint32_t vec4Count) = 0;
    virtual void Pad5F() = 0; virtual void Pad60() = 0; virtual void Pad61() = 0; virtual void Pad62() = 0;
    virtual void Pad63() = 0; virtual void Pad64() = 0; virtual void Pad65() = 0; virtual void Pad66() = 0;
    virtual void Pad67() = 0; virtual void Pad68() = 0; virtual void Pad69() = 0; virtual void Pad6A() = 0;
    virtual void Pad6B() = 0; virtual void Pad6C() = 0;
    virtual int __stdcall SetPixelShaderConstantF(uint32_t startReg, const float* pData, uint32_t vec4Count) = 0;
};

struct ShaderObj {
    void je_render_0063e500();
};

struct MaterialData {
    uint8_t pad00[0x10];
    float param10;
    uint8_t pad14[0x38];
    uint32_t param4c;
    uint32_t param50;
};

struct MeshData {
    uint8_t pad00[0xb8];
    uint32_t flagsB8;
    uint8_t padBC[0x38];
    MaterialData* defaultMaterial;
};

struct NodeOwner {
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0A() = 0; virtual void Pad0B() = 0;
    virtual void Pad0C() = 0; virtual void Pad0D() = 0; virtual void Pad0E() = 0; virtual void Pad0F() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1A() = 0; virtual void Pad1B() = 0;
    virtual void Pad1C() = 0; virtual void Pad1D() = 0; virtual void Pad1E() = 0; virtual void Pad1F() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad2A() = 0; virtual void Pad2B() = 0;
    virtual void Pad2C() = 0; virtual void Pad2D() = 0; virtual void Pad2E() = 0; virtual void Pad2F() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0;
    virtual void Pad34() = 0; virtual void Pad35() = 0; virtual void Pad36() = 0; virtual void Pad37() = 0;
    virtual void Pad38() = 0; virtual void Pad39() = 0; virtual void Pad3A() = 0; virtual void Pad3B() = 0;
    virtual void Pad3C() = 0; virtual void Pad3D() = 0; virtual void Pad3E() = 0; virtual void Pad3F() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0;
    virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad4A() = 0; virtual void Pad4B() = 0;
    virtual void Pad4C() = 0; virtual void Pad4D() = 0; virtual void Pad4E() = 0; virtual void Pad4F() = 0;
    virtual void Pad50() = 0; virtual void Pad51() = 0; virtual void Pad52() = 0; virtual void Pad53() = 0;
    virtual void Pad54() = 0; virtual void Pad55() = 0; virtual void Pad56() = 0; virtual void Pad57() = 0;
    virtual void Pad58() = 0; virtual void Pad59() = 0; virtual void Pad5A() = 0; virtual void Pad5B() = 0;
    virtual void Pad5C() = 0; virtual void Pad5D() = 0; virtual void Pad5E() = 0; virtual void Pad5F() = 0;
    virtual void Pad60() = 0; virtual void Pad61() = 0; virtual void Pad62() = 0; virtual void Pad63() = 0;
    virtual void Pad64() = 0; virtual void Pad65() = 0; virtual void Pad66() = 0; virtual void Pad67() = 0;
    virtual void Pad68() = 0; virtual void Pad69() = 0; virtual void Pad6A() = 0; virtual void Pad6B() = 0;
    virtual void Pad6C() = 0; virtual void Pad6D() = 0; virtual void Pad6E() = 0; virtual void Pad6F() = 0;
    virtual void Pad70() = 0; virtual void Pad71() = 0; virtual void Pad72() = 0; virtual void Pad73() = 0;
    virtual void Pad74() = 0; virtual void Pad75() = 0; virtual void Pad76() = 0; virtual void Pad77() = 0;
    virtual void Pad78() = 0; virtual void Pad79() = 0; virtual void Pad7A() = 0; virtual void Pad7B() = 0;
    virtual void Pad7C() = 0; virtual void Pad7D() = 0; virtual void Pad7E() = 0; virtual void Pad7F() = 0;
    virtual void Pad80() = 0; virtual void Pad81() = 0; virtual void Pad82() = 0; virtual void Pad83() = 0;
    virtual void Pad84() = 0; virtual void Pad85() = 0; virtual void Pad86() = 0; virtual void Pad87() = 0;
    virtual void Pad88() = 0; virtual void Pad89() = 0; virtual void Pad8A() = 0; virtual void Pad8B() = 0;
    virtual void Pad8C() = 0; virtual void Pad8D() = 0; virtual void Pad8E() = 0; virtual void Pad8F() = 0;
    virtual float GetAlpha() = 0;
};

struct RenderNode {
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0A() = 0; virtual void Pad0B() = 0;
    virtual void Pad0C() = 0; virtual void Pad0D() = 0; virtual void Pad0E() = 0; virtual void Pad0F() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1A() = 0;
    virtual int CheckSpecialMode() = 0;

    MeshData* mesh;
    uint8_t pad08[0x30];
    NodeOwner* owner;
    uint8_t pad3C[0x30];
    float alpha;
    MaterialData* material;
};

struct RendererState {
    uint8_t pad00[0x420];
    uint32_t flag420;
    float val424;
    float val428;
    uint8_t pad42C[0x8C];
    uint32_t passMode4B8;
    uint32_t shaderMode4BC;
};

extern uint8_t g_bSpecialFlag;
extern ShaderObj* g_pShaderAlt;
extern ShaderObj* g_pShaderA;
extern ShaderObj* g_pShaderB;
extern RendererState* g_pRenderer;
extern D3DDevice9* g_pD3DDevice;
extern float g_psConst[4];

extern void __cdecl je_render_005c8840(int state);
extern void __cdecl je_render_005c88f0(int state);
extern void __cdecl je_render_005c7a80(int a, int b);
extern void __cdecl je_render_005d2b70(int stage, int enable, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4);
extern void __cdecl je_render_005f5c20(RenderNode* node);

static inline void SetVSConst4(uint32_t reg, float x, float y, float z, float w) {
    float c[4] = { x, y, z, w };
    g_pD3DDevice->SetVertexShaderConstantF(reg, c, 1);
}

void __cdecl sub_005f6900(RenderNode* node) {
    MeshData* mesh = node->mesh;
    MaterialData* mat = node->material;
    if (!mat) {
        mat = mesh->defaultMaterial;
    }

    if (node->CheckSpecialMode() && !g_bSpecialFlag) {
        g_pShaderAlt->je_render_0063e500();
        g_pRenderer->shaderMode4BC = 2;
    } else {
        SetVSConst4(17, g_pRenderer->val424, g_pRenderer->val428, g_pRenderer->flag420 ? -0.5f : 0.5f, 0.5f);

        ShaderObj* shader = ((mesh->flagsB8 & 0x40) == 0) ? g_pShaderA : g_pShaderB;
        shader->je_render_0063e500();

        if (g_pRenderer->passMode4B8 != 13) {
            SetVSConst4(16, 0.0f, 2.0f, 3.0f, 1.0f);
        }
        g_pRenderer->shaderMode4BC = 1;
    }

    SetVSConst4(14, mat->param10, 0.0f, 0.0f, 0.0f);

    g_pRenderer->passMode4B8 = 13;
    je_render_005c8840(6);
    je_render_005c8840(7);
    je_render_005c8840(8);
    je_render_005c7a80(2, 3);
    je_render_005d2b70(19, 1, mat->param4c, 0, 0, mat->param50);
    je_render_005d2b70(11, 1, 0, 0, 0, 0);

    float alpha = node->alpha;
    if (node->owner != 0) {
        alpha *= node->owner->GetAlpha();
    }
    g_psConst[0] = alpha;
    g_pD3DDevice->SetPixelShaderConstantF(0, g_psConst, 1);

    je_render_005f5c20(node);
    je_render_005d2b70(11, 0, 0, 0, 0, 0);
    je_render_005d2b70(19, 0, 0, 0, 0, 0);
    je_render_005c88f0(6);
    je_render_005c88f0(7);
    je_render_005c88f0(8);
}

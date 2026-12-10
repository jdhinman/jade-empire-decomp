// Function: je_render_005aae70
// Address:  0x005aae70 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:34:00.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aae70
/*
 * Notes:
 * CRenderMeshNode::RenderMeshPass (VA 0x005aae70, 270 bytes) is a multiple-inheritance virtual override (`CRenderMeshNode : public CRenderNodeBase, public CMeshRenderComponent`, secondary `this` at `+0x10`, `ret 0x8`) that resolves lazy alpha-blend flags and special shader overrides, determines single-pass vs two-pass draw mode, and submits a mesh draw call to the render device.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx` enters as `CMeshRenderComponent*` in `edi`; primary `CRenderNodeBase*` computed via `lea ebx, [edi-0x10]`):
 *   - `CRenderNodeBase` vtable (`[ebx]`): `+0x58` `ClearFlag`, `+0x5c` `SetFlag`, `+0x60` `HasFlag`, `+0x220` `PostRender`, `+0x238` `IsSinglePassNode`.
 *   - `[ebx+0x6c]` (`[edi+0x5c]`): `void* m_pMaterialData` (checked via `CheckAlphaMaterial` 0x005a90d0).
 *   - `[edi+0x34]`: `SMaterialFlags* m_pMaterialFlags` (`+0x50` `uint16_t m_wFlags`, bit 11 selects single-pass mode).
 *   - `[edi+0x68]`: `m_aTransformData` (passed to `SetTransform` / `BindGeometry`).
 *   - `[edi+0x1d8]`: `uint32_t m_nVertexStreamParam`, `[edi+0x1f8]`: `uint32_t m_nDrawFlags`.
 *   - `[edi+0x23c]`: `CShaderHolder* m_pShaderHolder` (`+0x04` `CShaderEffect* m_pEffect`: `+0x00` `m_nTypeFlags`, `+0x3d` `m_bSpecialFlag`).
 * - `pContext` (`[esp+0x4]`, held in `esi`): `CRenderContext*` (`+0x440` `CRenderDevice* m_pDevice`, vtable `+0x20`/`+0x24`/`+0x28`).
 * - `nPassFlags` (`[esp+0x8]`): pass bitmask forwarded to `DrawPrimitive`.
 * 
 * Algorithm & Side Effects:
 * 1. If flag `0x10000000` is set, evaluates `CheckAlphaMaterial(m_pMaterialData)` to set or clear flag `0x80000000`, then clears `0x10000000`.
 * 2. If `m_pShaderHolder` is non-null and its effect passes the `0x1001` type-mask downcast with `m_bSpecialFlag != 0`, calls `ApplyEffect(g_pDefaultShaderEffect)` (0x005a15d0, global 0x0079e0e0).
 * 3. Chooses `nRenderMode = 1` if `(m_pMaterialFlags && IsSinglePass()) || IsSinglePassNode()`, else `2`.
 * 4. Calls `m_pDevice->SetTransform`, `BindGeometry`, `DrawPrimitive(nPassFlags, 3, nRenderMode, m_nDrawFlags)`, and `PostRender(m_pDevice)`.
 * 
 * Compiler Codegen Notes:
 * - Implementing `RenderMeshPass` as a secondary-base virtual override emits `lea ebx, [edi-0x10]` with zero null checks; writing the `0x1001` ternary downcast inline and `IsSinglePass()` as `((m_wFlags >> 11) & 1) != 0` matches MSVC 7.1's `and/sub/neg/sbb/not/and` and `mov cx; shr ecx, 0xb; test cl, 1` across all 95 instructions.
 */

#include "je_common.h"

extern "C" bool CheckAlphaMaterial(void* pMaterialData);
extern void* g_pDefaultShaderEffect;

struct CShaderEffect {
    uint32_t m_nTypeFlags;
    uint8_t m_pad04[0x39];
    uint8_t m_bSpecialFlag;
};

struct CShaderHolder {
    uint8_t m_pad00[0x04];
    CShaderEffect* m_pEffect;
};

struct SMaterialFlags {
    uint8_t m_pad00[0x50];
    uint16_t m_wFlags;

    bool IsSinglePass() const { return ((m_wFlags >> 11) & 1) != 0; }
};

struct CRenderDevice {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void SetTransform(void* pTransform, uint32_t nStreamParam);
    virtual void BindGeometry(void* pTransform);
    virtual void DrawPrimitive(uint32_t nPassFlags, int32_t nPrimType, int32_t nRenderMode, uint32_t nDrawFlags);
};

struct CRenderContext {
    uint8_t m_pad00[0x440];
    CRenderDevice* m_pDevice;
};

struct CRenderNodeBase {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void ClearFlag(uint32_t nFlag);
    virtual void SetFlag(uint32_t nFlag);
    virtual bool HasFlag(uint32_t nFlag);
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual void VFunc180();
    virtual void VFunc184();
    virtual void VFunc188();
    virtual void VFunc18C();
    virtual void VFunc190();
    virtual void VFunc194();
    virtual void VFunc198();
    virtual void VFunc19C();
    virtual void VFunc1A0();
    virtual void VFunc1A4();
    virtual void VFunc1A8();
    virtual void VFunc1AC();
    virtual void VFunc1B0();
    virtual void VFunc1B4();
    virtual void VFunc1B8();
    virtual void VFunc1BC();
    virtual void VFunc1C0();
    virtual void VFunc1C4();
    virtual void VFunc1C8();
    virtual void VFunc1CC();
    virtual void VFunc1D0();
    virtual void VFunc1D4();
    virtual void VFunc1D8();
    virtual void VFunc1DC();
    virtual void VFunc1E0();
    virtual void VFunc1E4();
    virtual void VFunc1E8();
    virtual void VFunc1EC();
    virtual void VFunc1F0();
    virtual void VFunc1F4();
    virtual void VFunc1F8();
    virtual void VFunc1FC();
    virtual void VFunc200();
    virtual void VFunc204();
    virtual void VFunc208();
    virtual void VFunc20C();
    virtual void VFunc210();
    virtual void VFunc214();
    virtual void VFunc218();
    virtual void VFunc21C();
    virtual void PostRender(CRenderDevice* pDevice);
    virtual void VFunc224();
    virtual void VFunc228();
    virtual void VFunc22C();
    virtual void VFunc230();
    virtual void VFunc234();
    virtual bool IsSinglePassNode();

    uint8_t m_pad04[0x0c];

    void ApplyEffect(void* pEffect);
};

struct CMeshRenderComponent {
    virtual void RenderMeshPass(CRenderContext* pContext, uint32_t nPassFlags) = 0;

    uint8_t m_pad04[0x30];
    SMaterialFlags* m_pMaterialFlags;
    uint8_t m_pad38[0x24];
    void* m_pMaterialData;
    uint8_t m_pad60[0x08];
    uint32_t m_aTransformData[4];
    uint8_t m_pad78[0x160];
    uint32_t m_nVertexStreamParam;
    uint8_t m_pad1DC[0x1c];
    uint32_t m_nDrawFlags;
    uint8_t m_pad1FC[0x40];
    CShaderHolder* m_pShaderHolder;
};

struct CRenderMeshNode : public CRenderNodeBase, public CMeshRenderComponent {
    virtual void RenderMeshPass(CRenderContext* pContext, uint32_t nPassFlags);
};

void CRenderMeshNode::RenderMeshPass(CRenderContext* pContext, uint32_t nPassFlags) {
    CRenderMeshNode* pOwner = this;

    if (pOwner->HasFlag(0x10000000)) {
        if (CheckAlphaMaterial(pOwner->m_pMaterialData)) {
            pOwner->SetFlag(0x80000000);
        } else {
            pOwner->ClearFlag(0x80000000);
        }
        pOwner->ClearFlag(0x10000000);
    }

    if (m_pShaderHolder != 0 && ((m_pShaderHolder->m_pEffect->m_nTypeFlags & 0x1001) == 0x1001 ? m_pShaderHolder->m_pEffect : (CShaderEffect*)0)->m_bSpecialFlag != 0) {
        pOwner->ApplyEffect(g_pDefaultShaderEffect);
    }

    int32_t nRenderMode;
    if ((m_pMaterialFlags && m_pMaterialFlags->IsSinglePass()) || pOwner->IsSinglePassNode()) {
        nRenderMode = 1;
    } else {
        nRenderMode = 2;
    }

    pContext->m_pDevice->SetTransform(&m_aTransformData, m_nVertexStreamParam);
    pContext->m_pDevice->BindGeometry(&m_aTransformData);
    pContext->m_pDevice->DrawPrimitive(nPassFlags, 3, nRenderMode, m_nDrawFlags);
    pOwner->PostRender(pContext->m_pDevice);
}

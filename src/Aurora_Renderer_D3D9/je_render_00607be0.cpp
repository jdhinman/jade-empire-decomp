// Function: je_render_00607be0
// Address:  0x00607be0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:31:48.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607be0
/*
 * Notes:
 * Dispatches rendering of a scene node to the specialized renderer for standard, skinned, or particle-emitter nodes based on its header type identifier, returning `100` for unrecognized types.
 * 
 * Subsystem & Role:
 * Part of the rendering pass dispatcher (`CRenderPassDispatcher::DispatchNodeRender`). Inspects the runtime type tag stored in a scene node's header and forwards the five rendering parameters to the matching specialized render entry point.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CRenderPassDispatcher*`.
 * - `pNode`: `CRenderSceneNode*` with `CRenderNodeHeader* m_pHeader` at `+0x04` (exposing `GetTypeIdPtr()` at `0x59d050`), virtual `GetSkinnedSubNode()` at vtable `+0x84`, and virtual `GetEmitterSubNode()` at vtable `+0x88`.
 * - `nA2..nA6`: five 32-bit pass/transform/state arguments forwarded verbatim.
 * - Globals: `g_nNodeTypeStandard` (`0x706288`, `0x6001`), `g_nNodeTypeSkinned` (`0x70628c`, `0xa001`), `g_nNodeTypeEmitter` (`0x706290`, `0x22001`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nTypeId = *pNode->m_pHeader->GetTypeIdPtr()`.
 * 2. If `nTypeId == g_nNodeTypeStandard`, returns `RenderStandardNode(pNode, nA2..nA6)` (`0x601090`).
 * 3. If `nTypeId == g_nNodeTypeSkinned`, queries `pNode->GetSkinnedSubNode()` and returns `RenderSkinnedNode(..., nA2..nA6)` (`0x601950`).
 * 4. If `nTypeId == g_nNodeTypeEmitter`, queries `pNode->GetEmitterSubNode()` and returns `RenderEmitterNode(..., nA2..nA6)` (`0x601ef0`).
 * 5. Otherwise returns error/unhandled code `100` (`0x64`).
 * 
 * Edge Cases & Invariants:
 * - Assumes `pNode` and `pNode->m_pHeader` are non-NULL.
 * 
 * Compiler Codegen:
 * MSVC 7.1 evaluates arguments right-to-left (`nA6..nA2`, then `pNode` or the virtual sub-node getter) and emits separate inline `pop edi; pop esi; ret 0x18` epilogues for all four return paths.
 */

extern const unsigned int g_nNodeTypeStandard;
extern const unsigned int g_nNodeTypeSkinned;
extern const unsigned int g_nNodeTypeEmitter;

struct CRenderNodeHeader {
    unsigned int* GetTypeIdPtr();
};

class CRenderSceneNode {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0;
    virtual void* GetSkinnedSubNode() = 0;
    virtual void* GetEmitterSubNode() = 0;

    CRenderNodeHeader* m_pHeader;
};

class CRenderPassDispatcher {
public:
    int RenderStandardNode(CRenderSceneNode* pNode, int nA2, int nA3, int nA4, int nA5, int nA6);
    int RenderSkinnedNode(void* pSubNode, int nA2, int nA3, int nA4, int nA5, int nA6);
    int RenderEmitterNode(void* pSubNode, int nA2, int nA3, int nA4, int nA5, int nA6);

    int DispatchNodeRender(CRenderSceneNode* pNode, int nA2, int nA3, int nA4, int nA5, int nA6);
};

int CRenderPassDispatcher::DispatchNodeRender(CRenderSceneNode* pNode, int nA2, int nA3, int nA4, int nA5, int nA6) {
    unsigned int nTypeId = *pNode->m_pHeader->GetTypeIdPtr();
    if (nTypeId == g_nNodeTypeStandard) {
        return RenderStandardNode(pNode, nA2, nA3, nA4, nA5, nA6);
    }
    if (nTypeId == g_nNodeTypeSkinned) {
        return RenderSkinnedNode(pNode->GetSkinnedSubNode(), nA2, nA3, nA4, nA5, nA6);
    }
    if (nTypeId == g_nNodeTypeEmitter) {
        return RenderEmitterNode(pNode->GetEmitterSubNode(), nA2, nA3, nA4, nA5, nA6);
    }
    return 100;
}

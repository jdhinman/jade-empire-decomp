// Function: je_render_005fa140
// Address:  0x005fa140 (525 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:48:28.582Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fa140
/*
 * Notes:
 * Purpose: CAuroraRenderer::sub_005fa140 performs recursive depth-limited scene-graph rendering over an Aurora node hierarchy in Aurora_Renderer_D3D9.cpp. For each visible node, it queries m_pData->IsSpecialNode() (je_render_0059d1d0) and skips the subtree when the node is flagged special and g_bAllowSpecialNodes is zero. Otherwise, it pushes the renderer transform stack (je_render_005c8f20), invokes PreTransform() (vtable +0x94), checks ShouldRender() (vtable +0x8c), and if true executes BeginRender() (+0x98), Render(nRenderPass) (+0xa0), and EndRender() (+0x9c). If g_nRemainingTraversalDepth is non-zero, it decrements the global depth counter, iterates all m_nChildCount children in m_ppChildren, restores the depth counter, and finally pops the transform stack (je_render_005cbb20).
 * 
 * Struct & Vtable Layout (CAuroraNode): +0x00 vptr (slots: +0x8c ShouldRender, +0x94 PreTransform, +0x98 BeginRender, +0x9c EndRender, +0xa0 Render(int)), +0x04 m_pData (CAuroraNodeData*), +0x28 m_bVisible (bool), +0x2c m_ppChildren (CAuroraNode**), +0x30 m_nChildCount (signed int).
 * 
 * ABI & Codegen Rationale: Uses MSVC __thiscall (this in ECX, 3 stack args, ret 0xc); the 3rd bool parameter is unused in release code and passed as 0 on recursive calls. The original MSVC .NET 2003 /G7 build unrolled self-recursion 2 levels deep (3 inline levels before the recursive call). Because standalone /Ob2 without pragmas or LTCG does not unroll self-recursion, a single __forceinline template<int UnrollDepth> struct cleanly reproduces the exact 147-instruction codegen, 0x8 local frame (spilling this and outer loop index while reusing arg2's stack slot for the middle loop index), and P4 alignment NOP.
 * 
 * Edge Cases: Setting g_nRemainingTraversalDepth to 0 renders only the current node and skips all children while still balancing PushRenderTransform/PopRenderTransform. Negative or zero m_nChildCount exits the loop immediately (signed jle/jl) while still restoring g_nRemainingTraversalDepth. Visibility (m_bVisible == false) or blocked special nodes short-circuit before pushing the transform stack.
 */

#include "je_common.h"

struct CAuroraNodeData {
    bool IsSpecialNode();
};

struct CAuroraNode {
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual bool ShouldRender() = 0;
    virtual void v36() = 0;
    virtual void PreTransform() = 0;
    virtual void BeginRender() = 0;
    virtual void EndRender() = 0;
    virtual void Render(int nPass) = 0;

    CAuroraNodeData* m_pData;
    uint8_t m_pad08[0x20];
    bool m_bVisible;
    CAuroraNode** m_ppChildren;
    int m_nChildCount;
};

extern "C" void PushRenderTransform();
extern "C" void PopRenderTransform();
extern int g_bAllowSpecialNodes;
extern int g_nRemainingTraversalDepth;

struct CAuroraRenderer {
    void sub_005fa140(CAuroraNode* pNode, int nRenderPass, bool bUnused);
};

template <int UnrollDepth>
struct NodeSubtreeRenderer {
    static __forceinline void Execute(CAuroraRenderer* pRenderer, CAuroraNode* pNode, int nRenderPass)
    {
        if (!pNode->m_bVisible) {
            return;
        }
        if (pNode->m_pData->IsSpecialNode() && !g_bAllowSpecialNodes) {
            return;
        }

        PushRenderTransform();
        pNode->PreTransform();
        if (pNode->ShouldRender()) {
            pNode->BeginRender();
            pNode->Render(nRenderPass);
            pNode->EndRender();
        }

        if (g_nRemainingTraversalDepth != 0) {
            --g_nRemainingTraversalDepth;
            for (int i = 0; i < pNode->m_nChildCount; ++i) {
                NodeSubtreeRenderer<UnrollDepth - 1>::Execute(pRenderer, pNode->m_ppChildren[i], nRenderPass);
            }
            ++g_nRemainingTraversalDepth;
        }

        PopRenderTransform();
    }
};

template <>
struct NodeSubtreeRenderer<0> {
    static __forceinline void Execute(CAuroraRenderer* pRenderer, CAuroraNode* pNode, int nRenderPass)
    {
        pRenderer->sub_005fa140(pNode, nRenderPass, false);
    }
};

void CAuroraRenderer::sub_005fa140(CAuroraNode* pNode, int nRenderPass, bool bUnused)
{
    NodeSubtreeRenderer<3>::Execute(this, pNode, nRenderPass);
}

// Function: je_render_0060a690
// Address:  0x0060a690 (1198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:08.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060a690
/*
 * Notes:
 * Purpose: Recursive hierarchy traversal in Aurora_Renderer_D3D9.cpp that walks a source scene/model node tree (AuroraSourceNode) in lockstep with a matching target/animation node tree (AuroraTargetNode), invoking the __thiscall member helper je_render_0060a050 on each matched node pair that passes distance/metric culling and state filtering. For each visited pair, the function calls vtable slot 156 (+0x270) on pSrcNode->m_pRenderObj (+0x38), compares the returned x87 float against pSrcNode->m_pData->m_fThreshold (pSrcNode+0x04 -> +0x38) using <= (fcomp / fnstsw ax / test ah,0x41 / jp), and checks pSrcNode->m_nFlag (+0x3c) == 0 before dispatching pDstNode->je_render_0060a050(pSrcNode, a3..a9).
 * 
 * Struct Layouts & Offsets: AuroraSourceNode stores m_pData* at +0x04, child array pointer m_ppChildren at +0x2c, signed child count m_nNumChildren at +0x30, m_pRenderObj* at +0x38, and m_nFlag at +0x3c. AuroraNodeData stores int16_t m_nNodeNumber at +0x04 and float m_fThreshold at +0x38. AuroraTargetNode stores int16_t m_nNodeNumber directly at +0x04, m_ppChildren at +0x2c, and m_nNumChildren at +0x30.
 * 
 * ABI & Codegen Rationale: Although heuristics flag ecx usage, the function is __cdecl with 9 32-bit stack arguments (self-call cleans 0x24 bytes and epilogue ends with plain ret), while je_render_0060a050 is a __thiscall method on AuroraTargetNode taking this in ECX and 8 stack arguments. The original binary expands 4 levels of self-recursion (5 copies of the loop body and 5 calls to je_render_0060a050, falling back to a direct recursive call to sub_0060a690 at depth 5) with a 0x54-byte local frame and shrink-wrapped push/pop ebx. Promoting m_nNodeNumber to int32_t reproduces the exact movsx + 32-bit cmp sequence at all 5 levels, and a depth-parameterized __forceinline template reproduces the exact 5-level unroll, stack layout, and register allocation without pragmas.
 * 
 * Edge Cases: Child loops guard against <= 0 child counts before indexing or computing (i + j) % nDstChildren (avoiding divide-by-zero when nDstChildren <= 0). Cyclic indexing starting at i prioritizes matching children in parallel order in O(1) while still handling reordered child arrays via linear wrap-around scan, breaking on the first matching m_nNodeNumber. NaN returns from GetRenderMetric() fail the <= test via x87 parity jump (jp) and safely skip je_render_0060a050 while still recursing into children.
 */

#include "je_common.h"

struct AuroraNodeData {
    uint32_t m_unk00;
    int16_t m_nNodeNumber;
    int16_t m_pad06;
    uint8_t m_pad08[0x30];
    float m_fThreshold;
};

#define VSLOT_4(p) virtual void p##_0() = 0; virtual void p##_1() = 0; virtual void p##_2() = 0; virtual void p##_3() = 0;
#define VSLOT_16(p) VSLOT_4(p##_0) VSLOT_4(p##_1) VSLOT_4(p##_2) VSLOT_4(p##_3)
#define VSLOT_64(p) VSLOT_16(p##_0) VSLOT_16(p##_1) VSLOT_16(p##_2) VSLOT_16(p##_3)

struct AuroraNodeRenderObj {
    VSLOT_64(a)
    VSLOT_64(b)
    VSLOT_16(c)
    VSLOT_4(d)
    VSLOT_4(e)
    VSLOT_4(f)
    virtual float GetRenderMetric() = 0;
};

struct AuroraSourceNode {
    uint32_t m_unk00;
    AuroraNodeData* m_pData;
    uint8_t m_pad08[0x24];
    AuroraSourceNode** m_ppChildren;
    int32_t m_nNumChildren;
    uint32_t m_unk34;
    AuroraNodeRenderObj* m_pRenderObj;
    int32_t m_nFlag;
};

struct AuroraTargetNode {
    uint32_t m_unk00;
    int16_t m_nNodeNumber;
    int16_t m_pad06;
    uint8_t m_pad08[0x24];
    AuroraTargetNode** m_ppChildren;
    int32_t m_nNumChildren;

    void je_render_0060a050(AuroraSourceNode* pSrc, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9);
};

void __cdecl sub_0060a690(AuroraSourceNode* pSrcNode, AuroraTargetNode* pDstNode, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9);

template <int Depth>
static __forceinline void __cdecl TraverseNodes(AuroraSourceNode* pSrcNode, AuroraTargetNode* pDstNode, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9)
{
    if (pSrcNode->m_pRenderObj->GetRenderMetric() <= pSrcNode->m_pData->m_fThreshold && pSrcNode->m_nFlag == 0) {
        pDstNode->je_render_0060a050(pSrcNode, a3, a4, a5, a6, a7, a8, a9);
    }

    int32_t nSrcChildren = pSrcNode->m_nNumChildren;
    AuroraTargetNode** ppDstChildren = pDstNode->m_ppChildren;
    int32_t nDstChildren = pDstNode->m_nNumChildren;

    for (int32_t i = 0; i < nSrcChildren; ++i) {
        AuroraSourceNode* pSrcChild = pSrcNode->m_ppChildren[i];
        int32_t nNodeNumber = pSrcChild->m_pData->m_nNodeNumber;
        for (int32_t j = 0; j < nDstChildren; ++j) {
            int32_t idx = (i + j) % nDstChildren;
            if (nNodeNumber == ppDstChildren[idx]->m_nNodeNumber) {
                TraverseNodes<Depth - 1>(pSrcChild, ppDstChildren[idx], a3, a4, a5, a6, a7, a8, a9);
                break;
            }
        }
    }
}

template <>
static __forceinline void __cdecl TraverseNodes<0>(AuroraSourceNode* pSrcNode, AuroraTargetNode* pDstNode, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9)
{
    if (pSrcNode->m_pRenderObj->GetRenderMetric() <= pSrcNode->m_pData->m_fThreshold && pSrcNode->m_nFlag == 0) {
        pDstNode->je_render_0060a050(pSrcNode, a3, a4, a5, a6, a7, a8, a9);
    }

    int32_t nSrcChildren = pSrcNode->m_nNumChildren;
    AuroraTargetNode** ppDstChildren = pDstNode->m_ppChildren;
    int32_t nDstChildren = pDstNode->m_nNumChildren;

    for (int32_t i = 0; i < nSrcChildren; ++i) {
        AuroraSourceNode* pSrcChild = pSrcNode->m_ppChildren[i];
        int32_t nNodeNumber = pSrcChild->m_pData->m_nNodeNumber;
        for (int32_t j = 0; j < nDstChildren; ++j) {
            int32_t idx = (i + j) % nDstChildren;
            if (nNodeNumber == ppDstChildren[idx]->m_nNodeNumber) {
                sub_0060a690(pSrcChild, ppDstChildren[idx], a3, a4, a5, a6, a7, a8, a9);
                break;
            }
        }
    }
}

void __cdecl sub_0060a690(AuroraSourceNode* pSrcNode, AuroraTargetNode* pDstNode, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9)
{
    TraverseNodes<4>(pSrcNode, pDstNode, a3, a4, a5, a6, a7, a8, a9);
}

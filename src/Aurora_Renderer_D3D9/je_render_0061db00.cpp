// Function: je_render_0061db00
// Address:  0x0061db00 (572 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:08:20.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061db00
/*
 * Notes:
 * Purpose: Resolves an inherited floating-point node property (at CAuroraNode+0x38) by walking up the Aurora Engine supermodel hierarchy when the node's value equals the sentinel bit pattern 0x501502f9 (IEEE-754 float 1.0e10f, used by BioWare's Aurora renderer to mark unset/inherited node attributes). Starting from the given supermodel pModel and reference node pNode, the method queries the node's name via CAuroraNode::je_render_005ab360() (__thiscall) and searches pModel's node tree rooted at pModel+0x28 via je_render_005b7770(pRootNode, szName) (__cdecl). If pModel is null or no matching node is found, it falls back to returning pNode+0x38. If a matching node is found and its 32-bit raw value at +0x38 differs from 0x501502f9, that float value is returned immediately via fld. Otherwise, it follows pFound->m_pModel (+0x08)->m_pSuperModel (+0x64) recursively.
 * 
 * Struct offsets: CAuroraNode::m_pModel at +0x08 (CAuroraModel*), CAuroraNode::m_val (float/uint32_t union) at +0x38; CAuroraModel::m_pRootNode at +0x28 (CAuroraNode*), CAuroraModel::m_pSuperModel at +0x64 (CAuroraModel*).
 * 
 * ABI and codegen rationale: __thiscall member on CAuroraRenderer (ecx = this saved in ebp, 2 stack args, ret 0x8, returns float in x87 st(0)). Because MSVC 2003 /O2 /Ob2 has inline_recursion disabled by default and converts direct tail-recursion into a loop, the original binary's 10-level unrolled chain (levels 0..9 ping-ponging esi/edi with ebx holding 0x501502f9, followed by a direct recursive call to sub_0061db00) is reproduced cleanly without pragmas via a compile-time Depth=1..9 __forceinline template whose Depth=1 specialization invokes sub_0061db00 directly. Comparing the sentinel with != on the union's uint32_t member emits integer cmp/je without x87 fcomp overhead and preserves exact branch layout. Edge cases: null pModel or missing node in a supermodel safely terminates and returns the last valid node's +0x38 value; chains deeper than 10 supermodels recurse normally via sub_0061db00, while pFound->m_pModel is assumed non-null whenever pFound has the sentinel value.
 */

#include "je_common.h"

struct CAuroraModel;

struct CAuroraNode {
    uint8_t pad00[0x08];
    CAuroraModel* m_pModel;
    uint8_t pad0C[0x2C];
    union {
        float f;
        uint32_t u;
    } m_val;

    const char* je_render_005ab360();
};

struct CAuroraModel {
    uint8_t pad00[0x28];
    CAuroraNode* m_pRootNode;
    uint8_t pad2C[0x38];
    CAuroraModel* m_pSuperModel;
};

extern "C" CAuroraNode* __cdecl je_render_005b7770(CAuroraNode* pRoot, const char* szName);

struct CAuroraRenderer {
    float sub_0061db00(CAuroraModel* pModel, CAuroraNode* pNode);
};

template <int Depth>
struct SuperModelLookup {
    static __forceinline float Resolve(CAuroraRenderer* pSelf, CAuroraModel* pModel, CAuroraNode* pNode) {
        if (pModel) {
            CAuroraNode* pFound = je_render_005b7770(pModel->m_pRootNode, pNode->je_render_005ab360());
            if (pFound) {
                if (pFound->m_val.u != 0x501502f9u) {
                    return pFound->m_val.f;
                }
                return SuperModelLookup<Depth - 1>::Resolve(pSelf, pFound->m_pModel->m_pSuperModel, pFound);
            }
        }
        return pNode->m_val.f;
    }
};

template <>
struct SuperModelLookup<1> {
    static __forceinline float Resolve(CAuroraRenderer* pSelf, CAuroraModel* pModel, CAuroraNode* pNode) {
        if (pModel) {
            CAuroraNode* pFound = je_render_005b7770(pModel->m_pRootNode, pNode->je_render_005ab360());
            if (pFound) {
                if (pFound->m_val.u != 0x501502f9u) {
                    return pFound->m_val.f;
                }
                return pSelf->sub_0061db00(pFound->m_pModel->m_pSuperModel, pFound);
            }
        }
        return pNode->m_val.f;
    }
};

float CAuroraRenderer::sub_0061db00(CAuroraModel* pModel, CAuroraNode* pNode) {
    if (pModel) {
        CAuroraNode* pFound = je_render_005b7770(pModel->m_pRootNode, pNode->je_render_005ab360());
        if (pFound) {
            if (pFound->m_val.u != 0x501502f9u) {
                return pFound->m_val.f;
            }
            return SuperModelLookup<9>::Resolve(this, pFound->m_pModel->m_pSuperModel, pFound);
        }
    }
    return pNode->m_val.f;
}

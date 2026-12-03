// Function: je_render_00607ed0
// Address:  0x00607ed0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:17.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607ed0
/*
 * Notes:
 * Purpose: Computes the effective accumulated alpha/opacity scalar for a rendered scene node in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp). First checks whether the render object (arg1) has an active alpha override at offset +0x148 (>= 1e-6f); if so, returns that override value immediately without traversing the hierarchy. Otherwise, initializes the accumulated float factor to 1.0f. If an alternate starting parent/override node (arg4) is supplied (non-null), the accumulator starts from arg2->m_fAlpha (+0x88) and traversal begins at arg4; otherwise traversal starts at arg2 with factor 1.0f. The loop walks upward along m_pParent (+0x64), multiplying the accumulator by each visited node's m_fAlpha (+0x88) until reaching a node whose CExoArrayList<uint32_t> at +0x58 (element pointer at +0x58, signed element count at +0x5c, capacity at +0x60) contains the target identifier (arg3), or until the parent chain terminates at NULL. Struct offsets: AuroraRenderObject::m_fAlphaOverride (+0x148, float); AuroraSceneNode::m_aElements.element (+0x58, uint32_t*), m_aElements.num (+0x5c, int32_t), m_aElements.array_size (+0x60, int32_t), m_pParent (+0x64, AuroraSceneNode*), m_fAlpha (+0x88, float). ABI & codegen rationale: Plain 4-argument __cdecl free function returning float on x87 ST(0) with caller stack cleanup (ret). Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /G7), where Pentium 4 tuning emits add/sub reg, 1 in the inlined CExoArrayList::Contains loop and the compound while (pNode != 0 && !Contains(nTargetId)) condition reproduces both the inline null-exhaustion return of 1.0f and the post-loop null check. Edge cases: returns 1.0f when traversal starts at NULL or exhausts the parent chain without finding nTargetId; empty or negative-count arrays (num <= 0) skip the element scan and multiply the node's alpha; override values strictly below 1e-6f (including 0.0f or negative sentinels) fall through to hierarchy traversal.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t m_pad000[0x148];
    float m_fAlphaOverride;
};

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    int32_t Contains(T value) const {
        int32_t count = 0;
        for (int32_t i = 0; i < num; ++i) {
            if (element[i] == value) {
                count++;
            }
        }
        return count;
    }
};

struct AuroraSceneNode {
    uint8_t m_pad000[0x58];
    CExoArrayList<uint32_t> m_aElements;
    AuroraSceneNode* m_pParent;
    uint8_t m_pad068[0x20];
    float m_fAlpha;
};

float sub_00607ed0(
    AuroraRenderObject* pRenderObject,
    AuroraSceneNode* pStartNode,
    uint32_t nTargetId,
    AuroraSceneNode* pOverrideNode)
{
    if (pRenderObject->m_fAlphaOverride >= 1e-6f) {
        return pRenderObject->m_fAlphaOverride;
    }

    float fAlpha = 1.0f;
    AuroraSceneNode* pNode;
    if (pOverrideNode != 0) {
        fAlpha = pStartNode->m_fAlpha;
        pNode = pOverrideNode;
    } else {
        pNode = pStartNode;
    }

    while (pNode != 0 && !pNode->m_aElements.Contains(nTargetId)) {
        fAlpha *= pNode->m_fAlpha;
        pNode = pNode->m_pParent;
    }

    if (pNode == 0) {
        return 1.0f;
    }
    return fAlpha;
}

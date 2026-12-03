// Function: je_render_0060dd70
// Address:  0x0060dd70 (1117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:28:44.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060dd70
/*
 * Notes:
 * Recursive paired hierarchy traversal in Aurora_Renderer_D3D9.cpp that walks a source render-node tree (srcNode) in lockstep with a matching target hierarchy (dstNode), invoking dstNode->je_render_0060dce0(srcNode, arg3, arg4, arg5, arg6) whenever the node passes its visibility gate: ((srcNode->owner->GetAlpha() <= srcNode->tmpl->alphaThreshold || !srcNode->owner->HasFlag(0x400000)) && srcNode->suppressed == 0). Struct layouts: RenderNode has NodeTemplate* at +0x04, RenderNode** children at +0x2c, int32_t numChildren at +0x30, RenderOwner* at +0x38, and int32_t suppressed at +0x3c; NodeTemplate has int16_t nodeId at +0x04 and float alphaThreshold at +0x38; TargetNode has int16_t nodeId directly at +0x04, TargetNode** children at +0x2c, and int32_t numChildren at +0x30; RenderOwner vtable exposes bool HasFlag(uint32_t) at +0x60 (called with 0x400000) and float GetAlpha() at +0x270. ABI & codegen: sub_0060dd70 is __cdecl taking 6 32-bit stack arguments (cleaned via add esp, 0x18 on the recursive call at L317) with a 0x4c-byte frame holding 19 spilled loop/array variables across 4 depth-unrolled levels (3 recursive inline expansions before the true self-call). Child matching uses a cyclic cursor lastIdx initialized to dstNode->numChildren, scanning [lastIdx+1, dstCount) then wrapping to [0, lastIdx) for O(1) amortized matching when child order agrees; unmatched children leave lastIdx unchanged, and failing the visibility gate skips only the current node's je_render_0060dce0 call while still descending into child nodes. Modders adjusting node visibility flags (0x400000), per-node suppression (+0x3c), or alpha thresholds (+0x38) should note that hiding a parent node here does not cull its subtree.
 */

#include "je_common.h"

struct RenderOwner {
    virtual void v000() = 0;
    virtual void v001() = 0;
    virtual void v002() = 0;
    virtual void v003() = 0;
    virtual void v004() = 0;
    virtual void v005() = 0;
    virtual void v006() = 0;
    virtual void v007() = 0;
    virtual void v008() = 0;
    virtual void v009() = 0;
    virtual void v010() = 0;
    virtual void v011() = 0;
    virtual void v012() = 0;
    virtual void v013() = 0;
    virtual void v014() = 0;
    virtual void v015() = 0;
    virtual void v016() = 0;
    virtual void v017() = 0;
    virtual void v018() = 0;
    virtual void v019() = 0;
    virtual void v020() = 0;
    virtual void v021() = 0;
    virtual void v022() = 0;
    virtual void v023() = 0;
    virtual bool HasFlag(uint32_t flag) = 0;
    virtual void v025() = 0;
    virtual void v026() = 0;
    virtual void v027() = 0;
    virtual void v028() = 0;
    virtual void v029() = 0;
    virtual void v030() = 0;
    virtual void v031() = 0;
    virtual void v032() = 0;
    virtual void v033() = 0;
    virtual void v034() = 0;
    virtual void v035() = 0;
    virtual void v036() = 0;
    virtual void v037() = 0;
    virtual void v038() = 0;
    virtual void v039() = 0;
    virtual void v040() = 0;
    virtual void v041() = 0;
    virtual void v042() = 0;
    virtual void v043() = 0;
    virtual void v044() = 0;
    virtual void v045() = 0;
    virtual void v046() = 0;
    virtual void v047() = 0;
    virtual void v048() = 0;
    virtual void v049() = 0;
    virtual void v050() = 0;
    virtual void v051() = 0;
    virtual void v052() = 0;
    virtual void v053() = 0;
    virtual void v054() = 0;
    virtual void v055() = 0;
    virtual void v056() = 0;
    virtual void v057() = 0;
    virtual void v058() = 0;
    virtual void v059() = 0;
    virtual void v060() = 0;
    virtual void v061() = 0;
    virtual void v062() = 0;
    virtual void v063() = 0;
    virtual void v064() = 0;
    virtual void v065() = 0;
    virtual void v066() = 0;
    virtual void v067() = 0;
    virtual void v068() = 0;
    virtual void v069() = 0;
    virtual void v070() = 0;
    virtual void v071() = 0;
    virtual void v072() = 0;
    virtual void v073() = 0;
    virtual void v074() = 0;
    virtual void v075() = 0;
    virtual void v076() = 0;
    virtual void v077() = 0;
    virtual void v078() = 0;
    virtual void v079() = 0;
    virtual void v080() = 0;
    virtual void v081() = 0;
    virtual void v082() = 0;
    virtual void v083() = 0;
    virtual void v084() = 0;
    virtual void v085() = 0;
    virtual void v086() = 0;
    virtual void v087() = 0;
    virtual void v088() = 0;
    virtual void v089() = 0;
    virtual void v090() = 0;
    virtual void v091() = 0;
    virtual void v092() = 0;
    virtual void v093() = 0;
    virtual void v094() = 0;
    virtual void v095() = 0;
    virtual void v096() = 0;
    virtual void v097() = 0;
    virtual void v098() = 0;
    virtual void v099() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void v139() = 0;
    virtual void v140() = 0;
    virtual void v141() = 0;
    virtual void v142() = 0;
    virtual void v143() = 0;
    virtual void v144() = 0;
    virtual void v145() = 0;
    virtual void v146() = 0;
    virtual void v147() = 0;
    virtual void v148() = 0;
    virtual void v149() = 0;
    virtual void v150() = 0;
    virtual void v151() = 0;
    virtual void v152() = 0;
    virtual void v153() = 0;
    virtual void v154() = 0;
    virtual void v155() = 0;
    virtual float GetAlpha() = 0;
};

struct NodeTemplate {
    uint8_t pad_00[0x04];
    int16_t nodeId;
    uint8_t pad_06[0x32];
    float alphaThreshold;
};

struct RenderNode {
    uint8_t pad_00[0x04];
    NodeTemplate* tmpl;
    uint8_t pad_08[0x24];
    RenderNode** children;
    int32_t numChildren;
    uint8_t pad_34[0x04];
    RenderOwner* owner;
    int32_t suppressed;
};

struct TargetNode {
    uint8_t pad_00[0x04];
    int16_t nodeId;
    uint8_t pad_06[0x26];
    TargetNode** children;
    int32_t numChildren;
    void je_render_0060dce0(RenderNode* node, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);
};

void __cdecl sub_0060dd70(RenderNode* srcNode, TargetNode* dstNode, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6);

template<int Depth>
static __forceinline void TraverseDepth(RenderNode* srcNode, TargetNode* dstNode, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6) {
    if ((srcNode->owner->GetAlpha() <= srcNode->tmpl->alphaThreshold || !srcNode->owner->HasFlag(0x400000)) && srcNode->suppressed == 0) {
        dstNode->je_render_0060dce0(srcNode, arg3, arg4, arg5, arg6);
    }
    int32_t srcCount = srcNode->numChildren;
    int32_t dstCount = dstNode->numChildren;
    RenderNode** srcChildren = srcNode->children;
    TargetNode** dstChildren = dstNode->children;
    int32_t lastIdx = dstCount;
    for (int32_t i = 0; i < srcCount; ++i) {
        RenderNode* srcChild = srcChildren[i];
        int32_t targetId = srcChild->tmpl->nodeId;
        bool found = false;
        int32_t j;
        for (j = lastIdx + 1; j < dstCount; ++j) {
            if (dstChildren[j]->nodeId == targetId) {
                found = true;
                break;
            }
        }
        if (!found) {
            for (j = 0; j < lastIdx; ++j) {
                if (dstChildren[j]->nodeId == targetId) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            TraverseDepth<Depth - 1>(srcChild, dstChildren[j], arg3, arg4, arg5, arg6);
            lastIdx = j;
        }
    }
}

template<>
__forceinline void TraverseDepth<0>(RenderNode* srcNode, TargetNode* dstNode, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6) {
    if ((srcNode->owner->GetAlpha() <= srcNode->tmpl->alphaThreshold || !srcNode->owner->HasFlag(0x400000)) && srcNode->suppressed == 0) {
        dstNode->je_render_0060dce0(srcNode, arg3, arg4, arg5, arg6);
    }
    int32_t srcCount = srcNode->numChildren;
    int32_t dstCount = dstNode->numChildren;
    RenderNode** srcChildren = srcNode->children;
    TargetNode** dstChildren = dstNode->children;
    int32_t lastIdx = dstCount;
    for (int32_t i = 0; i < srcCount; ++i) {
        RenderNode* srcChild = srcChildren[i];
        int32_t targetId = srcChild->tmpl->nodeId;
        bool found = false;
        int32_t j;
        for (j = lastIdx + 1; j < dstCount; ++j) {
            if (dstChildren[j]->nodeId == targetId) {
                found = true;
                break;
            }
        }
        if (!found) {
            for (j = 0; j < lastIdx; ++j) {
                if (dstChildren[j]->nodeId == targetId) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            sub_0060dd70(srcChild, dstChildren[j], arg3, arg4, arg5, arg6);
            lastIdx = j;
        }
    }
}

void __cdecl sub_0060dd70(RenderNode* srcNode, TargetNode* dstNode, int32_t arg3, int32_t arg4, int32_t arg5, int32_t arg6) {
    if ((srcNode->owner->GetAlpha() <= srcNode->tmpl->alphaThreshold || !srcNode->owner->HasFlag(0x400000)) && srcNode->suppressed == 0) {
        dstNode->je_render_0060dce0(srcNode, arg3, arg4, arg5, arg6);
    }
    int32_t srcCount = srcNode->numChildren;
    int32_t dstCount = dstNode->numChildren;
    RenderNode** srcChildren = srcNode->children;
    TargetNode** dstChildren = dstNode->children;
    int32_t lastIdx = dstNode->numChildren;
    for (int32_t i = 0; i < srcCount; ++i) {
        RenderNode* srcChild = srcChildren[i];
        int32_t targetId = srcChild->tmpl->nodeId;
        bool found = false;
        int32_t j;
        for (j = lastIdx + 1; j < dstCount; ++j) {
            if (dstChildren[j]->nodeId == targetId) {
                found = true;
                break;
            }
        }
        if (!found) {
            for (j = 0; j < lastIdx; ++j) {
                if (dstChildren[j]->nodeId == targetId) {
                    found = true;
                    break;
                }
            }
        }
        if (found) {
            TraverseDepth<2>(srcChild, dstChildren[j], arg3, arg4, arg5, arg6);
            lastIdx = j;
        }
    }
}

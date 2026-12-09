// Function: je_render_005a96d0
// Address:  0x005a96d0 (995 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:27:20.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a96d0
/*
 * Notes:
 * UpdateNodeRenderFlag recursively traverses an Aurora scene-graph CAuroraNode hierarchy bottom-up to compute and cache each node's m_bHasRenderable flag, indicating whether the node or any descendant contains active renderable geometry or effects.
 * 
 * Parameters & Struct Offsets:
 * - pNode (CAuroraNode*, __cdecl stack argument): root of the subtree to update.
 * - CAuroraNode: vtable at +0x00 with virtual predicates at +0x54 (HasRenderableGeometry) and +0x5c (HasRenderableEffect), boolean flag m_bHasRenderable at +0x28, child pointer array m_ppChildren at +0x2c, and signed child count m_nChildCount at +0x30.
 * 
 * Algorithm & Side Effects:
 * - Resets pNode->m_bHasRenderable = false before visiting children.
 * - Loops i from 0 to m_nChildCount - 1, recursively calling UpdateNodeRenderFlag(m_ppChildren[i]); if any child returns true, sets pNode->m_bHasRenderable = true without short-circuiting so every descendant's cached flag is updated.
 * - Evaluates both virtual predicates HasRenderableGeometry() (+0x54) and HasRenderableEffect() (+0x5c) unconditionally, setting m_bHasRenderable = true if either returns nonzero.
 * - Returns pNode->m_bHasRenderable in AL.
 * 
 * Codegen Notes:
 * - Compiled with #pragma inline_recursion(on) under /Ob2, causing MSVC 7.1 to unroll 8 levels of self-recursion directly inside the function body (using the 0x34-byte stack frame for levels 1..6 loop indices and node pointers, ebp/ebx for level 7, and esi/edi for level 8 before emitting the sole recursive call).
 */

#include "je_common.h"

#pragma inline_recursion(on)

class CAuroraNode {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual int HasRenderableGeometry() { return 0; }
    virtual void VFunc58() {}
    virtual int HasRenderableEffect() { return 0; }

    uint8_t m_pad04[0x24];
    bool m_bHasRenderable;
    uint8_t m_pad29[0x3];
    CAuroraNode** m_ppChildren;
    int m_nChildCount;
};

bool __cdecl UpdateNodeRenderFlag(CAuroraNode* pNode) {
    pNode->m_bHasRenderable = false;

    for (int i = 0; i < pNode->m_nChildCount; ++i) {
        if (UpdateNodeRenderFlag(pNode->m_ppChildren[i])) {
            pNode->m_bHasRenderable = true;
        }
    }

    if (pNode->HasRenderableGeometry()) {
        pNode->m_bHasRenderable = true;
    }

    if (pNode->HasRenderableEffect()) {
        pNode->m_bHasRenderable = true;
    }

    return pNode->m_bHasRenderable;
}

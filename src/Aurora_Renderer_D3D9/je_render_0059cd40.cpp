// Function: je_render_0059cd40
// Address:  0x0059cd40 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:30:25.956Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cd40
/*
 * Notes:
 * CRenderBspNode::ScalarDeletingDestructor (Aurora_Renderer_D3D9.cpp) is the MSVC-synthesized scalar deleting destructor for a non-virtual binary spatial/render tree node in Jade Empire's D3D9 Aurora renderer. It recursively destroys both child subtrees and optionally frees the node's own heap storage before returning `this`.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CRenderBspNode instance being destroyed.
 * - `nFlags` (stack +0x4, uint32_t): MSVC deleting-destructor bitmask; bit 0 (`0x1`) requests heap deallocation via global `operator delete(this)`.
 * - `m_pLeftChild` (+0x18, CRenderBspNode*): pointer to the left/front child node (nullable).
 * - `m_pRightChild` (+0x1c, CRenderBspNode*): pointer to the right/back child node (nullable).
 * 
 * Algorithm & Edge Cases:
 * - If `m_pLeftChild` is non-null, recursively invokes its scalar deleting destructor with `nFlags = 1` (destroy and free).
 * - If `m_pRightChild` is non-null, recursively invokes its scalar deleting destructor with `nFlags = 1`.
 * - Tests bit 0 of `nFlags`; if set, frees `this` via global `operator delete`.
 * - Returns `this` in EAX per the MSVC deleting destructor ABI.
 * - Note: deep unbalanced trees recurse linearly on the call stack (post-order traversal).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) preserves `this` in `esi`, checks each child pointer in `ecx` with `test ecx, ecx; je` before `push 1; call`, tests `BYTE PTR [esp+0x8], 0x1` directly on the incoming stack slot, calls `operator delete` with `add esp, 4`, and returns `esi` via `mov eax, esi; pop esi; ret 0x4`.
 */

#include "je_common.h"

class CRenderBspNode {
public:
    unsigned char m_pad000[0x18];
    CRenderBspNode* m_pLeftChild;
    CRenderBspNode* m_pRightChild;

    CRenderBspNode* ScalarDeletingDestructor(uint32_t nFlags);
};

CRenderBspNode* CRenderBspNode::ScalarDeletingDestructor(uint32_t nFlags) {
    if (m_pLeftChild) {
        m_pLeftChild->ScalarDeletingDestructor(1);
    }
    if (m_pRightChild) {
        m_pRightChild->ScalarDeletingDestructor(1);
    }
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}

// Function: je_render_005e0110
// Address:  0x005e0110 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:40:59.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0110
/*
 * Notes:
 * CAuroraRenderContext::GetActiveNodeParam queries a floating-point parameter from the context's active scene node when the node is present and passes its virtual validity check (Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CAuroraRenderContext*` holding a `CAuroraSceneNode* m_pActiveNode` pointer at offset `+0x210`.
 * - `CAuroraSceneNode`: Polymorphic render/scene node with a virtual predicate at vtable slot 7 (byte offset `+0x1C`, `IsValid()`) and a 32-bit IEEE-754 `float m_fParam` field at offset `+0x44`.
 * - Return value (`ST(0)`): 32-bit `float` loaded onto the x87 FPU stack.
 * 
 * Behavior & Invariants:
 * - Checks `m_pActiveNode != NULL`.
 * - If non-null, calls `m_pActiveNode->IsValid()` via vtable slot 7 (`[eax+0x1C]`).
 * - If `IsValid()` returns non-zero, reloads `m_pActiveNode` from `[esi+0x210]` and returns `m_pActiveNode->m_fParam` (`fld DWORD PTR [ecx+0x44]`).
 * - If `m_pActiveNode` is null or `IsValid()` returns `0`, returns `0.0f`.
 * 
 * Codegen Notes:
 * - Writing `if (m_pActiveNode != 0 && m_pActiveNode->IsValid()) return m_pActiveNode->m_fParam; return 0.0f;` reproduces `cmp DWORD PTR [esi+0x210], 0`, the post-call reload of `m_pActiveNode`, and `fld DWORD PTR ds:<0.0f>` across all 16 instructions.
 */

#include "je_common.h"

class CAuroraSceneNode {
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual void VSlot05() {}
    virtual void VSlot06() {}
    virtual int IsValid() { return 0; }

    unsigned char m_pad04[0x40];
    float m_fParam;
};

class CAuroraRenderContext {
public:
    unsigned char m_pad00[0x210];
    CAuroraSceneNode* m_pActiveNode;

    float GetActiveNodeParam();
};

float CAuroraRenderContext::GetActiveNodeParam() {
    if (m_pActiveNode != 0 && m_pActiveNode->IsValid()) {
        return m_pActiveNode->m_fParam;
    }
    return 0.0f;
}

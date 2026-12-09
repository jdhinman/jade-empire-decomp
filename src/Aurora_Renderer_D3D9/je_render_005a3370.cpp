// Function: je_render_005a3370
// Address:  0x005a3370 (769 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:39:33.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3370
/*
 * Notes:
 * Subsystem & Role:
 * CSceneGraph::FindFirstAttachedObject (VA 0x005a3370, 769 bytes, __thiscall, 1 stack arg `CRenderNode* pNode`, ret 0x4) recursively traverses an Aurora D3D9 render-node subtree in depth-first order and returns the first non-null attached object returned by `CRenderNode::GetAttachedObject()` (vtable +0x74).
 * 
 * Parameters & Key Struct Layouts:
 * - `this` (ECX, spilled to [esp+0x38] on entry and reloaded at L193 for the deepest recursive call): `CSceneGraph` instance.
 * - `CRenderNode* pNode` ([esp+0x40] after sub esp,0x38 + push esi): subtree root to search.
 * - `CRenderNode` (polymorphic):
 *   - vtable +0x74: `void* GetAttachedObject()`, queried to test presence and then invoked a second time to return the pointer.
 *   - +0x2c (`CRenderNode**`): `m_pChildren`, contiguous array of child node pointers.
 *   - +0x30 (`int`): `m_nChildCount`, child count.
 * 
 * Algorithm & Side Effects:
 * 1. Returns null immediately if `pNode == 0`.
 * 2. Calls `pNode->GetAttachedObject()`; if non-null, calls `pNode->GetAttachedObject()` again and returns the result.
 * 3. Iterates `i = 0 .. pNode->m_nChildCount - 1`, recursively invoking `FindFirstAttachedObject(pNode->m_pChildren[i])` and returning the first non-null pointer discovered.
 * 4. Returns null if the entire subtree has no node with a non-null attached object.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2) using `#pragma inline_recursion(on)` and `#pragma inline_depth(8)`.
 * - MSVC unrolls 7 inline recursive levels inside the 0x38-byte stack frame (spilling `this`, per-level node pointers, and per-level loop indices) before emitting a direct recursive `call 0x005a3370` at L195.
 * - Null entries in `m_pChildren` are safely skipped at every inlined recursion level.
 */

#include "je_common.h"

struct CRenderNode {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70();
    virtual void* GetAttachedObject(); // +0x74

    unsigned char m_pad04[0x28];
    CRenderNode** m_pChildren; // +0x2c
    int m_nChildCount;         // +0x30
};

struct CSceneGraph {
    void* FindFirstAttachedObject(CRenderNode* pNode);
};

#pragma inline_recursion(on)
#pragma inline_depth(8)

void* CSceneGraph::FindFirstAttachedObject(CRenderNode* pNode) {
    if (pNode == 0) {
        return 0;
    }
    if (pNode->GetAttachedObject() != 0) {
        return pNode->GetAttachedObject();
    }
    for (int i = 0; i < pNode->m_nChildCount; i++) {
        void* pFound = FindFirstAttachedObject(pNode->m_pChildren[i]);
        if (pFound != 0) {
            return pFound;
        }
    }
    return 0;
}

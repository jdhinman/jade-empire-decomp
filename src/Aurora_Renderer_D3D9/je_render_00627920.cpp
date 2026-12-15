// Function: je_render_00627920
// Address:  0x00627920 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:16:51.860Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627920
/*
 * Notes:
 * CAurModelTraverser::VisitDummyNode (VA 0x00627920, 67 B, Aurora_Renderer_D3D9.cpp) traverses the child array of an Aurora model header/dummy node (node type flag `0x1`) during recursive scene-graph dispatch, forwarding each child node to the type-dispatching visitor `VisitNode` (VA `0x628370`).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 12 bytes via `ret 0xc`): `CAurModelTraverser*` visitor instance.
 * - `pNode` (`[esp+0xc]` after `push ebx; push edi`): `CAurModelNode*` whose child list is being traversed.
 *   - `pNode+0x00` (`m_nNodeType`): Aurora node type bitmask (`0x1` = base/dummy node, `0x221` = trimesh variant, `0x9` = light/emitter).
 *   - `pNode+0x2c` (`m_pChildren`): `CAurModelNode**` dynamic array buffer of child node pointers.
 *   - `pNode+0x30` (`m_nChildCount`): signed 32-bit count of child nodes.
 * - `pRenderContext` (`[esp+0x18]` in loop): pass-through context pointer forwarded to `VisitNode`.
 * - `pTransformData` (`[esp+0x1c]` in loop): pass-through transform/state pointer forwarded to `VisitNode`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `pNode->m_nChildCount != 0`; if zero, returns immediately without touching `esi` or `ebp`.
 * 2. Loops `i` from `0` while `i < pNode->m_nChildCount`, calling `this->VisitNode(pNode->m_pChildren[i], pRenderContext, pTransformData)`.
 * 3. Mutually recursive with `VisitNode` (`0x628370`, which tail-jumps here for type `0x1`) and also called from `0x628750`.
 * 
 * Codegen Notes:
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: emits an explicit `test eax, eax; je` guard followed by `test eax, eax; jle` for the `for` loop, lazily pushes `esi` and `ebp` (hoisting `pTransformData` into `ebp`), aligns the loop header with `lea ecx, [ecx+0]`, and uses `add esi, 1` with reloaded `m_pChildren` and `m_nChildCount` each iteration.
 */

#include "je_common.h"

struct CAurModelNode {
    uint32_t m_nNodeType;
    unsigned char m_pad04[0x28];
    CAurModelNode** m_pChildren; // 0x2c
    int m_nChildCount;           // 0x30
};

class CAurModelTraverser {
public:
    void VisitNode(CAurModelNode* pNode, void* pRenderContext, void* pTransformData);
    void VisitDummyNode(CAurModelNode* pNode, void* pRenderContext, void* pTransformData);
};

void CAurModelTraverser::VisitDummyNode(CAurModelNode* pNode, void* pRenderContext, void* pTransformData) {
    if (pNode->m_nChildCount != 0) {
        for (int i = 0; i < pNode->m_nChildCount; i++) {
            VisitNode(pNode->m_pChildren[i], pRenderContext, pTransformData);
        }
    }
}

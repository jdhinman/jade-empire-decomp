// Function: je_render_005a2e70
// Address:  0x005a2e70 (771 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:38:23.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2e70
/*
 * Notes:
 * Subsystem & Role:
 * FindRenderNodeByName (VA 0x005a2e70, 771 bytes, __cdecl, 2 stack args `CRenderNode* pNode, const char* szName`) performs a depth-first recursive search over the Aurora D3D9 scene-graph hierarchy to locate the first render node whose name matches `szName`.
 * 
 * Parameters & Key Struct Layouts:
 * - Parameters:
 *   - `CRenderNode* pNode` ([esp+0x34] after sub esp,0x2c + push esi): root node of the subtree to search.
 *   - `const char* szName` ([esp+0x3c] after push ebx): target node name to match.
 * - CRenderNode (polymorphic):
 *   - vtable +0x04: `const char* GetName()`, returns the node's C-string name.
 *   - +0x2c (`CRenderNode**`): `m_pChildren`, contiguous array of child node pointers.
 *   - +0x30 (`int`): `m_nChildCount`, number of child pointers in `m_pChildren`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns null immediately if `pNode == 0` or `szName == 0`.
 * 2. Calls `pNode->GetName()` (vtable +0x04) and compares it against `szName` via CRT `_stricmp` (0x006b56cc, __cdecl); returns `pNode` if the comparison yields 0.
 * 3. Iterates `i = 0 .. pNode->m_nChildCount - 1`, recursively calling `FindRenderNodeByName(pNode->m_pChildren[i], szName)` and returning the first non-null result found.
 * 4. Returns null if no node in the subtree matches. Read-only traversal with no state mutation.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2) with `#pragma inline_recursion(on)` and `#pragma inline_depth(8)` (MSVC's default recursion inline depth of 8 when `inline_recursion` is enabled).
 * - MSVC unrolls 7 inline recursive levels inside the function body, spilling intermediate node pointers and loop counters into a 0x2c-byte stack frame, before emitting a direct recursive `call 0x005a2e70` at the deepest level (L205).
 * - Null child pointers inside `m_pChildren` are safely skipped via the inlined `if (pNode == 0) return 0;` guard at every unrolled level.
 */

#include "je_common.h"

extern "C" int _stricmp(const char* s1, const char* s2);

struct CRenderNode {
    virtual void V00();
    virtual const char* GetName(); // +0x04

    unsigned char m_pad04[0x28];
    CRenderNode** m_pChildren; // +0x2c
    int m_nChildCount;         // +0x30
};

#pragma inline_recursion(on)
#pragma inline_depth(8)

CRenderNode* FindRenderNodeByName(CRenderNode* pNode, const char* szName) {
    if (pNode == 0) {
        return 0;
    }
    if (szName == 0) {
        return 0;
    }
    if (_stricmp(pNode->GetName(), szName) == 0) {
        return pNode;
    }
    for (int i = 0; i < pNode->m_nChildCount; i++) {
        CRenderNode* pFound = FindRenderNodeByName(pNode->m_pChildren[i], szName);
        if (pFound != 0) {
            return pFound;
        }
    }
    return 0;
}

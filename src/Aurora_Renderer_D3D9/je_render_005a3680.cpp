// Function: je_render_005a3680
// Address:  0x005a3680 (773 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:40:22.524Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3680
/*
 * Notes:
 * Subsystem & Role:
 * SetSubtreeMeshFlag (VA 0x005a3680, 773 bytes, __cdecl, 2 stack args `CRenderNode* pNode, uint8_t bFlag`) recursively walks an Aurora D3D9 scene-graph subtree and sets a byte render flag at offset +0x68 on every node's attached render mesh.
 * 
 * Parameters & Key Struct Layouts:
 * - `CRenderNode* pNode` ([esp+0x50] after sub esp,0x48 + push esi): non-null root node of the subtree.
 * - `uint8_t bFlag` ([esp+0x58] after push edi; [esp+0x60] after push ebx + push ebp): boolean/byte flag written to `pMesh->m_bFlag68`.
 * - `CRenderNode` (polymorphic):
 *   - vtable +0x54: `CRenderMesh* GetMesh()`, returns the node's mesh sub-object or null.
 *   - +0x2c (`CSimpleArray<CRenderNode*>`, 8 bytes: `CRenderNode** m_pData` at +0x2c, `int m_nCount` at +0x30): child node array with inline `operator[](int)`.
 * - `CRenderMesh`: +0x68 (`uint8_t`) `m_bFlag68`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `pNode->GetMesh()`; if non-null, writes `bFlag` to `pMesh->m_bFlag68`.
 * 2. Loops `i = 0 .. pNode->m_aChildren.m_nCount - 1`, recursively calling `SetSubtreeMeshFlag(pNode->m_aChildren[i], bFlag)` on each child.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2) with `#pragma inline_recursion(on)` and `#pragma inline_depth(10)`.
 * - MSVC unrolls 10 recursive levels inline inside the 0x48-byte stack frame. Because `CSimpleArray::operator[]` is itself an inline member function, it inlines at recursion levels 0..9 (depth <= 10) and falls back to an out-of-line call (0x004b9510) alongside the recursive self-call (0x005a3680) at the deepest level (L170-L175).
 * - Assumes `pNode` and all entries in `m_aChildren` are non-null (no null guard before the vtable dereference).
 */

#include "je_common.h"

struct CRenderMesh {
    unsigned char m_pad00[0x68];
    uint8_t m_bFlag68; // +0x68
};

template <typename T>
struct CSimpleArray {
    T* m_pData;
    int m_nCount;

    T& operator[](int nIndex) {
        return m_pData[nIndex];
    }
};

struct CRenderNode {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50();
    virtual CRenderMesh* GetMesh(); // +0x54

    unsigned char m_pad04[0x28];
    CSimpleArray<CRenderNode*> m_aChildren; // +0x2c
};

#pragma inline_recursion(on)
#pragma inline_depth(10)

void SetSubtreeMeshFlag(CRenderNode* pNode, uint8_t bFlag) {
    CRenderMesh* pMesh = pNode->GetMesh();
    if (pMesh != 0) {
        pMesh->m_bFlag68 = bFlag;
    }
    for (int i = 0; i < pNode->m_aChildren.m_nCount; i++) {
        SetSubtreeMeshFlag(pNode->m_aChildren[i], bFlag);
    }
}

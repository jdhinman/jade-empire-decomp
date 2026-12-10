// Function: je_render_005b56c0
// Address:  0x005b56c0 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:38:11.647Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b56c0
/*
 * Notes:
 * CloneModelNodeTree (Aurora_Renderer_D3D9.cpp, 0x005B56C0) performs a recursive deep copy of a CModelNode scene-graph subtree, duplicating each node via CloneShallow, resizing its child pointer array, recursively cloning every child, and wiring each cloned child's m_pParent back-pointer.
 * 
 * Parameters (__cdecl):
 * - pSource (esp+0x4): root CModelNode* to clone; returns NULL immediately when pSource is NULL.
 * 
 * Key struct offsets:
 * - CModelNode::m_children (+0x2C): CModelNodeArray with m_pData at +0x2C and m_nCount at +0x30.
 * - CModelNode::m_pParent (+0x34): pointer to the owning parent CModelNode.
 * 
 * Algorithm and side effects:
 * 1. Returns NULL if pSource == NULL.
 * 2. Allocates a shallow copy pClone = pSource->CloneShallow() (0x005B5270) and resizes pClone->m_children via Resize(pSource->m_children.m_nCount) (0x005A1C70).
 * 3. Iterates i = 0..m_nCount - 1, recursively cloning each child via CloneModelNodeTree(pSource->m_children[i]), storing it into pClone->m_children[i], and assigning pClone->m_children[i]->m_pParent = pClone.
 * 4. Returns pClone.
 * 
 * Codegen notes:
 * Compiled under `#pragma inline_recursion(on)` with CModelNodeArray::operator[] returning `CModelNode*&`. MSVC 7.1 (/O2) automatically self-inlines CloneModelNodeTree two levels deep before emitting the recursive call to 0x005B56C0, evaluating LHS `operator[]` ahead of the recursive call and producing the exact 0x18 stack frame and 116/116 instruction match.
 */

#pragma inline_recursion(on)

class CModelNode;

struct CModelNodeArray {
    CModelNode** m_pData; // +0x00
    int m_nCount;         // +0x04

    void Resize(int nCount);
    CModelNode*& operator[](int nIndex) { return m_pData[nIndex]; }
};

class CModelNode {
public:
    uint32_t m_pad00[0x2C / 4];
    CModelNodeArray m_children; // 0x2C (m_pData at +0x2C, m_nCount at +0x30)
    CModelNode* m_pParent;      // 0x34

    CModelNode* CloneShallow();
};

CModelNode* __cdecl CloneModelNodeTree(CModelNode* pSource)
{
    if (!pSource) {
        return 0;
    }

    CModelNode* pClone = pSource->CloneShallow();
    pClone->m_children.Resize(pSource->m_children.m_nCount);
    for (int i = 0; i < pSource->m_children.m_nCount; ++i) {
        pClone->m_children[i] = CloneModelNodeTree(pSource->m_children[i]);
        pClone->m_children[i]->m_pParent = pClone;
    }
    return pClone;
}

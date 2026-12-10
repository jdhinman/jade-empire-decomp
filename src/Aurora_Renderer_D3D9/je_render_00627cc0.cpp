// Function: je_render_00627cc0
// Address:  0x00627cc0 (388 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:34.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627cc0
/*
 * Notes:
 * RebuildNodeGeometryRecursive performs a post-order traversal over an Aurora scene-node hierarchy, invoking ProcessNodeMeshData on every node whose mesh data contains at least one submesh and vertex. Parameters: CAurSceneNode* pNode and int nBaseOffset (__cdecl). For each child in pNode->m_pChildren (+0x2c, count at +0x30), it recurses on pNode->m_pChildren[i] with the same nBaseOffset, then queries pNode->GetNodeData() (0x59d160). If the returned CAurNodeData* is non-null, m_nSubMeshCount (+0xec, signed 16-bit) > 0, and m_nVertexCount (+0xb4) > 0, it calls ProcessNodeMeshData(pData->m_nDataOffset (+0xf0) + nBaseOffset, pData) (0x618d60). Compiler note: compiled under MSVC 7.1 /O2 with #pragma inline_recursion(on) and #pragma inline_depth(3), unrolling three nested child-loop levels before emitting the recursive self-call at depth 4.
 */

#pragma inline_recursion(on)
#pragma inline_depth(3)

struct CAurNodeData {
    unsigned int m_pad00[45];
    int m_nVertexCount;
    unsigned int m_padB8[13];
    short m_nSubMeshCount;
    unsigned short m_padEE;
    int m_nDataOffset;
};

struct CAurSceneNode {
    unsigned int m_pad00[11];
    CAurSceneNode** m_pChildren;
    int m_nChildCount;

    CAurNodeData* GetNodeData();
};

void __cdecl ProcessNodeMeshData(int nAbsoluteOffset, CAurNodeData* pData);

void __cdecl RebuildNodeGeometryRecursive(CAurSceneNode* pNode, int nBaseOffset) {
    for (int i = 0; i < pNode->m_nChildCount; ++i) {
        RebuildNodeGeometryRecursive(pNode->m_pChildren[i], nBaseOffset);
    }
    CAurNodeData* pData = pNode->GetNodeData();
    if (pData != 0 && pData->m_nSubMeshCount > 0 && pData->m_nVertexCount > 0) {
        ProcessNodeMeshData(pData->m_nDataOffset + nBaseOffset, pData);
    }
}

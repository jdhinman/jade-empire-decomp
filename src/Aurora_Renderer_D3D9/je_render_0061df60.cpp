// Function: je_render_0061df60
// Address:  0x0061df60 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:04:41.988Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061df60
/*
 * Notes:
 * CMeshGeometry::RemapTriangleIndices rewrites all three vertex indices of every triangle in the geometry's CMeshData sub-object (pointer at this+0xa8) through a vertex-remapping lookup table SIndexRemapTable. It reads nCount = m_pMeshData->m_nFaceCount (+0x58) and, if positive, iterates over each 32-byte SFaceEntry in m_pMeshData->m_pFaces (+0x54), updating m_pVertIndices[0], [1], and [2] (pointer at face +0x00) to pRemap->m_pMap[oldIndex]. Because each indirect store through m_pVertIndices could theoretically alias m_pMeshData or pRemap->m_pMap, MSVC 7.1 reloads the pointers between components while strength-reducing the face array stride (+0x20 per iteration in edi) and counting down nCount in ebx.
 */

struct SIndexRemapTable {
    int* m_pMap;
};

struct SFaceEntry {
    int* m_pVertIndices;
    unsigned int m_pad04[7];
};

struct CMeshData {
    unsigned int m_pad00[21];
    SFaceEntry* m_pFaces;
    int m_nFaceCount;
};

struct CMeshGeometry {
    unsigned int m_pad00[42];
    CMeshData* m_pMeshData;

    void RemapTriangleIndices(const SIndexRemapTable* pRemap);
};

void CMeshGeometry::RemapTriangleIndices(const SIndexRemapTable* pRemap) {
    int nCount = m_pMeshData->m_nFaceCount;
    for (int i = 0; i < nCount; ++i) {
        SFaceEntry* pFace = &m_pMeshData->m_pFaces[i];
        pFace->m_pVertIndices[0] = pRemap->m_pMap[pFace->m_pVertIndices[0]];
        pFace->m_pVertIndices[1] = pRemap->m_pMap[pFace->m_pVertIndices[1]];
        pFace->m_pVertIndices[2] = pRemap->m_pMap[pFace->m_pVertIndices[2]];
    }
}

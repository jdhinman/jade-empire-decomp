// Function: je_res_0064e9f0
// Address:  0x0064e9f0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:35:29.337Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064e9f0
/*
 * Notes:
 * CMeshAdjacencyBuilder::CMeshAdjacencyBuilder constructs and populates the triangle-edge adjacency table for a mesh with nFaceCount triangular faces backed by pFaceData. The object stores m_nFaceCount (+0x00), m_pFaceData (+0x04), m_pAdjacency (+0x08, array of 0x18-byte STriangleAdjacency entries), and m_pVisitedFlags (+0x0c, per-face bitmask array).
 * 
 * During construction, it allocates nFaceCount integer flags and nFaceCount 24-byte adjacency records via operator new[]. For every face in [0, nFaceCount), it initializes the three edge-neighbor indices (m_nEdge0, m_nEdge1, m_nEdge2 at offsets +0x00, +0x04, and +0x08 of each entry) to -1. It then zeros m_pVisitedFlags using memset(m_pVisitedFlags, 0, m_nFaceCount * sizeof(int)) and iterates over all faces i and all three edges j in [0, 2]; whenever bit (1 << j) in m_pVisitedFlags[i] is not yet set, it invokes BuildEdgeAdjacency(i, j) to resolve and record matching neighbor edges across faces. After the adjacency pass completes, m_pVisitedFlags is cleared back to zero with a second memset. Using nFaceCount for the loop bounds and m_nFaceCount for the memset byte counts reproduces MSVC 7.1's exact ebp vs [esi] operand selection and rep stosd/stosb lowering.
 */

#include <string.h>

struct STriangleAdjacency {
    int m_nEdge0;
    int m_nEdge1;
    int m_nEdge2;
    int m_nExtra0;
    int m_nExtra1;
    int m_nExtra2;
};

class CMeshAdjacencyBuilder {
public:
    int m_nFaceCount;
    void* m_pFaceData;
    STriangleAdjacency* m_pAdjacency;
    int* m_pVisitedFlags;

    CMeshAdjacencyBuilder(int nFaceCount, void* pFaceData);
    void BuildEdgeAdjacency(int nFaceIndex, int nEdgeIndex);
};

CMeshAdjacencyBuilder::CMeshAdjacencyBuilder(int nFaceCount, void* pFaceData) {
    m_nFaceCount = nFaceCount;
    m_pFaceData = pFaceData;
    m_pVisitedFlags = new int[nFaceCount];
    m_pAdjacency = new STriangleAdjacency[nFaceCount];

    for (int i = 0; i < nFaceCount; ++i) {
        m_pAdjacency[i].m_nEdge0 = -1;
        m_pAdjacency[i].m_nEdge1 = -1;
        m_pAdjacency[i].m_nEdge2 = -1;
    }

    memset(m_pVisitedFlags, 0, m_nFaceCount * sizeof(int));

    for (int i = 0; i < nFaceCount; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (!(m_pVisitedFlags[i] & (1 << j))) {
                BuildEdgeAdjacency(i, j);
            }
        }
    }

    memset(m_pVisitedFlags, 0, m_nFaceCount * sizeof(int));
}

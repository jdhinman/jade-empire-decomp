// Function: je_render_00605d20
// Address:  0x00605d20 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:31:36.104Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00605d20
/*
 * Notes:
 * CAurDeformMesh::RecomputeNormals recalculates per-face normals and smooth per-vertex normals for a dynamic/deformed Aurora mesh after vertex positions have changed.
 * 
 * Signature & Parameters:
 * - this (ECX): CAurDeformMesh* holding CAurMeshHeader* m_pHeader (+0x04), CVector* m_pVertices (+0x80), and CVector* m_pNormals (+0x84).
 * - CAurMeshHeader contains SAurFace* m_pFaces (+0x3c, stride 0x1c bytes with CVector m_vNormal at +0x00 and signed 16-bit vertex indices m_nVert0/1/2 at +0x14/+0x16/+0x18), int m_nFaceCount (+0x40), short m_nVertexCount (+0xec), and SIntArray* m_pVertexFaceLists (+0x160, stride 0x0c bytes storing adjacent face indices per vertex).
 * 
 * Algorithm & Side Effects:
 * 1. Face pass: iterates i = 0 .. m_nFaceCount - 1, resolves pointers to vertices v1, v2, v0 from m_pVertices, and updates pFace->m_vNormal via ComputeFaceNormal(*pV1, *pV2, *pV0).
 * 2. Vertex pass: iterates v = 0 .. m_nVertexCount - 1, zeroes a local accumulator CVector vSum, sums m_vNormal for every adjacent face index in m_pVertexFaceLists[v], normalizes vSum via AurNormalizeVector(vSum), and writes the result to m_pNormals[v].
 * 
 * Codegen Details:
 * Evaluating local pointers pV1, pV2, pV0 in (v1, v2, v0) order before calling ComputeFaceNormal forces pV2 to spill to [esp+0x14], expanding the stack frame to the exact 0x20 bytes under /G7 and aligning every stack slot and register (ecx/edx) across both loops.
 */

struct CVector {
    float x, y, z;
};

extern "C" CVector AurNormalizeVector(const CVector& v);

struct SAurFace {
    CVector m_vNormal;
    int m_nPad0c[2];
    short m_nVert0;
    short m_nVert1;
    short m_nVert2;
    short m_nPad1a;
};

struct SIntArray {
    int* m_pData;
    int m_nCount;
    int m_nAllocated;
};

struct CAurMeshHeader {
    int m_nPad0[15];
    SAurFace* m_pFaces;
    int m_nFaceCount;
    int m_nPad44[42];
    short m_nVertexCount;
    short m_nPadEE;
    int m_nPadF0[28];
    SIntArray* m_pVertexFaceLists;
};

class CAurDeformMesh {
public:
    int m_nPad0;
    CAurMeshHeader* m_pHeader;
    int m_nPad8[30];
    CVector* m_pVertices;
    CVector* m_pNormals;

    CVector ComputeFaceNormal(const CVector& v1, const CVector& v2, const CVector& v0);
    void RecomputeNormals();
};

void CAurDeformMesh::RecomputeNormals() {
    CAurMeshHeader* pHeader = m_pHeader;

    for (int i = 0; i < pHeader->m_nFaceCount; i++) {
        SAurFace* pFace = &pHeader->m_pFaces[i];
        CVector* pV1 = &m_pVertices[pFace->m_nVert1];
        CVector* pV2 = &m_pVertices[pFace->m_nVert2];
        CVector* pV0 = &m_pVertices[pFace->m_nVert0];
        pFace->m_vNormal = ComputeFaceNormal(*pV1, *pV2, *pV0);
    }

    for (int v = 0; v < pHeader->m_nVertexCount; v++) {
        CVector vSum;
        vSum.x = 0.0f;
        vSum.y = 0.0f;
        vSum.z = 0.0f;

        for (int j = 0; j < pHeader->m_pVertexFaceLists[v].m_nCount; j++) {
            SAurFace* pFace = &pHeader->m_pFaces[pHeader->m_pVertexFaceLists[v].m_pData[j]];
            vSum.x += pFace->m_vNormal.x;
            vSum.y += pFace->m_vNormal.y;
            vSum.z += pFace->m_vNormal.z;
        }

        vSum = AurNormalizeVector(vSum);
        m_pNormals[v] = vSum;
    }
}

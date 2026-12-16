// Function: je_render_0061ff40
// Address:  0x0061ff40 (973 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:03.084Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ff40
/*
 * Notes:
 * BioWare Aurora Engine D3D9 mesh geometry compiler CAuroraMeshGeometry::BuildUniqueVerticesAndFaces (VA 0x0061ff40, 973 bytes, 284 instructions, Aurora_Renderer_D3D9). Converts raw unindexed/split-attribute mesh faces into deduplicated vertex buffers and indexed triangle faces, then optionally strips degenerate triangles sharing any two vertex indices.
 * 
 * Calling Convention & Stack Frame:
 * - __thiscall on CAuroraMeshGeometry* (this in ECX, 0 stack args, plain ret). Uses a 0x30-byte local stack frame with C++ SEH unwind handler (fs:0x0) guarding the `new CUniqueVertex(...)` allocation. Callee-saved EBX, EBP, ESI, EDI hold `&m_arrFaces` (EBX in prologue/epilogue, reused for `nPosIdx*12`/`pColor`/`pVert` inside `for(j)`), `j*4` (EBP inside `for(j)` and backward face index in the degenerate-face purge), `this` (ESI), and face/array pointers (EDI).
 * 
 * Struct Layouts & Callees:
 * - CAuroraMeshGeometry: `CAuroraArrayList<SMeshFace> m_arrFaces` (+0x3C), `CMeshVertexData* m_pMeshData` (+0xA8), `unsigned short m_nUniqueVertCount` (+0xEC), `KeepDegenerateFaces()` (0x0059d010).
 * - CMeshVertexData: `m_arrPositions` (+0x00), `m_arrUVs[4]` (+0x0C), `m_arrNormals` (+0x3C), `m_arrColors` (+0x48), `m_arrRawFaces` (+0x54), `m_arrTangents` (+0x84), `m_arrUniqueVerts` (+0x90), `HasUVChannel(int)` (0x0059de40).
 * - `SMeshFace` (28 bytes / 0x1C): `m_nSurfaceId` (+0x10), `unsigned short m_nVertIdx[3]` (+0x14).
 * - `CUniqueVertex` (92 bytes / 0x5C): constructed via `operator new` (0x006b27aa) + ctor (0x005d4c30), compared via `Equals(CUniqueVertex*)` (0x005d4d80), freed via `operator delete` (0x006b2306).
 * - `CAuroraArrayList<T>::Allocate` (0x005a1e00 for SMeshFace, 0x0059a2d0 for CUniqueVertex*).
 * 
 * Algorithm & Edge Cases:
 * - Resizes `m_arrFaces` to `m_arrRawFaces.m_nCount` and copies each face's `m_nSurfaceId`. For every raw face `i` and corner `j` in 0..2, resolves position, tangent, optional 4 UV channels, optional normal, and optional vertex color, constructs a `CUniqueVertex`, linearly deduplicates against `m_arrUniqueVerts` (deleting duplicates), assigns `m_nVertIdx[j]`, and updates `m_nUniqueVertCount`. If `!KeepDegenerateFaces()`, walks `m_arrFaces` backward and removes any face with duplicate vertex indices via `DelIndex`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Caching `CUniqueVertex* pOther = m_pMeshData->m_arrUniqueVerts.m_pData[k]` before `pOther->Equals(pVert)` breaks the Chaitin-Briggs coloring tie between EBX and EBP inside `for (j=0; j<3; j++)` without perturbing `&m_arrFaces` in EBX.
 * - Writing `CAuroraArrayList::DelIndex(int nIdx)` as `m_nCount--; while (nIdx < m_nCount) { m_pData[nIdx] = m_pData[nIdx + 1]; nIdx++; }` places `mov eax, ebp` immediately before `jge` at L261 and emits the 7-dword `rep movsd` struct shift, achieving a 284/284 (100.00%) exact match.
 */

#include "je_common.h"

class CVector {
public:
    float x;
    float y;
    float z;
};

template <class T>
class CAuroraArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    void Add(T elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated != 0 ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nCount] = elem;
        m_nCount++;
    }

    void DelIndex(int nIdx) {
        m_nCount--;
        while (nIdx < m_nCount) {
            m_pData[nIdx] = m_pData[nIdx + 1];
            nIdx++;
        }
    }
};

struct SMeshFace {
    int m_nPad00[4];
    int m_nSurfaceId;
    unsigned short m_nVertIdx[3];
    unsigned short m_nPad1A;
};

struct SRawFace {
    int* m_pPosIdx;
    int* m_pTanIdx;
    int* m_pUVIdx[4];
    int m_nPad18;
    int m_nSurfaceId;
};

class CUniqueVertex {
public:
    int m_nData[23];

    CUniqueVertex(
        CVector* pPos,
        CVector* pTan,
        CVector* pUV0,
        CVector* pUV1,
        CVector* pUV2,
        CVector* pUV3,
        CVector* pNormal,
        unsigned int* pColor
    );

    bool Equals(CUniqueVertex* pOther);
};

class CMeshVertexData {
public:
    CAuroraArrayList<CVector> m_arrPositions;
    CAuroraArrayList<CVector> m_arrUVs[4];
    CAuroraArrayList<CVector> m_arrNormals;
    CAuroraArrayList<unsigned int> m_arrColors;
    CAuroraArrayList<SRawFace> m_arrRawFaces;
    int m_nPad60[9];
    CAuroraArrayList<CVector> m_arrTangents;
    CAuroraArrayList<CUniqueVertex*> m_arrUniqueVerts;

    bool HasUVChannel(int nChannel);
};

class CAuroraMeshGeometry {
public:
    int m_nPad00[15];
    CAuroraArrayList<SMeshFace> m_arrFaces;
    int m_nPad48[24];
    CMeshVertexData* m_pMeshData;
    int m_nPadAC[16];
    unsigned short m_nUniqueVertCount;
    unsigned short m_nPadEE;

    int KeepDegenerateFaces();
    void BuildUniqueVerticesAndFaces();
};

void CAuroraMeshGeometry::BuildUniqueVerticesAndFaces() {
    m_arrFaces.SetSize(m_pMeshData->m_arrRawFaces.m_nCount);

    for (int i = 0; i < m_pMeshData->m_arrRawFaces.m_nCount; i++) {
        m_arrFaces.m_pData[i].m_nSurfaceId = m_pMeshData->m_arrRawFaces.m_pData[i].m_nSurfaceId;
    }

    for (int i = 0; i < m_pMeshData->m_arrRawFaces.m_nCount; i++) {
        for (int j = 0; j < 3; j++) {
            int nPosIdx = m_pMeshData->m_arrRawFaces.m_pData[i].m_pPosIdx[j];
            CVector* pPos = &m_pMeshData->m_arrPositions.m_pData[nPosIdx];

            CVector* pUV0;
            if (m_pMeshData->HasUVChannel(0)) {
                pUV0 = &m_pMeshData->m_arrUVs[0].m_pData[m_pMeshData->m_arrRawFaces.m_pData[i].m_pUVIdx[0][j]];
            } else {
                pUV0 = 0;
            }

            CVector* pUV1;
            if (m_pMeshData->HasUVChannel(1)) {
                pUV1 = &m_pMeshData->m_arrUVs[1].m_pData[m_pMeshData->m_arrRawFaces.m_pData[i].m_pUVIdx[1][j]];
            } else {
                pUV1 = 0;
            }

            CVector* pUV2;
            if (m_pMeshData->HasUVChannel(2)) {
                pUV2 = &m_pMeshData->m_arrUVs[2].m_pData[m_pMeshData->m_arrRawFaces.m_pData[i].m_pUVIdx[2][j]];
            } else {
                pUV2 = 0;
            }

            CVector* pUV3;
            if (m_pMeshData->HasUVChannel(3)) {
                pUV3 = &m_pMeshData->m_arrUVs[3].m_pData[m_pMeshData->m_arrRawFaces.m_pData[i].m_pUVIdx[3][j]];
            } else {
                pUV3 = 0;
            }

            CVector* pTan = &m_pMeshData->m_arrTangents.m_pData[m_pMeshData->m_arrRawFaces.m_pData[i].m_pTanIdx[j]];

            CVector* pNormal = 0;
            if (m_pMeshData->m_arrNormals.m_nCount > 0) {
                pNormal = &m_pMeshData->m_arrNormals.m_pData[nPosIdx];
            }

            unsigned int* pColor = 0;
            if (m_pMeshData->m_arrColors.m_nCount > 0) {
                pColor = &m_pMeshData->m_arrColors.m_pData[nPosIdx];
            }

            CUniqueVertex* pVert = new CUniqueVertex(pPos, pTan, pUV0, pUV1, pUV2, pUV3, pNormal, pColor);

            bool bFound = false;
            for (int k = 0; k < m_pMeshData->m_arrUniqueVerts.m_nCount; k++) {
                CUniqueVertex* pOther = m_pMeshData->m_arrUniqueVerts.m_pData[k];
                if (pOther->Equals(pVert)) {
                    delete pVert;
                    m_arrFaces.m_pData[i].m_nVertIdx[j] = (unsigned short)k;
                    bFound = true;
                    break;
                }
            }

            if (!bFound) {
                m_arrFaces.m_pData[i].m_nVertIdx[j] = (unsigned short)m_pMeshData->m_arrUniqueVerts.m_nCount;
                m_pMeshData->m_arrUniqueVerts.Add(pVert);
            }
        }
    }

    m_nUniqueVertCount = (unsigned short)m_pMeshData->m_arrUniqueVerts.m_nCount;

    if (!KeepDegenerateFaces()) {
        int i = m_arrFaces.m_nCount;
        while (i != 0) {
            i--;
            if (m_arrFaces.m_pData[i].m_nVertIdx[0] == m_arrFaces.m_pData[i].m_nVertIdx[1] ||
                m_arrFaces.m_pData[i].m_nVertIdx[0] == m_arrFaces.m_pData[i].m_nVertIdx[2] ||
                m_arrFaces.m_pData[i].m_nVertIdx[1] == m_arrFaces.m_pData[i].m_nVertIdx[2]) {
                m_arrFaces.DelIndex(i);
            }
        }
    }
}

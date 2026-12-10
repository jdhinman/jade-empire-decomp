// Function: je_render_00621e90
// Address:  0x00621e90 (1630 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:05:49.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00621e90
/*
 * Notes:
 * Subsystem & Role:
 * Aurora D3D9 renderer cloth/dangly-mesh compilation routine (CDanglyMeshHeader::BuildUniqueVertices). Converts raw per-face vertex/normal/UV/color/bone index tuples in m_pCompileData into deduplicated hardware-ready CUniqueVertex entries, updates triangle face indices, remaps dangly-mesh spring constraints and simulation particles to the new unique vertex indices, and prunes degenerate triangles and zero-length self-constraints.
 * 
 * Key Struct Offsets & Data Layout:
 * - CDanglyMeshHeader (this in ebp):
 *   +0x3c..+0x47: m_Faces (CAuroraArray<CMeshFace>, stride 0x1c; +0x10 material ID, +0x14..+0x19 short m_nVertIdx[3])
 *   +0xa8: m_pCompileData (CMeshCompileData*: +0x00 verts, +0x0c/+0x18/+0x24/+0x30 texcoords 0..3, +0x3c/+0x40 colors, +0x48/+0x4c bone map, +0x54/+0x58 raw faces stride 0x20, +0x84 normals, +0x90 m_UniqueVerts array)
 *   +0xec: m_wVertexCount (16-bit unique vertex count)
 *   +0x130..+0x13b: m_Constraints130 (CAuroraArray-like constraint list, stride 0x0c: m_nVertA, m_nVertB, m_fRestLen)
 *   +0x13c..+0x147: m_pParticles / m_nParticleCount (stride 0x30: +0x00 m_nVertIdx)
 *   +0x148..+0x153: m_Constraints148 (secondary constraint list, stride 0x0c)
 * 
 * Algorithm & Side Effects:
 * 1. Sizes m_Faces to m_pCompileData->m_nRawFaceCount and copies each raw face's material ID.
 * 2. For each face and its 3 corners, resolves position, normal, optional texture channels 0..3 (via HasTexChannel), optional vertex color, and optional bone weight entry; constructs a heap CUniqueVertex (0x5c bytes).
 * 3. Linearly searches m_UniqueVerts via CUniqueVertex::Equals. On match, deletes the temporary vertex and records the existing index; on miss, appends the vertex. Both paths push the original vertex index to local aOldIndices and the resulting unique index to aNewIndices.
 * 4. Stores m_wVertexCount, then remaps m_Constraints130, m_Constraints148, and m_pParticles through aOldIndices.IndexOf -> aNewIndices.
 * 5. Unless KeepDegenerateFaces() returns nonzero, scans m_Faces backward removing any face with duplicate vertex indices (m_nVertIdx[0/1/2]). Finally removes self-referencing constraints (m_nVertA == m_nVertB) backward from m_Constraints130 and forward from m_Constraints148.
 * 
 * Codegen & Edge-Case Notes:
 * MSVC 7.1 emits a 2-state C++ EH frame for stack arrays aOldIndices and aNewIndices (freed via C free() in ~CAuroraArray). Same-TU non-inlined CAuroraArray<T>::Allocate lets the optimizer hoist aOldIndices.m_pData and m_nNum across the three remap loops. Calling aNewIndices.Add in both deduplication branches triggers tail-merging and fixes stack slot order. Iterating RemoveAt directly on parameter nIndex with a local T* pArr = m_pData reproduces the exact register copy and SIB operand ordering (lea edi, [edx+ecx*1]).
 */

extern "C" void free(void* p);

struct CVector3 {
    float x;
    float y;
    float z;
};

template <typename T>
struct CAuroraArray {
    T* m_pData;
    int m_nNum;
    int m_nAllocated;

    CAuroraArray() {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }

    ~CAuroraArray() {
        if (m_pData) {
            free(m_pData);
        }
    }

    __declspec(noinline) void Allocate(int nNewSize) {
        int nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum;
        T* pOld = m_pData;
        if (nNewSize != 0) {
            m_pData = new T[nNewSize];
            if (m_pData) {
                m_nAllocated = nNewSize;
                for (int i = 0; i < nCopy; ++i) {
                    m_pData[i] = pOld[i];
                }
                delete[] pOld;
            } else {
                m_pData = pOld;
            }
        } else {
            delete[] pOld;
            m_pData = 0;
            m_nAllocated = 0;
        }
    }

    void SetSize(int nCount) {
        Allocate(nCount);
        m_nNum = nCount;
    }

    void Add(T item) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nNum++] = item;
    }

    int IndexOf(T item) const {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pData[i] == item) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex) {
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            T* pArr = m_pData;
            pArr[nIndex] = pArr[nIndex + 1];
        }
    }
};

struct CUniqueVertex {
    int m_nData[23]; // 0x5c bytes

    CUniqueVertex(CVector3* pPos, CVector3* pNorm, CVector3* pTex0, CVector3* pTex1,
                  CVector3* pTex2, CVector3* pTex3, CVector3* pColor, int* pBone);
    bool Equals(CUniqueVertex* pOther);
};

struct CRawFace {
    int* m_pVertIdx;    // +0x00
    int* m_pNormIdx;    // +0x04
    int* m_pTexIdx0;    // +0x08
    int* m_pTexIdx1;    // +0x0c
    int* m_pTexIdx2;    // +0x10
    int* m_pTexIdx3;    // +0x14
    int m_nField18;     // +0x18
    int m_nMaterialId;  // +0x1c (total 0x20)
};

struct CMeshFace {
    int m_nPad00[4];    // +0x00..+0x0f
    int m_nMaterialId;  // +0x10
    short m_nVertIdx[3];// +0x14..+0x19
    short m_nPad1A;     // +0x1a (total 0x1c)
};

struct CDanglyConstraint {
    int m_nVertA;       // +0x00
    int m_nVertB;       // +0x04
    float m_fRestLen;   // +0x08 (total 0x0c)
};

struct CDanglyConstraintArray {
    CDanglyConstraint* m_pData;
    int m_nNum;
    int m_nAllocated;

    void RemoveConstraint(int nIndex);
};

struct CDanglyParticle {
    int m_nVertIdx;     // +0x00
    int m_nPad04[11];   // +0x04..+0x2f (total 0x30)
};

struct CMeshCompileData {
    CVector3* m_pVerts;                         // +0x00
    unsigned char m_pad04[0x08];
    CVector3* m_pTVerts0;                       // +0x0c
    unsigned char m_pad10[0x08];
    CVector3* m_pTVerts1;                       // +0x18
    unsigned char m_pad1C[0x08];
    CVector3* m_pTVerts2;                       // +0x24
    unsigned char m_pad28[0x08];
    CVector3* m_pTVerts3;                       // +0x30
    unsigned char m_pad34[0x08];
    CVector3* m_pColors;                        // +0x3c
    int m_nColorCount;                          // +0x40
    int m_nColorAlloc;                          // +0x44
    int* m_pBoneMap;                            // +0x48
    int m_nBoneMapCount;                        // +0x4c
    int m_nBoneMapAlloc;                        // +0x50
    CRawFace* m_pRawFaces;                      // +0x54
    int m_nRawFaceCount;                        // +0x58
    unsigned char m_pad5C[0x28];
    CVector3* m_pNormals;                       // +0x84
    unsigned char m_pad88[0x08];
    CAuroraArray<CUniqueVertex*> m_UniqueVerts; // +0x90..+0x9b

    bool HasTexChannel(int nChannel);
};

struct CDanglyMeshHeader {
    unsigned char m_pad00[0x3c];
    CAuroraArray<CMeshFace> m_Faces;            // +0x3c..+0x47
    unsigned char m_pad48[0x60];
    CMeshCompileData* m_pCompileData;           // +0xa8
    unsigned char m_padAC[0x40];
    short m_wVertexCount;                       // +0xec
    unsigned char m_padEE[0x42];
    CDanglyConstraintArray m_Constraints130;    // +0x130..+0x13b
    CDanglyParticle* m_pParticles;              // +0x13c
    int m_nParticleCount;                       // +0x140
    int m_nParticleAlloc;                       // +0x144
    CDanglyConstraintArray m_Constraints148;    // +0x148..+0x153

    int KeepDegenerateFaces();
    void BuildUniqueVertices();
};

void CDanglyMeshHeader::BuildUniqueVertices() {
    CAuroraArray<int> aOldIndices;
    CAuroraArray<int> aNewIndices;

    m_Faces.SetSize(m_pCompileData->m_nRawFaceCount);

    int i;
    for (i = 0; i < m_pCompileData->m_nRawFaceCount; i++) {
        m_Faces.m_pData[i].m_nMaterialId = m_pCompileData->m_pRawFaces[i].m_nMaterialId;
    }

    for (i = 0; i < m_pCompileData->m_nRawFaceCount; i++) {
        for (int j = 0; j < 3; j++) {
            int nOrigVert = m_pCompileData->m_pRawFaces[i].m_pVertIdx[j];
            CVector3* pPos = &m_pCompileData->m_pVerts[nOrigVert];

            CVector3* pTex0;
            if (m_pCompileData->HasTexChannel(0)) {
                pTex0 = &m_pCompileData->m_pTVerts0[m_pCompileData->m_pRawFaces[i].m_pTexIdx0[j]];
            } else {
                pTex0 = 0;
            }
            CVector3* pTex1;
            if (m_pCompileData->HasTexChannel(1)) {
                pTex1 = &m_pCompileData->m_pTVerts1[m_pCompileData->m_pRawFaces[i].m_pTexIdx1[j]];
            } else {
                pTex1 = 0;
            }
            CVector3* pTex2;
            if (m_pCompileData->HasTexChannel(2)) {
                pTex2 = &m_pCompileData->m_pTVerts2[m_pCompileData->m_pRawFaces[i].m_pTexIdx2[j]];
            } else {
                pTex2 = 0;
            }
            CVector3* pTex3;
            if (m_pCompileData->HasTexChannel(3)) {
                pTex3 = &m_pCompileData->m_pTVerts3[m_pCompileData->m_pRawFaces[i].m_pTexIdx3[j]];
            } else {
                pTex3 = 0;
            }

            CVector3* pNorm = &m_pCompileData->m_pNormals[m_pCompileData->m_pRawFaces[i].m_pNormIdx[j]];
            CVector3* pColor = 0;
            if (m_pCompileData->m_nColorCount > 0) {
                pColor = &m_pCompileData->m_pColors[nOrigVert];
            }
            int* pBone = 0;
            if (m_pCompileData->m_nBoneMapCount > 0) {
                pBone = &m_pCompileData->m_pBoneMap[nOrigVert];
            }

            CUniqueVertex* pVert = new CUniqueVertex(pPos, pNorm, pTex0, pTex1, pTex2, pTex3, pColor, pBone);
            bool bFound = false;
            for (int k = 0; k < m_pCompileData->m_UniqueVerts.m_nNum; k++) {
                if (m_pCompileData->m_UniqueVerts.m_pData[k]->Equals(pVert)) {
                    delete pVert;
                    aOldIndices.Add(nOrigVert);
                    m_Faces.m_pData[i].m_nVertIdx[j] = (short)k;
                    aNewIndices.Add(k);
                    bFound = true;
                    break;
                }
            }
            if (!bFound) {
                m_Faces.m_pData[i].m_nVertIdx[j] = (short)m_pCompileData->m_UniqueVerts.m_nNum;
                m_pCompileData->m_UniqueVerts.Add(pVert);
                aOldIndices.Add(nOrigVert);
                aNewIndices.Add(m_Faces.m_pData[i].m_nVertIdx[j]);
            }
        }
    }

    m_wVertexCount = (short)m_pCompileData->m_UniqueVerts.m_nNum;

    for (i = 0; i < m_Constraints130.m_nNum; i++) {
        CDanglyConstraint& c = m_Constraints130.m_pData[i];
        int nOldA = c.m_nVertA;
        c.m_nVertA = aNewIndices.m_pData[aOldIndices.IndexOf(nOldA)];
        int nOldB = c.m_nVertB;
        c.m_nVertB = aNewIndices.m_pData[aOldIndices.IndexOf(nOldB)];
    }

    for (i = 0; i < m_Constraints148.m_nNum; i++) {
        CDanglyConstraint& c = m_Constraints148.m_pData[i];
        int nOldA = c.m_nVertA;
        c.m_nVertA = aNewIndices.m_pData[aOldIndices.IndexOf(nOldA)];
        int nOldB = c.m_nVertB;
        c.m_nVertB = aNewIndices.m_pData[aOldIndices.IndexOf(nOldB)];
    }

    for (i = 0; i < m_nParticleCount; i++) {
        CDanglyParticle& p = m_pParticles[i];
        p.m_nVertIdx = aNewIndices.m_pData[aOldIndices.IndexOf(p.m_nVertIdx)];
    }

    if (!KeepDegenerateFaces()) {
        int nFace = m_Faces.m_nNum;
        while (nFace != 0) {
            nFace--;
            if (m_Faces.m_pData[nFace].m_nVertIdx[0] == m_Faces.m_pData[nFace].m_nVertIdx[1] ||
                m_Faces.m_pData[nFace].m_nVertIdx[0] == m_Faces.m_pData[nFace].m_nVertIdx[2] ||
                m_Faces.m_pData[nFace].m_nVertIdx[1] == m_Faces.m_pData[nFace].m_nVertIdx[2]) {
                m_Faces.RemoveAt(nFace);
            }
        }
    }

    for (i = m_Constraints130.m_nNum - 1; i >= 0; i--) {
        CDanglyConstraint& c = m_Constraints130.m_pData[i];
        if (c.m_nVertA == c.m_nVertB) {
            m_Constraints130.RemoveConstraint(i);
        }
    }

    for (i = 0; i < m_Constraints148.m_nNum; i++) {
        CDanglyConstraint& c = m_Constraints148.m_pData[i];
        if (c.m_nVertA == c.m_nVertB) {
            m_Constraints148.RemoveConstraint(i);
        }
    }
}

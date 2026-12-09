// Function: je_render_0062ee80
// Address:  0x0062ee80 (1305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:25:58.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062ee80
/*
 * Notes:
 * CMeshNode::BuildIndexedVertices compiles raw per-face mesh geometry held by the mesh builder (CMeshBuilder at CMeshNode+0xA8) into deduplicated indexed vertices, remapped per-vertex skin weights, and cleaned triangle faces.
 * 
 * Key structures and offsets:
 * - CMeshNode+0x3C: CAuroraArray<CMeshFace> m_aFaces (28-byte face records with m_nSmoothGroup at +0x10 and three unsigned short vertex indices m_aVertIdx[3] at +0x14).
 * - CMeshNode+0xA8: CMeshBuilder* m_pBuilder containing positions (+0x00), four texture coordinate channels (+0x0C, +0x18, +0x24, +0x30), vertex colors (+0x48), build faces (+0x54, 32 bytes each with index pointer arrays and smooth group at +0x1C), normals (+0x84), and unique CMeshVertex* entries (+0x90).
 * - CMeshNode+0xEC: unsigned short m_nVertexCount.
 * - CMeshNode+0x120: CAuroraArray<CSkinWeightEntry> m_aSkinWeights (52-byte entries with four heap channel buffers at +0x00..+0x0C).
 * 
 * Algorithm and side effects:
 * 1. Sizes m_aFaces to the builder face count and copies each face's smoothing group.
 * 2. Iterates every face corner (f, c in 0..2), assembling position, normal, up to four optional UV channels via HasTexCoordChannel(0..3), and optional vertex color into a newly allocated 92-byte CMeshVertex.
 * 3. Linearly scans m_aUniqueVerts via CMeshVertex::Equals; matches delete the temporary vertex and reuse the existing index, while misses append both the vertex and its original position index to a local aOrigPosIndices array.
 * 4. Stores the final unique vertex count in m_nVertexCount, snapshots m_aSkinWeights into aOldWeights, resizes m_aSkinWeights to aOrigPosIndices.m_nCount, and deep-copies each entry from its original position index.
 * 5. For non-skin mesh nodes (AsSkinMeshNode() == nullptr), scans m_aFaces backwards and removes degenerate triangles sharing duplicate vertex indices via DelIndex.
 * 
 * Codegen notes:
 * Defining the CAuroraArray<T> template Allocate and copy-constructor methods in the translation unit allows MSVC 7.1 (/O2 /G7 /EHsc) to perform same-TU mod/ref analysis, promoting aOrigPosIndices.m_nCount to edi across array operations and matching all three EH states, 0x48-byte frame layout, and 388 instructions exactly.
 */

#include "je_common.h"

struct CMeshVec3 {
    float x;
    float y;
    float z;
};

template <typename T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    CAuroraArray() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }
    CAuroraArray(const CAuroraArray<T>& rOther) {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        Allocate(rOther.m_nAllocated);
        m_nCount = rOther.m_nCount;
        for (int i = 0; i < m_nCount; ++i) {
            m_pElements[i] = rOther.m_pElements[i];
        }
    }
    ~CAuroraArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nNewSize) {
        int nCopy = (nNewSize < m_nCount) ? nNewSize : m_nCount;
        T* pOld = m_pElements;
        if (nNewSize != 0) {
            m_pElements = new T[nNewSize];
            if (m_pElements) {
                m_nAllocated = nNewSize;
                for (int i = 0; i < nCopy; ++i) {
                    m_pElements[i] = pOld[i];
                }
                delete[] pOld;
            } else {
                m_pElements = pOld;
            }
        } else {
            delete[] pOld;
            m_pElements = 0;
            m_nAllocated = 0;
        }
    }

    void SetSize(int nNewSize) {
        Allocate(nNewSize);
        m_nCount = nNewSize;
    }

    void Add(T elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }

    void DelIndex(int nIndex) {
        --m_nCount;
        while (nIndex < m_nCount) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
            ++nIndex;
        }
    }
};

struct CMeshFace {
    unsigned char m_pad00[0x10];
    int m_nSmoothGroup;
    unsigned short m_aVertIdx[3];
    unsigned short m_nPad1A;
};

struct CBuildFace {
    int* m_pPosIdx;
    int* m_pNormalIdx;
    int* m_apTexCoordIdx[4];
    int m_nPad18;
    int m_nSmoothGroup;
};

class CMeshVertex {
public:
    unsigned char m_data[0x5c];

    CMeshVertex(
        CMeshVec3* pPos,
        CMeshVec3* pNormal,
        CMeshVec3* pUV0,
        CMeshVec3* pUV1,
        CMeshVec3* pUV2,
        CMeshVec3* pUV3,
        void* pUnused,
        unsigned int* pColor);

    bool Equals(const CMeshVertex* pOther);
};

class CMeshBuilder {
public:
    CAuroraArray<CMeshVec3> m_aPositions;
    CAuroraArray<CMeshVec3> m_aTexCoords[4];
    unsigned char m_pad3C[0x0c];
    CAuroraArray<unsigned int> m_aColors;
    CAuroraArray<CBuildFace> m_aFaces;
    unsigned char m_pad60[0x24];
    CAuroraArray<CMeshVec3> m_aNormals;
    CAuroraArray<CMeshVertex*> m_aUniqueVerts;

    bool HasTexCoordChannel(int nChannel);
};

class CSkinWeightEntry {
public:
    void* m_pData0;
    void* m_pData1;
    void* m_pData2;
    void* m_pData3;
    unsigned char m_data10[0x24];

    ~CSkinWeightEntry();
    void CopyChannelData(void* p0, void* p1, void* p2, void* p3);

    CSkinWeightEntry& operator=(const CSkinWeightEntry& rOther) {
        delete[] (unsigned char*)m_pData0;
        delete[] (unsigned char*)m_pData1;
        delete[] (unsigned char*)m_pData2;
        delete[] (unsigned char*)m_pData3;
        memcpy(this, &rOther, sizeof(CSkinWeightEntry));
        m_pData0 = 0;
        m_pData1 = 0;
        m_pData2 = 0;
        m_pData3 = 0;
        CopyChannelData(rOther.m_pData0, rOther.m_pData1, rOther.m_pData2, rOther.m_pData3);
        return *this;
    }
};

class CMeshNode {
public:
    unsigned char m_pad00[0x3c];
    CAuroraArray<CMeshFace> m_aFaces;
    unsigned char m_pad48[0x60];
    CMeshBuilder* m_pBuilder;
    unsigned char m_padAC[0x40];
    unsigned short m_nVertexCount;
    unsigned char m_padEE[0x32];
    CAuroraArray<CSkinWeightEntry> m_aSkinWeights;

    CMeshNode* AsSkinMeshNode();
    void BuildIndexedVertices();
};

void CMeshNode::BuildIndexedVertices() {
    CAuroraArray<int> aOrigPosIndices;
    int f, c, v;

    m_aFaces.SetSize(m_pBuilder->m_aFaces.m_nCount);
    for (f = 0; f < m_pBuilder->m_aFaces.m_nCount; ++f) {
        m_aFaces.m_pElements[f].m_nSmoothGroup = m_pBuilder->m_aFaces.m_pElements[f].m_nSmoothGroup;
    }

    for (f = 0; f < m_pBuilder->m_aFaces.m_nCount; ++f) {
        for (c = 0; c < 3; ++c) {
            int nPosIdx = m_pBuilder->m_aFaces.m_pElements[f].m_pPosIdx[c];
            CMeshVec3* pPos = &m_pBuilder->m_aPositions.m_pElements[nPosIdx];

            CMeshVec3* pUV0 = m_pBuilder->HasTexCoordChannel(0)
                ? &m_pBuilder->m_aTexCoords[0].m_pElements[m_pBuilder->m_aFaces.m_pElements[f].m_apTexCoordIdx[0][c]]
                : 0;
            CMeshVec3* pUV1 = m_pBuilder->HasTexCoordChannel(1)
                ? &m_pBuilder->m_aTexCoords[1].m_pElements[m_pBuilder->m_aFaces.m_pElements[f].m_apTexCoordIdx[1][c]]
                : 0;
            CMeshVec3* pUV2 = m_pBuilder->HasTexCoordChannel(2)
                ? &m_pBuilder->m_aTexCoords[2].m_pElements[m_pBuilder->m_aFaces.m_pElements[f].m_apTexCoordIdx[2][c]]
                : 0;
            CMeshVec3* pUV3 = m_pBuilder->HasTexCoordChannel(3)
                ? &m_pBuilder->m_aTexCoords[3].m_pElements[m_pBuilder->m_aFaces.m_pElements[f].m_apTexCoordIdx[3][c]]
                : 0;

            CMeshVec3* pNormal = &m_pBuilder->m_aNormals.m_pElements[m_pBuilder->m_aFaces.m_pElements[f].m_pNormalIdx[c]];

            unsigned int* pColor = 0;
            if (m_pBuilder->m_aColors.m_nCount > 0) {
                pColor = &m_pBuilder->m_aColors.m_pElements[nPosIdx];
            }

            CMeshVertex* pVert = new CMeshVertex(pPos, pNormal, pUV0, pUV1, pUV2, pUV3, 0, pColor);

            bool bFound = false;
            for (v = 0; v < m_pBuilder->m_aUniqueVerts.m_nCount; ++v) {
                if (m_pBuilder->m_aUniqueVerts.m_pElements[v]->Equals(pVert)) {
                    delete pVert;
                    m_aFaces.m_pElements[f].m_aVertIdx[c] = (unsigned short)v;
                    bFound = true;
                    break;
                }
            }
            if (!bFound) {
                m_aFaces.m_pElements[f].m_aVertIdx[c] = (unsigned short)m_pBuilder->m_aUniqueVerts.m_nCount;
                m_pBuilder->m_aUniqueVerts.Add(pVert);
                aOrigPosIndices.Add(nPosIdx);
            }
        }
    }

    m_nVertexCount = (unsigned short)m_pBuilder->m_aUniqueVerts.m_nCount;

    CAuroraArray<CSkinWeightEntry> aOldWeights(m_aSkinWeights);
    m_aSkinWeights.m_nCount = 0;
    m_aSkinWeights.SetSize(aOrigPosIndices.m_nCount);
    for (f = 0; f < aOrigPosIndices.m_nCount; ++f) {
        m_aSkinWeights.m_pElements[f] = aOldWeights.m_pElements[aOrigPosIndices.m_pElements[f]];
    }

    if (!AsSkinMeshNode()) {
        f = m_aFaces.m_nCount;
        while (f != 0) {
            --f;
            if (m_aFaces.m_pElements[f].m_aVertIdx[0] == m_aFaces.m_pElements[f].m_aVertIdx[1] ||
                m_aFaces.m_pElements[f].m_aVertIdx[0] == m_aFaces.m_pElements[f].m_aVertIdx[2] ||
                m_aFaces.m_pElements[f].m_aVertIdx[1] == m_aFaces.m_pElements[f].m_aVertIdx[2]) {
                m_aFaces.DelIndex(f);
            }
        }
    }
}

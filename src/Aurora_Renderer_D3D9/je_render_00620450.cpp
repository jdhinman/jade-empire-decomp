// Function: je_render_00620450
// Address:  0x00620450 (792 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:44:57.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00620450
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraMeshGeometry::WeldAndRemapVertices (0x00620450, 792 bytes, Aurora Renderer / Mesh Geometry subsystem) collapses and averages mesh vertex positions and optional vertex normals according to an integer vertex-remap table produced during mesh welding or LOD simplification.
 * 
 * Parameters & Key Structs:
 * - this (CAuroraMeshGeometry*): mesh geometry object whose CMeshVertexData* pointer resides at offset +0xa8.
 * - pIndexMap (CAuroraArrayList<int>*): 12-byte dynamic array ({ m_pData, m_nCount, m_nAllocated }) mapping each source vertex index to its target welded vertex index.
 * - CMeshVertexData: embeds CAuroraArrayList<CVector> m_arrPositions at +0x00 and CAuroraArrayList<CVector> m_arrNormals at +0x3c, where CVector is a 12-byte (x, y, z) float triple with inline operator+= and out-of-line operator/=(float) (0x5c0cc0).
 * 
 * Algorithm & Side Effects:
 * 1. Scans pIndexMap to find nMaxIndex (initialized to -1) and sets nNewCount = nMaxIndex + 1.
 * 2. Allocates a temporary CAuroraArrayList<int> arrCounts of size nNewCount, zeroes it, and tallies occurrences per target index (note: the original code performs an initial tally pass and then zeroes arrCounts again while initializing arrNewPositions, before re-tallying during position accumulation).
 * 3. Allocates CAuroraArrayList<CVector> arrNewPositions of size nNewCount, zeroes each vector, sums m_pMeshData->m_arrPositions[i] into arrNewPositions[pIndexMap[i]] while incrementing arrCounts[nIdx], divides each summed position by (float)arrCounts[i], and replaces m_pMeshData->m_arrPositions via operator=.
 * 4. If m_pMeshData->m_arrNormals.m_nCount != 0, repeats the allocate/zero/accumulate/divide/assign pipeline for m_arrNormals using the accumulated arrCounts divisor array.
 * 
 * Edge Cases & Compiler Codegen Details:
 * If any target bucket index in [0, nNewCount) is unreferenced, arrCounts[i] remains 0 and CVector::operator/= divides by 0.0f. Under MSVC 7.1 (/O2 /EHsc /GS), defining CAuroraArrayList<T>::Allocate in the same TU as __declspec(noinline) enables intra-TU non-escape analysis on the three local arrays (SEH states 0..2), allowing arrCounts.m_pData to stay hoisted in ebp across loops and enabling rep stosd idiom recognition on the zero-fill loop, while __forceinline operator= reproduces the exact 0x2c stack frame and 261/261 instruction stream.
 */

#include "je_common.h"

extern "C" void free(void* pBlock);
extern "C" void* realloc(void* pBlock, unsigned int nBytes);

class CVector {
public:
    float x;
    float y;
    float z;

    CVector& operator+=(const CVector& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    CVector& operator/=(float fDiv);
};

template <class T>
class CAuroraArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nAllocated;

    CAuroraArrayList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }

    ~CAuroraArrayList() {
        if (m_pData != 0) {
            free(m_pData);
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        if (nSize > m_nAllocated) {
            m_pData = (T*)realloc(m_pData, nSize * sizeof(T));
            m_nAllocated = nSize;
        }
    }

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    T& operator[](int nIdx) {
        return m_pData[nIdx];
    }

    __forceinline CAuroraArrayList& operator=(const CAuroraArrayList& other) {
        m_nCount = 0;
        Allocate(other.m_nCount);
        m_nCount = other.m_nCount;
        for (int i = 0; i < other.m_nCount; i++) {
            m_pData[i] = other.m_pData[i];
        }
        return *this;
    }
};

class CMeshVertexData {
public:
    CAuroraArrayList<CVector> m_arrPositions;
    int m_nPad0C[12];
    CAuroraArrayList<CVector> m_arrNormals;
};

class CAuroraMeshGeometry {
public:
    int m_nPad00[42];
    CMeshVertexData* m_pMeshData;

    void WeldAndRemapVertices(CAuroraArrayList<int>* pIndexMap);
};

void CAuroraMeshGeometry::WeldAndRemapVertices(CAuroraArrayList<int>* pIndexMap) {
    int nMaxIndex = -1;
    for (int i = 0; i < pIndexMap->m_nCount; i++) {
        if (nMaxIndex <= pIndexMap->m_pData[i]) {
            nMaxIndex = pIndexMap->m_pData[i];
        }
    }

    CAuroraArrayList<int> arrCounts;
    int nNewCount = nMaxIndex + 1;
    arrCounts.SetSize(nNewCount);
    for (int i = 0; i < nNewCount; i++) {
        arrCounts.m_pData[i] = 0;
    }

    for (int i = 0; i < pIndexMap->m_nCount; i++) {
        arrCounts[pIndexMap->m_pData[i]]++;
    }

    CAuroraArrayList<CVector> arrNewPositions;
    arrNewPositions.SetSize(nNewCount);
    for (int i = 0; i < nNewCount; i++) {
        arrNewPositions[i].x = 0.0f;
        arrNewPositions[i].y = 0.0f;
        arrNewPositions[i].z = 0.0f;
        arrCounts[i] = 0;
    }

    for (int i = 0; i < pIndexMap->m_nCount; i++) {
        int nIdx = pIndexMap->m_pData[i];
        arrNewPositions[nIdx] += m_pMeshData->m_arrPositions[i];
        arrCounts[nIdx]++;
    }

    for (int i = 0; i < nNewCount; i++) {
        arrNewPositions[i] /= (float)arrCounts[i];
    }

    m_pMeshData->m_arrPositions = arrNewPositions;

    if (m_pMeshData->m_arrNormals.m_nCount != 0) {
        CAuroraArrayList<CVector> arrNewNormals;
        arrNewNormals.SetSize(nNewCount);
        for (int i = 0; i < nNewCount; i++) {
            arrNewNormals[i].x = 0.0f;
            arrNewNormals[i].y = 0.0f;
            arrNewNormals[i].z = 0.0f;
        }

        for (int i = 0; i < pIndexMap->m_nCount; i++) {
            int nIdx = pIndexMap->m_pData[i];
            arrNewNormals[nIdx] += m_pMeshData->m_arrNormals[i];
        }

        for (int i = 0; i < nNewCount; i++) {
            arrNewNormals[i] /= (float)arrCounts[i];
        }

        m_pMeshData->m_arrNormals = arrNewNormals;
    }
}

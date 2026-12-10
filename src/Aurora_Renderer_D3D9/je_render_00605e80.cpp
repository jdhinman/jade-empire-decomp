// Function: je_render_00605e80
// Address:  0x00605e80 (245 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:58:05.984Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00605e80
/*
 * Notes:
 * CAurSkinMeshNode::ComputeBoundingBox (Aurora renderer / skinned mesh bounds subsystem) recomputes the node's axis-aligned bounding box from its currently transformed vertex array using the vertex index list stored in the shared mesh data.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurSkinMeshNode instance.
 *   - +0x04: m_pMeshData (CAurMeshData*) containing CExoArrayList<uint32_t> m_aBoundVertIndices at +0x194 (m_pElements at +0x194, m_nNumElements at +0x198).
 *   - +0x44: Vector m_vBoundsMin (x at +0x44, y at +0x48, z at +0x4C).
 *   - +0x50: Vector m_vBoundsMax (x at +0x50, y at +0x54, z at +0x58).
 *   - +0x80: Vector* m_pVertices (12-byte vertex positions indexed by m_aBoundVertIndices).
 * 
 * Algorithm & Side Effects:
 * 1. Seeds both m_vBoundsMin and m_vBoundsMax with the 3D position of m_pVertices[m_aBoundVertIndices[0]].
 * 2. Iterates i = 1 .. m_nNumElements - 1. For each indexed vertex pVert, updates each axis independently using mutually exclusive if (pVert->c < min.c) min.c = pVert->c; else if (pVert->c > max.c) max.c = pVert->c; checks across x, y, and z.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * Assumes m_aBoundVertIndices contains at least one valid vertex index (index 0 is dereferenced unconditionally before checking m_nNumElements > 1). Caching pIndices (&m_pMeshData->m_aBoundVertIndices) in esi and pFirstVert in eax reproduces the exact twin 12-byte struct copies, ebx/ebp caching of &m_vBoundsMin/&m_vBoundsMax, and x87 fcomp/fnstsw sequences (test ah, 0x5; jp for < and test ah, 0x41; jne for >).
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nArraySize;
};

class CAurMeshData {
public:
    uint8_t m_pad00[0x194];
    CExoArrayList<uint32_t> m_aBoundVertIndices;
};

class CAurSkinMeshNode {
public:
    uint32_t m_pad00;
    CAurMeshData* m_pMeshData;
    uint8_t m_pad08[0x3C];
    Vector m_vBoundsMin;
    Vector m_vBoundsMax;
    uint8_t m_pad5C[0x24];
    Vector* m_pVertices;

    void ComputeBoundingBox();
};

void CAurSkinMeshNode::ComputeBoundingBox() {
    CExoArrayList<uint32_t>* pIndices = &m_pMeshData->m_aBoundVertIndices;
    Vector* pFirstVert = &m_pVertices[pIndices->m_pElements[0]];
    m_vBoundsMin = *pFirstVert;
    m_vBoundsMax = *pFirstVert;

    for (int32_t i = 1; i < pIndices->m_nNumElements; ++i) {
        Vector* pVert = &m_pVertices[pIndices->m_pElements[i]];
        if (pVert->x < m_vBoundsMin.x) {
            m_vBoundsMin.x = pVert->x;
        } else if (pVert->x > m_vBoundsMax.x) {
            m_vBoundsMax.x = pVert->x;
        }
        if (pVert->y < m_vBoundsMin.y) {
            m_vBoundsMin.y = pVert->y;
        } else if (pVert->y > m_vBoundsMax.y) {
            m_vBoundsMax.y = pVert->y;
        }
        if (pVert->z < m_vBoundsMin.z) {
            m_vBoundsMin.z = pVert->z;
        } else if (pVert->z > m_vBoundsMax.z) {
            m_vBoundsMax.z = pVert->z;
        }
    }
}

// Function: je_render_0061e0a0
// Address:  0x0061e0a0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:53:48.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e0a0
/*
 * Notes:
 * Role and Subsystem:
 * Part of the Aurora D3D9 renderer mesh preprocessing and batching subsystem (Aurora_Renderer_D3D9.cpp). This helper function tests whether all three vertex indices of a triangle face are already contained in a given dynamic integer array list. Its caller in the renderer partitions 28-byte (0x1C-byte) mesh face records into subsets (such as bone-palette or index-buffer batches) and negates the boolean result to decide whether a face requires adding new entries to the working subset.
 * 
 * Parameters and Data Layout:
 * - pFace (const CAuroraMeshFace*, stack arg 1 at [esp+0x4]): Pointer to a 28-byte (0x1C) triangle face descriptor. The three signed 16-bit vertex indices m_aVertexIndices[3] reside at byte offsets 0x14, 0x16, and 0x18 (following the 12-byte normal vector, 4-byte plane distance, and 4-byte surface flags).
 * - pVertexList (const CExoArrayList<int32_t>*, stack arg 2 at [esp+0x8]): Pointer to a standard BioWare CExoArrayList<int32_t> with m_pElements (int32_t*) at offset 0x0 and m_nCount (int32_t) at offset 0x4.
 * 
 * Algorithm and Edge Cases:
 * Iterates over the three triangle corners (i = 0..2), sign-extending each 16-bit index to int32_t and performing a linear search via CExoArrayList<int32_t>::IndexOf. Returns false immediately if pVertexList->m_nCount <= 0 or if any corner index is not found (IndexOf returns -1); returns true only when all three vertex indices are present.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) as a __cdecl function (plain ret). Inlining CExoArrayList<int32_t>::IndexOf preserves the redundant `cmp eax, 0xffffffff; je` check on the match path and hoists `m_nCount` into EDX outside the outer 3-iteration loop while walking `m_aVertexIndices` with a 2-byte stride in EDI.
 */

#include "je_common.h"

struct CAuroraMeshFace {
    Vector3 m_vNormal;
    float m_fPlaneDistance;
    int32_t m_nSurfaceFlags;
    int16_t m_aVertexIndices[3];
    uint16_t m_nPadding;
};

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    int32_t IndexOf(const T& value) const {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == value) {
                return i;
            }
        }
        return -1;
    }
};

bool AreFaceVerticesInList(const CAuroraMeshFace* pFace, const CExoArrayList<int32_t>* pVertexList) {
    for (int32_t i = 0; i < 3; ++i) {
        if (pVertexList->IndexOf((int32_t)pFace->m_aVertexIndices[i]) == -1) {
            return false;
        }
    }
    return true;
}

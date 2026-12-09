// Function: je_render_00615990
// Address:  0x00615990 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:02:40.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615990
/*
 * Notes:
 * CSceneContainer::CollectMeshes (0x00615990, 212 B) gathers all mesh/render-node pointers from every child scene group and from the container's own local array into a caller-supplied CExoArrayList, forming the first member of a three-method collection triplet alongside 0x00615a70 and 0x00615b50.
 * 
 * Parameters & Layout:
 * - this (CSceneContainer*): holds CExoArrayList<CSceneChild*>* m_pChildren at +0x0C and CExoArrayList<void*> m_aLocalMeshes at +0x34 (elements at +0x34, count at +0x38, capacity at +0x3C).
 * - CSceneChild: holds CExoArrayList<void*> m_aMeshes at +0x0C (elements at +0x0C, count at +0x10).
 * - pOutList (CExoArrayList<void*>*): destination dynamic array (elements at +0x00, count at +0x04, capacity at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Resets pOutList->m_nCount = 0 without freeing existing capacity.
 * 2. Iterates i = 0 .. m_pChildren->m_nCount - 1; for each child pointer, iterates j = 0 .. pChild->m_aMeshes.m_nCount - 1 and appends each element via CExoArrayList::Add(const T&), growing capacity via Allocate(m_nAllocated ? m_nAllocated * 2 : 8) (0x0059a2d0) whenever count == capacity.
 * 3. Iterates j = 0 .. m_aLocalMeshes.m_nCount - 1 and appends each local element to pOutList using the same inlined Add helper.
 * 
 * Codegen Notes:
 * - Passing const T& to CExoArrayList::Add causes MSVC 7.1 to materialize the element address into ebp/ebx before the conditional Allocate call and dereference it after reallocation, matching the shrink-wrapped push ebp, dead-parameter loop counter reuse at [esp+0x14]/[esp+0x18], and all 80 instructions byte-for-byte.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    void Add(const T& elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

class CSceneChild {
public:
    uint8_t m_pad00[0x0C];
    CExoArrayList<void*> m_aMeshes;    // +0x0C
    CExoArrayList<void*> m_aLights;    // +0x18
    CExoArrayList<void*> m_aEmitters;  // +0x24
};

class CSceneContainer {
public:
    uint8_t m_pad00[0x0C];
    CExoArrayList<CSceneChild*>* m_pChildren; // +0x0C
    uint8_t m_pad10[0x18];
    CExoArrayList<void*> m_aLocalLights;      // +0x28
    CExoArrayList<void*> m_aLocalMeshes;      // +0x34
    CExoArrayList<void*> m_aLocalEmitters;    // +0x40

    void CollectMeshes(CExoArrayList<void*>* pOutList);
};

void CSceneContainer::CollectMeshes(CExoArrayList<void*>* pOutList) {
    pOutList->m_nCount = 0;

    for (int i = 0; i < m_pChildren->m_nCount; i++) {
        CSceneChild* pChild = m_pChildren->m_pElements[i];
        for (int j = 0; j < pChild->m_aMeshes.m_nCount; j++) {
            pOutList->Add(pChild->m_aMeshes.m_pElements[j]);
        }
    }

    for (int j = 0; j < m_aLocalMeshes.m_nCount; j++) {
        pOutList->Add(m_aLocalMeshes.m_pElements[j]);
    }
}

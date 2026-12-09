// Function: je_render_00615a70
// Address:  0x00615a70 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:03:06.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615a70
/*
 * Notes:
 * CSceneContainer::CollectLights (0x00615a70, 212 B) gathers all light/secondary scene-node pointers from every child scene group and from the container's own local array into a caller-supplied CExoArrayList, forming the second member of the 212-byte collection triplet (0x00615990 / 0x00615a70 / 0x00615b50).
 * 
 * Parameters & Layout:
 * - this (CSceneContainer*): holds CExoArrayList<CSceneChild*>* m_pChildren at +0x0C and CExoArrayList<void*> m_aLocalLights at +0x28 (elements at +0x28, count at +0x2C, capacity at +0x30).
 * - CSceneChild: holds CExoArrayList<void*> m_aLights at +0x18 (elements at +0x18, count at +0x1C).
 * - pOutList (CExoArrayList<void*>*): destination dynamic array (elements at +0x00, count at +0x04, capacity at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Clears pOutList->m_nCount = 0 while preserving previously allocated buffer capacity.
 * 2. Iterates i = 0 .. m_pChildren->m_nCount - 1; for each child group, loops j = 0 .. pChild->m_aLights.m_nCount - 1 and appends each pointer via CExoArrayList::Add(const T&), calling Allocate(m_nAllocated ? m_nAllocated * 2 : 8) (0x0059a2d0) on growth.
 * 3. Iterates j = 0 .. m_aLocalLights.m_nCount - 1 and appends each local element to pOutList via the same inlined Add routine.
 * 
 * Codegen Notes:
 * - Identical 80-instruction structure to 0x00615990 with child array offset +0x18/+0x1C and container local array offset +0x28/+0x2C. Taking const T& in Add preserves the exact lea ebp/ebx before Allocate and deferred dereference after reallocation.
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

    void CollectLights(CExoArrayList<void*>* pOutList);
};

void CSceneContainer::CollectLights(CExoArrayList<void*>* pOutList) {
    pOutList->m_nCount = 0;

    for (int i = 0; i < m_pChildren->m_nCount; i++) {
        CSceneChild* pChild = m_pChildren->m_pElements[i];
        for (int j = 0; j < pChild->m_aLights.m_nCount; j++) {
            pOutList->Add(pChild->m_aLights.m_pElements[j]);
        }
    }

    for (int j = 0; j < m_aLocalLights.m_nCount; j++) {
        pOutList->Add(m_aLocalLights.m_pElements[j]);
    }
}

// Function: je_render_00615b50
// Address:  0x00615b50 (212 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:03:25.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615b50
/*
 * Notes:
 * CSceneContainer::CollectEmitters (0x00615b50, 212 B) gathers all emitter/particle scene-node pointers from every child scene group and from the container's own local array into a caller-supplied CExoArrayList, completing the 212-byte collection triplet (0x00615990 / 0x00615a70 / 0x00615b50).
 * 
 * Parameters & Layout:
 * - this (CSceneContainer*): holds CExoArrayList<CSceneChild*>* m_pChildren at +0x0C and CExoArrayList<void*> m_aLocalEmitters at +0x40 (elements at +0x40, count at +0x44, capacity at +0x48).
 * - CSceneChild: holds CExoArrayList<void*> m_aEmitters at +0x24 (elements at +0x24, count at +0x28).
 * - pOutList (CExoArrayList<void*>*): destination dynamic array (elements at +0x00, count at +0x04, capacity at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Clears pOutList->m_nCount = 0 while preserving existing heap capacity.
 * 2. Iterates i = 0 .. m_pChildren->m_nCount - 1; for each child group, loops j = 0 .. pChild->m_aEmitters.m_nCount - 1 and appends each pointer via CExoArrayList::Add(const T&), calling Allocate(m_nAllocated ? m_nAllocated * 2 : 8) (0x0059a2d0) whenever count == allocated.
 * 3. Iterates j = 0 .. m_aLocalEmitters.m_nCount - 1 and appends each local element to pOutList using the same inlined Add helper.
 * 
 * Codegen Notes:
 * - Identical 80-instruction codegen to 0x00615990 and 0x00615a70 with child array offset +0x24/+0x28 and container local array offset +0x40/+0x44. Passing const T& to Add matches the exact deferred dereference and shrink-wrapped register saves byte-for-byte.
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

    void CollectEmitters(CExoArrayList<void*>* pOutList);
};

void CSceneContainer::CollectEmitters(CExoArrayList<void*>* pOutList) {
    pOutList->m_nCount = 0;

    for (int i = 0; i < m_pChildren->m_nCount; i++) {
        CSceneChild* pChild = m_pChildren->m_pElements[i];
        for (int j = 0; j < pChild->m_aEmitters.m_nCount; j++) {
            pOutList->Add(pChild->m_aEmitters.m_pElements[j]);
        }
    }

    for (int j = 0; j < m_aLocalEmitters.m_nCount; j++) {
        pOutList->Add(m_aLocalEmitters.m_pElements[j]);
    }
}

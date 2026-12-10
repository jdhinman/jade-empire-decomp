// Function: je_render_00603640
// Address:  0x00603640 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:28:19.298Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00603640
/*
 * Notes:
 * CAurSceneContainer::RemoveAndDeleteObject searches the container's pointer array at offset 0x220 (m_pElement at 0x220, m_nNum at 0x224) for pTarget, compacts subsequent pointers downward to preserve order, and frees pTarget via global operator delete. Parameters: implicit this pointer in ecx (CAurSceneContainer*) and CAurSubObject* pTarget. The outer loop walks m_aObjects.m_pElement using a stride-4 pointer in edx until m_aObjects.m_pElement[i] equals pTarget. On match, it decrements m_aObjects.m_nNum by 1, shifts elements [i+1 .. m_nNum] left by one slot, invokes operator delete(pTarget), and returns. If the array is empty or pTarget is not present, the function exits without modifying state or freeing memory.
 */

struct CAurSubObject {
    int m_nDummy;
};

struct CAurSubObjectArray {
    CAurSubObject** m_pElement;
    int m_nNum;

    void DelIndex(int nIndex) {
        m_nNum--;
        while (nIndex < m_nNum) {
            m_pElement[nIndex] = m_pElement[nIndex + 1];
            nIndex++;
        }
    }
};

struct CAurSceneContainer {
    unsigned int m_pad00[136];
    CAurSubObjectArray m_aObjects;

    void RemoveAndDeleteObject(CAurSubObject* pTarget);
};

void CAurSceneContainer::RemoveAndDeleteObject(CAurSubObject* pTarget) {
    for (int i = 0; i < m_aObjects.m_nNum; ++i) {
        if (pTarget == m_aObjects.m_pElement[i]) {
            m_aObjects.DelIndex(i);
            delete pTarget;
            return;
        }
    }
}

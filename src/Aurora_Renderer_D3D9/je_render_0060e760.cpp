// Function: je_render_0060e760
// Address:  0x0060e760 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:25:38.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060e760
/*
 * Notes:
 * CAurScene::RemoveObjectAtIndex removes an object entry from the scene's object list by index, cleans up any associated sub-items owned by that object while guarding against re-entrant scene destruction via an intrusive weak-reference guard, and notifies the removed object.
 * 
 * Parameters & Key Offsets:
 * - this (ECX / ESI): CAurScene* instance.
 *   - +0x04: CExoArrayList<CSafeScenePtr*> m_aWeakRefs (intrusive weak-reference list nulled if the scene is destroyed re-entrantly).
 *   - +0x50: CExoArrayList<SSceneObjectEntry> m_aObjects (8-byte entries: CAurObject* m_pObject, int m_nFlags).
 *   - +0x268: CExoArrayList<CSceneSubItem*> m_aSubItems (sub-items whose m_pOwner at +0x0c points to an object reference at +0x88).
 * - nIndex ([esp+4]): index in m_aObjects to remove.
 * 
 * Behavior & Side Effects:
 * 1. Reads pObject = m_aObjects[nIndex].m_pObject and compacts m_aObjects via DelIndex(nIndex). Returns immediately if pObject is null.
 * 2. Registers a stack-allocated RAII CSafeScenePtr pSelf(this) in m_aWeakRefs (growing the array by 2x or initial capacity 8 when full).
 * 3. Iterates m_aSubItems in reverse; whenever pItem->m_pOwner->m_pObject == pObject, removes the entry via DelIndex(i), calls RemoveSubItem(pItem, 0), and returns immediately if pSelf.m_pScene was nulled (scene destroyed re-entrantly).
 * 4. Calls pObject->OnRemovedFromScene(this) and unregisters pSelf from m_aWeakRefs in ~CSafeScenePtr().
 * 
 * Compiler Codegen Notes:
 * - No local sub esp is needed: CSafeScenePtr (4 bytes) reuses the dead nIndex parameter slot [esp+0x20] with /EHsc state 0.
 * - Writing CExoArrayList::DelIndex using the nIndex parameter directly (for (; nIndex < m_nNum; nIndex++)) produces the exact direct-memory cmp edi, [esi+0x26c] at L59, and inlining ~CSafeScenePtr() collapses the early return on pSelf.m_pScene == 0 straight to the shared epilogue.
 */

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nSize);

    void Add(T t) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNum] = t;
        m_nNum++;
    }

    int IndexOf(T t) const {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElements[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int nIndex) {
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
        }
    }

    __forceinline void Remove(T t) {
        int nIdx = IndexOf(t);
        DelIndex(nIdx);
    }
};

class CAurScene;

class CSafeScenePtr {
public:
    CAurScene* m_pScene;

    CSafeScenePtr(CAurScene* pScene);
    ~CSafeScenePtr();
};

class CAurObject {
public:
    void OnRemovedFromScene(CAurScene* pScene);
};

struct SSceneObjectEntry {
    CAurObject* m_pObject;
    int m_nFlags;
};

class CSubItemOwner {
public:
    unsigned char m_pad00[0x88];
    CAurObject* m_pObject;
};

class CSceneSubItem {
public:
    unsigned char m_pad00[0x0c];
    CSubItemOwner* m_pOwner;
};

class CAurScene {
public:
    unsigned char m_pad00[0x04];
    CExoArrayList<CSafeScenePtr*> m_aWeakRefs;
    unsigned char m_pad10[0x40];
    CExoArrayList<SSceneObjectEntry> m_aObjects;
    unsigned char m_pad5C[0x20c];
    CExoArrayList<CSceneSubItem*> m_aSubItems;

    void RemoveSubItem(CSceneSubItem* pItem, int bFlag);
    void RemoveObjectAtIndex(int nIndex);
};

inline CSafeScenePtr::CSafeScenePtr(CAurScene* pScene) {
    m_pScene = pScene;
    m_pScene->m_aWeakRefs.Add(this);
}

__forceinline CSafeScenePtr::~CSafeScenePtr() {
    if (m_pScene != 0) {
        m_pScene->m_aWeakRefs.Remove(this);
    }
}

void CAurScene::RemoveObjectAtIndex(int nIndex) {
    CAurObject* pObject = m_aObjects.m_pElements[nIndex].m_pObject;
    m_aObjects.DelIndex(nIndex);

    if (pObject == 0) {
        return;
    }

    CSafeScenePtr pSelf(this);

    for (int i = m_aSubItems.m_nNum - 1; i >= 0; i--) {
        CSceneSubItem* pItem = m_aSubItems.m_pElements[i];
        if (pItem->m_pOwner->m_pObject == pObject) {
            m_aSubItems.DelIndex(i);
            RemoveSubItem(pItem, 0);
            if (pSelf.m_pScene == 0) {
                return;
            }
        }
    }

    pObject->OnRemovedFromScene(this);
}

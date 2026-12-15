// Function: je_render_005dea50
// Address:  0x005dea50 (304 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:03:11.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dea50
/*
 * Notes:
 * CAurResourceObserver::~CAurResourceObserver is the virtual destructor for an Aurora renderer observer/subscription owner class (vtable at 0x0070a568, scalar deleting destructor at 0x005defa0).
 * 
 * Struct Layout:
 * - +0x00: vtable pointer (set to 0x0070a568 on entry).
 * - +0x04..+0x0f: CExoArrayList<CAurResourceSubscription*> m_aSubscriptions (m_pElements at +0x04, m_nNum at +0x08, m_nArraySize at +0x0c).
 * - +0x10: CAurResourceRegistry* m_pRegistry (back-pointer field m_pActiveObserver at +0x20c).
 * - CAurResourceSubscription has CAurResourceObserver* m_pObserver at +0x00.
 * 
 * Algorithm & Side Effects:
 * - Establishes an SEH frame to unwind m_aSubscriptions if an exception occurs.
 * - Snapshots m_aSubscriptions.m_nNum and iterates through each non-null subscription pointer: if pSub->m_pObserver is non-null, locates pSub in the peer observer's m_aSubscriptions via IndexOf and shifts trailing entries down via DelIndex, then deletes pSub.
 * - Calls m_aSubscriptions.SetSize(0) (which inlines Allocate(0) to free the old backing buffer and zero m_nArraySize/m_pElements, then sets m_nNum = 0).
 * - Clears m_pRegistry->m_pActiveObserver if m_pRegistry is non-null and points to this.
 * - Runs ~CExoArrayList() to release any remaining backing buffer and restores fs:0x0.
 * 
 * Codegen:
 * - Compiled with MSVC 7.1 /G7 (Pentium 4 tuning), emitting add/sub by 1, 16-byte loop alignment nops, and branchless min clamp (setg/sub/and) inside Allocate(0).
 */

#include "je_common.h"

struct CAurResourceSubscription;

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    int32_t IndexOf(T element) {
        for (int32_t i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == element) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int32_t nIndex) {
        m_nNum--;
        for (int32_t i = nIndex; i < m_nNum; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    void Allocate(int32_t nSize) {
        T* pOld = m_pElements;
        m_nArraySize = nSize;
        m_pElements = (nSize > 0) ? new T[nSize] : 0;
        int32_t nCopy = (m_nNum <= nSize) ? m_nNum : nSize;
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nNum = nSize;
    }
};

class CAurResourceObserver;

class CAurResourceRegistry {
public:
    uint8_t m_pad00[0x20c];
    CAurResourceObserver* m_pActiveObserver;
};

struct CAurResourceSubscription {
    CAurResourceObserver* m_pObserver;
};

class CAurResourceObserver {
public:
    CExoArrayList<CAurResourceSubscription*> m_aSubscriptions;
    CAurResourceRegistry* m_pRegistry;

    virtual ~CAurResourceObserver();
};

CAurResourceObserver::~CAurResourceObserver() {
    int32_t nCount = m_aSubscriptions.m_nNum;
    for (int32_t i = 0; i < nCount; ++i) {
        CAurResourceSubscription* pSub = m_aSubscriptions.m_pElements[i];
        if (pSub) {
            if (pSub->m_pObserver) {
                CExoArrayList<CAurResourceSubscription*>& aList = pSub->m_pObserver->m_aSubscriptions;
                aList.DelIndex(aList.IndexOf(pSub));
            }
            delete pSub;
        }
    }
    m_aSubscriptions.SetSize(0);
    if (m_pRegistry && m_pRegistry->m_pActiveObserver == this) {
        m_pRegistry->m_pActiveObserver = 0;
    }
}

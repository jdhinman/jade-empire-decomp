// Function: je_crt_00459970
// Address:  0x00459970 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:40:15.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459970
/*
 * Notes:
 * CManagedHandle::Unregister removes the handle's registration entry from the global g_aHandleSlots list (if present) and tail-calls ReleaseInternal to complete teardown.
 * 
 * Parameters: None (implicit this in ECX).
 * 
 * Key globals and fields: g_aHandleSlots (global CExoArrayList<SHandleSlot> with 8-byte entries storing m_nHandleId at element offset +0x04) and CManagedHandle::m_nHandleId (+0x00).
 * 
 * Algorithm: Snapshots nCount = g_aHandleSlots.m_nCount and linearly scans i from 0 to nCount - 1 using the bounds-checked CExoArrayList::operator[] (which asserts at "../commoninclude\\exobase.h" line 1835 on out-of-range indices). When an entry's m_nHandleId matches this->m_nHandleId, calls g_aHandleSlots.DelIndex(i) and exits the loop. Finally calls this->ReleaseInternal().
 * 
 * Compiler codegen details: MSVC 7.1 emits two tail-duplicated epilogues ending in a sibling tail-call jump (jmp ReleaseInternal): one when the loop completes without finding a match and one shared by the empty-list and post-DelIndex break paths.
 */

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nPad0[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct SHandleSlot {
    int m_nType;
    int m_nHandleId;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void DelIndex(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssertHandler->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

extern CExoArrayList<SHandleSlot> g_aHandleSlots;

class CManagedHandle {
public:
    int m_nHandleId;

    void ReleaseInternal();
    void Unregister();
};

void CManagedHandle::Unregister() {
    int nCount = g_aHandleSlots.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (g_aHandleSlots[i].m_nHandleId == m_nHandleId) {
            g_aHandleSlots.DelIndex(i);
            break;
        }
    }
    ReleaseInternal();
}

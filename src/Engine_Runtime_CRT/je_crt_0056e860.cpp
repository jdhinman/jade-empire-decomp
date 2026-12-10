// Function: je_crt_0056e860
// Address:  0x0056e860 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:43:37.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e860
/*
 * Notes:
 * COverlayStackManager::RemoveEntry removes an entry from the manager's ordered stack array at offset 0x1004 and reactivates the new top entry if the stack remains non-empty. Parameters: implicit this pointer in ecx (COverlayStackManager*) and void* pTarget identifying the entry to remove. The method calls FindEntryIndex(pTarget); if a non-negative index is returned, it removes that element via m_aEntries.RemoveAt(nIndex) and computes nLastIndex = m_aEntries.m_nNum - 1. When nLastIndex >= 0, it fetches m_aEntries[nLastIndex] through the bounds-checked CExoArrayList::operator[] (logging via exobase.h line 0x72b if out of bounds) and, if non-null, invokes virtual slot 0x4 (Activate) passing the address of the entry's embedded payload field at offset 0x4. Because Activate is a void __thiscall virtual method taking a single 4-byte argument matching RemoveEntry's own stack parameter layout, MSVC 7.1 /O2 applies sibling tail-call optimization, overwriting [esp+4] with &pTop->m_nPayload and jumping directly via jmp DWORD PTR [eax+4].
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CStackEntry {
    virtual void VFunc00() = 0;
    virtual void Activate(void* pPayload) = 0;
    unsigned int m_nPayload;
};

struct CExoArrayListEntryPtr {
    int m_nNum;
    int m_nArraySize;
    CStackEntry** m_pElement;

    void RemoveAt(int nIndex);
    __forceinline CStackEntry* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct COverlayStackManager {
    unsigned int m_pad00[1025];
    CExoArrayListEntryPtr m_aEntries;

    int FindEntryIndex(void* pTarget);
    void RemoveEntry(void* pTarget);
};

void COverlayStackManager::RemoveEntry(void* pTarget) {
    int nIndex = FindEntryIndex(pTarget);
    if (nIndex >= 0) {
        m_aEntries.RemoveAt(nIndex);
        int nLastIndex = m_aEntries.m_nNum - 1;
        if (nLastIndex >= 0) {
            CStackEntry* pTop = m_aEntries[nLastIndex];
            if (pTop != 0) {
                pTop->Activate(&pTop->m_nPayload);
            }
        }
    }
}

// Function: je_crt_006950c0
// Address:  0x006950c0 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:40:24.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006950c0
/*
 * Notes:
 * CExoArrayList<void*>::DelIndex removes the pointer element at nIndex from a dynamic Aurora array list, shifting all subsequent elements down by one slot.
 * 
 * Parameters: int nIndex (0-based index of the element to delete).
 * 
 * Key fields on CExoArrayList<void*>: m_nCount (+0x00, active element count), m_nAllocated (+0x04, capacity), and m_pElements (+0x08, contiguous pointer buffer).
 * 
 * Algorithm: Validates 0 <= nIndex < m_nCount, invoking g_pExoBase->m_pAssertHandler->Assert(2030, "..\\commoninclude\\exobase.h", 0) on out-of-bounds input. Decrements m_nCount, then shifts m_pElements[nIndex] = m_pElements[nIndex + 1] while nIndex < m_nCount, incrementing nIndex in place. Finally asserts m_nCount >= 0 (line 2037 / 0x7F5).
 * 
 * Compiler codegen details: Mutating the parameter nIndex directly in the while loop causes MSVC 7.1 to keep nIndex in edi, reload m_nCount each iteration, and perform the post-loop negative-count check after popping esi and edi.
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

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void DelIndex(int nIndex);
};

template <class T>
void CExoArrayList<T>::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pAssertHandler->Assert(2030, "..\\commoninclude\\exobase.h", 0);
    }
    m_nCount--;
    while (nIndex < m_nCount) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
        nIndex++;
    }
    if (m_nCount < 0) {
        g_pExoBase->m_pAssertHandler->Assert(2037, "..\\commoninclude\\exobase.h", 0);
    }
}

template void CExoArrayList<void*>::DelIndex(int nIndex);

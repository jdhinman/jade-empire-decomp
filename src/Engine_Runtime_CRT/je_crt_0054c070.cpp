// Function: je_crt_0054c070
// Address:  0x0054c070 (366 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:55.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c070
/*
 * Notes:
 * CSlotListPanel::CompactOccupiedEntries compacts an Aurora CExoArrayList of CSlotEntry pointers located at object offset +0x2dc (m_nNum at +0x2dc, m_pElement at +0x2e4) by moving occupied entries ahead of unoccupied entries while preserving their relative order. It caches the initial list length nCount = m_aEntries.m_nNum and iterates index i from 0 to nCount - 1. Whenever m_aEntries[i]->m_bOccupied (+0x1c) is zero, an inner loop scans j from i + 1 to nCount - 1 for the first entry whose m_bOccupied flag is non-zero; upon finding one, it swaps m_aEntries[i] and m_aEntries[j] through a temporary pointer and breaks out of the inner search. Because every subscript access uses the bounds-checked CExoArrayList::operator[], MSVC 7.1 inlines six assertion checks against line 0x72b of ../commoninclude\exobase.h (two for the condition reads and four for the three-step pointer swap), spilling nCount to a stack slot while temporarily reusing ebp for pTemp across the swap.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct CSlotEntry {
    unsigned int m_pad00[7];
    int m_bOccupied;
};

struct CSlotListPanel {
    unsigned int m_pad00[183];
    CExoArrayList<CSlotEntry*> m_aEntries;

    void CompactOccupiedEntries();
};

void CSlotListPanel::CompactOccupiedEntries() {
    int nCount = m_aEntries.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        if (m_aEntries[i]->m_bOccupied == 0) {
            for (int j = i + 1; j < nCount; ++j) {
                if (m_aEntries[j]->m_bOccupied != 0) {
                    CSlotEntry* pTemp = m_aEntries[i];
                    m_aEntries[i] = m_aEntries[j];
                    m_aEntries[j] = pTemp;
                    break;
                }
            }
        }
    }
}

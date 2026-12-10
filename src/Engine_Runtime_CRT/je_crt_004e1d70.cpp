// Function: je_crt_004e1d70
// Address:  0x004e1d70 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:27:15.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1d70
/*
 * Notes:
 * CItemInventory::FindItemSlot searches the inventory's embedded CExoArrayList<SItemSlot> (at offset +0x04: m_nCount at +0x04, m_nAlloc at +0x08, m_pElements at +0x0C, with 8-byte SItemSlot elements whose 16-bit m_nItemId lies at offset +0x00) for a requested item template ID.
 * 
 * Parameters: unsigned short nItemId (16-bit item identifier) and int* pOutIndex (optional pointer receiving the matching zero-based index when non-null).
 * 
 * Algorithm: iterates i from 0 while i < m_aItems.m_nCount, evaluating the inlined CExoArrayList::operator[] bounds assertion (exobase.h line 1835) and comparing m_aItems[i].m_nItemId == nItemId. On the first match, stores i into *pOutIndex if pOutIndex is non-null and returns 1; otherwise returns 0 after exhausting the array.
 * 
 * Under MSVC 7.1 /O2, loading nItemId into bx inside the non-empty loop guard and indexing 8-byte elements via [ecx+esi*8] matches all 38 instructions with zero stack delta.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SItemSlot {
    unsigned short m_nItemId;
    unsigned short m_nPad2;
    int m_nPad4;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CItemInventory {
public:
    int m_nPad0;
    CExoArrayList<SItemSlot> m_aItems;

    int FindItemSlot(unsigned short nItemId, int* pOutIndex);
};

int CItemInventory::FindItemSlot(unsigned short nItemId, int* pOutIndex) {
    for (int i = 0; i < m_aItems.m_nCount; ++i) {
        if (m_aItems[i].m_nItemId == nItemId) {
            if (pOutIndex != 0) {
                *pOutIndex = i;
            }
            return 1;
        }
    }
    return 0;
}

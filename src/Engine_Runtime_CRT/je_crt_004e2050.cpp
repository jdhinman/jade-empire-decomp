// Function: je_crt_004e2050
// Address:  0x004e2050 (345 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:17:33.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e2050
/*
 * Notes:
 * CInventoryList::AddOrStackItem (0x004e2050, 345 B, Engine_Runtime_CRT.cpp) inserts a new inventory entry into a sorted CExoArray<SInventoryEntry> list or stacks its quantity onto an existing matching entry.
 * 
 * Parameters and key struct layouts:
 * - pItem (const SInventoryEntry*): 8-byte item record containing uint16_t m_nItemId (+0x00), uint8_t m_nSubType (+0x02), uint8_t m_nQuantity (+0x03), and uint32_t m_nFlags (+0x04), with helper method uint8_t GetSortKey() const (0x004e1930).
 * - CInventoryList: CExoArray<SInventoryEntry> m_aEntries at +0x04 (m_nNum at +0x04, m_nSize at +0x08, m_pElements at +0x0C; bounds-checked operator[] asserting at line 0x72B of exobase.h; InsertAt at 0x004e1fa0).
 * 
 * Algorithm & side effects:
 * 1. Extracts pItem->m_nItemId (zero-extended to int) and pItem->GetSortKey(), and snapshots nCount = m_aEntries.m_nNum.
 * 2. Iterates i from 0 while i < nCount:
 *    - If m_aEntries[i].GetSortKey() == nKey and m_aEntries[i].m_nItemId == nItemId, reads both m_aEntries[i].m_nQuantity and pItem->m_nQuantity, writes their sum back to m_aEntries[i].m_nQuantity, and returns immediately.
 *    - If nKey < m_aEntries[i].GetSortKey(), breaks out at insertion index i.
 * 3. If i >= 0, inserts pItem at position i via m_aEntries.InsertAt(pItem, i).
 * 
 * Compiler codegen details:
 * - Loading both uint8_t nExisting = m_aEntries[i].m_nQuantity and uint8_t nAdd = pItem->m_nQuantity before the second bounds-checked operator[] forces nExisting to spill to [esp+0x13] while nAdd stays in bl across ReportAssertion, reproducing sub esp, 0xC and all 113/113 instructions identically on MSVC 7.1 /O2.
 */

class CErrorLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, int nFlag);
};

class CAppGlobals {
public:
    uint32_t m_pad00[2];
    CErrorLogger* m_pLogger; // +0x08
};

extern CAppGlobals* g_pAppGlobals;

struct SInventoryEntry {
    uint16_t m_nItemId;   // +0x00
    uint8_t m_nSubType;   // +0x02
    uint8_t m_nQuantity;  // +0x03
    uint32_t m_nFlags;    // +0x04

    uint8_t GetSortKey() const;
};

template <typename T>
class CExoArray {
public:
    int m_nNum;     // +0x00
    int m_nSize;    // +0x04
    T* m_pElements; // +0x08

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pAppGlobals->m_pLogger->ReportAssertion(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void InsertAt(const T* pItem, int nIndex);
};

class CInventoryList {
public:
    uint32_t m_pad00;
    CExoArray<SInventoryEntry> m_aEntries; // +0x04

    void AddOrStackItem(const SInventoryEntry* pItem);
};

void CInventoryList::AddOrStackItem(const SInventoryEntry* pItem)
{
    int nItemId = pItem->m_nItemId;
    uint8_t nKey = pItem->GetSortKey();
    int nCount = m_aEntries.m_nNum;
    int i = 0;

    for (; i < nCount; ++i) {
        if (nKey == m_aEntries[i].GetSortKey() && nItemId == m_aEntries[i].m_nItemId) {
            uint8_t nExisting = m_aEntries[i].m_nQuantity;
            uint8_t nAdd = pItem->m_nQuantity;
            m_aEntries[i].m_nQuantity = nAdd + nExisting;
            return;
        }
        if (nKey < m_aEntries[i].GetSortKey()) {
            break;
        }
    }

    if (i >= 0) {
        m_aEntries.InsertAt(pItem, i);
    }
}

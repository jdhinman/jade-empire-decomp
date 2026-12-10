// Function: je_crt_00459730
// Address:  0x00459730 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:22:19.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459730
/*
 * Notes:
 * Removes an element at the specified index from an Aurora dynamic array of 8-byte pair structures (CExoArrayList<SItemPair8>::DelIndex, __thiscall, parameter int nIndex). The array header layout stores m_nNum at +0x0, m_nArraySize at +0x4, and SItemPair8* m_pElement at +0x8. Before modifying the list, it validates 0 <= nIndex < m_nNum and invokes g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\exobase.h", 0) on out-of-bounds indices. It then decrements m_nNum, shifts all trailing 8-byte elements down by one slot (m_pElement[i] = m_pElement[i + 1] for i in [nIndex, m_nNum)), and performs a post-condition assertion at line 0x7f5 confirming m_nNum >= 0. Edge cases: deleting the last element performs zero shift iterations; buffer capacity m_nArraySize is preserved without shrinking. Compiler notes: MSVC 7.1 emits two 32-bit dword moves per 8-byte struct assignment, preserves nIndex in esi and this in edi, and pops both callee-saved registers ahead of the final post-condition branch.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SItemPair8 {
    int m_nFirst;
    int m_nSecond;
};

class CExoArrayListPair8 {
public:
    int m_nNum;
    int m_nArraySize;
    SItemPair8* m_pElement;

    void DelIndex(int nIndex);
};

void CExoArrayListPair8::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pDebug->Assert(0x7ee, "../commoninclude\\exobase.h", 0);
    }
    --m_nNum;
    while (nIndex < m_nNum) {
        m_pElement[nIndex] = m_pElement[nIndex + 1];
        ++nIndex;
    }
    if (m_nNum < 0) {
        g_pExoBase->m_pDebug->Assert(0x7f5, "../commoninclude\\exobase.h", 0);
    }
}

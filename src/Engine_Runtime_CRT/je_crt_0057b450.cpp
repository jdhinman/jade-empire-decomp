// Function: je_crt_0057b450
// Address:  0x0057b450 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:48:03.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b450
/*
 * Notes:
 * CElement12Array::RemoveAt (0x0057b450, 116 B) in Engine_Runtime_CRT.cpp is the CExoArrayList<T>::RemoveAt(int) template instantiation for a 12-byte element type with a non-trivial copy-assignment operator (0x00653700), removing the element at nIndex and compacting trailing elements in order.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CExoArrayList<CArrayElement12> (+0x00 int m_nNum, +0x04 int m_nArraySize, +0x08 CArrayElement12* m_pElements).
 * - nIndex (int, [esp+4] -> EDI): zero-based index of the element to remove.
 * - CArrayElement12 (12 bytes): copy-assigned via CArrayElement12::operator= (0x00653700).
 * 
 * Algorithm & Side Effects:
 * - Validates 0 <= nIndex < m_nNum; on violation, logs an assertion via g_pExoBaseGlobals->m_pLogger->ReportAssertion (0x006531f0) at ../commoninclude\exobase.h line 0x7ee.
 * - Decrements m_nNum by 1 (`add DWORD PTR [esi], -1`).
 * - Loops `while (nIndex < m_nNum)`, shifting each subsequent 12-byte element down by one slot (`m_pElements[nIndex] = m_pElements[nIndex + 1]`) using an induction variable scaled by 12 (`lea ebx, [edi+edi*2]; add ebx, ebx; add ebx, ebx; add ebx, 0xc`) and calling operator=.
 * - Post-checks m_nNum >= 0, asserting at ../commoninclude\exobase.h line 0x7f5 if negative.
 * 
 * Compiler Codegen & Modding Notes:
 * - Mutating nIndex directly inside while (nIndex < m_nNum) instead of introducing a separate loop counter keeps nIndex in EDI, shrink-wraps push ebx into the shift loop, and emits direct cmp edi, [esi] across all 42 instructions.
 * - Modders inspecting CExoArrayList removals should note that RemoveAt preserves relative element order via O(N) shifting and does not shrink m_nArraySize.
 */

class CDebugAssertLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CDebugAssertLogger* m_pLogger;
};

extern CExoBaseGlobals* g_pExoBaseGlobals;

class CArrayElement12 {
public:
    int m_nField00;
    int m_nField04;
    int m_nField08;

    CArrayElement12& operator=(const CArrayElement12& other);
};

class CElement12Array {
public:
    int m_nNum;
    int m_nArraySize;
    CArrayElement12* m_pElements;

    void RemoveAt(int nIndex);
};

void CElement12Array::RemoveAt(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x7ee, "../commoninclude\\exobase.h", 0);
    }
    m_nNum--;
    while (nIndex < m_nNum) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
        nIndex++;
    }
    if (m_nNum < 0) {
        g_pExoBaseGlobals->m_pLogger->ReportAssertion(0x7f5, "../commoninclude\\exobase.h", 0);
    }
}

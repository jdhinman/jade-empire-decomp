// Function: je_crt_0051d0c0
// Address:  0x0051d0c0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:10.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d0c0
/*
 * Notes:
 * CExoArrayList<uint32_t>::Insert(const uint32_t& rValue, int32_t nIndex) in Engine_Runtime_CRT.cpp (VA 0x0051d0c0, 130 bytes). Uses 32-bit x86 __thiscall ABI (this in ECX, 2 stack args, callee cleans via `ret 0x8`). Struct layout: +0x00 m_nCount (int32_t), +0x04 m_nAllocated (int32_t), +0x08 m_pData (uint32_t*). First validates `0 <= nIndex < m_nCount + 1`, logging an assertion via g_pAssertManager->m_pLogger (+0x08) at line 0x838 (2104) via je_res_006531f0 if out of range. Saves the prior count, appends rValue via Add (je_crt_004064a0) to ensure capacity and bump m_nCount, then shifts elements [nIndex..oldCount-1] up by one slot. Asserts `i == nIndex` at line 0x840 (2112) before writing rValue into m_pData[nIndex]. Under MSVC .NET 2003 (cl.exe 13.10.3077), the out-of-line member definition produces an exact 47-instruction match including `add eax, 0x1` and `sub esi, 0x1`.
 */

#include "je_common.h"

struct CAssertLogger {
    void ReportAssertion(int nLine, const char* szFile, int nFlag);
};

struct CAssertManager {
    uint8_t pad00[0x08];
    CAssertLogger* m_pLogger;
};

extern CAssertManager* g_pAssertManager;

struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAllocated;
    uint32_t* m_pData;

    void Add(const uint32_t& rValue);
    void sub_0051d0c0(const uint32_t& rValue, int32_t nIndex);
};

void CExoArrayList::sub_0051d0c0(const uint32_t& rValue, int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount + 1) {
        g_pAssertManager->m_pLogger->ReportAssertion(0x838, "arraylist.h", 0);
    }
    int32_t i = m_nCount;
    Add(rValue);
    while (i > nIndex) {
        m_pData[i] = m_pData[i - 1];
        i--;
    }
    if (i != nIndex) {
        g_pAssertManager->m_pLogger->ReportAssertion(0x840, "arraylist.h", 0);
    }
    m_pData[nIndex] = rValue;
}

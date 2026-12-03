// Function: je_crt_0040a9c0
// Address:  0x0040a9c0 (261 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:06:31.086Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a9c0
/*
 * Notes:
 * Resizes a dynamic array of 16-byte CResRef resource reference entries (CExoArrayList<CResRef>, with m_nCount at +0x0, m_nAllocated at +0x4, and m_pData at +0x8). It first asserts nSize > 0 via the global assertion logger (g_pAssert->m_pLog08->je_res_006531f0 at line 0x742), saves the old buffer pointer, updates m_nAllocated to nSize, and allocates nSize * 16 bytes with operator new (je_crt_006b27aa) followed by default-constructing each CResRef element (je_res_00654d20) under EH state 0. After asserting that allocation succeeded (line 0x747), it computes nCopy = (m_nAllocated < m_nCount) ? m_nAllocated : m_nCount and copies existing entries via CResRef::operator=(const CResRef&) (je_res_00655020, returning CResRef by value into a 16-byte stack temporary). Finally, it frees the previous buffer via operator delete (je_crt_006b2306) if non-null. Modders inspecting or patching resource lists should note that shrinking m_nAllocated below m_nCount preserves only the first m_nAllocated entries without updating m_nCount.
 */

typedef int int32_t;

struct CAssertLog {
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    char m_pad0[0x8];
    CAssertLog* m_pLog08;
};

extern CAssertMgr* g_pAssert;

struct CResRef {
    char m_resRef[16];
    CResRef();
    CResRef operator=(const CResRef& rhs);
};

struct CExoArrayList_CResRef {
    int32_t m_nCount;
    int32_t m_nAllocated;
    CResRef* m_pData;

    void Allocate(int32_t nSize);
};

void CExoArrayList_CResRef::Allocate(int32_t nSize) {
    if (nSize <= 0) {
        g_pAssert->m_pLog08->Assert(0x742, "ExoArrayList.h", 0);
    }
    CResRef* pOld = m_pData;
    m_nAllocated = nSize;
    m_pData = new CResRef[nSize];
    if (m_pData == 0) {
        g_pAssert->m_pLog08->Assert(0x747, "ExoArrayList.h", 0);
    }
    int32_t nCopy = (m_nAllocated < m_nCount) ? m_nAllocated : m_nCount;
    for (int32_t i = 0; i < nCopy; i++) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

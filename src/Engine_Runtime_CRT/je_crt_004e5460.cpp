// Function: je_crt_004e5460
// Address:  0x004e5460 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:20:21.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5460
/*
 * Notes:
 * Template instantiation of BioWare CExoArrayList<T>::Allocate(int32_t nSize) for a polymorphic 0x5C-byte (92-byte) element class with a virtual destructor and custom assignment operator (0x004E52E0). Using the Variant A layout (m_nCount at +0x00, m_nAlloc at +0x04, m_pData at +0x08), it asserts nSize > 0 (line 0x742), saves the old array pointer, updates m_nAlloc = nSize, allocates new CElem5C[nSize] (asserting non-null at line 0x747), copies min(m_nAlloc, m_nCount) elements via operator=, and destroys the old array via its virtual vector deleting destructor. Modders analyzing memory tables containing these 92-byte polymorphic records can rely on this exact element stride and virtual-destructor layout.
 */

typedef int int32_t;

struct CAssertSub {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    int32_t m_n00;
    int32_t m_n04;
    CAssertSub* m_pSub08;
};

extern CAssertMgr* g_pAssertMgr;

struct CElem5C {
    char m_pad[0x58];

    CElem5C();
    virtual ~CElem5C();
    CElem5C& operator=(const CElem5C& rhs);
};

struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    CElem5C* m_pData;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    if (nSize <= 0) {
        g_pAssertMgr->m_pSub08->AssertFail(0x742, "array.h", 0);
    }
    CElem5C* pOld = m_pData;
    m_nAlloc = nSize;
    m_pData = new CElem5C[nSize];
    if (m_pData == 0) {
        g_pAssertMgr->m_pSub08->AssertFail(0x747, "array.h", 0);
    }
    int32_t nCopy = (m_nAlloc < m_nCount) ? m_nAlloc : m_nCount;
    for (int32_t i = 0; i < nCopy; i++) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

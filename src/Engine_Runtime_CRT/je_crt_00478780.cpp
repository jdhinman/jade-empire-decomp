// Function: je_crt_00478780
// Address:  0x00478780 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:20:10.123Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478780
/*
 * Notes:
 * Template instantiation CExoArrayList<CExoString>::Allocate(int32_t nSize) managing dynamic arrays of 12-byte CExoString objects (m_nCount at +0x00, m_nAlloc at +0x04, m_pData at +0x08). It asserts nSize > 0 (line 0x742), saves the old buffer pointer, updates m_nAlloc, heap-allocates new CExoString[nSize] with EH-guarded eh_vector_constructor_iterator (stride 0x0c), asserts non-null (line 0x747), copies min(m_nAlloc, m_nCount) existing strings via CExoString::operator=, and destroys/frees the previous buffer using delete[] (eh_vector_destructor_iterator + operator delete).
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CAssertLog {
    void Assert(int32_t nLine, const char* szFile, int32_t nZero);
};

struct CAssertMgr {
    char m_pad0[0x8];
    CAssertLog* m_pLog;
};

extern CAssertMgr* g_pAssert;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    CExoString* m_pData;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    if (nSize <= 0) {
        g_pAssert->m_pLog->Assert(0x742, "file.cpp", 0);
    }
    CExoString* pOld = m_pData;
    m_nAlloc = nSize;
    m_pData = new CExoString[nSize];
    if (m_pData == 0) {
        g_pAssert->m_pLog->Assert(0x747, "file.cpp", 0);
    }
    int32_t nCopy = (m_nAlloc < m_nCount) ? m_nAlloc : m_nCount;
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

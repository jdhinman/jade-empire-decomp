// Function: je_crt_0046cf20
// Address:  0x0046cf20 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:50:41.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046cf20
/*
 * Notes:
 * Destructor for a UI/game manager subclass inheriting from a 0xd4-byte base class (CBase). It first invokes Cleanup() to release active state, then calls delete[] on two heap-allocated polymorphic object arrays stored at +0xd4 (whose element type has its virtual destructor at vtable slot +0x04) and +0xd8 (virtual destructor at vtable slot +0x00). Next it iterates over an embedded dynamic pointer array at +0x104 (m_nCount at +0x104, m_nAlloc at +0x108, m_pData at +0x10c), using bounds-checked operator[] (firing an assertion at line 0x72b on out-of-range access) to delete each owned element, resets m_nCount to zero, frees the backing pointer buffer in ~CExoArrayList(), and finally invokes ~CBase().
 */

typedef int int32_t;

struct CAssertLog {
    void Assert(int32_t nLine, const char* szFile, int32_t nZero);
};

struct CAssertMgr {
    char m_pad0[0x8];
    CAssertLog* m_pLog;
};

extern CAssertMgr* g_pAssert;

struct CArrD4 {
    virtual void V00();
    virtual ~CArrD4();
};

struct CArrD8 {
    virtual ~CArrD8();
};

struct CItem {
    int32_t m_nVal;
};

struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    CItem** m_pData;

    CItem* operator[](int32_t i) {
        if (i < 0 || i >= m_nCount) {
            g_pAssert->m_pLog->Assert(0x72b, "file.cpp", 0);
        }
        return m_pData[i];
    }

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CBase {
    char m_pad0[0xd4];
    ~CBase();
};

struct CDerived : public CBase {
    CArrD4* m_pArrD4;
    CArrD8* m_pArrD8;
    char m_padDC[0x104 - 0xdc];
    CExoArrayList m_arr104;

    void Cleanup();
    ~CDerived();
};

CDerived::~CDerived() {
    Cleanup();
    delete[] m_pArrD4;
    delete[] m_pArrD8;
    for (int32_t i = 0; i < m_arr104.m_nCount; ++i) {
        delete m_arr104[i];
    }
    m_arr104.m_nCount = 0;
}

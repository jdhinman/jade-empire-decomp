// Function: je_game_0045bcd0
// Address:  0x0045bcd0 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:10:55.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045bcd0
/*
 * Notes:
 * This destructor tears down a game container object holding two dynamic CArray<T> members (layout: m_nCount at +0x0, m_nAllocated at +0x4, m_pData at +0x8): an integer/value array m_arr04 at offset +0x04 and an owning pointer array m_arr10 at offset +0x10. It first clears m_arr04, then iterates through m_arr10[0..m_nCount-1] using bounds-checked operator[] (which asserts line 0x72b on out-of-range access) and calls delete (destructor + operator delete) on each non-null CItem* element. After clearing m_arr10, the compiler-generated member unwind runs ~CArray() on m_arr10 (EH state 0) and m_arr04 (EH state -1).
 */

typedef int int32_t;

struct CAssertLog {
    void AssertFail(int32_t nLine, const char* szFile, int32_t nFlag);
};

struct CAssertMgr {
    char m_pad0[8];
    CAssertLog* m_pLog08;
};

extern CAssertMgr* g_pAssert;

template <class T>
struct CArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pData;

    ~CArray() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }

    void Clear() {
        if (m_pData != 0) {
            delete[] m_pData;
            m_pData = 0;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }

    T& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pAssert->m_pLog08->AssertFail(0x72b, "array.h", 0);
        }
        return m_pData[nIdx];
    }
};

struct CItem {
    ~CItem();
};

struct CContainer {
    int32_t m_pad00;
    CArray<int32_t> m_arr04;
    CArray<CItem*> m_arr10;

    ~CContainer();
};

CContainer::~CContainer() {
    m_arr04.Clear();
    for (int32_t i = 0; i < m_arr10.m_nCount; ++i) {
        CItem* pItem = m_arr10[i];
        if (pItem != 0) {
            delete pItem;
        }
    }
    m_arr10.Clear();
}

// Function: je_crt_004580c0
// Address:  0x004580c0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:54:31.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004580c0
/*
 * Notes:
 * Default constructor for a 0x1c-byte reference-counted tracker object containing two 12-byte CExoArrayList<int32_t> members at +0x00 (SEH state 0) and +0x10 (SEH state 1) separated by an integer field at +0x0c. After zero-initializing both arrays via their inlined constructors, it increments the global instance counter, calls m_arr00.Allocate(3), sets m_arr00.m_nNum = 3 and m_nField0C = -1, and fills all three slots of m_arr00 with -1 using bounds-checked operator[] (asserting line 0x72b on out-of-range). Finally, if the global instance count is 1 or less (first active instance), it calls InitStatic() to perform one-time initialization before returning this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CAssertLogger {
public:
    void LogAssert(int32_t nLine, const char* szFile, int32_t nFlags);
};

struct CEngineApp {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

extern CEngineApp* g_pEngineApp;
extern int32_t g_nInstanceCount;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nNum;
    int32_t m_nAlloc;
    T* m_pData;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }

    ~CExoArrayList();

    void Allocate(int32_t nSize);

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pEngineApp->m_pLogger->LogAssert(0x72b, "ExoArrayList.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CTrackerObj {
public:
    CExoArrayList<int32_t> m_arr00;
    int32_t m_nField0C;
    CExoArrayList<int32_t> m_arr10;

    void InitStatic();
    CTrackerObj();
};

CTrackerObj::CTrackerObj() {
    ++g_nInstanceCount;
    m_arr00.Allocate(3);
    m_arr00.m_nNum = 3;
    m_nField0C = -1;
    for (int32_t i = 0; i < 3; ++i) {
        m_arr00[i] = -1;
    }
    if (g_nInstanceCount <= 1) {
        InitStatic();
    }
}

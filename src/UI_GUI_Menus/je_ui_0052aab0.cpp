// Function: je_ui_0052aab0
// Address:  0x0052aab0 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:46:05.011Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052aab0
/*
 * Notes:
 * Virtual destructor for a GUI manager/cache object containing five parallel 12-byte dynamic arrays. On entry (SEH state 4), it installs the class vtable and invokes ClearCache(0xffff, 3.402823466e+38f) (passing mask 0xffff and FLT_MAX 0x7f7fffff) to flush all cached entries regardless of age or category. The compiler-generated unwind epilogue then destroys all five embedded dynamic arrays in reverse declaration order (SEH states 3, 2, 1, 0, and -1), freeing each non-null heap buffer stored at offsets +0x40, +0x34, +0x28, +0x1c, and +0x10 via operator delete before restoring the FS:[0] exception chain.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CSimpleArray {
public:
    int32_t m_nNum;
    int32_t m_nAlloc;
    void* m_pData;

    ~CSimpleArray() {
        if (m_pData) {
            delete[] (char*)m_pData;
        }
    }
};

class CGuiFontMgr {
public:
    virtual ~CGuiFontMgr();
    uint32_t m_nField04;
    CSimpleArray m_arr08;
    CSimpleArray m_arr14;
    CSimpleArray m_arr20;
    CSimpleArray m_arr2C;
    CSimpleArray m_arr38;

    void ClearCache(int32_t nFlags, float fMaxAge);
};

CGuiFontMgr::~CGuiFontMgr() {
    ClearCache(0xffff, 3.402823466e+38f);
}

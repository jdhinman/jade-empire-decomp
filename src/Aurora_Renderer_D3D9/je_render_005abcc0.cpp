// Function: je_render_005abcc0
// Address:  0x005abcc0 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:45:43.068Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005abcc0
/*
 * Notes:
 * CRenderNodeDerived::~CRenderNodeDerived is the non-virtual destructor for a 0x7c-byte renderer node derived from the 0x40-byte CRenderBase. It installs an EH guard at state 5, invokes Cleanup() if the leading handle at +0x00 (m_val00) is non-zero, and clears +0x00 to zero. It then iterates over all elements in the pointer array m_arr70 (+0x70), deleting each heap-allocated element via operator delete, and zeroes m_arr70.m_nNum (+0x74). Next, it unwinds all five embedded 12-byte CExoArrayList buffers at +0x70, +0x64, +0x58, +0x4c, and +0x40 across EH states 4..0 (freeing each non-null m_pData via delete[]), resets the EH state to -1, and calls CRenderBase::~CRenderBase. Modders adding pointers to m_arr70 must ensure they are heap-allocated since teardown unconditionally deletes every entry.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CRenderBase {
public:
    uint32_t m_val00;
    uint8_t m_pad04[0x3c];
    ~CRenderBase();
};

template <class T>
class CExoArrayList {
public:
    T* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CRenderNode {
public:
    uint32_t m_pad;
};

class CRenderNodeDerived : public CRenderBase {
public:
    CExoArrayList<uint32_t> m_arr40;
    CExoArrayList<uint32_t> m_arr4C;
    CExoArrayList<uint32_t> m_arr58;
    CExoArrayList<uint32_t> m_arr64;
    CExoArrayList<CRenderNode*> m_arr70;

    void Cleanup();
    ~CRenderNodeDerived();
};

CRenderNodeDerived::~CRenderNodeDerived() {
    if (m_val00 != 0) {
        Cleanup();
    }
    m_val00 = 0;
    for (int32_t i = 0; i < m_arr70.m_nNum; ++i) {
        delete m_arr70.m_pData[i];
    }
    m_arr70.m_nNum = 0;
}

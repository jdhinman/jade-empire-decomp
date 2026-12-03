// Function: je_render_005ee700
// Address:  0x005ee700 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:48:29.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ee700
/*
 * Notes:
 * Destructor for a renderer link container wrapping a CExoArrayList<CLinkItem*> at offset +0x00 (m_pData at +0x00, m_nNum at +0x04, m_nAlloc at +0x08). On entry (SEH state 0), it iterates backwards from m_nNum - 1 down to 0, invoking CLinkItem::SetOwner(0) to clear the back-pointer at offset +0x00 of each referenced item so detached items do not hold dangling container pointers. Next, it runs the inlined CExoArrayList::Allocate(0) routine, which computes the branchless min(m_nNum, 0) copy count, zeroes m_nAlloc and m_pData, frees the old buffer via operator delete if non-null, and sets m_nNum to 0. Finally, it transitions to SEH state -1 and runs the inlined ~CExoArrayList() buffer cleanup before returning.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CLinkItem {
    void* m_pOwner;
    void SetOwner(void* p) { m_pOwner = p; }
};

template <typename T>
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

    void Allocate(int32_t nSize) {
        T* pOld = m_pData;
        int32_t nCopy = (m_nNum > nSize) ? nSize : m_nNum;
        m_nAlloc = nSize;
        if (nSize > 0) {
            m_pData = new T[nSize];
        } else {
            m_pData = 0;
        }
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nNum = nSize;
    }
};

class CLinkContainer {
public:
    CExoArrayList<CLinkItem*> m_list;

    ~CLinkContainer();
};

CLinkContainer::~CLinkContainer() {
    for (int32_t i = m_list.m_nNum - 1; i >= 0; --i) {
        m_list.m_pData[i]->SetOwner(0);
    }
    m_list.Allocate(0);
}

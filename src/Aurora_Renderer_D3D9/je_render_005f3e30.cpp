// Function: je_render_005f3e30
// Address:  0x005f3e30 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:49:08.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3e30
/*
 * Notes:
 * Destructor for a second template instantiation of the Aurora renderer node-link container (mirroring je_render_005ee700) that holds a CExoArrayList<CNodeLink*> at offset +0x00. On entry (SEH state 0), it loops backwards from m_nNum - 1 down to 0, calling CNodeLink::SetOwner(0) to clear each child link back-pointer at offset +0x00. It then executes the inlined CExoArrayList::Allocate(0) method, which computes the branchless min(m_nNum, 0) copy count, zeroes m_nAlloc and m_pData, frees the previous pointer buffer via operator delete if non-null, and sets m_nNum to 0. Finally, it transitions to SEH state -1 and runs the inlined ~CExoArrayList() cleanup.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CNodeLink {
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

class CNodeLinkContainer {
public:
    CExoArrayList<CNodeLink*> m_list;

    ~CNodeLinkContainer();
};

CNodeLinkContainer::~CNodeLinkContainer() {
    for (int32_t i = m_list.m_nNum - 1; i >= 0; --i) {
        m_list.m_pData[i]->SetOwner(0);
    }
    m_list.Allocate(0);
}

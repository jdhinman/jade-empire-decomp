// Function: je_render_0060da10
// Address:  0x0060da10 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:03:14.389Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060da10
/*
 * Notes:
 * This derived renderer virtual destructor tears down a scene/resource handle that is tracked in two external containers. If m_pObj0C (+0x0c) is non-null, it scans m_pOwner14 (+0x14) -> m_list268 (+0x268 data, +0x26c count) from back to front, removing every matching pointer via an inlined shift-left DelIndex loop, and then releases m_pObj0C via FreeObj0C. Next, its embedded CWrap10 member at +0x10 unlinks itself from m_pNode->m_list04 (+0x04) via a non-throwing Remove call. Finally, the inlined CBase destructor restores the base vtable and deletes m_pSub08 (+0x08) if non-null.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CSub08 {
    ~CSub08();
    static void operator delete(void* p);
};

struct CBase {
    int32_t m_pad04;
    CSub08* m_pSub08;

    virtual ~CBase() {
        if (m_pSub08 != 0) {
            delete m_pSub08;
        }
    }
};

struct CWrap10;

struct CNodeList {
    void Remove(CWrap10* const& item) throw();
};

struct CNode {
    int32_t m_pad00;
    CNodeList m_list04;
};

struct CWrap10 {
    CNode* m_pNode;

    ~CWrap10() {
        if (m_pNode != 0) {
            CNodeList* pList = &m_pNode->m_list04;
            pList->Remove(this);
        }
    }
};

struct CPtrArray {
    void** m_pData;
    int32_t m_nCount;
};

struct COwner {
    char m_pad0[0x268];
    CPtrArray m_list268;

    __forceinline void DelIndex(int32_t i) {
        int32_t j = i;
        if (i < --m_list268.m_nCount) {
            do {
                m_list268.m_pData[j] = m_list268.m_pData[j + 1];
                ++j;
            } while (j < m_list268.m_nCount);
        }
    }
};

extern void __cdecl FreeObj0C(void* pObj);

struct CDerived : public CBase {
    void* m_pObj0C;
    CWrap10 m_wrap10;
    COwner* m_pOwner14;

    virtual ~CDerived();
};

CDerived::~CDerived() {
    if (m_pObj0C != 0) {
        int32_t i = m_pOwner14->m_list268.m_nCount;
        while (i != 0) {
            --i;
            if (m_pOwner14->m_list268.m_pData[i] == m_pObj0C) {
                m_pOwner14->DelIndex(i);
            }
        }
        FreeObj0C(m_pObj0C);
    }
}

// Function: je_crt_004f6930
// Address:  0x004f6930 (216 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:21:28.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f6930
/*
 * Notes:
 * CComplexSceneObject::Clear releases all dynamically owned sub-objects and resets state fields for a derived BioWare Aurora scene object. It begins by calling CBaseSceneObject::ClearBase() on this to tear down base-class resources, then resets m_nSelectedIndex (this+0x3a8) and m_nHighlightIndex (this+0x3ac) to -1.
 * 
 * Next, it iterates from 0 to m_aEntries.m_nNum (this+0x368) over the embedded CExoArrayList<CEntryItem*> at this+0x368..0x370. Each access invokes CExoArrayList::operator[], which performs a bounds check asserting through g_pExoBase->m_pDebug->Assert at ../commoninclude\exobase.h line 0x72b on out-of-range indices, and deletes each non-null CEntryItem* via its virtual deleting destructor at vtable slot 0. After deleting all entries, m_aEntries.Clear() frees m_pElements (+0x370) via operator delete[], zeroes m_pElements and m_nAllocated (+0x36c), and resets m_nNum (+0x368) to 0.
 * 
 * Finally, it deletes m_pVisual (this+0x300, virtual destructor at vtable slot 1, offset +0x4) and nulls it, deletes m_pController (this+0x39c, virtual destructor at vtable slot 0) and nulls it, clears m_nState (+0x380) to 0, and resets m_nActiveId (+0x378) to -1. MSVC 7.1 (/O2) caches zero in ebx across the entire cleanup path and interleaves pointer nulling with the subsequent null checks.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Clear() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nNum = 0;
    }
};

class CEntryItem {
public:
    virtual ~CEntryItem();
};

class CVisualResource {
public:
    virtual void Release();
    virtual ~CVisualResource();
};

class CSubController {
public:
    virtual ~CSubController();
};

class CBaseSceneObject {
public:
    void ClearBase();
};

class CComplexSceneObject : public CBaseSceneObject {
public:
    unsigned char m_pad00[0x300];
    CVisualResource* m_pVisual;
    unsigned char m_pad304[0x64];
    CExoArrayList<CEntryItem*> m_aEntries;
    unsigned char m_pad374[0x4];
    int m_nActiveId;
    unsigned char m_pad37C[0x4];
    int m_nState;
    unsigned char m_pad384[0x18];
    CSubController* m_pController;
    unsigned char m_pad3A0[0x8];
    int m_nSelectedIndex;
    int m_nHighlightIndex;

    void Clear();
};

void CComplexSceneObject::Clear() {
    ClearBase();
    m_nSelectedIndex = -1;
    m_nHighlightIndex = -1;
    for (int i = 0; i < m_aEntries.m_nNum; i++) {
        delete m_aEntries[i];
    }
    m_aEntries.Clear();
    if (m_pVisual) {
        delete m_pVisual;
    }
    m_pVisual = 0;
    if (m_pController) {
        delete m_pController;
    }
    m_pController = 0;
    m_nState = 0;
    m_nActiveId = -1;
}

// Function: je_render_005b29f0
// Address:  0x005b29f0 (322 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:16:36.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b29f0
/*
 * Notes:
 * Implements CAurSceneGroup::~CAurSceneGroup() in Aurora_Renderer_D3D9.cpp, the virtual destructor for an Aurora renderer group node that detaches all child items from their owning group before releasing its array storage.
 * 
 * Class Layout & Key Offsets:
 * - Base class CAurObject (+0x0..+0xb7) provides a virtual destructor ~CAurObject().
 * - Derived member CExoArrayList<CAurSceneItem*> m_aItems at +0xb8 stores T* m_pElements (+0xb8), int m_nCount (+0xbc), and int m_nAllocated (+0xc0).
 * - Each CAurSceneItem stores its parent group pointer CAurSceneGroup* m_pGroup at +0x0.
 * 
 * Algorithm & Side Effects:
 * - Restores the CAurSceneGroup vftable and enters C++ EH state 1.
 * - Iterates backwards from m_aItems.m_nCount - 1 down to 0: for each child pItem, if pItem->m_pGroup is non-null, removes pItem from pItem->m_pGroup->m_aItems via IndexOf + Remove (shifting trailing pointers left and decrementing m_nCount), then clears pItem->m_pGroup = 0.
 * - Releases the backing array by calling m_aItems.Allocate(0) and resetting m_aItems.m_nCount = 0.
 * - Transitions to EH state 0 to run ~CExoArrayList() (conditionally freeing m_pElements) and EH state -1 to invoke base ~CAurObject().
 * 
 * Codegen Notes:
 * - Calling m_aItems.Allocate(0) and m_aItems.m_nCount = 0 directly in the destructor (without an extra Clear wrapper) matches all 95 instructions under MSVC 7.1 /O2 /G7 with 0 stack delta.
 */

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    int IndexOf(T elem) {
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void Remove(T elem) {
        int nIdx = IndexOf(elem);
        m_nCount--;
        for (int i = nIdx; i < m_nCount; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    void Allocate(int nSize) {
        T* pOld = m_pElements;
        m_nAllocated = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int nCopy = (m_nCount > nSize) ? nSize : m_nCount;
        for (int i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
    }
};

class CAurSceneGroup;

class CAurSceneItem {
public:
    CAurSceneGroup* m_pGroup;
};

class CAurObject {
public:
    unsigned char m_pad04[0xb4];

    virtual ~CAurObject();
};

class CAurSceneGroup : public CAurObject {
public:
    CExoArrayList<CAurSceneItem*> m_aItems; // 0xb8

    virtual ~CAurSceneGroup();
};

CAurSceneGroup::~CAurSceneGroup() {
    for (int i = m_aItems.m_nCount - 1; i >= 0; i--) {
        CAurSceneItem* pItem = m_aItems.m_pElements[i];
        if (pItem->m_pGroup != 0) {
            pItem->m_pGroup->m_aItems.Remove(pItem);
        }
        pItem->m_pGroup = 0;
    }
    m_aItems.Allocate(0);
    m_aItems.m_nCount = 0;
}

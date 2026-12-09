// Function: je_render_00622570
// Address:  0x00622570 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:56:45.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00622570
/*
 * Notes:
 * Member function CModelNode::ClearSubData() in the render/model node subsystem (0x00622570, 198 bytes, __thiscall, 0-byte local frame).
 * 
 * Role and Algorithm:
 * Releases all dynamically allocated sub-items owned by this->m_pSubData (offset 0xA8) and destroys the sub-data object itself. If m_pSubData is non-null:
 * 1. Iterates i from 0 to m_pSubData->m_aItems.m_nCount - 1 (CExoArrayList<SSubItem*> at offset 0x90 of CNodeSubData: m_pData at 0x90, m_nCount at 0x94, m_nCapacity at 0x98) and calls operator delete (0x006b2306) on each SSubItem* element.
 * 2. Calls CExoArrayList<SSubItem*>::Allocate(0) (inlined), which resets m_nCapacity and m_pData to 0, computes the branchless copy count min(0, oldCount) via setg/sub/and, runs the copy loop if positive, calls operator delete[] (0x006b423a) on the old buffer if non-null, and sets m_nCount = nNewCapacity (0).
 * 3. If m_pSubData is non-null, invokes its destructor CNodeSubData::~CNodeSubData() (0x005aba50) and frees it with operator delete (0x006b2306), then clears this->m_pSubData to NULL.
 * 
 * Compiler Codegen Notes:
 * Setting m_nCount = nNewCapacity (0) inside Allocate(0) lets MSVC 7.1 keep ebp = 0 across the whole function, shrink-wrap push ebx/pop ebx strictly around the inner copy loop, and leave the old pointer in edx across the copy.
 */

template <typename T>
class CExoArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity) {
        T* pOld = m_pData;
        m_nCapacity = nNewCapacity;
        if (nNewCapacity > 0) {
            m_pData = new T[nNewCapacity];
        } else {
            m_pData = 0;
        }
        int nCopy = (m_nCapacity < m_nCount) ? m_nCapacity : m_nCount;
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nCount = nNewCapacity;
    }
};

struct SSubItem {
    int m_nData;
};

class CNodeSubData {
public:
    unsigned char m_pad00[0x90];
    CExoArrayList<SSubItem*> m_aItems;

    ~CNodeSubData();
};

class CModelNode {
public:
    unsigned char m_pad00[0xa8];
    CNodeSubData* m_pSubData;

    void ClearSubData();
};

void CModelNode::ClearSubData() {
    if (m_pSubData) {
        for (int i = 0; i < m_pSubData->m_aItems.m_nCount; ++i) {
            delete m_pSubData->m_aItems.m_pData[i];
        }
        m_pSubData->m_aItems.Allocate(0);
    }

    if (m_pSubData) {
        delete m_pSubData;
    }
    m_pSubData = 0;
}

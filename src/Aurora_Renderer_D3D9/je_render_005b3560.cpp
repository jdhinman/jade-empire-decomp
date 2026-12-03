// Function: je_render_005b3560
// Address:  0x005b3560 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:49:08.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3560
/*
 * Notes:
 * This renderer model method extracts pointers to sub-structures at offset +0x120 from scene graph nodes that carry both flag bits 0x01 and 0x20 (trimesh/geometry node flags). It retrieves the root node from this->m_pSub44 (+0x44) -> m_pRoot28 (+0x28), flattens the node tree into a stack-allocated CExoArrayList<CNode*> via CollectNodes, and clears the caller-provided output list via SetSize(0). It then iterates over every collected node, checks (m_nFlags & 0x21) == 0x21, verifies m_pSubF4 (+0xf4) is non-null, and appends &pSub->m_field120 to pOutList before freeing the temporary node array.
 */

typedef int int32_t;

template <class T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    CExoArrayList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pData = 0;
    }

    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }

    void Allocate(int32_t nSize) {
        T* pOld = m_pData;
        int32_t nCopy = nSize < m_nCount ? nSize : m_nCount;
        if (nSize != 0) {
            m_pData = new T[nSize];
            if (m_pData != 0) {
                m_nAllocated = nSize;
            } else {
                m_pData = pOld;
                return;
            }
        } else {
            m_nAllocated = 0;
            m_pData = 0;
        }
        for (int32_t i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
    }

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    void Add(T item);
};

struct CSubF4 {
    char m_pad0[0x120];
    int32_t m_field120;
};

struct CNode {
    int32_t m_nFlags;
    char m_pad4[0xf0];
    CSubF4* m_pSubF4;
};

struct CSub44 {
    char m_pad0[0x28];
    void* m_pRoot28;
};

extern void __cdecl CollectNodes(void* pRoot, CExoArrayList<CNode*>* pOut);

struct CModel {
    char m_pad0[0x44];
    CSub44* m_pSub44;

    void GetTaggedEntries(CExoArrayList<void*>* pOutList);
};

void CModel::GetTaggedEntries(CExoArrayList<void*>* pOutList) {
    CExoArrayList<CNode*> nodes;
    CollectNodes(m_pSub44->m_pRoot28, &nodes);
    pOutList->SetSize(0);
    for (int32_t i = 0; i < nodes.m_nCount; ++i) {
        CNode* pNode = nodes.m_pData[i];
        if ((pNode->m_nFlags & 0x21) == 0x21) {
            CSubF4* pSub = pNode->m_pSubF4;
            if (pSub != 0) {
                pOutList->Add(&pSub->m_field120);
            }
        }
    }
}

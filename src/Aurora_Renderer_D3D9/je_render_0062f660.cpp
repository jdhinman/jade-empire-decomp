// Function: je_render_0062f660
// Address:  0x0062f660 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:15:06.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062f660
/*
 * Notes:
 * CAurModelNodeMap::BuildNodeTable walks the Aurora model node tree and fills m_nodes so each node index maps to its CAurNode pointer. this holds CExoArrayList at +0 (data/count/capacity) and the root owner at +0x0c. If the owner is null the function returns after destroying an empty queue. Otherwise it queues owner->+0x6c, then repeatedly pops the front node, reads a signed short index from node->+0x04->+0x04, grows m_nodes to index+8 with zero fill when needed, stores the node, enqueues each child from +0x2c/+0x30, and shifts the queue left. Queue growth starts at 8 and doubles. The local queue destructor frees the buffer with operator delete. Used by the model-node map constructor at 0x0062f8e0.
 */

extern void* __cdecl AllocArray(unsigned int nBytes);
extern void __cdecl FreeArray(void* pMem);

struct CAurNodeHeader {
    unsigned char m_pad00[4];
    short m_nIndex;
};

struct CAurNode {
    unsigned char m_pad00[4];
    CAurNodeHeader* m_pHeader;
    unsigned char m_pad08[0x24];
    CAurNode** m_ppChildren;
    int m_nChildren;
    unsigned char m_pad34[0x38];
    CAurNode* m_pSelf;
};

template <typename T>
class CExoArrayList {
public:
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    CExoArrayList() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
    }

    ~CExoArrayList() {
        if (m_pData) {
            ::operator delete(m_pData);
        }
    }

    void Allocate(int nNewCapacity);
    void Add(const T& value);
    void DelIndex(int nIndex);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nNewCapacity) {
    T* pOldData = m_pData;
    int nCount = (nNewCapacity < m_nCount) ? nNewCapacity : m_nCount;
    if (nNewCapacity != 0) {
        m_pData = (T*)AllocArray(nNewCapacity * sizeof(T));
        if (m_pData) {
            m_nCapacity = nNewCapacity;
        } else {
            m_pData = pOldData;
            return;
        }
    } else {
        m_nCapacity = 0;
        m_pData = 0;
    }
    for (int i = 0; i < nCount; i++) {
        m_pData[i] = pOldData[i];
    }
    if (pOldData) {
        FreeArray(pOldData);
    }
}

template <typename T>
void CExoArrayList<T>::Add(const T& value) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
    }
    m_pData[m_nCount] = value;
    m_nCount++;
}

template <typename T>
void CExoArrayList<T>::DelIndex(int nIndex) {
    m_nCount--;
    for (int i = nIndex; i < m_nCount; ++i) {
        m_pData[i] = m_pData[i + 1];
    }
}

class CAurModelNodeMap {
public:
    CExoArrayList<CAurNode*> m_nodes;
    CAurNode* m_pRootOwner;

    void BuildNodeTable();
};

void CAurModelNodeMap::BuildNodeTable() {
    CExoArrayList<CAurNode*> queue;
    CAurNode* pOwner = m_pRootOwner;
    if (pOwner != 0) {
        queue.Add(pOwner->m_pSelf);
        while (queue.m_nCount != 0) {
            CAurNode* pNode = queue.m_pData[0];
            int nIndex = pNode->m_pHeader->m_nIndex;
            int nOldCount = m_nodes.m_nCount;
            if (nIndex >= nOldCount) {
                m_nodes.Allocate(nIndex + 8);
                m_nodes.m_nCount = nIndex + 8;
                for (int i = nOldCount; i < m_nodes.m_nCount; ++i) {
                    m_nodes.m_pData[i] = 0;
                }
            }
            m_nodes.m_pData[nIndex] = pNode;
            for (int i = 0; i < pNode->m_nChildren; ++i) {
                queue.Add(pNode->m_ppChildren[i]);
            }
            queue.DelIndex(0);
        }
    }
}

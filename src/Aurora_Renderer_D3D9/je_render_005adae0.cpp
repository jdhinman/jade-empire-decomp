// Function: je_render_005adae0
// Address:  0x005adae0 (430 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:33:16.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005adae0
/*
 * Notes:
 * CAurModel::TraverseNodes performs a breadth-first traversal of a D3D9 Aurora model's node hierarchy and dispatches a mode-selected virtual collection callback on every visited node. Inherited across multiple model/geometry vtables in Aurora_Renderer_D3D9.cpp, it takes `nTraversalMode` (`int`) and `pContext` (`void*`) via `__thiscall` (`ret 0x8`).
 * 
 * Key structures and offsets:
 * - `CAurModel::m_pRootNode` (`+0x6c`): root `CAurNode*` pushed onto the traversal queue first.
 * - `CAurNode::m_children` (`+0x2c`): `CExoArrayList<CAurNode*>` (`m_pElements` at `+0x2c`, `m_nNumElements` at `+0x30`, `m_nArraySize` at `+0x34`).
 * - `CAurNode` virtual slots `+0x2c` (mode 1, `CollectRenderPassB`) and `+0x30` (mode 0, `CollectRenderPassA`): each receives `(&primaryList, &secondaryList, pContext)`.
 * 
 * Algorithm & invariants:
 * 1. Constructs three local `CExoArrayList` containers protected by C++ EH unwind states: `nodeQueue` pre-allocated with capacity 36 (`0x24`), plus empty `primaryList` and `secondaryList`.
 * 2. Enqueues `m_pRootNode` and loops while `nodeQueue.m_nNumElements != 0`, popping index 0 via `DelIndex(0)` (left-shifting remaining pointers), appending every child in `pNode->m_children`, and switching on `nTraversalMode` (`0` -> vtable `+0x30`, `1` -> vtable `+0x2c`; other modes traverse without invoking a callback).
 * 3. Unwinds and frees all three lists' heap buffers on exit.
 * 
 * Codegen note: Defining `CExoArrayList<T>::Allocate` in the translation unit allows MSVC 7.1 escape analysis to prove `nodeQueue` does not escape, keeping `m_pElements` in `ebp`, `m_nNumElements` in `esi`, and `m_nArraySize` in `ecx` across both the `DelIndex` shift loop and virtual dispatch.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    CExoArrayList(int nInitialSize = 0) {
        m_nNumElements = 0;
        m_nArraySize = 0;
        m_pElements = 0;
        if (nInitialSize > 0) {
            Allocate(nInitialSize);
        }
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    void Allocate(int nSize) {
        T* pOld = m_pElements;
        int nCopy = m_nNumElements;
        if (nSize < nCopy) {
            nCopy = nSize;
        }
        if (nSize != 0) {
            m_pElements = new T[nSize];
            if (m_pElements != 0) {
                m_nArraySize = nSize;
            } else {
                m_pElements = pOld;
                return;
            }
        } else {
            m_nArraySize = 0;
            m_pElements = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
    }

    void Add(const T& element) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements++] = element;
    }

    void DelIndex(int nIndex) {
        m_nNumElements--;
        for (int i = nIndex; i < m_nNumElements; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

class CAurNode {
public:
    virtual void NodeMethod0() = 0;
    virtual void NodeMethod1() = 0;
    virtual void NodeMethod2() = 0;
    virtual void NodeMethod3() = 0;
    virtual void NodeMethod4() = 0;
    virtual void NodeMethod5() = 0;
    virtual void NodeMethod6() = 0;
    virtual void NodeMethod7() = 0;
    virtual void NodeMethod8() = 0;
    virtual void NodeMethod9() = 0;
    virtual void NodeMethod10() = 0;
    virtual void CollectRenderPassB(CExoArrayList<void*>* pListA, CExoArrayList<void*>* pListB, void* pContext) = 0;
    virtual void CollectRenderPassA(CExoArrayList<void*>* pListA, CExoArrayList<void*>* pListB, void* pContext) = 0;

    unsigned char m_padBase[0x28];
    CExoArrayList<CAurNode*> m_children;
};

class CAurModel {
public:
    unsigned char m_padModel[0x6c];
    CAurNode* m_pRootNode;

    void TraverseNodes(int nTraversalMode, void* pContext);
};

void CAurModel::TraverseNodes(int nTraversalMode, void* pContext) {
    CExoArrayList<CAurNode*> nodeQueue(36);
    CExoArrayList<void*> primaryList;
    CExoArrayList<void*> secondaryList;

    nodeQueue.Add(m_pRootNode);

    while (nodeQueue.m_nNumElements != 0) {
        CAurNode* pNode = nodeQueue.m_pElements[0];
        nodeQueue.DelIndex(0);

        for (int i = 0; i < pNode->m_children.m_nNumElements; i++) {
            nodeQueue.Add(pNode->m_children.m_pElements[i]);
        }

        switch (nTraversalMode) {
            case 0:
                pNode->CollectRenderPassA(&primaryList, &secondaryList, pContext);
                break;
            case 1:
                pNode->CollectRenderPassB(&primaryList, &secondaryList, pContext);
                break;
        }
    }
}

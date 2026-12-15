// Function: je_render_005adc90
// Address:  0x005adc90 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:20:53.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005adc90
/*
 * Notes:
 * Implements CAurModel::ReleaseMeshRenderData, which performs a breadth-first traversal of an Aurora model's node hierarchy to collect and free all unique CAurRenderData objects attached to mesh nodes.
 * 
 * Parameters & Layout:
 * - __thiscall on CAurModel taking no arguments (ret 0).
 * - CAurModel::m_pRootNode is at +0x6C.
 * - CAurNode exposes virtual AsMeshNode() at vtable slot +0x54 and stores its child list CExoArrayList<CAurNode*> m_aChildren at +0x2C (m_pElements +0x2C, m_nNumElements +0x30).
 * - CAurMeshNode stores CAurRenderData* m_pRenderData at +0x70.
 * 
 * Algorithm & Side Effects:
 * - Allocates two local CExoArrayList containers (guarded by SEH): aNodeQueue pre-allocated to 36 (0x24) entries, and an empty aDeferredDeletes list.
 * - Enqueues m_pRootNode into aNodeQueue and loops while aNodeQueue.m_nNumElements != 0: pops index 0 (shifting remaining elements left via DelIndex(0)), appends all children of the current node, queries AsMeshNode(), and if the returned mesh node has a non-null m_pRenderData pointer, adds it via AddUnique to aDeferredDeletes and zeroes m_pRenderData.
 * - After traversal completes, iterates over aDeferredDeletes and invokes operator delete (calling non-virtual ~CAurRenderData + free) on each unique render data object, then destroys both lists.
 * 
 * Compiler Notes:
 * - Defining CExoArrayList<T>::Allocate and AddUnique bodies in the same TU allows MSVC 7.1 same-TU escape/alias analysis to prove aNodeQueue and aDeferredDeletes do not escape, enregistering m_pElements (EBX/EDI) and m_nNumElements (ESI) across the BFS loop and virtual call.
 */

#include "je_common.h"

class CAurRenderData {
public:
    ~CAurRenderData();
};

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

    __declspec(noinline) void Allocate(int nSize) {
        T* pOld = m_pElements;
        int nCount = m_nNumElements;
        if (nSize < nCount) {
            nCount = nSize;
        }
        if (nSize) {
            m_pElements = new T[nSize];
            for (int i = 0; i < nCount; ++i) {
                m_pElements[i] = pOld[i];
            }
        } else {
            m_pElements = 0;
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nArraySize = nSize;
    }

    void Add(const T& item) {
        if (m_nNumElements == m_nArraySize) {
            int nNew = m_nArraySize * 2;
            if (m_nArraySize == 0) {
                nNew = 8;
            }
            Allocate(nNew);
        }
        m_pElements[m_nNumElements] = item;
        m_nNumElements++;
    }

    __declspec(noinline) void AddUnique(const T& item) {
        for (int i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == item) {
                return;
            }
        }
        Add(item);
    }

    void DelIndex(int nIndex) {
        --m_nNumElements;
        for (int i = nIndex; i < m_nNumElements; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

class CAurMeshNode {
public:
    unsigned char m_pad00[0x70];
    CAurRenderData* m_pRenderData;
};

class CAurNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual CAurMeshNode* AsMeshNode();

    unsigned char m_pad04[0x28];
    CExoArrayList<CAurNode*> m_aChildren;
};

class CAurModel {
public:
    unsigned char m_pad00[0x6C];
    CAurNode* m_pRootNode;

    void ReleaseMeshRenderData();
};

void CAurModel::ReleaseMeshRenderData() {
    CExoArrayList<CAurNode*> aNodeQueue(0x24);
    CExoArrayList<CAurRenderData*> aDeferredDeletes;

    aNodeQueue.Add(m_pRootNode);
    while (aNodeQueue.m_nNumElements != 0) {
        CAurNode* pNode = aNodeQueue.m_pElements[0];
        aNodeQueue.DelIndex(0);

        for (int i = 0; i < pNode->m_aChildren.m_nNumElements; ++i) {
            aNodeQueue.Add(pNode->m_aChildren.m_pElements[i]);
        }

        CAurMeshNode* pMesh = pNode->AsMeshNode();
        if (pMesh && pMesh->m_pRenderData) {
            aDeferredDeletes.AddUnique(pMesh->m_pRenderData);
            pMesh->m_pRenderData = 0;
        }
    }

    for (int i = 0; i < aDeferredDeletes.m_nNumElements; ++i) {
        delete aDeferredDeletes.m_pElements[i];
    }
}

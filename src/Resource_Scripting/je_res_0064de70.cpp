// Function: je_res_0064de70
// Address:  0x0064de70 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:21:24.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064de70
/*
 * Notes:
 * CSceneQueryProcessor::ExecuteQuery(void* pArg0, void* pArg1, void* pArg2, int nMaxCount, void* pArg4, CQueryResult* pResult) runs a scene/object query and submits tracked object pointers to the processor callback.
 * 
 * Parameters & Layout:
 * - this (ECX): CSceneQueryProcessor with virtual methods PrepareQuery (vtable+0x20), BeginQuery (+0x24), FillQueryResult (+0x28), and SubmitResults (+0x10); holds CTrackedObject** m_pObjects at +0x24 and int m_nObjectCount at +0x28.
 * - pResult: optional caller-supplied CQueryResult (m_pElements at +0x04, m_nStartIndex at +0x08, m_nCount at +0x0C).
 * - CTrackedObject holds a CExoArrayListSimple<CTrackedPtr*> m_aBackRefs at +0xB8 (m_pElements +0xB8, m_nCount +0xBC, m_nAllocated +0xC0).
 * 
 * Behavior:
 * 1. Invokes PrepareQuery(pArg0, pArg1) and BeginQuery(pArg0).
 * 2. If pResult is non-null, calls FillQueryResult(pArg2, nMaxCount, pArg4, pResult) and SubmitResults(pResult->m_pElements, pResult->m_nStartIndex, pResult->m_nCount), then returns.
 * 3. Otherwise constructs a local CExoArrayListTracked<CTrackedPtr>, clamps nCount = min(nMaxCount, m_nObjectCount), allocates nCount elements, and assigns m_pObjects[i] into pDst[i], updating each object's back-reference list (removing from old target via IndexOf+shift and adding to new target with capacity doubling from 8). Calls SubmitResults(aTemp.m_pElements, 0, nCount) and destroys the temporary array via __ehvec_dtor + operator delete.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) inlines CTrackedPtr::operator=, IndexOf, Remove, and Add; caching CTrackedPtr* pDst = aTemp.m_pElements enables edi pointer induction across the loop.
 */

#include <stddef.h>

template <typename T>
struct CExoArrayListSimple {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    __forceinline void Add(T elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }

    __forceinline int IndexOf(T elem) {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(T elem) {
        int nIndex = IndexOf(elem);
        --m_nCount;
        for (int i = nIndex; i < m_nCount; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }
};

struct CTrackedPtr;

struct CTrackedObject {
    unsigned char m_pad00[0xb8];
    CExoArrayListSimple<CTrackedPtr*> m_aBackRefs;
};

struct CTrackedPtr {
    CTrackedObject* m_pObject;

    ~CTrackedPtr();

    __forceinline CTrackedPtr& operator=(CTrackedObject* pNew) {
        if (m_pObject != NULL) {
            m_pObject->m_aBackRefs.Remove(this);
        }
        m_pObject = pNew;
        if (pNew != NULL) {
            pNew->m_aBackRefs.Add(this);
        }
        return *this;
    }
};

template <typename T>
struct CExoArrayListTracked {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    CExoArrayListTracked() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = NULL;
        Allocate(0);
    }

    ~CExoArrayListTracked() {
        if (m_pElements != NULL) {
            delete[] m_pElements;
        }
    }
};

struct CQueryResult {
    unsigned char m_pad00[0x04];
    CTrackedPtr* m_pElements;
    int m_nStartIndex;
    int m_nCount;
};

class CSceneQueryProcessor {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void SubmitResults(CTrackedPtr* pElements, int nStartIndex, int nCount);
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void PrepareQuery(void* pArg0, void* pArg1);
    virtual void BeginQuery(void* pArg0);
    virtual void FillQueryResult(void* pArg2, int nMaxCount, void* pArg4, CQueryResult* pResult);

    unsigned char m_pad04[0x20];
    CTrackedObject** m_pObjects;
    int m_nObjectCount;

    void ExecuteQuery(void* pArg0, void* pArg1, void* pArg2, int nMaxCount, void* pArg4, CQueryResult* pResult);
};

void CSceneQueryProcessor::ExecuteQuery(void* pArg0, void* pArg1, void* pArg2, int nMaxCount, void* pArg4, CQueryResult* pResult) {
    PrepareQuery(pArg0, pArg1);
    BeginQuery(pArg0);

    if (pResult != NULL) {
        FillQueryResult(pArg2, nMaxCount, pArg4, pResult);
        SubmitResults(pResult->m_pElements, pResult->m_nStartIndex, pResult->m_nCount);
        return;
    }

    CExoArrayListTracked<CTrackedPtr> aTemp;
    int nCount = nMaxCount;
    if (nCount >= m_nObjectCount) {
        nCount = m_nObjectCount;
    }
    aTemp.Allocate(nCount);
    aTemp.m_nCount = nCount;

    CTrackedPtr* pDst = aTemp.m_pElements;
    for (int i = 0; i < nCount; ++i) {
        pDst[i] = m_pObjects[i];
    }

    SubmitResults(aTemp.m_pElements, 0, nCount);
}

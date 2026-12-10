// Function: je_render_005ec020
// Address:  0x005ec020 (1532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:54:21.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ec020
/*
 * Notes:
 * Subsystem & Role:
 * CAuroraRender::SortTranslucentMeshes is the back-to-front depth-sorting pipeline for translucent/alpha-blended render meshes in the Jade Empire Aurora D3D9 renderer. It groups translucent meshes by parent model or spatial cluster before sorting buckets and rewriting the caller's render list in draw order.
 * 
 * Parameters & Key Offsets:
 * - arrMeshes (CExoArrayList<CRenderMesh*>&): in-place array of translucent mesh pointers (m_pElements at +0x00, m_nCount at +0x04, m_nAllocated at +0x08).
 * - CRenderMesh::m_pModel (+0x38): non-null when the mesh belongs to a multi-part model that must sort as a cohesive group.
 * - CRenderCamera (g_pRenderCamera): world position at +0x7c copied into g_vSortCamPos, and virtual GetForwardVector() (+0x34) copied into g_vSortCamDir for comparator distance projection.
 * - CSortBucket interface: pure virtual base (~CSortBucket at +0x00, GetCenter at +0x04, GetMeshes at +0x08, GetMeshCount at +0x0c, SortInternal at +0x10, AddMesh at +0x18, GetModelKey at +0x1c) implemented by CModelSortGroup (0x24 B), CClusterSortGroup (0x1c B), and CSingleMeshSortItem (0x14 B).
 * 
 * Algorithm & Side Effects:
 * 1. If g_bSimpleAlphaSort is set, falls back to a flat qsort with CompareMeshSimple and returns immediately.
 * 2. Snapshots camera position and forward vector into global sort state.
 * 3. Partitions arrMeshes into model-keyed CModelSortGroup buckets (arrGroups) for meshes with non-null m_pModel, and standalone CSingleMeshSortItem entries (arrItems) for ungrouped meshes.
 * 4. Collects center positions from arrItems into arrPositions and runs spatial clustering (ClusterSortPositions with radius 0.1f) to produce cluster centers (arrCenters) and per-item cluster indices (arrClusterIds).
 * 5. Instantiates CClusterSortGroup buckets (arrClusters), transfers each item's mesh into its assigned cluster via AddMesh, and deletes the temporary CSingleMeshSortItem objects.
 * 6. Merges arrClusters and arrGroups into arrAllBuckets (pre-allocated to their combined size), sorts buckets via qsort(CompareSortBucket), invokes SortInternal() on every bucket, flattens all sorted mesh pointers back into arrMeshes, and frees every non-null, non-sentinel (0xdddddddd) bucket.
 * 
 * Compiler Codegen Notes:
 * Defining CExoArrayList<T>::Allocate in the same translation unit lets MSVC 7.1 prove that local array addresses do not escape globally, enregistering array counts/pointers across virtual calls and qsort. Making CSortBucket a pure interface with an inline virtual destructor and initializing CExoArrayList::m_arrMeshes via an optional-allocation default constructor reproduces the exact 12-state SEH unwind table (0..11) and 0x70-byte stack frame across all 473 instructions.
 */

#include <stdlib.h>

struct CVector {
    float x;
    float y;
    float z;
};

struct CRenderMesh {
    unsigned char m_pad00[0x38];
    void* m_pModel;                     // +0x38
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    CExoArrayList() {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        InitOptional(0);
    }
    CExoArrayList(int nInitialSize) {
        m_nCount = 0;
        m_nAllocated = 0;
        m_pElements = 0;
        Allocate(nInitialSize);
    }
    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Allocate(int nSize) {
        int nCopy = m_nCount;
        T* pOld = m_pElements;
        if (nSize < nCopy) nCopy = nSize;
        if (nSize != 0) {
            m_pElements = new T[nSize];
            if (!m_pElements) {
                m_pElements = pOld;
                return;
            }
            m_nAllocated = nSize;
        } else {
            m_nAllocated = 0;
            m_pElements = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void InitOptional(int n) {
        if (n > 0) {
            Allocate(n);
        }
    }

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
    void ReserveAndReset(int nSize) {
        Allocate(nSize);
        m_nCount = 0;
    }

    T& operator[](int i) { return m_pElements[i]; }
    void Add(T elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

struct CSortBucket {
    virtual ~CSortBucket() {}                       // +0x00
    virtual const CVector& GetCenter();             // +0x04
    virtual CRenderMesh** GetMeshes();              // +0x08
    virtual int GetMeshCount();                     // +0x0c
    virtual void SortInternal();                    // +0x10
    virtual void VFunc14();                         // +0x14
    virtual void AddMesh(CRenderMesh* pMesh);       // +0x18
    virtual void* GetModelKey();                    // +0x1c
};

struct CModelSortGroup : public CSortBucket {
    CExoArrayList<CRenderMesh*> m_arrMeshes; // +0x04
    void* m_pModel;                     // +0x10
    CVector m_vCenter;                  // +0x14
    unsigned char m_bFlag;              // +0x20

    CModelSortGroup(void* pModel) {
        m_pModel = pModel;
        m_vCenter.x = 0.0f;
        m_vCenter.y = 0.0f;
        m_vCenter.z = 0.0f;
        m_bFlag = 0;
    }
    virtual ~CModelSortGroup();
};

struct CClusterSortGroup : public CSortBucket {
    CExoArrayList<CRenderMesh*> m_arrMeshes; // +0x04
    CVector m_vCenter;                  // +0x10

    CClusterSortGroup(const CVector& vCenter) {
        m_vCenter = vCenter;
    }
    virtual ~CClusterSortGroup();
};

struct CSingleMeshSortItem : public CSortBucket {
    unsigned char m_pad04[0x10];        // total 0x14

    CSingleMeshSortItem(CRenderMesh* pMesh);
    virtual ~CSingleMeshSortItem();
};

struct CRenderCamera {
    unsigned char m_pad04[0x78];
    CVector m_vPosition;                // +0x7c

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual CVector GetForwardVector(); // +0x34
};

extern int g_bSimpleAlphaSort;
extern CRenderCamera* g_pRenderCamera;
extern CVector g_vSortCamPos;
extern CVector g_vSortCamDir;

extern int __cdecl CompareMeshSimple(const void* pA, const void* pB);
extern int __cdecl CompareSortBucket(const void* pA, const void* pB);
extern void __cdecl ClusterSortPositions(CExoArrayList<CVector>* pInPositions, float fRadius,
                                         CExoArrayList<CVector>* pOutCenters,
                                         CExoArrayList<int>* pOutIndices);

struct CAuroraRender {
    void SortTranslucentMeshes(CExoArrayList<CRenderMesh*>& arrMeshes);
};

void CAuroraRender::SortTranslucentMeshes(CExoArrayList<CRenderMesh*>& arrMeshes) {
    if (g_bSimpleAlphaSort) {
        qsort(arrMeshes.m_pElements, arrMeshes.m_nCount, 4, CompareMeshSimple);
        return;
    }

    g_vSortCamPos = g_pRenderCamera->m_vPosition;
    g_vSortCamDir = g_pRenderCamera->GetForwardVector();

    CExoArrayList<CModelSortGroup*> arrGroups;
    CExoArrayList<CSingleMeshSortItem*> arrItems;

    for (int i = 0; i < arrMeshes.m_nCount; i++) {
        CRenderMesh* pMesh = arrMeshes.m_pElements[i];
        if (pMesh->m_pModel != 0) {
            int j;
            for (j = 0; j < arrGroups.m_nCount; j++) {
                if (arrGroups.m_pElements[j]->GetModelKey() == pMesh->m_pModel) {
                    break;
                }
            }
            if (j == arrGroups.m_nCount) {
                arrGroups.Add(new CModelSortGroup(pMesh->m_pModel));
            }
            CSortBucket* pBucket = arrGroups.m_pElements[j];
            if (pBucket != 0) {
                pBucket->AddMesh(pMesh);
            }
        } else {
            arrItems.Add(new CSingleMeshSortItem(pMesh));
        }
    }

    CExoArrayList<CVector> arrPositions(0);
    arrPositions.SetSize(arrItems.m_nCount);
    for (int i = 0; i < arrItems.m_nCount; i++) {
        arrPositions[i] = arrItems[i]->GetCenter();
    }

    CExoArrayList<CVector> arrCenters;
    CExoArrayList<int> arrClusterIds;
    ClusterSortPositions(&arrPositions, 0.1f, &arrCenters, &arrClusterIds);

    CExoArrayList<CClusterSortGroup*> arrClusters;
    for (int i = 0; i < arrClusterIds.m_nCount; i++) {
        arrClusters.Add(new CClusterSortGroup(arrCenters[arrClusterIds[i]]));
    }

    for (int i = 0; i < arrItems.m_nCount; i++) {
        arrClusters[arrClusterIds[i]]->AddMesh(arrItems[i]->GetMeshes()[0]);
        delete arrItems[i];
    }

    CExoArrayList<CSortBucket*> arrAllBuckets;
    arrAllBuckets.ReserveAndReset(arrGroups.m_nCount + arrClusters.m_nCount);
    for (int i = 0; i < arrClusters.m_nCount; i++) {
        arrAllBuckets.Add(arrClusters.m_pElements[i]);
    }
    for (int i = 0; i < arrGroups.m_nCount; i++) {
        arrAllBuckets.Add(arrGroups.m_pElements[i]);
    }

    if (arrAllBuckets.m_nCount > 0) {
        qsort(arrAllBuckets.m_pElements, arrAllBuckets.m_nCount, 4, CompareSortBucket);
    }

    for (int i = 0; i < arrAllBuckets.m_nCount; i++) {
        CSortBucket* pB = arrAllBuckets.m_pElements[i];
        pB->SortInternal();
    }

    int nOutIdx = 0;
    for (int i = 0; i < arrAllBuckets.m_nCount; i++) {
        CRenderMesh** ppMeshes = arrAllBuckets.m_pElements[i]->GetMeshes();
        int nBucketCount = arrAllBuckets.m_pElements[i]->GetMeshCount();
        for (int j = 0; j < nBucketCount; j++) {
            arrMeshes.m_pElements[nOutIdx] = ppMeshes[j];
            nOutIdx++;
        }
    }

    for (int i = 0; i < arrAllBuckets.m_nCount; i++) {
        CSortBucket* pBucket = arrAllBuckets.m_pElements[i];
        if (pBucket != reinterpret_cast<CSortBucket*>(0xdddddddd) && pBucket != 0) {
            delete pBucket;
        }
    }
}

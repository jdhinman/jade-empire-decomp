// Function: je_render_005edbc0
// Address:  0x005edbc0 (575 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:26:00.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005edbc0
/*
 * Notes:
 * ClearSceneResources (0x005edbc0, Aurora_Renderer_D3D9.cpp) is an internal static renderer cleanup helper that releases all unreferenced render objects, scene items, root node, and dynamic pointer arrays owned by a `CRenderScene`.
 * 
 * ABI & Struct Layout:
 * - Internal `static` function compiled under MSVC 7.1 `/O2` with automatic custom-register ABI (`ret`, 0 stack args):
 *   - `ESI`: `CRenderScene* pScene`.
 *   - `EAX` (saved to `EBX`): `CAuroraRenderer* pRenderer` (`CNodeManager* m_pNodeManager` at `+0x440`).
 * - `CRenderScene` layout:
 *   - `+0x00`, `+0x0C`, `+0x18`, `+0x24`: four 12-byte `CRenderArray<CRenderObject*>` containers (`m_pData`, `m_nCount`, `m_nAlloc`); each `CRenderObject` has `int m_nRefCount` at `+0x38` and a virtual destructor.
 *   - `+0x3C`: `CRenderArray<CSceneItem*>` (non-virtual destructor `0x613380` + `operator delete` `0x6b2306`).
 *   - `+0x48`: `CRenderObject* m_pRootNode`.
 *   - `+0x74`, `+0x7C`, `+0x84`: three 8-byte `CSimpleArray<CRenderObject*>` containers (`m_pData`, `m_nCount`).
 * 
 * Algorithm & Side Effects:
 * 1. Deletes all zero-refcount (`m_nRefCount == 0`) objects in `m_aNodes00`, `m_aNodes18` (first notifying `pRenderer->m_pNodeManager->RemoveNode(pObj, 0)`), `m_aNodes0C`, and `m_aNodes24` (checking `m_aNodes0C.m_pData[i]->m_nRefCount == 0`).
 * 2. Deletes all `m_aItems3C` entries and `m_pRootNode`, then zeroes all five array counts and `m_pRootNode`.
 * 3. Deletes all entries in `m_aDynamic84`, `m_aDynamic7C`, and `m_aDynamic74`, calling `Resize(0)` on each to free their backing buffers.
 * 
 * Compiler Notes:
 * Defining `ClearSceneResources` as `static __declspec(noinline)` with a same-TU caller reproduces the `ESI`/`EAX` ABI, and inlining `CSimpleArray::Resize(0)` with `(nOldCount <= nNewSize) ? nOldCount : nNewSize` produces the exact `setg cl; sub ecx, 1; and ecx, eax` sequences across all 220 instructions.
 */

struct CRenderObject {
    unsigned char m_pad00[0x34];
    int m_nRefCount;

    virtual ~CRenderObject();
};

struct CSceneItem {
    int m_dummy;
    ~CSceneItem();
};

struct CNodeManager {
    virtual void RemoveNode(CRenderObject* pObj, int bFlag);
};

struct CAuroraRenderer {
    unsigned char m_pad00[0x440];
    CNodeManager* m_pNodeManager;
};

template <class T>
struct CRenderArray {
    T* m_pData;
    int m_nCount;
    int m_nAlloc;
};

template <class T>
struct CSimpleArray {
    T* m_pData;
    int m_nCount;

    void Resize(int nNewSize) {
        int nOldCount = m_nCount;
        T* pOld = m_pData;
        m_nCount = nNewSize;
        if (nNewSize > 0) {
            m_pData = new T[nNewSize];
        } else {
            m_pData = 0;
        }
        int nCopy = (nOldCount <= nNewSize) ? nOldCount : nNewSize;
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }
};

struct CRenderScene {
    CRenderArray<CRenderObject*> m_aNodes00;
    CRenderArray<CRenderObject*> m_aNodes0C;
    CRenderArray<CRenderObject*> m_aNodes18;
    CRenderArray<CRenderObject*> m_aNodes24;
    unsigned char m_pad30[0x0C];
    CRenderArray<CSceneItem*> m_aItems3C;
    CRenderObject* m_pRootNode;
    unsigned char m_pad4C[0x28];
    CSimpleArray<CRenderObject*> m_aDynamic74;
    CSimpleArray<CRenderObject*> m_aDynamic7C;
    CSimpleArray<CRenderObject*> m_aDynamic84;
};

static __declspec(noinline) void ClearSceneResources(CRenderScene* pScene, CAuroraRenderer* pRenderer) {
    int i;
    for (i = 0; i < pScene->m_aNodes00.m_nCount; ++i) {
        if (pScene->m_aNodes00.m_pData[i]->m_nRefCount == 0) {
            delete pScene->m_aNodes00.m_pData[i];
        }
    }
    for (i = 0; i < pScene->m_aNodes18.m_nCount; ++i) {
        if (pScene->m_aNodes18.m_pData[i]->m_nRefCount == 0) {
            pRenderer->m_pNodeManager->RemoveNode(pScene->m_aNodes18.m_pData[i], 0);
            delete pScene->m_aNodes18.m_pData[i];
        }
    }
    for (i = 0; i < pScene->m_aNodes0C.m_nCount; ++i) {
        if (pScene->m_aNodes0C.m_pData[i]->m_nRefCount == 0) {
            delete pScene->m_aNodes0C.m_pData[i];
        }
    }
    for (i = 0; i < pScene->m_aNodes24.m_nCount; ++i) {
        if (pScene->m_aNodes0C.m_pData[i]->m_nRefCount == 0) {
            delete pScene->m_aNodes24.m_pData[i];
        }
    }
    for (i = 0; i < pScene->m_aItems3C.m_nCount; ++i) {
        delete pScene->m_aItems3C.m_pData[i];
    }
    delete pScene->m_pRootNode;

    pScene->m_aNodes00.m_nCount = 0;
    pScene->m_aNodes0C.m_nCount = 0;
    pScene->m_aNodes18.m_nCount = 0;
    pScene->m_aNodes24.m_nCount = 0;
    pScene->m_aItems3C.m_nCount = 0;
    pScene->m_pRootNode = 0;

    for (i = 0; i < pScene->m_aDynamic84.m_nCount; ++i) {
        delete pScene->m_aDynamic84.m_pData[i];
    }
    for (i = 0; i < pScene->m_aDynamic7C.m_nCount; ++i) {
        delete pScene->m_aDynamic7C.m_pData[i];
    }
    pScene->m_aDynamic84.Resize(0);
    pScene->m_aDynamic7C.Resize(0);

    for (i = 0; i < pScene->m_aDynamic74.m_nCount; ++i) {
        delete pScene->m_aDynamic74.m_pData[i];
    }
    pScene->m_aDynamic74.Resize(0);
}

void ShutdownRenderScene(CRenderScene* pScene, CAuroraRenderer* pRenderer) {
    ClearSceneResources(pScene, pRenderer);
}

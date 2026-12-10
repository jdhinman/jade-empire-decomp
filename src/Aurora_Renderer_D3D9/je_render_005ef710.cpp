// Function: je_render_005ef710
// Address:  0x005ef710 (1018 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:43:51.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef710
/*
 * Notes:
 * CAurScene::~CAurScene() tears down an Aurora D3D9 renderer scene object, detaching attached scene objects and lights, unregistering the scene from the global scene list, releasing owned resources/textures, and unwinding all embedded CExoArrayList and base sub-objects.
 * 
 * Object layout and key fields (total size >= 0x4ac):
 * - Base CAurSceneBase (0x10 bytes: vptr + 0xc-byte CBaseSub04 at +0x4 with non-inline destructor 0x5ee700).
 * - Embedded polymorphic CBaseSub10 (derived from CBaseSub10Base) at +0x10 (0x1c bytes).
 * - Texture pointers at +0x2c, +0x30, +0x34, +0x470, +0x474 (released via 0x599690), and resource pointer at +0x3b8 (released via 0x5c80a0).
 * - Embedded CExoArrayList members: m_arr3C (+0x3c), m_arrBuckets[5] (+0x48), m_arrObjLists[2] (+0x408), m_arr458 (+0x458), m_arr464 (+0x464), m_arrLights (+0x48c), and m_arr4A0 (+0x4a0).
 * - Embedded CAurRootNode at +0x84 (dtor 0x5b5840), plus heap-owned sub-objects m_pSub378 (+0x378), m_pSub440 (+0x440), m_pSub444 (+0x444), and polymorphic m_pSub448 (+0x448).
 * 
 * Algorithm and side effects:
 * 1. Detaches every object in m_arrObjLists[0..1] (calling Detach(0, 1, 3) on the back element until empty) and detaches m_rootNode.
 * 2. Removes this from global g_arrScenes (0x79e184) via linear search (IndexOf) and element compaction.
 * 3. Deletes and nulls m_pSub448 and m_pSub440, then drains m_arrLights from back to front: deactivates active lights (+0xf2), calls RemoveLight (0x5ef650), deletes each CAurLight, and decrements m_nNum.
 * 4. Deletes and nulls m_pSub444 and m_pSub378, releases all five texture pointers and the +0x3b8 resource, clears all five m_arrBuckets entries with Allocate(0), flushes two global render queues (0x5e5400, 0x635950), clears m_arrLights with Allocate(0), and frees g_arrScenes's backing buffer if now empty.
 * 5. Unwinds all 9 SEH-tracked members (states 8..1, using __ehvec_dtor for the 2- and 5-element CExoArrayList arrays) and inlined CBaseSub10/CAurSceneBase destructors (state -1).
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /EHsc):
 * - CExoArrayList::Allocate(int nSize) assigns m_nNum = nSize (not nCopy), keeping nCopy in scratch ecx rather than spilling to ebp/edi.
 * - Deriving CBaseSub10 from CBaseSub10Base places the [esi+0x10] vtable reset strictly before CAurSceneBase's lea ecx, [esi+0x4] and state -1 store, achieving an exact 300/300 instruction match.
 */

#include <stddef.h>

typedef unsigned int uint32_t;

template <typename T>
class CExoArrayList {
public:
    T* m_pData;
    int m_nNum;
    int m_nAlloc;

    ~CExoArrayList() {
        if (m_pData != 0) {
            operator delete(m_pData);
        }
    }

    void Allocate(int nSize) {
        T* pOld = m_pData;
        int nCopy = (nSize < m_nNum) ? nSize : m_nNum;
        m_nAlloc = nSize;
        if (nSize > 0) {
            m_pData = (T*)operator new(nSize * sizeof(T));
        } else {
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            operator delete(pOld);
        }
        m_nNum = nSize;
    }

    int IndexOf(T elem) {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pData[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void Remove(T elem) {
        int nIdx = IndexOf(elem);
        --m_nNum;
        for (int i = nIdx; i < m_nNum; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
    }
};

class CExoArrayListNonInline {
public:
    void** m_pData;
    int m_nNum;
    int m_nAlloc;

    ~CExoArrayListNonInline();

    void Allocate(int nSize) {
        void** pOld = m_pData;
        int nCopy = (nSize < m_nNum) ? nSize : m_nNum;
        m_nAlloc = nSize;
        if (nSize > 0) {
            m_pData = (void**)operator new(nSize * sizeof(void*));
        } else {
            m_pData = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld != 0) {
            operator delete(pOld);
        }
        m_nNum = nSize;
    }
};

class CAurObj {
public:
    void Detach(int nArg1, int nArg2, int nArg3);
};

class CAurRootNode {
public:
    int m_nPad00[189];

    ~CAurRootNode();
    void Detach(int nArg1, int nArg2, int nArg3);
};

class CAurSubObj378 {
public:
    ~CAurSubObj378();
};

class CAurSubObj440 {
public:
    ~CAurSubObj440();
};

class CAurSubObj444 {
public:
    ~CAurSubObj444();
};

class CAurSubObj448 {
public:
    virtual ~CAurSubObj448();
};

class CAurLight {
public:
    unsigned char m_nPad00[0xf2];
    unsigned char m_bActive;

    ~CAurLight();
};

class CBaseSub04 {
public:
    int m_nPad00[3];
    ~CBaseSub04();
};

class CBaseSub10Base {
public:
    virtual ~CBaseSub10Base() {}
};

class CBaseSub10 : public CBaseSub10Base {
public:
    int m_nPad04[6];
    virtual ~CBaseSub10() {}
};

class CAurSceneBase {
public:
    CBaseSub04 m_sub04;

    virtual ~CAurSceneBase() {}
};

extern void __cdecl ReleaseSceneTexture(void* pTex);
extern void __cdecl ReleaseSceneResource(void* pRes);
extern void __cdecl FlushRenderQueueA();
extern void __cdecl FlushRenderQueueB();

class CAurScene;
extern CExoArrayList<CAurScene*> g_arrScenes;

class CAurScene : public CAurSceneBase {
public:
    CBaseSub10 m_sub10;
    void* m_pTex2C;
    void* m_pTex30;
    void* m_pTex34;
    int m_nPad38;
    CExoArrayList<void*> m_arr3C;
    CExoArrayListNonInline m_arrBuckets[5];
    CAurRootNode m_rootNode;
    CAurSubObj378* m_pSub378;
    int m_nPad37C[15];
    void* m_pRes3B8;
    int m_nPad3BC[19];
    CExoArrayListNonInline m_arrObjLists[2];
    int m_nPad420[8];
    CAurSubObj440* m_pSub440;
    CAurSubObj444* m_pSub444;
    CAurSubObj448* m_pSub448;
    int m_nPad44C[3];
    CExoArrayList<void*> m_arr458;
    CExoArrayList<void*> m_arr464;
    void* m_pTex470;
    void* m_pTex474;
    int m_nPad478[5];
    CExoArrayList<CAurLight*> m_arrLights;
    int m_nPad498[2];
    CExoArrayList<void*> m_arr4A0;

    virtual ~CAurScene();
    void RemoveLight(CAurLight* pLight);
};

CAurScene::~CAurScene() {
    for (int i = 0; i < 2; ++i) {
        while (m_arrObjLists[i].m_nNum > 0) {
            ((CAurObj*)m_arrObjLists[i].m_pData[m_arrObjLists[i].m_nNum - 1])->Detach(0, 1, 3);
        }
    }

    m_rootNode.Detach(0, 1, 3);

    g_arrScenes.Remove(this);

    if (m_pSub448 != 0) {
        delete m_pSub448;
    }
    m_pSub448 = 0;

    if (m_pSub440 != 0) {
        delete m_pSub440;
    }
    m_pSub440 = 0;

    while (m_arrLights.m_nNum > 0) {
        if (m_arrLights.m_pData[m_arrLights.m_nNum - 1]->m_bActive != 0) {
            m_arrLights.m_pData[m_arrLights.m_nNum - 1]->m_bActive = 0;
            RemoveLight(m_arrLights.m_pData[m_arrLights.m_nNum - 1]);
        }
        if (m_arrLights.m_pData[m_arrLights.m_nNum - 1] != 0) {
            delete m_arrLights.m_pData[m_arrLights.m_nNum - 1];
        }
        --m_arrLights.m_nNum;
    }

    if (m_pSub444 != 0) {
        delete m_pSub444;
    }
    m_pSub444 = 0;

    if (m_pSub378 != 0) {
        delete m_pSub378;
    }
    m_pSub378 = 0;

    if (m_pTex470 != 0) {
        ReleaseSceneTexture(m_pTex470);
        m_pTex470 = 0;
    }
    if (m_pTex2C != 0) {
        ReleaseSceneTexture(m_pTex2C);
        m_pTex2C = 0;
    }
    if (m_pTex30 != 0) {
        ReleaseSceneTexture(m_pTex30);
        m_pTex30 = 0;
    }
    if (m_pTex474 != 0) {
        ReleaseSceneTexture(m_pTex474);
        m_pTex474 = 0;
    }
    if (m_pTex34 != 0) {
        ReleaseSceneTexture(m_pTex34);
        m_pTex34 = 0;
    }
    if (m_pRes3B8 != 0) {
        ReleaseSceneResource(m_pRes3B8);
        m_pRes3B8 = 0;
    }

    for (int i = 0; i < 5; ++i) {
        m_arrBuckets[i].Allocate(0);
    }

    FlushRenderQueueA();
    FlushRenderQueueB();

    m_arrLights.Allocate(0);

    if (g_arrScenes.m_nNum == 0) {
        g_arrScenes.Allocate(0);
    }
}

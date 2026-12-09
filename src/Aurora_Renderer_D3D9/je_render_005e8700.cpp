// Function: je_render_005e8700
// Address:  0x005e8700 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:12:07.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e8700
/*
 * Notes:
 * CRenderScene::UpdateAndSubmitLayers executes a full per-frame update, sort, and submission pass over the renderer's five global render-layer lists (g_aRenderLayers[0..4], 12-byte CExoArrayList<CRenderLayerItem*> entries) and an auxiliary item list (g_aExtraRenderItems).
 * 
 * It first resets three global per-frame render counters (g_nRenderStatA, g_nRenderStatB, g_nRenderStatC) to zero. Next, for each layer i in [0, 5), it iterates all elements j in [0, g_aRenderLayers[i].m_nCount) and invokes virtual slot 1 (Update(this, g_fFrameDeltaTime) at vtable +0x04). It then updates every item in g_aExtraRenderItems via UpdateExtra(this, g_fFrameDeltaTime). After updates complete, it sorts all five layer arrays in place using CRT qsort with 4-byte pointer elements and comparator CompareRenderLayerItems. Finally, for each layer i in [0, 5), it calls virtual slot 66 (SubmitLayer(&g_aRenderLayers[i], &pOutputLayers[i]) at vtable +0x108); indexing the parallel 12-byte-stride pOutputLayers array reproduces MSVC 7.1's sub edi, esi / lea eax, [edi+esi] induction-variable optimization.
 */

#include <stdlib.h>

class CRenderScene;

class CRenderLayerItem {
public:
    virtual void V0();
    virtual void Update(CRenderScene* pScene, float fDeltaTime);
};

class CRenderExtraItem {
public:
    void UpdateExtra(CRenderScene* pScene, float fDeltaTime);
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

extern int g_nRenderStatA;
extern int g_nRenderStatB;
extern int g_nRenderStatC;
extern float g_fFrameDeltaTime;
extern CExoArrayList<CRenderLayerItem*> g_aRenderLayers[5];
extern CExoArrayList<CRenderExtraItem*> g_aExtraRenderItems;

extern int __cdecl CompareRenderLayerItems(const void* pA, const void* pB);

class CRenderScene {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65();
    virtual void SubmitLayer(CExoArrayList<CRenderLayerItem*>* pLayer, CExoArrayList<CRenderLayerItem*>* pOutputLayer);

    void UpdateAndSubmitLayers(CExoArrayList<CRenderLayerItem*>* pOutputLayers);
};

void CRenderScene::UpdateAndSubmitLayers(CExoArrayList<CRenderLayerItem*>* pOutputLayers) {
    g_nRenderStatA = 0;
    g_nRenderStatB = 0;
    g_nRenderStatC = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < g_aRenderLayers[i].m_nCount; ++j) {
            g_aRenderLayers[i].m_pElements[j]->Update(this, g_fFrameDeltaTime);
        }
    }

    for (int j = 0; j < g_aExtraRenderItems.m_nCount; ++j) {
        g_aExtraRenderItems.m_pElements[j]->UpdateExtra(this, g_fFrameDeltaTime);
    }

    for (int i = 0; i < 5; ++i) {
        qsort(g_aRenderLayers[i].m_pElements, g_aRenderLayers[i].m_nCount, sizeof(CRenderLayerItem*), CompareRenderLayerItems);
    }

    for (int i = 0; i < 5; ++i) {
        SubmitLayer(&g_aRenderLayers[i], &pOutputLayers[i]);
    }
}

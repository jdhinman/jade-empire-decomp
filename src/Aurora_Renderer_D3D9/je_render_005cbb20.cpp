// Function: je_render_005cbb20
// Address:  0x005cbb20 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T21:07:17.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005cbb20
/*
 * Notes:
 * Purpose: Releases Direct3D render-stage resources in Aurora_Renderer_D3D9.cpp by decrementing a global stage reference counter and dispatching on a separate global stage index (0..3) via a 4-entry jump table.
 * Inputs & State: Reads global integer g_nReleaseStage (0..3) and decrements global integer g_nRefCount (which compiles to sub DWORD PTR ds:<addr>, 1 when paired with the switch load). Operates on four global resource interfaces (g_pObj0..g_pObj3), a sub-object interface g_pSubObj, a Direct3D device interface g_pDevice, and a saved state pointer g_pSavedState.
 * Behavior: Cases 0, 1, and 3 call virtual slot +0x0c (stdcall Release) on g_pObj0, g_pObj1, and g_pObj3 respectively. Case 2 calls Release on g_pObj2, saves and temporarily clears g_pSavedState to nullptr, queries g_pSubObj via virtual slot +0x44 (stdcall), passes stage index 3 and the queried value to g_pDevice virtual slot +0xb0 (stdcall), and restores g_pSavedState.
 * Modding Relevance: Modders hooking D3D9 device resets, render-target teardown, or post-processing passes should preserve the temporary clearing and restoration of g_pSavedState around the stage-3 device state call in case 2, as re-entrant D3D state callbacks check g_pSavedState to avoid recursive state changes.
 */

#include "je_common.h"

struct IResourceObj {
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void v08() = 0;
    virtual unsigned long __stdcall Release() = 0; // +0x0c
};

struct ISubObj {
    virtual void v00() = 0; virtual void v04() = 0; virtual void v08() = 0; virtual void v0c() = 0;
    virtual void v10() = 0; virtual void v14() = 0; virtual void v18() = 0; virtual void v1c() = 0;
    virtual void v20() = 0; virtual void v24() = 0; virtual void v28() = 0; virtual void v2c() = 0;
    virtual void v30() = 0; virtual void v34() = 0; virtual void v38() = 0; virtual void v3c() = 0;
    virtual void v40() = 0;
    virtual int __stdcall GetValue() = 0; // +0x44
};

struct IDeviceLike {
    virtual void v00() = 0; virtual void v04() = 0; virtual void v08() = 0; virtual void v0c() = 0;
    virtual void v10() = 0; virtual void v14() = 0; virtual void v18() = 0; virtual void v1c() = 0;
    virtual void v20() = 0; virtual void v24() = 0; virtual void v28() = 0; virtual void v2c() = 0;
    virtual void v30() = 0; virtual void v34() = 0; virtual void v38() = 0; virtual void v3c() = 0;
    virtual void v40() = 0; virtual void v44() = 0; virtual void v48() = 0; virtual void v4c() = 0;
    virtual void v50() = 0; virtual void v54() = 0; virtual void v58() = 0; virtual void v5c() = 0;
    virtual void v60() = 0; virtual void v64() = 0; virtual void v68() = 0; virtual void v6c() = 0;
    virtual void v70() = 0; virtual void v74() = 0; virtual void v78() = 0; virtual void v7c() = 0;
    virtual void v80() = 0; virtual void v84() = 0; virtual void v88() = 0; virtual void v8c() = 0;
    virtual void v90() = 0; virtual void v94() = 0; virtual void v98() = 0; virtual void v9c() = 0;
    virtual void va0() = 0; virtual void va4() = 0; virtual void va8() = 0; virtual void vac() = 0;
    virtual int __stdcall SetState(int nStage, int nVal) = 0; // +0xb0
};

extern int g_nReleaseStage;
extern int g_nRefCount;
extern IResourceObj* g_pObj0;
extern IResourceObj* g_pObj1;
extern IResourceObj* g_pObj2;
extern IResourceObj* g_pObj3;
extern ISubObj* g_pSubObj;
extern IDeviceLike* g_pDevice;
extern void* g_pSavedState;

void ReleaseRenderStageResources() {
    g_nRefCount--;
    switch (g_nReleaseStage) {
    case 0:
        g_pObj0->Release();
        break;
    case 1:
        g_pObj1->Release();
        break;
    case 2: {
        g_pObj2->Release();
        void* pSaved = g_pSavedState;
        g_pSavedState = 0;
        g_pDevice->SetState(3, g_pSubObj->GetValue());
        g_pSavedState = pSaved;
        break;
    }
    case 3:
        g_pObj3->Release();
        break;
    }
}

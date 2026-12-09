// Function: je_render_0059bd40
// Address:  0x0059bd40 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:46:32.127Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059bd40
/*
 * Notes:
 * RebuildAllRenderResources (0x0059bd40, 197 bytes) performs a full device-reset rebuild of all registered render resources by copying the master resource list, releasing every resource, re-copying the list, and triggering a full reload pass.
 * 
 * Parameters:
 * - None (cdecl free function operating on global CExoArrayList<CRenderResource*> instances g_aRegisteredRenderResources at 0x0076eca0/0x0076eca4 and g_aPendingRenderResources at 0x0076ecac/0x0076ecb0).
 * 
 * Algorithm and side effects:
 * 1. Copies g_aRegisteredRenderResources into g_aPendingRenderResources (resets count to 0, calls Allocate at 0x0059a2d0, sets count, and copies element pointers).
 * 2. Iterates i from 0 to g_aPendingRenderResources.m_nCount - 1 and calls CRenderResource::ReleaseResource (0x0059a5a0) on each entry (iterating over the copy avoids mutation hazards if release alters the master list).
 * 3. Copies g_aRegisteredRenderResources into g_aPendingRenderResources a second time to refresh the pending queue.
 * 4. Calls ReloadPendingRenderResources (0x0059bc20) and returns 1.
 * 
 * Compiler notes:
 * Force-inlining CExoArrayList::operator= with a cached local int nCount = rhs.m_nCount holds nCount in esi across Allocate and the copy loop in both expansions, matching all 51 instructions at 100.00%.
 */

class CRenderResource {
public:
    void ReleaseResource();
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);

    __forceinline CExoArrayList<T>& operator=(const CExoArrayList<T>& rhs) {
        int nCount = rhs.m_nCount;
        m_nCount = 0;
        Allocate(nCount);
        m_nCount = nCount;
        for (int i = 0; i < nCount; ++i) {
            m_pElements[i] = rhs.m_pElements[i];
        }
        return *this;
    }
};

extern CExoArrayList<CRenderResource*> g_aRegisteredRenderResources;
extern CExoArrayList<CRenderResource*> g_aPendingRenderResources;

extern void __cdecl ReloadPendingRenderResources();

int __cdecl RebuildAllRenderResources() {
    g_aPendingRenderResources = g_aRegisteredRenderResources;
    for (int i = 0; i < g_aPendingRenderResources.m_nCount; ++i) {
        g_aPendingRenderResources.m_pElements[i]->ReleaseResource();
    }
    g_aPendingRenderResources = g_aRegisteredRenderResources;
    ReloadPendingRenderResources();
    return 1;
}

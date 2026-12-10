// Function: je_render_0059afb0
// Address:  0x0059afb0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:03:15.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059afb0
/*
 * Notes:
 * Subsystem: D3D9 Render Surface / Resource Tracking Cleanup (`CRenderSurface::UnregisterFromLists`, Aurora_Renderer_D3D9.cpp).
 * Role: Removes a render surface object (`this`) from the global pending-update surface list if present, and then unregisters it from either the global dynamic surface list or static surface list based on its `m_bDynamic` flag.
 * 
 * Parameters & Key Struct Offsets (`CRenderSurface*` in `ecx`):
 * - `+0xa5`: `unsigned char m_bDynamic` (non-zero selects `g_aDynamicSurfaces` at `0x76ec94`; zero selects `g_aStaticSurfaces` at `0x76ecb8`).
 * - Global `CExoArrayList<CRenderSurface*>` instances (`+0x00` = `m_pElements`, `+0x04` = `m_nNum`, `+0x08` = `m_nAlloc`):
 *   - `g_aPendingSurfaces` (`0x76eca0`, count at `0x76eca4`).
 *   - `g_aDynamicSurfaces` (`0x76ec94`).
 *   - `g_aStaticSurfaces` (`0x76ecb8`).
 * - `CRenderSurfaceList::Remove(CRenderSurface* const&)` (`0x5ab220`).
 * 
 * Algorithm & Codegen Details:
 * Scans `g_aPendingSurfaces[0..m_nNum-1]` counting entries matching `this` (shrink-wrapping `push edi` around the non-empty loop). If the match count is non-zero, spills `this` into the 4-byte stack slot (`[esp+0x4]`) and calls `g_aPendingSurfaces.Remove(pSelf)`. Then checks `m_bDynamic != 0` and removes `this` from either `g_aDynamicSurfaces` or `g_aStaticSurfaces`. Modders hooking D3D9 device-reset resource tracking can inspect these three global lists (`0x76ec94`, `0x76eca0`, `0x76ecb8`) to enumerate all active render surfaces.
 */

class CRenderSurface;

class CRenderSurfaceList {
public:
    CRenderSurface** m_pElements;     // +0x00
    int m_nNum;                       // +0x04
    int m_nAlloc;                     // +0x08

    void Remove(CRenderSurface* const& pSurface);
};

extern CRenderSurfaceList g_aDynamicSurfaces;
extern CRenderSurfaceList g_aPendingSurfaces;
extern CRenderSurfaceList g_aStaticSurfaces;

class CRenderSurface {
public:
    unsigned char m_pad00[0xa5];
    unsigned char m_bDynamic;         // +0xa5

    void UnregisterFromLists();
};

void CRenderSurface::UnregisterFromLists() {
    int nMatches = 0;
    for (int i = 0; i < g_aPendingSurfaces.m_nNum; i++) {
        if (g_aPendingSurfaces.m_pElements[i] == this) {
            nMatches++;
        }
    }
    if (nMatches != 0) {
        g_aPendingSurfaces.Remove(this);
    }
    if (m_bDynamic != 0) {
        g_aDynamicSurfaces.Remove(this);
    } else {
        g_aStaticSurfaces.Remove(this);
    }
}

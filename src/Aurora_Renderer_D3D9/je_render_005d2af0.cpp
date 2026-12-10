// Function: je_render_005d2af0
// Address:  0x005d2af0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:20:19.779Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d2af0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora D3D9 resource manager (`ReleaseD3DResourceHandles` in `Aurora_Renderer_D3D9.cpp`). Iterates through an array of integer resource handles, releasing both COM interfaces owned by each valid table slot, freeing the `CD3DResourcePair` wrapper, and nulling out the global table slot.
 * 
 * Parameters & Key Struct Offsets:
 * - Free `cdecl` function (`ret`): `(unsigned int nCount, int* pnHandles)`.
 * - `g_ppD3DResourceTable` (`0x76fae4`): global array of `CD3DResourcePair*` indexed by handle.
 * - `g_nD3DResourceTableCapacity` (`0x76fae8`): signed upper bound on valid handle indices.
 * - `CD3DResourcePair`: `+0x00` (`m_pPrimary`, COM `IUnknown*`), `+0x04` (`m_pSecondary`, COM `IUnknown*`), each released via `__stdcall` virtual slot `+0x08` (`Release()`).
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` while `i < nCount` (unsigned `jbe`/`jb`).
 * 2. Reads `nHandle = pnHandles[i]`; skips if `nHandle < 0 || nHandle >= g_nD3DResourceTableCapacity` or `g_ppD3DResourceTable[nHandle] == 0`.
 * 3. For non-null `pEntry`, calls `Release()` and nulls `m_pPrimary` if non-null, calls `Release()` and nulls `m_pSecondary` if non-null, deletes `pEntry` (`operator delete` at `0x6b2306`), and clears `g_ppD3DResourceTable[nHandle] = 0`.
 * 
 * Modding & Codegen Notes:
 * Safe bulk teardown routine for paired D3D9 vertex/index buffers or surface/texture pairs. MSVC 7.1 shrink-wraps `push esi; push edi` inside the `nCount > 0` guard and uses `__stdcall` COM vtable calls (`push eax; call [reg+8]`) with no caller stack cleanup.
 */

struct IUnknownCom {
    virtual int __stdcall QueryInterface(void* pIid, void** ppObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct CD3DResourcePair {
    IUnknownCom* m_pPrimary;
    IUnknownCom* m_pSecondary;
};

extern CD3DResourcePair** g_ppD3DResourceTable;
extern int g_nD3DResourceTableCapacity;

void ReleaseD3DResourceHandles(unsigned int nCount, int* pnHandles) {
    for (unsigned int i = 0; i < nCount; ++i) {
        int nHandle = pnHandles[i];
        if (nHandle >= 0 && nHandle < g_nD3DResourceTableCapacity) {
            CD3DResourcePair* pEntry = g_ppD3DResourceTable[nHandle];
            if (pEntry != 0) {
                if (pEntry->m_pPrimary != 0) {
                    pEntry->m_pPrimary->Release();
                    pEntry->m_pPrimary = 0;
                }
                if (pEntry->m_pSecondary != 0) {
                    pEntry->m_pSecondary->Release();
                    pEntry->m_pSecondary = 0;
                }
                delete pEntry;
                g_ppD3DResourceTable[nHandle] = 0;
            }
        }
    }
}

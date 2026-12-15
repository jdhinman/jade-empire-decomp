// Function: je_res_00656c80
// Address:  0x00656c80 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:33:51.472Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656c80
/*
 * Notes:
 * CExoResMan::ReleaseResource (Resource_Scripting.cpp, __thiscall, 97 B) decrements the reference count for a managed resource and unloads it once neither the entry nor its linked dependency record retains active references.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CExoResMan*` in `ecx`/`esi`): resource manager instance.
 * - `pRes` (`CRes*`, stack arg `[esp+0xc]`): resource handle passed to `FindResourceEntry` and `UnloadResource`.
 * - `CResEntry`: `m_nRefCount` (`+0x08`, `int32_t`), `m_bHasDependents` (`+0x0c`, `int32_t`), `m_pDepNode` (`+0x4c`, pointing via `m_pData` to secondary `m_nRefCount` at `+0x1c`).
 * 
 * Algorithm & Edge Cases:
 * Looks up `pRes` via `FindResourceEntry`; returns `-1` if absent. Decrements `m_nRefCount` and clamps negatives to `0`. If `<= 0`, checks `m_bHasDependents`; if non-zero, loads the dependency refcount into `nRefCount` and returns it if `> 0`. Otherwise calls `UnloadResource(pRes, 4)` and normalizes its boolean result to `0` (success) or `-1` (failure) via `(UnloadResource(pRes, 4) != 0) - 1`.
 * 
 * Compiler Codegen:
 * Clamping `nRefCount = 0` inside the `< 0` branch and funneling both positive exits to one trailing `return nRefCount;` keeps `nRefCount` in `ecx` and shares the `mov eax, ecx` epilogue.
 */

#include "je_common.h"

struct CRes;

struct CResDependencyData {
    uint8_t m_pad00[0x1c];
    int32_t m_nRefCount;
};

struct CResDependencyNode {
    CResDependencyData *m_pData;
};

struct CResEntry {
    uint32_t m_pad00[2];
    int32_t m_nRefCount;
    int32_t m_bHasDependents;
    uint8_t m_pad10[0x3c];
    CResDependencyNode *m_pDepNode;
};

struct CExoResMan {
    CResEntry *FindResourceEntry(CRes *pRes);
    int32_t UnloadResource(CRes *pRes, int32_t nFlags);
    int32_t ReleaseResource(CRes *pRes);
};

int32_t CExoResMan::ReleaseResource(CRes *pRes) {
    CResEntry *pEntry = FindResourceEntry(pRes);
    if (!pEntry) {
        return -1;
    }
    int32_t nRefCount = --pEntry->m_nRefCount;
    if (nRefCount < 0) {
        pEntry->m_nRefCount = 0;
        nRefCount = 0;
    }
    if (nRefCount <= 0) {
        if (pEntry->m_bHasDependents == 0 || (nRefCount = pEntry->m_pDepNode->m_pData->m_nRefCount) <= 0) {
            return (UnloadResource(pRes, 4) != 0) - 1;
        }
    }
    return nRefCount;
}

// Function: je_res_00657aa0
// Address:  0x00657aa0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:56:25.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657aa0
/*
 * Notes:
 * Role and Subsystem:
 * Resource eviction/discard handler `CExoResManInternal::Discard` in BioWare's Aurora resource manager (`exoresman.cpp`, grouped in `Resource_Scripting.cpp`). When a resource is scheduled to be discarded or evicted from the cache, this method checks whether the resource is currently demanded, defers eviction if active demands remain, or tail-calls `CExoResManInternal::Free` with the appropriate cache-update flag.
 * 
 * Parameters and Data Layout:
 * - `this` (`CExoResManInternal*`, passed in ECX via `__thiscall` and forwarded unmodified to `Free`).
 * - `pRes` (`CRes*`, stack arg 1 at `[esp+0x4]`):
 *   - `+0x04`: `uint16_t m_nDemands` (active demand count)
 *   - `+0x08`: `uint32_t m_nFlags` (top two bits `0xC0000000` encode resource residency/storage mode)
 *   - `+0x0C`: `uint8_t m_nStateFlags` (bits `0x04` and `0x10` indicate cached/loaded state)
 *   - `+0x0D`: `uint8_t m_nDeferredFlags` (bit `0x01` marks the resource for deferred discard once demands drop to zero)
 *   - `+0x10`: `void* m_pData` (pointer to the loaded resource payload buffer)
 * - `bUnused` (`int32_t`, stack arg 2 at `[esp+0x8]`): Unused parameter retained to match the 2-argument `__thiscall` ABI of `Free`.
 * 
 * Algorithm and Edge Cases:
 * Returns immediately if `pRes == NULL`. If `pRes->m_nDemands > 0`, sets bit `0x01` in `m_nDeferredFlags` and returns without freeing. Otherwise, if `(m_nFlags & 0xC0000000) == 0x40000000`, calls `Free(pRes, 0)`. Else if `(m_nStateFlags & 0x14) != 0`, calls `Free(pRes, pRes->m_pData != NULL ? 1 : 0)`.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method with 2 stack arguments (`ret 0x8`). Because `Discard` and `Free` share identical stack argument counts, MSVC performs full sibling-call tail optimization (`jmp CExoResManInternal::Free`), overwriting `[esp+0x8]` with `1` or `0` and `[esp+0x4]` with `pRes` while keeping `this` live in ECX.
 */

#include "je_common.h"

struct CRes {
    void* m_pVftable;
    uint16_t m_nDemands;
    uint16_t m_nRequests;
    uint32_t m_nFlags;
    uint8_t m_nStateFlags;
    uint8_t m_nDeferredFlags;
    uint16_t m_nPad0E;
    void* m_pData;
};

class CExoResManInternal {
public:
    void Free(CRes* pRes, int32_t bUpdateCache);
    void Discard(CRes* pRes, int32_t bUnused);
};

void CExoResManInternal::Discard(CRes* pRes, int32_t bUnused) {
    if (pRes == 0) {
        return;
    }
    if (pRes->m_nDemands > 0) {
        pRes->m_nDeferredFlags |= 0x1;
        return;
    }
    if ((pRes->m_nFlags & 0xC0000000) == 0x40000000) {
        Free(pRes, 0);
    } else if ((pRes->m_nStateFlags & 0x14) != 0) {
        if (pRes->m_pData != 0) {
            Free(pRes, 1);
        } else {
            Free(pRes, 0);
        }
    }
}

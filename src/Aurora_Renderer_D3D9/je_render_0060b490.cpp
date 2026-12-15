// Function: je_render_0060b490
// Address:  0x0060b490 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:06:40.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b490
/*
 * Notes:
 * Role & Subsystem:
 * CRenderBucketMap::CollectItems(CAuroraArrayList<void*>* pOutList) (Aurora_Renderer_D3D9.cpp, VA 0x0060b490, 57 bytes) extracts the primary pointer field from each 8-byte key/item entry in the internal array at `+0x50` and writes them into a caller-supplied dynamic pointer array.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CRenderBucketMap*`): Renderer container object.
 *   - `+0x50` (`m_aEntries`): `CAuroraArrayList<CRenderKeyEntry>` (`+0x50` `m_pElements`, `+0x54` `m_nNumUsed`), where each `CRenderKeyEntry` is 8 bytes (`+0x00` `void* m_pItem`, `+0x04` `uint32_t m_nKey`).
 * - `pOutList` (`[esp+0x04]` on entry, `ret 0x4`): Output `CAuroraArrayList<void*>*` (`+0x00` `m_pElements`, `+0x04` `m_nNumUsed`, `+0x08` `m_nArraySize`).
 * 
 * Algorithm & Edge Cases:
 * Resizes `pOutList` to `m_aEntries.m_nNumUsed` via `pOutList->Allocate(nCount)` (`0x0059a2d0`) and sets `pOutList->m_nNumUsed = nCount`. If `nCount > 0`, loops `i = 0 .. pOutList->m_nNumUsed - 1` copying `m_aEntries.m_pElements[i].m_pItem` (`stride 8`) into `pOutList->m_pElements[i]` (`stride 4`).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /G7`, emitting `add eax, 0x1` instead of `inc eax`, testing the cached `edi` count before entering the loop, and reloading `pOutList->m_nNumUsed` (`[esi+0x4]`) each iteration due to potential pointer aliasing between `pOutList` and `m_pElements`.
 */

#include "je_common.h"

template <typename T>
struct CAuroraArrayList {
    T* m_pElements;
    int32_t m_nNumUsed;
    int32_t m_nArraySize;

    void Allocate(int32_t nNewSize);

    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nNumUsed = nSize;
    }
};

struct CRenderKeyEntry {
    void* m_pItem;
    uint32_t m_nKey;
};

class CRenderBucketMap {
public:
    unsigned char m_pad00[0x50];
    CAuroraArrayList<CRenderKeyEntry> m_aEntries;

    void CollectItems(CAuroraArrayList<void*>* pOutList);
};

void CRenderBucketMap::CollectItems(CAuroraArrayList<void*>* pOutList) {
    pOutList->SetSize(m_aEntries.m_nNumUsed);
    for (int32_t i = 0; i < pOutList->m_nNumUsed; ++i) {
        pOutList->m_pElements[i] = m_aEntries.m_pElements[i].m_pItem;
    }
}

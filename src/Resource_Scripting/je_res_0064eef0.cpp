// Function: je_res_0064eef0
// Address:  0x0064eef0 (560 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:10:21.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064eef0
/*
 * Notes:
 * Purpose: Selects the best next triangle strip from a list of candidate strips to maximize post-transform GPU vertex cache hits. For each strip in pStrips, the function copies the incoming VertexCache state into simFwd and simRev, simulates pushing every 16-bit vertex index forward (0..n-1) and backward (n-1..0) via VertexCache::AddVertex(2, index) (je_res_0064eaf0), keeps whichever direction yields more hits, and computes the net hit gain (simFwd.m_nHits - pInitCache->m_nHits). Strips are ranked by highest signed gain, breaking ties by lowest unsigned m_nTieBreaker. If the winning strip scored higher in reverse, its index buffer is reversed in place and its winding flag is inverted when the index count is odd (preserving triangle face orientation after strip reversal). Finally, the winning strip pointer is swapped into the first slot of pStrips and pStrips->Begin() (TriStrip**) is returned.
 * 
 * Struct Layouts & Offsets:
 * - TriStripList: +0x00 TriStrip** m_pData, +0x04 uint32_t m_nCount. Begin() returns m_nCount ? m_pData : NULL; operator[] indexes m_pData directly.
 * - TriStrip: +0x00 int m_bWinding (toggled via !m_bWinding on odd-length reversal), +0x0C uint32_t m_nNumIndices, +0x10 uint16_t* m_pIndices, +0x14 uint32_t m_nTieBreaker.
 * - VertexCache (0x88 bytes, 8-byte aligned): +0x00 int m_nHits, followed by internal cache state containing an 8-byte aligned member and byte buffer that triggers MSVC /GS cookie protection.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-). Uses __thiscall (2 stack args, ret 0x8; ecx unused), 8-byte stack alignment (and esp, 0xfffffff8) with a 0x134-byte frame holding simFwd (+0x28), simRev (+0xb0), and the /GS cookie (+0x13c). Passing uint32_t to AddVertex emits movzx loads; caching nNumIndices before the forward loop matches the spilled bound at [esp+0x24]; and reading (*pStrips)[i]->m_nTieBreaker in the nGain > nBestGain branch gives loop index i higher register-allocation priority than pStrips, placing i in eax and pStrips in edx so edx stays live across the reversal loop and reproduces the exact 16-bit spill at [esp+0x10] and all 176 instructions.
 * 
 * Edge Cases: Returns NULL immediately if pStrips->m_nCount == 0. Handles 0-index strips (both simulation loops skipped) and 0/1-index winning strips (reversal swap loop skipped via test eax, eax; jle). Skips the final element swap when pBest is already equal to pStrips->Begin().
 */

#include "je_common.h"

struct Strip {
    int winding;
    int pad04;
    int pad08;
    uint32_t count;
    uint16_t* indices;
    uint32_t cost;
};

struct StripList {
    Strip** data;
    uint32_t count;

    Strip** begin() {
        return count ? data : 0;
    }
};

struct CacheState {
    int hits;
    int pad04;
    double metric;
    char entries[120];

    void AddVertex(int mode, uint32_t index);
};

class StripSelector {
public:
    Strip** sub_0064eef0(StripList* list, const CacheState* cache);
};

Strip** StripSelector::sub_0064eef0(StripList* list, const CacheState* cache) {
    if (list->count == 0) {
        return 0;
    }

    Strip** bestPtr = list->begin();
    int bestReversed = 0;
    int bestDelta = -1;
    uint32_t bestCost = (*bestPtr)->cost;

    for (uint32_t i = 0; i < list->count; ++i) {
        Strip* strip = list->data[i];
        int isReversed = 0;
        uint32_t n = strip->count;
        CacheState fwdCache = *cache;
        for (uint32_t j = 0; j < n; ++j) {
            fwdCache.AddVertex(2, strip->indices[j]);
        }

        CacheState revCache = *cache;
        for (int j = (int)strip->count - 1; j >= 0; --j) {
            revCache.AddVertex(2, strip->indices[j]);
        }

        if (revCache.hits > fwdCache.hits) {
            fwdCache = revCache;
            isReversed = 1;
        }

        int delta = fwdCache.hits - cache->hits;
        if (delta > bestDelta) {
            bestDelta = delta;
            bestPtr = &list->data[i];
            bestReversed = isReversed;
            bestCost = list->data[i]->cost;
        } else if (delta == bestDelta && list->data[i]->cost < bestCost) {
            bestPtr = &list->data[i];
            bestReversed = isReversed;
            bestCost = list->data[i]->cost;
        }
    }

    if (bestReversed) {
        Strip* bestStrip = *bestPtr;
        int left = 0;
        int right = (int)bestStrip->count - 1;
        while (left < right) {
            uint16_t tmp = bestStrip->indices[left];
            bestStrip->indices[left] = bestStrip->indices[right];
            bestStrip->indices[right] = tmp;
            ++left;
            --right;
        }
        if (bestStrip->count & 1) {
            bestStrip->winding = !bestStrip->winding;
        }
    }

    if (bestPtr != list->begin()) {
        Strip* tmp = *bestPtr;
        *bestPtr = *list->begin();
        *list->begin() = tmp;
    }

    return list->begin();
}

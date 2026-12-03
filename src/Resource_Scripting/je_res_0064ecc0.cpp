// Function: je_res_0064ecc0
// Address:  0x0064ecc0 (550 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:07:15.112Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ecc0
/*
 * Notes:
 * Resource_Scripting.cpp __cdecl triangle-strip cache-optimization selector (VA 0x0064ECC0, 550 bytes, 175 instructions, plain ret, 2 stack arguments: StripList *stripList at [ebp+0x8] and const VertexCacheSim *baseCache at [ebp+0xc]). Purpose: selects the best next triangle strip from stripList to maximize post-transform vertex cache hits relative to baseCache, optionally reversing an even-length strip in place (preserving triangle winding order), and swaps the winning Strip* entry to the front of stripList before returning stripList->Begin(). Struct layouts: StripList has Strip **m_pData at +0x00 and uint32_t m_nCount at +0x04 with an inline Begin() returning (m_nCount ? m_pData : 0), which accounts for the repeated non-zero count guards around the swap and return (MSVC cannot prove pointer stores do not alias m_nCount). Strip has uint32_t m_nMaterialKey at +0x00, uint32_t m_nNumIndices at +0x0c, and uint16_t *m_pIndices at +0x10. VertexCacheSim is a 0x88-byte (136 B, 0x22 dwords) 8-byte-aligned POD struct with int32_t m_nHits at +0x00, a byte buffer triggering MSVC /GS security cookie protection (@__security_check_cookie@4 at VA 0x006B2A40), and a __thiscall AddVertex(int32_t, uint32_t) method (VA 0x0064EAF0) invoked with mode=2 for each 16-bit vertex index. ABI & codegen details: the two 8-byte-aligned 0x88-byte simulation copies (simFwd at esp+0x30 and simRev at esp+0xb8) produce the aligned prologue (`and esp, 0xfffffff8; sub esp, 0x13c`) and `rep movsd` (`ecx=0x22`) copies; ordering `bestLen = curLen` before `bestReversed = curReversed` inside the best-gain update and initializing `bestReversed = 0` before `bestGain = -1` matches MSVC 2003's exact spill-slot assignment and prologue scheduling. Edge cases: returns NULL immediately if stripList->m_nCount == 0; skips candidate strips whose m_nMaterialKey differs from strip 0 or whose index-count parity differs from bestLen; only simulates and permits in-place reversal when (curLen & 1) == 0 so winding order is preserved; handles 0-index or 1-index strips safely in both simulation loops and the signed two-pointer reversal loop.
 */

#include "je_common.h"

struct Strip {
    uint32_t m_nMaterialKey;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    uint32_t m_nNumIndices;
    uint16_t *m_pIndices;
};

struct StripList {
    Strip **m_pData;
    uint32_t m_nCount;

    Strip **Begin() {
        return m_nCount ? m_pData : 0;
    }
};

struct VertexCacheSim {
    int32_t m_nHits;
    uint32_t m_nPad04;
    double m_dAlign;
    char m_Buf[0x78];

    void AddVertex(int32_t mode, uint32_t vertexIndex);
};

Strip **sub_0064ecc0(StripList *stripList, const VertexCacheSim *baseCache) {
    if (stripList->m_nCount == 0) {
        return 0;
    }
    Strip **bestPtr = stripList->Begin();
    Strip *firstStrip = *bestPtr;
    uint32_t bestLen = firstStrip->m_nNumIndices;
    uint32_t targetKey = firstStrip->m_nMaterialKey;
    int32_t bestReversed = 0;
    int32_t bestGain = -1;

    for (uint32_t i = 0; i < stripList->m_nCount; i++) {
        Strip *cur = stripList->m_pData[i];
        uint32_t curLen = cur->m_nNumIndices;
        int32_t curReversed = 0;
        if (cur->m_nMaterialKey != targetKey) {
            continue;
        }
        if ((bestLen & 1) != (curLen & 1)) {
            continue;
        }
        VertexCacheSim simFwd = *baseCache;
        for (uint32_t j = 0; j < curLen; j++) {
            simFwd.AddVertex(2, cur->m_pIndices[j]);
        }
        if ((curLen & 1) == 0) {
            VertexCacheSim simRev = *baseCache;
            for (int32_t j = (int32_t)cur->m_nNumIndices - 1; j >= 0; j--) {
                simRev.AddVertex(2, cur->m_pIndices[j]);
            }
            if (simRev.m_nHits > simFwd.m_nHits) {
                simFwd = simRev;
                curReversed = 1;
            }
        }
        int32_t gain = simFwd.m_nHits - baseCache->m_nHits;
        if (gain > bestGain) {
            bestGain = gain;
            bestPtr = &stripList->m_pData[i];
            bestLen = curLen;
            bestReversed = curReversed;
        }
    }

    if (bestReversed) {
        Strip *bestStrip = *bestPtr;
        int32_t lo = 0;
        int32_t hi = (int32_t)bestStrip->m_nNumIndices - 1;
        while (lo < hi) {
            uint16_t tmp = bestStrip->m_pIndices[lo];
            bestStrip->m_pIndices[lo] = bestStrip->m_pIndices[hi];
            bestStrip->m_pIndices[hi] = tmp;
            lo++;
            hi--;
        }
    }

    if (bestPtr != stripList->Begin()) {
        Strip *tmp = *bestPtr;
        *bestPtr = *stripList->Begin();
        *stripList->Begin() = tmp;
    }

    return stripList->Begin();
}

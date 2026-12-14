// Function: je_res_0064f120
// Address:  0x0064f120 (437 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:35:16.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064f120
/*
 * Notes:
 * Stitches a list of triangle strips into a single contiguous 16-bit index buffer in the mesh stripifier, using an 18-entry simulated vertex cache to greedily select the next best strip and inserting degenerate triangles to connect strips while preserving winding order.
 * 
 * Parameters & Struct Layout:
 * - pStrips (CTriStripList*): list container with STriStrip** m_pData (+0x0) and uint32_t m_nCount (+0x4).
 * - ppOutIndices (uint16_t**): receives the newly allocated stitched index buffer.
 * - STriStrip: uint32_t m_bEvenWinding (+0x0), uint32_t m_nNumIndices (+0xc), uint16_t* m_pIndices (+0x10).
 * - SVertexCache (0x88 bytes on stack): int m_nMisses (+0x0), uint16_t m_aIndices[18] (+0x4, initialized to 0xffff), int m_aTimestamps[18] (+0x28), int m_nCursor (+0x70), char m_aUsed[18] (+0x74, triggering /GS stack cookie).
 * 
 * Algorithm & Side Effects:
 * - Computes upper-bound index count (m_nCount * 3 + 2 + sum of strip lengths) and allocates uint16_t[nMaxIndices].
 * - Emits the first strip into pOut while feeding each vertex index into SVertexCache::AddVertex(1, idx), then removes it from pStrips.
 * - While strips remain, calls FindBestNextStrip(pStrips, &cCache), inserts up to two degenerate connector indices if the new strip's first vertex differs from the previous output vertex, inserts one additional parity vertex if winding parity mismatches (~nOutCount & 1), emits the strip indices into pOut and the cache, and removes the strip.
 * - Stores pOut in *ppOutIndices and returns the final stitched index count.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /G7 /GS) inlines the 36-byte memset(m_aIndices, 0xff) as 9 dword stores of -1, protects the 0x90-byte frame with a /GS cookie due to char m_aUsed[18], and schedules add esi, 1 before each AddVertex call.
 */

#include "je_common.h"
#include <string.h>

struct STriStrip {
    uint32_t m_bEvenWinding;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    uint32_t m_nNumIndices;
    uint16_t* m_pIndices;
};

struct CTriStripList {
    STriStrip** m_pData;
    uint32_t m_nCount;

    STriStrip** GetFirst() {
        return m_nCount ? m_pData : NULL;
    }

    void Remove(STriStrip** pIter);
};

struct SVertexCache {
    int m_nMisses;
    uint16_t m_aIndices[18];
    int m_aTimestamps[18];
    int m_nCursor;
    char m_aUsed[18];

    SVertexCache() {
        m_nCursor = 0;
        m_nMisses = 0;
        memset(m_aIndices, 0xff, sizeof(m_aIndices));
    }

    int AddVertex(int nPass, int nVertexIndex);
};

extern STriStrip** FindBestNextStrip(CTriStripList* pStrips, SVertexCache* pCache);

uint32_t __stdcall StitchTriangleStrips(CTriStripList* pStrips, uint16_t** ppOutIndices) {
    uint32_t nMaxIndices = pStrips->m_nCount * 3 + 2;
    for (uint32_t i = 0; i < pStrips->m_nCount; i++) {
        nMaxIndices += pStrips->m_pData[i]->m_nNumIndices;
    }

    uint16_t* pOut = new uint16_t[nMaxIndices];
    SVertexCache cCache;
    uint32_t nOutCount = 0;

    STriStrip** pIter = pStrips->GetFirst();
    STriStrip* pFirst = *pIter;
    for (uint32_t i = 0; i < pFirst->m_nNumIndices; i++) {
        pOut[nOutCount++] = pFirst->m_pIndices[i];
        cCache.AddVertex(1, pFirst->m_pIndices[i]);
    }
    pStrips->Remove(pIter);

    while (pStrips->m_nCount != 0) {
        pIter = FindBestNextStrip(pStrips, &cCache);
        STriStrip* pNext = *pIter;
        uint16_t wPrev = pOut[nOutCount - 1];
        uint16_t wFirst = pNext->m_pIndices[0];
        if (wFirst != wPrev) {
            pOut[nOutCount++] = wPrev;
            pOut[nOutCount++] = wFirst;
        }
        if (pNext->m_bEvenWinding != ((~nOutCount) & 1)) {
            pOut[nOutCount++] = wFirst;
        }
        for (uint32_t j = 0; j < pNext->m_nNumIndices; j++) {
            pOut[nOutCount++] = pNext->m_pIndices[j];
            cCache.AddVertex(1, pNext->m_pIndices[j]);
        }
        pStrips->Remove(pIter);
    }

    *ppOutIndices = pOut;
    return nOutCount;
}

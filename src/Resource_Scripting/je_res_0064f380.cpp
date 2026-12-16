// Function: je_res_0064f380
// Address:  0x0064f380 (949 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:58:19.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064f380
/*
 * Notes:
 * Subsystem & Purpose: CStripper::BuildStitchedStrip (VA 0x0064f380, 949 bytes, 290 x86 instructions, Resource_Scripting.cpp — mesh triangle stripifier derived from Xbox XDK TriStripper) splits an input CStripList of triangle strips into cache-sized sub-strips (at most 18 triangles per sub-strip), scores each sub-strip's mesh adjacency count, and greedily stitches all sub-strips into a single contiguous 16-bit vertex index buffer using a simulated 18-entry post-transform GPU vertex cache while inserting degenerate connector vertices to maintain triangle winding parity. Called by je_res_0064f740.
 * 
 * ABI & Registers: 32-bit x86 __thiscall (this = CStripper* in ECX, 2 stack arguments: CStripList* pInputStrips at [esp+0xd8] and uint16_t** ppOutIndices at [esp+0xdc], ret 0x8, returns stitched index count uint32_t in EAX). Local frame is 0xb8 bytes with /EHsc SEH states 0..1 (guarding new CStripList and new CStrip) and /GS 1.0 stack cookie (__security_check_cookie je_crt_006b2a40) protecting the 0x90-byte scratch/cache region at [esp+0x34..0xc3].
 * 
 * Struct Layouts & Callees: CStripper holds uint32_t m_nNumTris (+0x00) and CTriInfo* m_pTris (+0x08; 24B entries with uint32_t m_aNeighbors[3] at +0x00). CStrip (24B) holds m_nWinding (+0x00), m_nNumTris (+0x04), m_pTris (+0x08), m_nNumVerts (+0x0c), m_pVerts (+0x10), m_nAdjCount (+0x14). CStripList (8B) holds CStrip** m_pStrips (+0x00) and uint32_t m_nCount (+0x04). CVertexCache (0x88B) holds m_nField00 (+0x00), uint16_t m_aEntries[18] (+0x04, cleared to 0xFFFF), m_aTimestamps[18] (+0x28), m_nHead (+0x70), and unsigned char m_aFlags[18] (+0x74). Callees: BuildVertList (je_res_0064e3d0), CStripList::Remove (je_res_0064ec00), FindBestStrip (je_res_0064eef0), CVertexCache::Insert (je_res_0064eaf0), ~CStripList (je_res_0064ec70), operator new/delete (je_crt_006b27aa / je_crt_006b2306).
 * 
 * Edge Cases & Invariants: Chunks strips at 18 triangles; detects exact 2-vertex overlap with matching winding parity (~nOutCount & 1) to skip emitting redundant connector indices (nStart = 2), otherwise emits degenerate bridge vertices when wFirst != pOut[nOutCount - 1] and an extra parity vertex if winding differs.
 * 
 * MSVC .NET 2003 Codegen Rationale: Compiled with /O2 /Ob2 /Oi /Oy /GS /EHsc /G7. Placing pSplitList in the outer scope and declaring the anonymous union of uint16_t aTempVerts[72] (0x90B) and CVertexCache cache (0x88B) inside a nested lexical block reproduces both the exact 0xb8 stack frame overlap at [esp+0x34] and c2.dll's /G7 DAG scheduling at L201..L210 (7 dword memset stores before add esp, 4, followed by xor edi, edi, cmp [ebx+0x4], eax, and the interleaved 8th/9th stores with m_nHead/m_nField00 zeroing) across all 290/290 instructions.
 */

#include <string.h>

void* __cdecl AllocateRaw(size_t nBytes);

struct CTriInfo {
    uint32_t m_aNeighbors[3];
    uint32_t m_pad0C[3]; // total 24 bytes (0x18)
};

struct CStrip {
    uint32_t m_nWinding;   // +0x00
    uint32_t m_nNumTris;   // +0x04
    uint32_t* m_pTris;     // +0x08
    uint32_t m_nNumVerts;  // +0x0C
    uint16_t* m_pVerts;    // +0x10
    uint32_t m_nAdjCount;  // +0x14

    CStrip(uint32_t nTris, uint32_t nVerts) {
        m_nNumTris = nTris;
        m_pTris = (uint32_t*)AllocateRaw(nTris * sizeof(uint32_t));
        m_nNumVerts = nVerts;
        m_pVerts = (uint16_t*)AllocateRaw(nVerts * sizeof(uint16_t));
    }
};

struct CStripList {
    CStrip** m_pStrips; // +0x00
    uint32_t m_nCount;  // +0x04

    CStripList(uint32_t nMaxStrips) {
        m_pStrips = (CStrip**)AllocateRaw(nMaxStrips * sizeof(CStrip*));
        m_nCount = 0;
    }

    ~CStripList();

    CStrip** GetFirst() {
        return m_nCount ? m_pStrips : 0;
    }

    void Remove(CStrip** ppStrip);
};

struct CVertexCache {
    int m_nField00;                // +0x00
    uint16_t m_aEntries[18];       // +0x04..+0x27 (36 bytes = 9 dwords)
    int m_aTimestamps[18];         // +0x28..+0x6F
    int m_nHead;                   // +0x70
    unsigned char m_aFlags[18];    // +0x74..+0x85 (padded to 0x88)

    void Reset() {
        m_nHead = 0;
        m_nField00 = 0;
        memset(m_aEntries, 0xFF, sizeof(m_aEntries));
    }

    int Insert(int nTimestamp, uint32_t nVert);
};

struct CStripper {
    uint32_t m_nNumTris;  // +0x00
    uint32_t m_pad04;     // +0x04
    CTriInfo* m_pTris;    // +0x08

    int BuildVertList(uint32_t nWinding, int nNumTris, uint32_t* pTris, uint16_t* pOutVerts);
    CStrip** FindBestStrip(CStripList* pList, CVertexCache* pCache);

    uint32_t BuildStitchedStrip(CStripList* pInputStrips, uint16_t** ppOutIndices);
};

uint32_t CStripper::BuildStitchedStrip(CStripList* pInputStrips, uint16_t** ppOutIndices)
{
    CStripList* pSplitList = new CStripList(m_nNumTris);
    {
        union {
            uint16_t aTempVerts[72];
            CVertexCache cache;
        };

    while (pInputStrips->m_nCount) {
        CStrip** ppStrip = pInputStrips->GetFirst();
        CStrip* pSrc = *ppStrip;
        int nOffset = 0;
        int nRemaining = (int)pSrc->m_nNumTris;

        do {
            int nChunk = nRemaining;
            if (nChunk > 18) {
                nChunk = 18;
            }
            uint32_t nIdx = pSplitList->m_nCount++;
            int nVertCount = BuildVertList(pSrc->m_nWinding, nChunk, pSrc->m_pTris + nOffset, aTempVerts);
            pSplitList->m_pStrips[nIdx] = new CStrip(nChunk, nVertCount);
            pSplitList->m_pStrips[nIdx]->m_nWinding = pSrc->m_nWinding;
            memcpy(pSplitList->m_pStrips[nIdx]->m_pTris, pSrc->m_pTris + nOffset, nChunk * sizeof(uint32_t));
            nOffset += nChunk;
            memcpy(pSplitList->m_pStrips[nIdx]->m_pVerts, aTempVerts, nVertCount * sizeof(uint16_t));
            nRemaining -= nChunk;
        } while (nRemaining > 0);

        pInputStrips->Remove(ppStrip);
    }

    for (uint32_t i = 0; i < pSplitList->m_nCount; i++) {
        CStrip* pStrip = pSplitList->m_pStrips[i];
        uint32_t nAdj = 0;
        for (uint32_t j = 0; j < pStrip->m_nNumTris; j++) {
            uint32_t nTri = pStrip->m_pTris[j];
            for (int k = 0; k < 3; k++) {
                if (m_pTris[nTri].m_aNeighbors[k] != 0xFFFFFFFF) {
                    nAdj++;
                }
            }
        }
        pStrip->m_nAdjCount = nAdj;
    }

    uint32_t nMaxVerts = pSplitList->m_nCount * 3 + 2;
    for (uint32_t i = 0; i < pSplitList->m_nCount; i++) {
        nMaxVerts += pSplitList->m_pStrips[i]->m_nNumVerts;
    }

    uint16_t* pOut = (uint16_t*)AllocateRaw(nMaxVerts * sizeof(uint16_t));
    uint32_t nOutCount = 0;

    {
        cache.Reset();

        while (pSplitList->m_nCount) {
            CStrip** ppBest = FindBestStrip(pSplitList, &cache);
            CStrip* pBest = *ppBest;
            uint16_t wFirst = pBest->m_pVerts[0];
            uint32_t nStart = 0;

            if (nOutCount > 0) {
                if (pOut[nOutCount - 1] == pBest->m_pVerts[1] &&
                    pOut[nOutCount - 2] == wFirst &&
                    pBest->m_nWinding == ((~nOutCount) & 1)) {
                    nStart = 2;
                } else if (wFirst != pOut[nOutCount - 1]) {
                    pOut[nOutCount] = pOut[nOutCount - 1];
                    nOutCount++;
                    pOut[nOutCount] = wFirst;
                    nOutCount++;
                }
            }

            if (pBest->m_nWinding != ((~nOutCount) & 1)) {
                pOut[nOutCount] = wFirst;
                nOutCount++;
            }

            for (; nStart < pBest->m_nNumVerts; nStart++) {
                pOut[nOutCount] = pBest->m_pVerts[nStart];
                cache.Insert(1, pBest->m_pVerts[nStart]);
                nOutCount++;
            }

            pSplitList->Remove(ppBest);
        }
    }

    delete pSplitList;
    *ppOutIndices = pOut;
    return nOutCount;
    }
}

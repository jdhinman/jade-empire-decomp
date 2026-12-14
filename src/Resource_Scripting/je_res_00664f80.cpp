// Function: je_res_00664f80
// Address:  0x00664f80 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:07:27.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664f80
/*
 * Notes:
 * COle2Reader::FreeStream (Resource_Scripting.cpp) releases an OLE2 compound-document stream descriptor allocated while iterating Excel Workbook streams during scripting resource loading.
 * 
 * Parameters and structure layout:
 * - Implicit __thiscall receiver (COle2Reader*, passed in ECX, unused by the body).
 * - pStream (SOle2Stream*, stack arg [esp+0x8]): 0x58-byte stream entry allocated by the directory iterator. Key fields include m_nSize (+0x00), m_szName (+0x04, compared against "Workbook" by the caller), m_nPosition (+0x3c), m_pBuffer (+0x40), m_nType (+0x48, where 2 denotes a stream), m_pSectorChain (+0x50, heap-allocated array of sector indices), and m_bUseBigBlocks (+0x54, distinguishing 512-byte sectors from 64-byte mini-sectors).
 * 
 * Algorithm and edge cases:
 * - Initializes return code nResult to -1. If pStream is NULL, skips all deallocation and returns -1.
 * - When pStream is non-NULL, checks pStream->m_pSectorChain (+0x50) and calls CRT free() on it if non-NULL, then calls CRT free() on pStream itself and returns 0.
 * - Note that m_pBuffer (+0x40) is not freed here; callers that read stream payload data must release or transfer ownership of m_pBuffer separately before calling FreeStream.
 * 
 * Codegen notes:
 * - Writing a single-exit local (int nResult = -1; if (pStream) { ... nResult = 0; } return nResult;) causes MSVC 7.1 (/O2 /Oy) to hoist "or eax, -1" before the NULL check ("test esi, esi; je") and share a single "pop esi; ret 4" epilogue, matching all 17 instructions exactly.
 */

#include "je_common.h"
#include <stdlib.h>

struct SOle2Stream {
    uint32_t m_nSize;
    char m_szName[56];
    uint32_t m_nPosition;
    void* m_pBuffer;
    uint32_t m_nReserved;
    uint32_t m_nType;
    uint32_t m_nStartSector;
    uint32_t* m_pSectorChain;
    int m_bUseBigBlocks;
};

class COle2Reader {
public:
    int FreeStream(SOle2Stream* pStream);
};

int COle2Reader::FreeStream(SOle2Stream* pStream) {
    int nResult = -1;
    if (pStream) {
        if (pStream->m_pSectorChain) {
            free(pStream->m_pSectorChain);
        }
        free(pStream);
        nResult = 0;
    }
    return nResult;
}

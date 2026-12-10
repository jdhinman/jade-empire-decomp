// Function: je_res_00665970
// Address:  0x00665970 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:43:44.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665970
/*
 * Notes:
 * CMemoryPool::AllocateChunk (VA 0x00665970, 275 bytes) allocates a new backing memory chunk of at least 1024 bytes (__thiscall, `ret 0x4`), grows the chunk descriptor table (`SMemoryChunk`) dynamically (starting at 8 entries and doubling thereafter), and advances `m_pCurrentChunk` to the newly added entry.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `ebx`): `CMemoryPool*`:
 *   - `+0x00`: `SMemoryChunk* m_pChunks` (array of 12-byte chunk headers)
 *   - `+0x04`: `SMemoryChunk* m_pCurrentChunk` (pointer to active chunk inside `m_pChunks`)
 *   - `+0x08`: `int32_t m_nCapacity` (allocated capacity of `m_pChunks`)
 * - `SMemoryChunk` (12 bytes): `+0x00` `uint8_t* m_pBuffer`, `+0x04` `int32_t m_nUsed`, `+0x08` `int32_t m_nSize`.
 * - `nMinBytes` (`[esp+0x4]`): minimum chunk size requested; clamped up to `1024` (`0x400`).
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `nChunkSize = (nMinBytes > 1024) ? nMinBytes : 1024` and allocates `pBuffer = new uint8_t[nChunkSize]` (0x006b27aa); returns `false` on OOM.
 * 2. Computes `nCurrentIndex = (!m_pChunks) ? -1 : (m_pCurrentChunk - m_pChunks)`.
 * 3. If `nCurrentIndex + 1 >= m_nCapacity`, selects `nNewCapacity = (m_nCapacity == 0) ? 8 : (m_nCapacity * 2)` and allocates `pNewChunks = new SMemoryChunk[nNewCapacity]`. On OOM, frees `pBuffer` via `delete[]` (0x006b2306) and returns `false`. Otherwise copies `(nCurrentIndex + 1) * 12` bytes via inline `memcpy`, frees old `m_pChunks`, and updates `m_nCapacity` and `m_pChunks`.
 * 4. Advances `m_pCurrentChunk = &m_pChunks[nCurrentIndex + 1]`, initializes `m_pBuffer = pBuffer`, `m_nSize = nChunkSize`, `m_nUsed = 0`, and returns `true`.
 * 
 * Compiler Codegen Notes:
 * - Writing `if (!m_pChunks) nCurrentIndex = -1; else nCurrentIndex = m_pCurrentChunk - m_pChunks;` places `or ebp, -1` on the fallthrough branch and emits `0x2aaaaaab` magic division by 12, matching all 104 instructions verbatim.
 */

#include "je_common.h"
#include <string.h>

struct SMemoryChunk {
    uint8_t* m_pBuffer;
    int32_t m_nUsed;
    int32_t m_nSize;
};

struct CMemoryPool {
    SMemoryChunk* m_pChunks;
    SMemoryChunk* m_pCurrentChunk;
    int32_t m_nCapacity;

    bool AllocateChunk(int32_t nMinBytes);
};

bool CMemoryPool::AllocateChunk(int32_t nMinBytes) {
    int32_t nChunkSize = nMinBytes;
    if (nChunkSize <= 1024) {
        nChunkSize = 1024;
    }

    uint8_t* pBuffer = new uint8_t[nChunkSize];
    if (!pBuffer) {
        return false;
    }

    int32_t nCurrentIndex;
    if (!m_pChunks) {
        nCurrentIndex = -1;
    } else {
        nCurrentIndex = (int32_t)(m_pCurrentChunk - m_pChunks);
    }

    if (nCurrentIndex + 1 >= m_nCapacity) {
        int32_t nNewCapacity;
        if (m_nCapacity == 0) {
            nNewCapacity = 8;
        } else {
            nNewCapacity = m_nCapacity * 2;
        }

        SMemoryChunk* pNewChunks = new SMemoryChunk[nNewCapacity];
        if (!pNewChunks) {
            delete[] pBuffer;
            return false;
        }

        memcpy(pNewChunks, m_pChunks, (nCurrentIndex + 1) * sizeof(SMemoryChunk));
        delete[] m_pChunks;
        m_nCapacity = nNewCapacity;
        m_pChunks = pNewChunks;
    }

    m_pCurrentChunk = &m_pChunks[nCurrentIndex + 1];
    m_pCurrentChunk->m_pBuffer = pBuffer;
    m_pCurrentChunk->m_nSize = nChunkSize;
    m_pCurrentChunk->m_nUsed = 0;
    return true;
}

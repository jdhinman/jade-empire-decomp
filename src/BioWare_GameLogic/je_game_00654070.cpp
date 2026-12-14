// Function: je_game_00654070
// Address:  0x00654070 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:44:18.390Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654070
/*
 * Notes:
 * Role & Subsystem:
 * `ReleaseExoBuffer` (VA 0x00654070, 35 bytes) in `BioWare_GameLogic.cpp`. Releases a heap-allocated data buffer held by a two-field `{ void* m_pData; uint32_t m_nLength; }` descriptor (matching the layout of `CExoString` or an owned byte/element buffer) and resets both fields to zero. Widely called across game logic, UI, AI, and engine cleanup paths (`0x0041c4f0`, `0x004424d0`, `0x00444ff0`, `0x0044aa10`, `0x0047afa0`, `0x0047bd30`).
 * 
 * Parameters & Key Offsets:
 * - `pBuffer` (`[esp+0x4]`, `CExoBuffer*`): Pointer to the 8-byte buffer descriptor. Must be non-null.
 * - `pBuffer + 0x00` (`m_pData`, `void*`): Heap pointer released via CRT `free` (`0x006b2306`) if non-null.
 * - `pBuffer + 0x04` (`m_nLength`, `uint32_t`): Allocated length/capacity cleared to `0` after freeing.
 * 
 * Algorithm & Side Effects:
 * - Checks `pBuffer->m_pData != NULL`. If null, leaves the struct untouched and returns immediately.
 * - If non-null, calls `free(pBuffer->m_pData)` (`__cdecl`, caller cleans 4 bytes), then zeroes `m_nLength` (`[esi+0x4]`) followed by `m_pData` (`[esi]`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Saving `pBuffer` in `esi` across the `free` call and zeroing `m_nLength` before `m_pData` matches the target binary instruction-for-instruction (12 instructions, 35 bytes).
 */

#include "je_common.h"

extern "C" void free(void* pBlock);

struct CExoBuffer {
    void* m_pData;
    uint32_t m_nLength;
};

void ReleaseExoBuffer(CExoBuffer* pBuffer) {
    if (pBuffer->m_pData) {
        free(pBuffer->m_pData);
        pBuffer->m_nLength = 0;
        pBuffer->m_pData = 0;
    }
}

// Function: je_render_00627970
// Address:  0x00627970 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:32:00.638Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627970
/*
 * Notes:
 * AppendVertexBatchData is a __stdcall Direct3D 9 Aurora renderer helper (12 bytes of stack arguments cleaned via ret 0xC) that delegates a vertex/geometry batch copy to CopyVertexBatchData and then advances three consecutive stream offset fields on the batch structure by the transferred count.
 * 
 * Parameters:
 * - pBatch ([esp+0x4] at entry, preserved in ESI): Pointer to the destination CAurVertexBatch instance (must be non-null).
 * - nCount ([esp+0x8] at entry, preserved in EDI): Number of elements/bytes appended and added to each stream offset.
 * - pSourceData ([esp+0xC] at entry, loaded into EAX): Source buffer/context pointer forwarded to CopyVertexBatchData.
 * 
 * Key struct layout & callee:
 * - CAurVertexBatch+0x120: m_nVertexOffset (uint32_t).
 * - CAurVertexBatch+0x124: m_nNormalOffset (uint32_t).
 * - CAurVertexBatch+0x128: m_nTexCoordOffset (uint32_t).
 * - CopyVertexBatchData (__stdcall, 3 stack parameters): Performs the underlying data copy into the batch buffers.
 * 
 * Algorithm & side effects:
 * Calls CopyVertexBatchData(pBatch, nCount, pSourceData), then increments m_nVertexOffset, m_nNormalOffset, and m_nTexCoordOffset in place by nCount.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Oy) interleaves loading pSourceData into EAX, saving ESI/EDI for pBatch and nCount across the __stdcall call, and emits three direct memory-operand `add DWORD PTR [esi+0x120..0x128], edi` updates before restoring EDI/ESI and returning via `ret 0xC` (15 instructions, 45 bytes).
 */

#include "je_common.h"

struct CAurVertexBatch {
    uint8_t m_pad00[0x120];
    uint32_t m_nVertexOffset;   // +0x120
    uint32_t m_nNormalOffset;   // +0x124
    uint32_t m_nTexCoordOffset; // +0x128
};

extern void __stdcall CopyVertexBatchData(CAurVertexBatch* pBatch, uint32_t nCount, void* pSourceData);

void __stdcall AppendVertexBatchData(CAurVertexBatch* pBatch, uint32_t nCount, void* pSourceData) {
    CopyVertexBatchData(pBatch, nCount, pSourceData);
    pBatch->m_nVertexOffset += nCount;
    pBatch->m_nNormalOffset += nCount;
    pBatch->m_nTexCoordOffset += nCount;
}

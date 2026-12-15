// Function: je_render_00613a90
// Address:  0x00613a90 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:16:52.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613a90
/*
 * Notes:
 * Buffered stream reader helper (`ReadCurrentStreamBytes`) used by the Aurora renderer/asset parser stack to lazily allocate a scratch buffer for the active stream context and read a requested number of bytes from its file handle.
 * 
 * Signature & ABI (`__cdecl`, caller cleans 4 bytes, plain `ret`):
 * - `nByteCount` (`[esp+0x8]` after `push esi`): number of 1-byte elements to read from the active stream.
 * - Returns `char*` in `EAX`: pointer to the context's scratch buffer (`m_pBuffer`) containing the bytes read.
 * 
 * Globals & struct layout:
 * - Reads the active `CStreamReaderContext*` from the top of the global array stack `g_StreamReaderStack` (`m_ppElements` at `0x0079e864`, `m_nCount` at `0x0079e868`, indexed at `[m_nCount - 1]`).
 * - `CStreamReaderContext`: `+0x00` `m_pFile` (`FILE*`), `+0x08` `m_pBuffer` (`char*`), `+0x14` `m_nBufferSize` (`uint32_t`).
 * - If `m_pBuffer == NULL`, allocates `m_nBufferSize` bytes via `malloc` (`0x006b27aa`), stores the pointer at `+0x08`, and writes `'\0'` to `m_pBuffer[0]`.
 * - Calls `fread(pContext->m_pBuffer, 1, nByteCount, pContext->m_pFile)` (`0x006b2fce`) and returns `pContext->m_pBuffer`.
 * 
 * Note: the caller is responsible for ensuring the stream stack is non-empty and `nByteCount <= m_nBufferSize`.
 */

#include "je_common.h"

struct CFileHandle;

extern "C" void* __cdecl malloc(uint32_t nSize);
extern "C" uint32_t __cdecl fread(void* pBuffer, uint32_t nElementSize, uint32_t nCount, CFileHandle* pStream);

struct CStreamReaderContext {
    CFileHandle* m_pFile;
    uint32_t m_nReserved04;
    char* m_pBuffer;
    uint32_t m_nReserved0C;
    uint32_t m_nReserved10;
    uint32_t m_nBufferSize;
};

struct CStreamReaderStack {
    CStreamReaderContext** m_ppElements;
    int32_t m_nCount;
};

extern CStreamReaderStack g_StreamReaderStack;

char* __cdecl ReadCurrentStreamBytes(uint32_t nByteCount) {
    CStreamReaderContext* pContext = g_StreamReaderStack.m_ppElements[g_StreamReaderStack.m_nCount - 1];
    if (!pContext->m_pBuffer) {
        pContext->m_pBuffer = (char*)malloc(pContext->m_nBufferSize);
        pContext->m_pBuffer[0] = '\0';
    }
    fread(pContext->m_pBuffer, 1, nByteCount, pContext->m_pFile);
    return pContext->m_pBuffer;
}

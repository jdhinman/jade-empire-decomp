// Function: je_render_00627a20
// Address:  0x00627a20 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:30:40.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00627a20
/*
 * Notes:
 * ExtractPushBufferIndices unpacks 16-bit triangle mesh indices from an Xbox/NV2A-format GPU push-buffer command stream into a flat caller-supplied index array. Using __cdecl with three parameters—pOutIndices (destination unsigned short buffer), pPushBuffer (pointer to the 32-bit push-buffer stream), and nMaxIndices (maximum number of 16-bit indices to copy)—the function reads the terminating sentinel word from pPushBuffer[0] and starts scanning packets at pPushBuffer + 2.
 * 
 * In each iteration, while the current packet header differs from nSentinel, the function extracts the 13-bit byte count from bits 16..28 ((nHeader >> 16) & 0x1FFF) and converts it to a 16-bit index count (nByteCount >> 1). If copying nCount indices would exceed nMaxIndices, nCount is clamped to nMaxIndices - nCopied. Whenever nCount > 0, it copies nCount * 2 bytes via memcpy from the packet payload to pOutIndices, advances both nCopied and pOutIndices, and then skips the full packet payload in 32-bit words (pCur += nByteCount >> 2) before reading the next header.
 * 
 * Under MSVC 7.1 /O2 /Oi, memcpy inlines as rep movsd followed by rep movsb, and the dead pPushBuffer stack slot is reused to store nCopied while nSentinel is cached in esi across the loop.
 */

#include <string.h>

void __cdecl ExtractPushBufferIndices(unsigned short* pOutIndices, unsigned int* pPushBuffer, int nMaxIndices) {
    unsigned int nSentinel = pPushBuffer[0];
    unsigned int* pCur = pPushBuffer + 2;
    int nCopied = 0;
    unsigned int nHeader = *pCur++;

    while (nHeader != nSentinel) {
        unsigned int nByteCount = (nHeader >> 16) & 0x1fff;
        int nCount = (int)(nByteCount >> 1);
        if (nCount + nCopied > nMaxIndices) {
            nCount = nMaxIndices - nCopied;
        }
        if (nCount > 0) {
            int nBytes = nCount * 2;
            memcpy(pOutIndices, pCur, nBytes);
            nCopied += nCount;
            pOutIndices = (unsigned short*)((unsigned char*)pOutIndices + nBytes);
        }
        pCur += (nByteCount >> 2);
        nHeader = *pCur++;
    }
}

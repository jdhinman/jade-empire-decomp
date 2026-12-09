// Function: je_res_00650d20
// Address:  0x00650d20 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:35:10.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650d20
/*
 * Notes:
 * CGffBufferWriter::ReallocListIndices reallocates or relocates a contiguous block inside the GFF list-indices scratch buffer when serializing or resizing GFF list-index arrays. It first checks that both the GFF header pointer at +0x40 and the list-indices buffer pointer at +0x70 are non-null, returning null immediately if either is uninitialized.
 * 
 * Next, it inspects m_pHeader->m_nListIndicesCount (header +0x34). If the existing block lies at the end of the buffer (m_nListIndicesCount == nOldOffset + nOldSize), it reuses nOldOffset for an in-place resize; otherwise it allocates at the current tail offset. Whenever nDestOffset + nNewSize >= m_nCapacity (+0x74), capacity is increased to m_nGrowStep + nDestOffset + nNewSize, m_nGrowStep (+0x3c) is doubled, existing used bytes are copied into a newly allocated char[] buffer, and the previous buffer is deleted. If relocation was required (nDestOffset != nOldOffset), the original nOldSize bytes are copied to the new offset and nOldSize is added to m_nWastedBytes (+0x78) for fragmentation tracking. Finally, m_nListIndicesCount is set to nDestOffset + nNewSize and m_pBuffer + nDestOffset is returned. Structuring the growth expression without reusing a local end-offset temporary reproduces MSVC 7.1's exact lea/add register sequence.
 */

#include <string.h>

struct SGffHeader {
    unsigned char m_pad00[0x34];
    unsigned int m_nListIndicesCount;
};

class CGffBufferWriter {
public:
    unsigned char m_pad00[0x3c];
    unsigned int m_nGrowStep;
    SGffHeader* m_pHeader;
    unsigned char m_pad44[0x2c];
    char* m_pBuffer;
    unsigned int m_nCapacity;
    unsigned int m_nWastedBytes;

    char* ReallocListIndices(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize);
};

char* CGffBufferWriter::ReallocListIndices(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize) {
    if (!m_pHeader || !m_pBuffer) {
        return 0;
    }

    unsigned int nDestOffset = m_pHeader->m_nListIndicesCount;
    if (nDestOffset == nOldOffset + nOldSize) {
        nDestOffset = nOldOffset;
    }

    if (nDestOffset + nNewSize >= m_nCapacity) {
        m_nCapacity = m_nGrowStep + nDestOffset + nNewSize;
        m_nGrowStep *= 2;
        char* pNewBuf = new char[m_nCapacity];
        memcpy(pNewBuf, m_pBuffer, m_pHeader->m_nListIndicesCount);
        delete[] m_pBuffer;
        m_pBuffer = pNewBuf;
    }

    if (nDestOffset != nOldOffset) {
        memcpy(m_pBuffer + nDestOffset, m_pBuffer + nOldOffset, nOldSize);
        m_nWastedBytes += nOldSize;
    }

    m_pHeader->m_nListIndicesCount = nDestOffset + nNewSize;
    return m_pBuffer + nDestOffset;
}

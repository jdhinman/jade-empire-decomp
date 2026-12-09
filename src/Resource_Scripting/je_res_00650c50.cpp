// Function: je_res_00650c50
// Address:  0x00650c50 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:33:53.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650c50
/*
 * Notes:
 * CGffBufferWriter::ReallocFieldData reallocates or relocates a contiguous block inside the GFF field-data scratch buffer when serializing or resizing variable-length GFF field payloads. It validates that the GFF header pointer at +0x40 and the field-data buffer pointer at +0x64 are non-null, returning null otherwise.
 * 
 * It checks whether the existing block (nOldOffset + nOldSize) sits at the current end of used field data (m_pHeader->m_nFieldDataCount at header +0x2c); if so, the block is resized in place by setting nDestOffset = nOldOffset, otherwise it is appended at the end of the buffer. If nDestOffset + nNewSize reaches or exceeds m_nCapacity (+0x68), the buffer grows to m_nGrowStep + nDestOffset + nNewSize while doubling m_nGrowStep (+0x38), copies existing used bytes into the newly allocated char[] buffer, and frees the old buffer. When the block had to be relocated (nDestOffset != nOldOffset), the old payload bytes are copied to nDestOffset and nOldSize is accumulated into m_nWastedBytes (+0x6c) to track fragmented space. Finally, m_nFieldDataCount is updated to nDestOffset + nNewSize and a pointer to the destination block is returned. Writing m_nCapacity = m_nGrowStep + nDestOffset + nNewSize directly reproduces MSVC 7.1's exact lea/add instruction sequence.
 */

#include <string.h>

struct SGffHeader {
    unsigned char m_pad00[0x2c];
    unsigned int m_nFieldDataCount;
};

class CGffBufferWriter {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_nGrowStep;
    unsigned char m_pad3c[0x4];
    SGffHeader* m_pHeader;
    unsigned char m_pad44[0x20];
    char* m_pBuffer;
    unsigned int m_nCapacity;
    unsigned int m_nWastedBytes;

    char* ReallocFieldData(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize);
};

char* CGffBufferWriter::ReallocFieldData(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize) {
    if (!m_pHeader || !m_pBuffer) {
        return 0;
    }

    unsigned int nDestOffset = m_pHeader->m_nFieldDataCount;
    if (nDestOffset == nOldOffset + nOldSize) {
        nDestOffset = nOldOffset;
    }

    if (nDestOffset + nNewSize >= m_nCapacity) {
        m_nCapacity = m_nGrowStep + nDestOffset + nNewSize;
        m_nGrowStep *= 2;
        char* pNewBuf = new char[m_nCapacity];
        memcpy(pNewBuf, m_pBuffer, m_pHeader->m_nFieldDataCount);
        delete[] m_pBuffer;
        m_pBuffer = pNewBuf;
    }

    if (nDestOffset != nOldOffset) {
        memcpy(m_pBuffer + nDestOffset, m_pBuffer + nOldOffset, nOldSize);
        m_nWastedBytes += nOldSize;
    }

    m_pHeader->m_nFieldDataCount = nDestOffset + nNewSize;
    return m_pBuffer + nDestOffset;
}

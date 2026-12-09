// Function: je_res_00650b80
// Address:  0x00650b80 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:10:41.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650b80
/*
 * Notes:
 * Member function CResourceBufferWriter::ReallocBlock(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize) in the GFF/resource serialization subsystem (0x00650b80, 200 bytes, __thiscall, 4-byte scratch stack slot via push ecx).
 * 
 * Role and Algorithm:
 * Resizes or relocates a serialized byte block inside the writer's growable byte buffer m_pBuffer (offset 0x5C, capacity m_nCapacity at 0x60, exponential growth step m_nGrowStep at 0x34, header pointer m_pHeader at 0x40 with m_nUsedSize at +0x24). Returns NULL if m_pHeader or m_pBuffer is NULL.
 * 1. Starts with nDestOffset = m_pHeader->m_nUsedSize; if the existing block sits right at the tail (nDestOffset == nOldOffset + nOldSize), reuses nDestOffset = nOldOffset in place.
 * 2. If nDestOffset + nNewSize >= m_nCapacity, grows m_nCapacity to m_nGrowStep + nDestOffset + nNewSize, doubles m_nGrowStep, allocates a new buffer via operator new[] (0x006b27aa), copies m_pHeader->m_nUsedSize bytes via intrinsic memcpy, frees the old buffer via operator delete[] (0x006b2306), and replaces m_pBuffer.
 * 3. If the block moved (nDestOffset != nOldOffset), copies nOldSize bytes from m_pBuffer + nOldOffset to m_pBuffer + nDestOffset.
 * 4. Updates m_pHeader->m_nUsedSize = nDestOffset + nNewSize and returns m_pBuffer + nDestOffset.
 * 
 * Compiler Codegen Notes:
 * Writing m_nCapacity = m_nGrowStep + nDestOffset + nNewSize directly causes MSVC 7.1 to emit lea edx, [eax+ebp] / add edx, ecx and matches the exact register assignment across both rep movsd/rep movsb memcpy expansions.
 */

#include <string.h>

struct SBufferHeader {
    unsigned char m_pad00[0x24];
    unsigned int m_nUsedSize;
};

class CResourceBufferWriter {
public:
    unsigned char m_pad00[0x34];
    unsigned int m_nGrowStep;
    unsigned char m_pad38[0x8];
    SBufferHeader* m_pHeader;
    unsigned char m_pad44[0x18];
    char* m_pBuffer;
    unsigned int m_nCapacity;

    char* ReallocBlock(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize);
};

char* CResourceBufferWriter::ReallocBlock(unsigned int nOldOffset, unsigned int nOldSize, unsigned int nNewSize) {
    if (!m_pHeader || !m_pBuffer) {
        return 0;
    }

    unsigned int nDestOffset = m_pHeader->m_nUsedSize;
    if (nDestOffset == nOldOffset + nOldSize) {
        nDestOffset = nOldOffset;
    }

    if (nDestOffset + nNewSize >= m_nCapacity) {
        m_nCapacity = m_nGrowStep + nDestOffset + nNewSize;
        m_nGrowStep *= 2;
        char* pNewBuf = new char[m_nCapacity];
        memcpy(pNewBuf, m_pBuffer, m_pHeader->m_nUsedSize);
        delete[] m_pBuffer;
        m_pBuffer = pNewBuf;
    }

    if (nDestOffset != nOldOffset) {
        memcpy(m_pBuffer + nDestOffset, m_pBuffer + nOldOffset, nOldSize);
    }

    m_pHeader->m_nUsedSize = nDestOffset + nNewSize;
    return m_pBuffer + nDestOffset;
}

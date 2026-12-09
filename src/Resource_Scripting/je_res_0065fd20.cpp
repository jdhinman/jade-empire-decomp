// Function: je_res_0065fd20
// Address:  0x0065fd20 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:27:12.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065fd20
/*
 * Notes:
 * CResTGA::DecompressRLE (0x0065fd20, 187 bytes) decompresses an RLE-encoded TGA/image resource payload in-place, replacing m_pData (+0x44) with the newly allocated uncompressed byte buffer.
 * 
 * Parameters:
 * - this (ecx): CResTGA resource object with m_bDecompressed (+0x28), m_nUncompressedSize (+0x38), m_nCompressedSize (+0x3c), and m_pData (+0x44).
 * 
 * Algorithm and side effects:
 * 1. Saves the original compressed pointer pOldData = m_pData, allocates m_nUncompressedSize + 10 bytes via operator new (0x006b27aa), and assigns m_pData. Returns 0 if allocation fails.
 * 2. Iterates while nDstPos < m_nUncompressedSize:
 *    - Bounds-checks nSrcPos + 2 <= m_nCompressedSize; on overflow jumps to the cleanup block.
 *    - Reads the packet header byte at pOldData[nSrcPos], computing nRunEnd = (header & 0x7f) + nDstPos + 1 and bIsRle = header & 0x80, then advances nSrcPos.
 *    - For RLE packets (bit 7 set), reads one repeat byte and fills m_pData[nDstPos..nRunEnd-1].
 *    - For raw packets (bit 7 clear), checks nSrcPos + (nRunEnd - nDstPos) <= m_nCompressedSize and copies literal bytes from pOldData to m_pData.
 * 3. On success, sets m_bDecompressed = 1 and returns 1. On bounds failure, deletes the new buffer via operator delete (0x006b2306), restores m_pData = pOldData, and returns 0.
 * 
 * Compiler notes:
 * Declaring nSrcPos before nDstPos sets cmp [edi+0x38], eax, and reading (pOldData[nSrcPos] & 0x7f) directly into nRunEnd before bIsRle = pOldData[nSrcPos] & 0x80 produces the exact and dl,0x80 / test dl,dl / je sequence across all 81 instructions.
 */

class CResTGA {
public:
    unsigned char m_pad00[0x28];
    int m_bDecompressed;
    unsigned char m_pad2c[0x0c];
    unsigned int m_nUncompressedSize;
    unsigned int m_nCompressedSize;
    unsigned char m_pad40[0x04];
    unsigned char* m_pData;

    int DecompressRLE();
};

int CResTGA::DecompressRLE() {
    unsigned char* pOldData = m_pData;
    unsigned char* pNewData = new unsigned char[m_nUncompressedSize + 10];
    m_pData = pNewData;
    if (!pNewData) {
        return 0;
    }

    unsigned int nSrcPos = 0;
    unsigned int nDstPos = 0;
    while (nDstPos < m_nUncompressedSize) {
        if (nSrcPos + 2 > m_nCompressedSize) {
            goto fail;
        }
        unsigned int nRunEnd = (pOldData[nSrcPos] & 0x7f) + nDstPos + 1;
        unsigned char bIsRle = pOldData[nSrcPos] & 0x80;
        nSrcPos++;
        if (bIsRle) {
            unsigned char nPixel = pOldData[nSrcPos++];
            while (nDstPos < nRunEnd) {
                m_pData[nDstPos++] = nPixel;
            }
        } else {
            if (nRunEnd - nDstPos + nSrcPos > m_nCompressedSize) {
                goto fail;
            }
            while (nDstPos < nRunEnd) {
                m_pData[nDstPos++] = pOldData[nSrcPos++];
            }
        }
    }

    m_bDecompressed = 1;
    return 1;
fail:
    delete[] m_pData;
    m_pData = pOldData;
    return 0;
}

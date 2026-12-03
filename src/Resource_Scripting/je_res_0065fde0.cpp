// Function: je_res_0065fde0
// Address:  0x0065fde0 (516 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:03.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065fde0
/*
 * Notes:
 * Purpose: Decompresses RLE-encoded 24-bit (RGB/BGR) or 32-bit (RGBA/BGRA) TGA image data in-place on a CResTGA resource object. Allocates a new destination buffer of m_nUncompressedSize + 10 bytes via operator new[] (je_crt_006b27aa) and stores it in m_pData while retaining the compressed source pointer in a local pointer.
 * 
 * Struct Offsets (this in ECX):
 * - +0x28 (int32_t m_bDecompressed): Set to 1 upon successful decompression.
 * - +0x38 (uint32_t m_nUncompressedSize): Expected total output byte count.
 * - +0x3C (uint32_t m_nCompressedSize): Input compressed buffer size used for packet bounds checks.
 * - +0x44 (uint8_t* m_pData): Replaced with newly allocated output buffer; restored to original source pointer on bounds error.
 * - +0x48 (CTgaHeader* m_pHeader): Pointer to 18-byte TGA header; byte +0x10 is pixelDepth (24 = 0x18, 32 = 0x20).
 * 
 * ABI & Codegen Rationale:
 * Compiled as a __thiscall member function with 0 stack arguments. Initializing nSrcIdx and nDstIdx before reading m_pHeader->m_nPixelDepth forces MSVC 2003 to load m_pHeader into EDX instead of ECX. Computing nEndDst from pSrc[nSrcIdx] & 0x7f prior to testing if (pSrc[nSrcIdx++] & 0x80) emits the exact mov bl,dl / and dl,0x80 / and ebx,0x7f / test dl,dl / je sequence instead of a sign-bit jns fold, and aligns the 32-bit RLE loop identically. Storing bytes via m_pData[nDstIdx++] causes MSVC to reload [esi+0x44] per byte due to uint8_t* aliasing rules. A shared cleanup label unifies all four bounds-check failure paths into one operator delete[] (je_crt_006b2306) epilogue.
 * 
 * Edge Cases & Modding Notes:
 * - Adds 10 guard bytes to the allocation (m_nUncompressedSize + 10), preventing minor overrun from malformed trailing packets.
 * - Bounds checks verify at least 1 header + 1 pixel (4 bytes for 24bpp, 5 bytes for 32bpp) before each packet, and verify nSrcIdx + (nEndDst - nDstIdx) <= m_nCompressedSize before raw packet copies; on failure, deletes the new buffer and restores m_pData.
 * - Unsupported pixel depths (anything other than 24 or 32) return 0 without freeing the newly allocated m_pData or restoring pSrc (a minor leak in the original engine).
 * - On success, the original compressed buffer pSrc is not freed by this function (caller/resource manager owns it), and an empty image (m_nUncompressedSize == 0) succeeds immediately for 24/32bpp.
 */

#include "je_common.h"

struct CTgaHeader {
    uint8_t m_pad[0x10];
    uint8_t m_nPixelDepth;
};

class CResTGA {
public:
    uint8_t m_pad00[0x28];
    int32_t m_bDecompressed;
    uint8_t m_pad2c[0x0c];
    uint32_t m_nUncompressedSize;
    uint32_t m_nCompressedSize;
    uint8_t m_pad40[0x04];
    uint8_t* m_pData;
    CTgaHeader* m_pHeader;

    int32_t sub_0065fde0();
};

int32_t CResTGA::sub_0065fde0() {
    uint8_t* pSrc = m_pData;
    m_pData = new uint8_t[m_nUncompressedSize + 10];
    if (!m_pData) {
        return 0;
    }

    uint32_t nSrcIdx = 0;
    uint32_t nDstIdx = 0;
    uint8_t nBpp = m_pHeader->m_nPixelDepth;

    if (nBpp == 24) {
        while (nDstIdx < m_nUncompressedSize) {
            if (nSrcIdx + 4 > m_nCompressedSize) {
                goto cleanup;
            }
            uint32_t nEndDst = nDstIdx + ((pSrc[nSrcIdx] & 0x7f) + 1) * 3;
            if (pSrc[nSrcIdx++] & 0x80) {
                while (nDstIdx < nEndDst) {
                    m_pData[nDstIdx++] = pSrc[nSrcIdx];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx + 1];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx + 2];
                }
                nSrcIdx += 3;
            } else {
                if (nSrcIdx + (nEndDst - nDstIdx) > m_nCompressedSize) {
                    goto cleanup;
                }
                while (nDstIdx < nEndDst) {
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                }
            }
        }
        m_bDecompressed = 1;
        return 1;
    } else if (nBpp == 32) {
        while (nDstIdx < m_nUncompressedSize) {
            if (nSrcIdx + 5 > m_nCompressedSize) {
                goto cleanup;
            }
            uint32_t nEndDst = nDstIdx + ((pSrc[nSrcIdx] & 0x7f) + 1) * 4;
            if (pSrc[nSrcIdx++] & 0x80) {
                while (nDstIdx < nEndDst) {
                    m_pData[nDstIdx++] = pSrc[nSrcIdx];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx + 1];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx + 2];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx + 3];
                }
                nSrcIdx += 4;
            } else {
                if (nSrcIdx + (nEndDst - nDstIdx) > m_nCompressedSize) {
                    goto cleanup;
                }
                while (nDstIdx < nEndDst) {
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                    m_pData[nDstIdx++] = pSrc[nSrcIdx++];
                }
            }
        }
        m_bDecompressed = 1;
        return 1;
    }
    return 0;

cleanup:
    delete[] m_pData;
    m_pData = pSrc;
    return 0;
}

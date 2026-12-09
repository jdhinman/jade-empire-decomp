// Function: je_res_0064f9d0
// Address:  0x0064f9d0 (182 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:02:38.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064f9d0
/*
 * Notes:
 * CResTpcTexture::GetTextureInfo unpacks a loaded BioWare TPC texture resource's header metadata and internal layout offsets into caller-supplied output pointers.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CResTpcTexture`, holding `int m_nMipOffset` at `+0x30`, `int m_nDataOffset` at `+0x34`, `int m_nLayerCount` at `+0x38`, and `STpcFileHeader* m_pHeader` at `+0x40`.
 * - `STpcFileHeader` stores `m_nAlphaTest` (`+0x4`), `unsigned short m_nWidth` (`+0x8`), `unsigned short m_nHeight` (`+0xa`), `unsigned char m_nEncodingFlags` (`+0xc`), `unsigned char m_nMipMapCount` (`+0xd`), `unsigned char m_nFormatFlags` (`+0xe`), and `unsigned int m_nCubeFaceMask` (`+0x10`).
 * - Ten `__thiscall` pointer arguments (`ret 0x28`): `pWidth`, `pHeight`, `pPixelFormat`, `pDataOffset`, `pMipOffset`, `pLayerCount`, `pFormatFlags`, `pAlphaTest`, `pCubeFaceMask`, `pMipMapCount`.
 * 
 * Algorithm & Side Effects:
 * - Returns `0` immediately if `m_pHeader == 0`.
 * - Writes width, height, alpha-test threshold, cube-face mask, mip count, data offset, mip offset, layer count, and format flags to their respective output pointers.
 * - Decodes `m_nEncodingFlags`: bit `1` writes `*pPixelFormat = 1`, bit `2` writes `3`, and bit `4` writes `4`; returns `1`.
 * 
 * Compiler Codegen:
 * - Straight-line 0-frame, 0-call implementation; repeated reads through `m_pHeader` reload `[ecx+0x40]` after each output pointer store because output pointers could alias `this` (`59/59`).
 */

#include "je_common.h"

struct STpcFileHeader {
    unsigned int m_nDataSize;
    unsigned int m_nAlphaTest;
    unsigned short m_nWidth;
    unsigned short m_nHeight;
    unsigned char m_nEncodingFlags;
    unsigned char m_nMipMapCount;
    unsigned char m_nFormatFlags;
    unsigned char m_nReserved;
    unsigned int m_nCubeFaceMask;
};

class CResTpcTexture {
public:
    int GetTextureInfo(
        unsigned int* pWidth,
        unsigned int* pHeight,
        unsigned char* pPixelFormat,
        int* pDataOffset,
        int* pMipOffset,
        int* pLayerCount,
        unsigned int* pFormatFlags,
        unsigned int* pAlphaTest,
        unsigned int* pCubeFaceMask,
        unsigned char* pMipMapCount);

    unsigned char m_padA[0x30];
    int m_nMipOffset;
    int m_nDataOffset;
    int m_nLayerCount;
    unsigned char m_padB[0x4];
    STpcFileHeader* m_pHeader;
};

int CResTpcTexture::GetTextureInfo(
    unsigned int* pWidth,
    unsigned int* pHeight,
    unsigned char* pPixelFormat,
    int* pDataOffset,
    int* pMipOffset,
    int* pLayerCount,
    unsigned int* pFormatFlags,
    unsigned int* pAlphaTest,
    unsigned int* pCubeFaceMask,
    unsigned char* pMipMapCount) {
    if (m_pHeader == 0) {
        return 0;
    }

    *pWidth = m_pHeader->m_nWidth;
    *pHeight = m_pHeader->m_nHeight;
    *pAlphaTest = m_pHeader->m_nAlphaTest;
    *pCubeFaceMask = m_pHeader->m_nCubeFaceMask;
    *pMipMapCount = m_pHeader->m_nMipMapCount;
    *pDataOffset = m_nDataOffset;
    *pMipOffset = m_nMipOffset;
    *pLayerCount = m_nLayerCount;
    *pFormatFlags = m_pHeader->m_nFormatFlags;

    if (m_pHeader->m_nEncodingFlags & 1) {
        *pPixelFormat = 1;
        return 1;
    }
    if (m_pHeader->m_nEncodingFlags & 2) {
        *pPixelFormat = 3;
        return 1;
    }
    if (m_pHeader->m_nEncodingFlags & 4) {
        *pPixelFormat = 4;
    }
    return 1;
}

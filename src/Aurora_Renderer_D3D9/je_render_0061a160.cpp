// Function: je_render_0061a160
// Address:  0x0061a160 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:49:32.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061a160
/*
 * Notes:
 * Role / Subsystem:
 * `WriteTGAFile` exports an uncompressed true-color (type 2) Targa (`.tga`) image file from a raw RGBA/RGB pixel buffer in the Aurora renderer (`Aurora_Renderer_D3D9.cpp`), called by screenshot/texture export routines such as `0x00599C60`.
 * 
 * Parameters & Key Struct Offsets:
 * - Free `cdecl` function with 5 arguments:
 *   - `szFileName` (`[esp+0x4]`): destination `.tga` file path.
 *   - `nWidth` (`[esp+0x8]`), `nHeight` (`[esp+0xC]`): image dimensions in pixels.
 *   - `nBytesPerPixel` (`[esp+0x10]`): byte depth per pixel (e.g., 3 for 24-bit RGB, 4 for 32-bit RGBA).
 *   - `pPixels` (`[esp+0x14]`): source pixel buffer (unmodified by this function).
 * - Packed 18-byte `STGAHeader` (`#pragma pack(push, 1)`) on the stack (`0x18`-byte frame with `FILE* fp`): `m_nImageType = 2`, `m_nWidth = (uint16_t)nWidth`, `m_nHeight = (uint16_t)nHeight`, `m_nBitsPerPixel = (uint8_t)(nBytesPerPixel * 8)`, all remaining header bytes zeroed.
 * 
 * Algorithm & Side Effects:
 * Opens `szFileName` in binary write mode (`"wb"` via `fopen` at `0x006B2B00`), writes the 18-byte header (`fwrite` at `0x006B2B13`), allocates a temporary `nWidth * nHeight * nBytesPerPixel`-byte working copy (`operator new[]` at `0x006B27AA`), copies `pPixels`, converts RGB/RGBA to TGA's BGR/BGRA byte order via `SwapImageRedBlue` (`0x00619420`), flips scanlines vertically via `FlipImageVertical` (`0x00619500`), writes the pixel payload, frees the copy (`operator delete` at `0x006B2306`), and closes the file (`fclose` at `0x006B2A4E`).
 * 
 * Compiler Codegen:
 * Using individual scalar `uint8_t`/`uint16_t` header fields avoids triggering MSVC 7.1 `/GS` cookie protection, keeping the frame at `0x18` bytes; MSVC `/O2` emits triple `add cl, cl` for `* 8`, inlines `memcpy` via `rep movsd`/`rep movsb`, and batches the stack cleanup (`add esp, 0x4C`), matching all 84 instructions cleanly.
 */

#include "je_common.h"
#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
struct STGAHeader {
    uint8_t m_nIdLength;
    uint8_t m_nColorMapType;
    uint8_t m_nImageType;
    uint8_t m_nColorMapOriginLo;
    uint8_t m_nColorMapOriginHi;
    uint8_t m_nColorMapLenLo;
    uint8_t m_nColorMapLenHi;
    uint8_t m_nColorMapDepth;
    uint16_t m_nXOrigin;
    uint16_t m_nYOrigin;
    uint16_t m_nWidth;
    uint16_t m_nHeight;
    uint8_t m_nBitsPerPixel;
    uint8_t m_nImageDescriptor;
};
#pragma pack(pop)

extern void SwapImageRedBlue(uint8_t* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBytesPerPixel);
extern void FlipImageVertical(uint8_t* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBytesPerPixel);

void WriteTGAFile(const char* szFileName, int32_t nWidth, int32_t nHeight, int32_t nBytesPerPixel, const void* pPixels) {
    STGAHeader header;
    header.m_nIdLength = 0;
    header.m_nColorMapType = 0;
    header.m_nImageType = 2;
    header.m_nColorMapOriginLo = 0;
    header.m_nColorMapOriginHi = 0;
    header.m_nColorMapLenLo = 0;
    header.m_nColorMapLenHi = 0;
    header.m_nColorMapDepth = 0;
    header.m_nXOrigin = 0;
    header.m_nYOrigin = 0;
    header.m_nWidth = (uint16_t)nWidth;
    header.m_nHeight = (uint16_t)nHeight;
    header.m_nBitsPerPixel = (uint8_t)(nBytesPerPixel * 8);
    header.m_nImageDescriptor = 0;

    FILE* fp = fopen(szFileName, "wb");
    fwrite(&header, sizeof(header), 1, fp);

    int32_t nSize = nWidth * nHeight * nBytesPerPixel;
    uint8_t* pCopy = new uint8_t[nSize];
    memcpy(pCopy, pPixels, nSize);

    SwapImageRedBlue(pCopy, nWidth, nHeight, nBytesPerPixel);
    FlipImageVertical(pCopy, nWidth, nHeight, nBytesPerPixel);

    fwrite(pCopy, 1, nSize, fp);
    delete[] pCopy;
    fclose(fp);
}

// Function: je_render_006195d0
// Address:  0x006195d0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:38:06.473Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006195d0
/*
 * Notes:
 * ReadTgaHeader (Aurora_Renderer_D3D9.cpp, VA 0x006195D0) is a free __cdecl utility helper used by the D3D9 renderer texture/image loading paths to parse the fixed 18-byte Targa (TGA) file header from an open CRT FILE stream.
 * 
 * Parameters:
 * - pFile (SFileStream*, [esp+4]): open CRT FILE* positioned at the start of the TGA header.
 * - pOutWidth (int*, [esp+8]): output pointer receiving the 16-bit unsigned image width (header offset +0x0C).
 * - pOutHeight (int*, [esp+12]): output pointer receiving the 16-bit unsigned image height (header offset +0x0E).
 * - pOutBytesPerPixel (int*, [esp+16]): output pointer receiving the pixel stride in bytes, derived from the 8-bit pixel depth at header offset +0x10 divided by 8 (right-shifted by 3).
 * 
 * Algorithm and side effects: allocates a packed 18-byte STgaHeader on the stack (aligned to a 20-byte frame via `sub esp, 0x14`), calls `fread(&header, 18, 1, pFile)` (VA 0x006B2FCE) to read the header and advance the stream by 18 bytes, then zero-extends width, height, and pixel depth into the three output pointers.
 * 
 * Edge cases and invariants: assumes all four pointer arguments are valid non-null pointers and does not check the return value of `fread` or validate TGA image type/ID length fields.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): defining STgaHeader with `#pragma pack(push, 1)` scalar fields rather than a `char[18]` array suppresses `/GS` stack cookie insertion while preserving the exact 0x14 stack frame and combined `add esp, 0x24` cleanup after the `__cdecl` `fread` call.
 */

#include "je_common.h"

struct SFileStream;

extern "C" size_t fread(void* pBuffer, size_t nElementSize, size_t nCount, SFileStream* pStream);

#pragma pack(push, 1)
struct STgaHeader {
    uint8_t m_nIdLength;
    uint8_t m_nColorMapType;
    uint8_t m_nImageType;
    uint16_t m_nColorMapOrigin;
    uint16_t m_nColorMapLength;
    uint8_t m_nColorMapDepth;
    uint16_t m_nXOrigin;
    uint16_t m_nYOrigin;
    uint16_t m_nWidth;
    uint16_t m_nHeight;
    uint8_t m_nBitsPerPixel;
    uint8_t m_nImageDescriptor;
};
#pragma pack(pop)

void ReadTgaHeader(SFileStream* pFile, int* pOutWidth, int* pOutHeight, int* pOutBytesPerPixel) {
    STgaHeader header;
    fread(&header, sizeof(STgaHeader), 1, pFile);
    *pOutWidth = header.m_nWidth;
    *pOutHeight = header.m_nHeight;
    *pOutBytesPerPixel = header.m_nBitsPerPixel >> 3;
}

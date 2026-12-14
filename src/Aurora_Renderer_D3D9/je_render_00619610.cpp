// Function: je_render_00619610
// Address:  0x00619610 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:42:26.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619610
/*
 * Notes:
 * Role & Subsystem:
 * TGA texture pixel-buffer reader helper (`ReadImagePixelData`, `Aurora_Renderer_D3D9.cpp`), called directly by the TGA loader at `0x00619640` (at `0x00619706`) immediately after parsing the `.tga` header (`width`, `height`, `bytesPerPixel`) via `0x006195d0`.
 * 
 * Parameters & ABI:
 * Standard x86 `__cdecl` free function (`ret`, caller cleans stack) taking four 32-bit parameters:
 * - `[esp+4]` (`FILE* pFile`): open binary CRT stream positioned at the start of the uncompressed TGA pixel payload.
 * - `[esp+8]` (`int nWidth`): image width in pixels.
 * - `[esp+12]` (`int nHeight`): image height in pixels.
 * - `[esp+16]` (`int nBytesPerPixel`): pixel stride in bytes (typically 3 for RGB24 or 4 for RGBA32).
 * 
 * Algorithm & Side Effects:
 * Computes `nTotalBytes = nWidth * nHeight * nBytesPerPixel` using two signed 32-bit `imul` instructions into `esi`, allocates `nTotalBytes` from the CRT heap via `malloc` (`0x006b27aa`), reads `nTotalBytes` single-byte elements from `pFile` into the buffer via `fread(pBuffer, 1, nTotalBytes, pFile)` (`0x006b2fce`), and returns the heap pointer in `EAX`. No integer-overflow, null-allocation, or short-read checks are performed; callers own the returned buffer and must release it with `free`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, `esi` holds `nTotalBytes` and `edi` holds `pBuffer` across both CRT calls, and stack cleanup for `malloc` (4 B) and `fread` (16 B) is coalesced into a single `add esp, 0x14`.
 */

#include <stdio.h>
#include <stdlib.h>

void* ReadImagePixelData(FILE* pFile, int nWidth, int nHeight, int nBytesPerPixel) {
    int nTotalBytes = nWidth * nHeight * nBytesPerPixel;
    void* pBuffer = malloc(nTotalBytes);
    fread(pBuffer, 1, nTotalBytes, pFile);
    return pBuffer;
}

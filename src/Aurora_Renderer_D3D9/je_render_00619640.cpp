// Function: je_render_00619640
// Address:  0x00619640 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:30:33.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619640
/*
 * Notes:
 * `LoadTgaImage` (at `0x00619640`, 283 bytes) is a `__cdecl` image loader in the Aurora D3D9 renderer that opens a Targa (`.tga`) file from disk (retrying with a `.tga` suffix if the raw path fails), parses its header and raw pixel payload, closes the file, and runs pixel format post-processing.
 * 
 * ### Parameters & Return Value
 * - `szFilename` (`const char*`): Path or base filename of the `.tga` texture. Returns `NULL` immediately if null or empty (`szFilename[0] == '\0'`).
 * - `pWidth` (`int32_t*`): Output pointer receiving the image width from `ReadTgaHeader` (`0x006195d0`).
 * - `pHeight` (`int32_t*`): Output pointer receiving the image height from `ReadTgaHeader`.
 * - `pBpp` (`int32_t*`): Output pointer receiving bits-per-pixel from `ReadTgaHeader`.
 * - Returns `uint8_t*`: Newly allocated, post-processed pixel buffer, or `NULL` if the file cannot be opened.
 * 
 * ### Algorithm & Side Effects
 * 1. Validates `szFilename != NULL && szFilename[0] != '\0'`.
 * 2. Formats `szFilename` into a 256-byte stack buffer `szPath` using `FormatSafeString(szPath, 256, "%s", szFilename)` (`0x005d5030`) and tries `fopen(szPath, "rb")` (`0x006b2b00`).
 * 3. If `fopen` fails, reformats with `"%s.tga"` (`0x00709940`) and retries `fopen(szPath, "rb")`; returns `NULL` if still null.
 * 4. Calls `ReadTgaHeader(pFile, pWidth, pHeight, pBpp)` (`0x006195d0`), allocates and reads pixels via `ReadTgaPixelData(pFile, *pWidth, *pHeight, *pBpp)` (`0x00619610`), closes `pFile` via `fclose` (`0x006b2a4e`), converts pixels in-place via `PostProcessTgaPixels(pPixels, *pWidth, *pHeight, *pBpp)` (`0x00619500`), and returns `pPixels`.
 * 
 * ### Compiler Codegen Notes
 * The 256-byte `char szPath[256]` stack array triggers MSVC 7.1 `/GS` stack cookie protection (`sub esp, 0x108`, `__security_cookie` at `0x00769df4`, `__security_check_cookie` at `0x006b2a40`) across all three return epilogues, and `/O2` coalesces the three `__cdecl` cleanup adjustments at L74 (`add esp, 0x34`) after `ReadTgaHeader`/`ReadTgaPixelData`/`fclose`/`PostProcessTgaPixels`.
 */

#include "je_common.h"
#include <stdio.h>

extern int32_t __cdecl FormatSafeString(char* szDest, int32_t nMaxLen, const char* szFmt, ...);
extern void __cdecl ReadTgaHeader(FILE* pFile, int32_t* pWidth, int32_t* pHeight, int32_t* pBpp);
extern uint8_t* __cdecl ReadTgaPixelData(FILE* pFile, int32_t nWidth, int32_t nHeight, int32_t nBpp);
extern void __cdecl PostProcessTgaPixels(uint8_t* pPixels, int32_t nWidth, int32_t nHeight, int32_t nBpp);

uint8_t* __cdecl LoadTgaImage(const char* szFilename, int32_t* pWidth, int32_t* pHeight, int32_t* pBpp) {
    char szPath[256];

    if (!szFilename || szFilename[0] == '\0') {
        return 0;
    }

    FormatSafeString(szPath, 256, "%s", szFilename);
    FILE* pFile = fopen(szPath, "rb");
    if (!pFile) {
        FormatSafeString(szPath, 256, "%s.tga", szFilename);
        pFile = fopen(szPath, "rb");
        if (!pFile) {
            return 0;
        }
    }

    ReadTgaHeader(pFile, pWidth, pHeight, pBpp);
    uint8_t* pPixels = ReadTgaPixelData(pFile, *pWidth, *pHeight, *pBpp);
    fclose(pFile);
    PostProcessTgaPixels(pPixels, *pWidth, *pHeight, *pBpp);
    return pPixels;
}

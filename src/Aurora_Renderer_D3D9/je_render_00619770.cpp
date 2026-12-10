// Function: je_render_00619770
// Address:  0x00619770 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:41:40.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00619770
/*
 * Notes:
 * LoadTgaImage (VA 0x00619770, 276 bytes) is a `__cdecl` TGA texture file loader that validates the requested filename, initializes the output pointers, attempts to open the file verbatim or with a `.tga` extension fallback, decodes the image stream, and closes the file.
 * 
 * Parameters & Key Offsets:
 * - `szFileName` (`[esp+0x4]`, held in `edi`): input path or base filename; `NULL` or empty string returns `0` immediately.
 * - `ppOutPixels` (`[esp+0x8]`, held in `ebx`): output pointer receiving decoded pixel buffer (zero-initialized).
 * - `pOutWidth` (`[esp+0x0c]`, held in `ebp`): output image width (zero-initialized).
 * - `pOutHeight` (`[esp+0x10]`): output image height (zero-initialized).
 * - Stack frame: 256-byte `char szPath[256]` plus 4-byte MSVC 7.1 `/GS` security cookie (`sub esp, 0x104`, checked via `__security_check_cookie` at 0x006b2a40 on all three return paths).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `szFileName == NULL || szFileName[0] == '\0'`.
 * 2. Zeroes `*ppOutPixels`, `*pOutWidth`, and `*pOutHeight`.
 * 3. Formats `szFileName` into `szPath` via `SafeSnprintf(szPath, 256, "%s", szFileName)` (0x005d5030) and opens it via `fopen(szPath, "rb")` (0x006b2b00).
 * 4. If the initial open fails, retries with `"%s.tga"` and `"rb"`.
 * 5. If a file stream was opened, calls `ReadTgaStream(pFile, ppOutPixels, pOutWidth, pOutHeight)` (0x006195d0), closes the handle via `fclose` (0x006b2a4e), and returns `1`; otherwise returns `0`.
 * 
 * Compiler Codegen Notes:
 * - Wrapping `ReadTgaStream` / `CloseFileStream` / `return 1;` inside `if (pFile)` followed by a trailing `return 0;` places the failure epilogue after the success epilogue (`je` past `ReadTgaStream`), matching all 79 instructions and all three `/GS` cookie checks verbatim.
 */

#include "je_common.h"

struct CFileStream;

extern "C" {
    int32_t SafeSnprintf(char* szDest, int32_t nMaxLen, const char* szFmt, ...);
    CFileStream* OpenFileStream(const char* szPath, const char* szMode);
    int32_t CloseFileStream(CFileStream* pFile);
    void ReadTgaStream(CFileStream* pFile, void** ppOutPixels, int32_t* pOutWidth, int32_t* pOutHeight);
}

int32_t LoadTgaImage(const char* szFileName, void** ppOutPixels, int32_t* pOutWidth, int32_t* pOutHeight) {
    char szPath[256];

    if (!szFileName || szFileName[0] == '\0') {
        return 0;
    }

    *ppOutPixels = 0;
    *pOutWidth = 0;
    *pOutHeight = 0;

    SafeSnprintf(szPath, 256, "%s", szFileName);
    CFileStream* pFile = OpenFileStream(szPath, "rb");
    if (!pFile) {
        SafeSnprintf(szPath, 256, "%s.tga", szFileName);
        pFile = OpenFileStream(szPath, "rb");
    }

    if (pFile) {
        ReadTgaStream(pFile, ppOutPixels, pOutWidth, pOutHeight);
        CloseFileStream(pFile);
        return 1;
    }

    return 0;
}

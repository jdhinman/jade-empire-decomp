// Function: je_render_005dabb0
// Address:  0x005dabb0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:44:52.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dabb0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer text-label UTF-8 setter (`CAurTextLabel::SetUtf8Text`). Converts a NUL-terminated UTF-8 string into the label's internal UTF-16 (`unsigned short`) buffer via Win32 `MultiByteToWideChar(CP_UTF8, ...)`, growing the buffer with `free`/`malloc` if required, invalidates the cached font glyph run, and resets layout flags.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CAurTextLabel` instance.
 *   - `+0x18`: `unsigned short* m_pWideText` (UTF-16 string buffer).
 *   - `+0x1C`: `void* m_pGlyphRun` (font glyph run handle passed to `InvalidateGlyphRun`).
 *   - `+0x2C`: `unsigned int m_nWideCapacity` (current buffer capacity / length in UTF-16 code units).
 *   - `+0x34`: `int m_nDirtyFlag` (cleared to `0`).
 *   - `+0x40`: `int m_nCachedWidth` (cleared to `0`).
 * - `pszUtf8` (`[esp+0x8]` after `push ebx`, preserved in `ebx`): NUL-terminated UTF-8 source string (`ret 0x4`).
 * - `g_pFontTextureManager` (`0x75ECF4`): global font texture manager singleton (`InvalidateGlyphRun` at `0x647840`).
 * 
 * Algorithm & Side Effects:
 * 1. Queries required UTF-16 code unit count `nLen` via `MultiByteToWideChar(CP_UTF8, 0, pszUtf8, -1, m_pWideText, 0)`.
 * 2. If `nLen > m_nWideCapacity` (unsigned comparison), frees `m_pWideText` and allocates `nLen * 2` bytes via `malloc`.
 * 3. Performs the actual UTF-8-to-UTF-16 conversion into `m_pWideText`, updates `m_nWideCapacity = nLen`, and explicitly NUL-terminates `m_pWideText[nLen - 1] = 0`.
 * 4. Calls `g_pFontTextureManager->InvalidateGlyphRun(m_pGlyphRun)` and clears `m_nDirtyFlag` and `m_nCachedWidth` to `0`.
 * 
 * Compiler Codegen Details:
 * - MSVC hoists the IAT pointer for `MultiByteToWideChar` into `ebp` across both calls and reuses `ebx = 0` (`xor ebx, ebx`) for the second call's `dwFlags`, the trailing NUL terminator store, and both field clears.
 */

#include <windows.h>

extern "C" {
    void free(void* pMem);
    void* malloc(unsigned int nSize);
}

class CFontTextureManager {
public:
    void InvalidateGlyphRun(void* pRunHandle);
};

extern CFontTextureManager* g_pFontTextureManager;

class CAurTextLabel {
public:
    unsigned char m_pad00[0x18];
    unsigned short* m_pWideText;
    void* m_pGlyphRun;
    unsigned char m_pad20[0x0C];
    unsigned int m_nWideCapacity;
    unsigned char m_pad30[0x04];
    int m_nDirtyFlag;
    unsigned char m_pad38[0x08];
    int m_nCachedWidth;

    void SetUtf8Text(const char* pszUtf8);
};

void CAurTextLabel::SetUtf8Text(const char* pszUtf8) {
    unsigned int nLen = (unsigned int)MultiByteToWideChar(CP_UTF8, 0, pszUtf8, -1, m_pWideText, 0);
    if (nLen > m_nWideCapacity) {
        free(m_pWideText);
        m_pWideText = (unsigned short*)malloc(nLen * sizeof(unsigned short));
    }
    MultiByteToWideChar(CP_UTF8, 0, pszUtf8, -1, m_pWideText, nLen);
    m_nWideCapacity = nLen;
    m_pWideText[nLen - 1] = 0;
    g_pFontTextureManager->InvalidateGlyphRun(m_pGlyphRun);
    m_nDirtyFlag = 0;
    m_nCachedWidth = 0;
}

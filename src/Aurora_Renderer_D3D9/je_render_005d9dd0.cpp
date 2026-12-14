// Function: je_render_005d9dd0
// Address:  0x005d9dd0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:02:42.611Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9dd0
/*
 * Notes:
 * Measures how many characters of a fixed-width font string fit within a horizontal width limit (`CFixedWidthFont::MeasureString`), stopping at width overflow, character count cap, or newline.
 * 
 * Parameters & Key Fields:
 * - `pOut` (`STextMetrics*`): In/out metrics struct (`m_nCharCount` at `+0x08` acts as an input stop-index cap and receives the measured character count; `m_fWidth` at `+0x0c` receives the accumulated pixel width).
 * - `szText` (`const char*`): Null-terminated ASCII string to measure.
 * - `fMaxWidth` (`float`): Maximum horizontal width threshold; each glyph midpoint is tested at `fWidth + 8.0f > fMaxWidth`.
 * - `bIgnoreNewline` (`unsigned char`): When `0`, stops upon encountering `'\n'` (`0x0a`).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `nLen = strlen(szText)` (inlined via `/Oi`).
 * 2. Iterates `i = 0 .. nLen - 1` with `fWidth` starting at `0.0f` and stepping by `16.0f` per glyph.
 * 3. If `fWidth + 8.0f > fMaxWidth`, `i == pOut->m_nCharCount`, or `(!bIgnoreNewline && szText[i] == '\n')`, writes `pOut->m_fWidth = fWidth`, `pOut->m_nCharCount = i`, and returns early.
 * 4. Otherwise writes `pOut->m_fWidth = fWidth` and `pOut->m_nCharCount = nLen`.
 */

#include <string.h>

struct STextMetrics {
    unsigned char m_pad00[0x08];
    int m_nCharCount;
    float m_fWidth;
};

struct CFixedWidthFont {
    void MeasureString(STextMetrics* pOut, const char* szText, float fMaxWidth, unsigned char bIgnoreNewline);
};

void CFixedWidthFont::MeasureString(STextMetrics* pOut, const char* szText, float fMaxWidth, unsigned char bIgnoreNewline) {
    int nLen = (int)strlen(szText);
    float fWidth = 0.0f;
    for (int i = 0; i < nLen; i++) {
        if (fWidth + 8.0f > fMaxWidth || i == pOut->m_nCharCount || (!bIgnoreNewline && szText[i] == '\n')) {
            pOut->m_fWidth = fWidth;
            pOut->m_nCharCount = i;
            return;
        }
        fWidth += 16.0f;
    }
    pOut->m_fWidth = fWidth;
    pOut->m_nCharCount = nLen;
}

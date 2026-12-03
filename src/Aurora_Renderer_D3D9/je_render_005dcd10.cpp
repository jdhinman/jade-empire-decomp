// Function: je_render_005dcd10
// Address:  0x005dcd10 (1042 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:11.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dcd10
/*
 * Notes:
 * AuroraTextLayout::sub_005dcd10 (Aurora_Renderer_D3D9.cpp) performs word-wrapping and line-break layout for UTF-16 text rendered by Jade Empire's D3D9 Aurora text renderer.
 * 
 * Struct layout (AuroraTextLayout):
 * - +0x04 m_nFlags (int32_t): layout flags; if both m_nFlags and m_nWidth are 0, layout returns early.
 * - +0x0c m_nWidth (int32_t): default wrap box width used when wrapWidth < 0.
 * - +0x14 m_fScale (float): horizontal text scale factor applied to glyph advance widths.
 * - +0x18 m_pText (uint16_t*): null-terminated UTF-16 source string.
 * - +0x1c m_nFontId (int32_t): font identifier passed to g_pFontManager->GetFont and GetGlyphTable.
 * - +0x30 m_lineWidths (CExoArrayList<int32_t>): output pixel widths per wrapped line (truncated via x87 fistp).
 * - +0x3c m_lineStarts (CExoArrayList<int32_t>): output starting character indices into m_pText for each line.
 * 
 * Related structures:
 * - FontObject: +0x04 m_scaleA (primary font scale), +0x08 m_scaleB (alternate font scale); methods GetHeight(), GetCharPage(uint16_t), IsAltFont(GlyphKey).
 * - GlyphInfo: +0x00 m_flags (0xff marks an invalid/missing glyph and aborts layout), +0x0a/+0x0b/+0x0c signed ABC advance metrics (int8_t m_a, m_b, m_c).
 * - GlyphKey: 4-byte struct holding uint16_t m_ch and uint8_t m_page (+1 byte pad).
 * 
 * Algorithm & Edge Cases:
 * - Returns early if (m_nFlags == 0 && m_nWidth == 0), m_pText is null/empty, or Prepare() fails.
 * - Resets m_lineWidths and m_lineStarts element counts to 0, pushes initial line start 0, then walks UTF-16 code units.
 * - Glyph width is (m_a + m_b + m_c) * m_fScale * scale; zero-width glyphs fall back to fontHeight * 0.5f.
 * - Recognizes '\n' (0x0a) and CanBreakLine(pText, lineStartPtr) break opportunities. A trailing '\n' followed by NUL exits the loop cleanly without emitting an extra empty line.
 * - Wraps when charWidth + curLineWidth >= maxWrapWidth - 6.0f or on '\n'. If no prior break opportunity exists on the current line (lastBreakIdx == 0), performs a hard mid-word break; otherwise breaks at lastBreakIdx, advancing past whitespace delimiters (0x09 tab, 0x0d CR, 0x20 space, 0x3000 CJK fullwidth space) and skipping consecutive whitespace at the wrap point.
 * - Appends the final line's truncated width to m_lineWidths after the loop.
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * - __thiscall member function taking one 32-bit stack argument (ret 0x4) with a 0x30-byte local frame and x87 FPU math.
 * - CExoArrayList<int32_t>::Add is defined inline (growth factor 2x, initial capacity 8) so MSVC selectively inlines the hot wrap-path appends while emitting out-of-line calls at the cold boundary points.
 * - Declaring and zero-initializing `float charWidth = 0.0f;` between `curLineWidth` and `curWordWidth` before the loop is key for MSVC 13.10's x87 commutative `OPADD` operand ordering: the dead initial store is eliminated, while `charWidth`'s symbol/SSA ordering between `curLineWidth` and `curWordWidth` causes MSVC to emit `fld charWidth; fadd curLineWidth` followed by `fld curWordWidth; fadd charWidth`, matching all 316 instructions byte-for-byte.
 */

#include "je_common.h"

struct GlyphKey {
    uint16_t m_ch;
    uint8_t m_page;
    uint8_t m_pad;
};

struct GlyphInfo {
    uint8_t m_flags;
    uint8_t m_pad01[9];
    int8_t m_a;
    int8_t m_b;
    int8_t m_c;
};

struct FontObject {
    uint32_t m_pad00;
    float m_scaleA;
    float m_scaleB;

    float GetHeight();
    uint8_t GetCharPage(uint16_t ch);
    int32_t IsAltFont(GlyphKey key);
};

struct GlyphTable {
    GlyphInfo* FindGlyph(const GlyphKey& key);
};

struct FontManager {
    FontObject* GetFont(int32_t fontId);
    GlyphTable* GetGlyphTable(int32_t fontId);
};

extern FontManager* g_pFontManager;
extern bool __cdecl CanBreakLine(const uint16_t* cur, const uint16_t* lineStart);

template <typename T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nNumElements;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);

    void Add(const T& value) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 8);
        }
        m_pData[m_nNumElements++] = value;
    }
};

struct AuroraTextLayout {
    uint32_t m_pad00;
    int32_t m_nFlags;
    uint32_t m_pad08;
    int32_t m_nWidth;
    uint32_t m_pad10;
    float m_fScale;
    uint16_t* m_pText;
    int32_t m_nFontId;
    uint32_t m_pad20[4];
    CExoArrayList<int32_t> m_lineWidths;
    CExoArrayList<int32_t> m_lineStarts;

    bool Prepare();
    void sub_005dcd10(int32_t wrapWidth);
};

void AuroraTextLayout::sub_005dcd10(int32_t wrapWidth) {
    if ((m_nFlags == 0 && m_nWidth == 0) || m_pText == 0 || *m_pText == 0) {
        return;
    }
    uint16_t* pText = m_pText;
    m_lineWidths.m_nNumElements = 0;
    m_lineStarts.m_nNumElements = 0;
    if (!Prepare()) {
        return;
    }

    FontObject* pFont = g_pFontManager->GetFont(m_nFontId);
    GlyphTable* pGlyphTable = g_pFontManager->GetGlyphTable(m_nFontId);

    int32_t lastBreakIdx = 0;
    int32_t charIndex = 0;
    float curLineWidth = 0.0f;
    float charWidth = 0.0f;
    float curWordWidth = 0.0f;
    float maxLineWidth = 0.0f;

    float maxWrapWidth = (float)(wrapWidth < 0 ? m_nWidth : wrapWidth);
    float fontHeight = pFont->GetHeight();


    m_lineStarts.Add(0);
    GlyphKey key;

    while (pText != 0 && *pText != 0) {
        key.m_page = pFont->GetCharPage(*pText);
        key.m_ch = *pText;

        GlyphInfo* pGlyph = pGlyphTable->FindGlyph(key);
        if (pGlyph == 0 || pGlyph->m_flags == 0xff) {
            return;
        }

        float scale = !pFont->IsAltFont(key) ? pFont->m_scaleA : pFont->m_scaleB;
        charWidth = (float)(pGlyph->m_a + pGlyph->m_b + pGlyph->m_c) * m_fScale * scale;
        if (charWidth == 0.0f) {
            charWidth = fontHeight * 0.5f;
        }

        int32_t isNewline = (*pText == 0xa);
        if (isNewline || CanBreakLine(pText, &m_pText[m_lineStarts.m_pData[m_lineStarts.m_nNumElements - 1]])) {
            lastBreakIdx = charIndex;
            curWordWidth = 0.0f;
            if (isNewline && pText[1] == 0) {
                break;
            }
        }

        if (charWidth + curLineWidth >= maxWrapWidth - 6.0f || isNewline) {
            if (lastBreakIdx == 0) {
                m_lineStarts.Add(charIndex + isNewline);
                m_lineWidths.Add((int32_t)curLineWidth);
                curWordWidth = 0.0f;
                lastBreakIdx = charIndex;
            } else {
                uint16_t bch = m_pText[lastBreakIdx];
                if (bch == 0x9 || bch == 0xd || bch == 0x20 || bch == 0x3000) {
                    m_lineStarts.Add(lastBreakIdx + 1);
                } else {
                    m_lineStarts.Add(lastBreakIdx);
                }
                m_lineWidths.Add((int32_t)(curLineWidth - curWordWidth));
                lastBreakIdx = 0;
            }

            if (curLineWidth > maxLineWidth) {
                maxLineWidth = curLineWidth;
            }
            curLineWidth = curWordWidth;

            int32_t skipped = 0;
            while (pText != 0 && (*pText == 0x9 || *pText == 0xd || *pText == 0x20 || *pText == 0x3000)) {
                pText++;
                skipped++;
            }
            if (skipped > 0) {
                charIndex += skipped - 1;
                pText--;
            }
        }

        curLineWidth += charWidth;
        curWordWidth += charWidth;
        if (pText != 0) {
            pText++;
            charIndex++;
        }
    }

    m_lineWidths.Add((int32_t)curLineWidth);
}

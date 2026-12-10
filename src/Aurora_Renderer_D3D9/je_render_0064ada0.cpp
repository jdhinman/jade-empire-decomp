// Function: je_render_0064ada0
// Address:  0x0064ada0 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:00:26.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064ada0
/*
 * Notes:
 * `CTextListSubWidget::SetLineText` (at `0x0064ada0`, 278 bytes) sets or replaces the text string for a given line index in an Aurora GUI multi-line text list widget, dynamically growing the backing line array if needed, reflowing line wrap metrics with the active font, and notifying the enclosing multi-line edit widget when new lines were appended.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CTextListSubWidget*`): Embedded sub-object located at offset `+0x29c` within `CMultiLineTextEdit`.
 *   - `+0x08`: `CTextFont* m_pFont` — active font object used to compute line wrap/layout metrics via `LayoutTextLine(CTextLine*, int32_t, int32_t)` (`0x005d9cf0`).
 *   - `+0x24`: `CTextLineArray m_aLines` — Aurora dynamic array (`m_pData` at `+0x24`, `m_nCount` at `+0x28`, `m_nCapacity` at `+0x2c`), growing by doubling capacity (initial capacity `8`) via `Allocate` (`0x00648350`).
 *   - `+0x50`: `int32_t m_nMaxWidth` — maximum line wrap width passed to `LayoutTextLine`.
 * - `nLineIdx` (`int32_t`): Zero-based target line index.
 * - `szText` (`const char*`): Null-terminated ASCII string to copy into the target `CTextLine` (`0x24` bytes, vtable `0x0070eedc`, text pointer `m_szText` at `+0x04`, wrap state `m_nWrapPos`/`m_nWrapWidth` at `+0x18`/`+0x1c`).
 * 
 * ### Algorithm & Side Effects
 * 1. While `m_aLines.m_nCount <= nLineIdx`, allocates a fresh zero-initialized `CTextLine` via `operator new` (`0x006b27aa`), appends it to `m_aLines`, and sets `bGrew = true`.
 * 2. Retrieves `pLine = m_aLines.m_pData[nLineIdx]`, computes `nLen = strlen(szText)`, caches `pOldText = pLine->m_szText`, allocates `nLen + 1` bytes via `malloc` (`0x006b423f`), null-terminates `pLine->m_szText[nLen]`, copies via `strncpy` (`0x006b2db0`), and releases `pOldText` via `free` (`0x006b423a`) if non-null.
 * 3. If `m_pFont` is non-null, resets `pLine->m_nWrapPos = 0` and `pLine->m_nWrapWidth = 0` and invokes `m_pFont->LayoutTextLine(pLine, m_nMaxWidth, 0)`.
 * 4. If `bGrew` is true, adjusts `this` backward by `0x29c` bytes to obtain the parent `CMultiLineTextEdit*` and calls `UpdateScroll()` (`0x00649c30`).
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2 /Oi` hoists `bGrew = true` into the growth-loop preheader right after `lea esi, [ebp+0x24]`, inlines `strlen` into an aligned byte-scanning loop (`mov edi, edi` 2-byte alignment NOP at `0x64ae3e`), and preserves `pOldText` load ordering after `strlen` so `ebp` is freed cleanly across the loop.
 */

#include "je_common.h"
#include <string.h>
#include <stdlib.h>

class CTextLine {
public:
    virtual void Destroy() {}

    char* m_szText;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint16_t m_wField10;
    uint16_t m_wField12;
    uint32_t m_nField14;
    int32_t m_nWrapPos;
    int32_t m_nWrapWidth;
    uint32_t m_nField20;

    CTextLine() {
        m_szText = 0;
        m_nField20 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_wField10 = 0;
        m_wField12 = 0;
        m_nField14 = 0;
        m_nWrapPos = 0;
        m_nWrapWidth = 0;
    }
};

class CTextLineArray {
public:
    CTextLine** m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nNewCapacity);
    void Add(CTextLine* pLine) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = pLine;
    }
};

class CTextFont {
public:
    void LayoutTextLine(CTextLine* pLine, int32_t nMaxWidth, int32_t nFlag);
};

class CMultiLineTextEdit {
public:
    void UpdateScroll();
};

class CTextListSubWidget {
public:
    uint8_t m_pad00[0x08];
    CTextFont* m_pFont;
    uint8_t m_pad0C[0x18];
    CTextLineArray m_aLines;
    uint8_t m_pad30[0x20];
    int32_t m_nMaxWidth;

    void SetLineText(int32_t nLineIdx, const char* szText);
};

void CTextListSubWidget::SetLineText(int32_t nLineIdx, const char* szText) {
    bool bGrew = false;
    while (m_aLines.m_nCount <= nLineIdx) {
        CTextLine* pNewLine = new CTextLine();
        m_aLines.Add(pNewLine);
        bGrew = true;
    }

    CTextLine* pLine = m_aLines.m_pData[nLineIdx];
    size_t nLen = strlen(szText);
    char* pOldText = pLine->m_szText;
    pLine->m_szText = (char*)malloc(nLen + 1);
    pLine->m_szText[nLen] = '\0';
    strncpy(pLine->m_szText, szText, nLen);

    if (pOldText) {
        free(pOldText);
    }

    if (m_pFont) {
        pLine->m_nWrapPos = 0;
        pLine->m_nWrapWidth = 0;
        m_pFont->LayoutTextLine(pLine, m_nMaxWidth, 0);
    }

    if (bGrew) {
        ((CMultiLineTextEdit*)((uint8_t*)this - 0x29c))->UpdateScroll();
    }
}

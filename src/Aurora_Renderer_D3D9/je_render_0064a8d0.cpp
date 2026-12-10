// Function: je_render_0064a8d0
// Address:  0x0064a8d0 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:33:05.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a8d0
/*
 * Notes:
 * CMultiLineTextEdit::MergeWithNextLine re-layouts a modified text line (`nLineIndex`, `ret 0x4`) in an embedded `CTextListSubWidget` (offset `+0x29c`, containing `m_pFont` at `+0x2a4`, `m_ppLines` at `+0x2c0`, `m_nLineCount` at `+0x2c4`, and `m_nMaxLineWidth` at `+0x2ec`) and pulls wrapped continuation text back from the following line when no explicit newline separates them.
 * 
 * First, it zeroes `m_nWrapPos` (`+0x18`) and `m_nWrapWidth` (`+0x1c`) on `m_ppLines[nLineIndex]` and calls `m_pFont->LayoutTextLine(pLine, m_nMaxLineWidth, 0)` (0x005d9cf0). If `nNextLine = nLineIndex + 1` is still within `m_nLineCount` and the character at `m_szText[m_nEndOffset + m_nStartOffset]` (`+0x04`, `+0x0c`, `+0x08`) is not `'\n'` (0x0a), it appends the entire text of `m_ppLines[nNextLine]` (length computed via inline `strlen`) to `m_ppLines[nLineIndex]` via `AppendText` (0x006480d0).
 * 
 * It then clears `m_ppLines[nNextLine]` via `SetText("", 0)` (0x00648080), resets its wrap fields (`+0x18`, `+0x1c`) to 0, re-layouts it via `LayoutTextLine`, and calls `ReflowWrappedLine(nLineIndex)` (0x0064a660). If `m_ppLines[nNextLine]->m_szText[0]` remains empty (`'\0'`), it removes that now-empty line via virtual `m_listWidget.RemoveLineAt(nNextLine)` (vtable `+0x98`). Always returns 0.
 * 
 * Under MSVC 7.1 `/O2`, caching `nNextLine = nLineIndex + 1` in `edi` while keeping the combined `if` without a temporary `CTextLine*` aligns the scratch register round-robin phase (`eax`/`ecx`/`edx`) from L31 through L82 for an exact 83/83 match.
 */

#include "je_common.h"
#include <string.h>

struct CTextLine {
    uint32_t m_nField00;
    char* m_szText;
    int32_t m_nStartOffset;
    int32_t m_nEndOffset;
    uint32_t m_nField10;
    uint32_t m_nField14;
    int32_t m_nWrapPos;
    int32_t m_nWrapWidth;

    void SetText(const char* szText, int32_t nLen);
    void AppendText(const char* szText, int32_t nLen);
};

class CFontRenderer {
public:
    void LayoutTextLine(CTextLine* pLine, int32_t nMaxWidth, int32_t bFlag);
};

class CTextListSubWidget {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {}
    virtual void RemoveLineAt(int32_t nLineIndex) {}

    uint32_t m_nField04;
    CFontRenderer* m_pFont;
    uint8_t m_pad0C[0x18];
    CTextLine** m_ppLines;
    int32_t m_nLineCount;
    uint8_t m_pad2C[0x24];
    int32_t m_nMaxLineWidth;
};

class CMultiLineTextEdit {
public:
    uint8_t m_pad00[0x29C];
    CTextListSubWidget m_listWidget;

    void ReflowWrappedLine(int32_t nLineIndex);
    int32_t MergeWithNextLine(int32_t nLineIndex);
};

int32_t CMultiLineTextEdit::MergeWithNextLine(int32_t nLineIndex) {
    m_listWidget.m_ppLines[nLineIndex]->m_nWrapPos = 0;
    m_listWidget.m_ppLines[nLineIndex]->m_nWrapWidth = 0;
    m_listWidget.m_pFont->LayoutTextLine(m_listWidget.m_ppLines[nLineIndex], m_listWidget.m_nMaxLineWidth, 0);

    int32_t nNextLine = nLineIndex + 1;
    if (nNextLine != m_listWidget.m_nLineCount &&
        m_listWidget.m_ppLines[nLineIndex]->m_szText[m_listWidget.m_ppLines[nLineIndex]->m_nEndOffset + m_listWidget.m_ppLines[nLineIndex]->m_nStartOffset] != '\n') {
        m_listWidget.m_ppLines[nLineIndex]->AppendText(
            m_listWidget.m_ppLines[nNextLine]->m_szText,
            strlen(m_listWidget.m_ppLines[nNextLine]->m_szText));
        m_listWidget.m_ppLines[nNextLine]->SetText("", 0);
        m_listWidget.m_ppLines[nNextLine]->m_nWrapPos = 0;
        m_listWidget.m_ppLines[nNextLine]->m_nWrapWidth = 0;
        m_listWidget.m_pFont->LayoutTextLine(m_listWidget.m_ppLines[nNextLine], m_listWidget.m_nMaxLineWidth, 0);
        ReflowWrappedLine(nLineIndex);
        if (m_listWidget.m_ppLines[nNextLine]->m_szText[0] == '\0') {
            m_listWidget.RemoveLineAt(nNextLine);
        }
    }

    return 0;
}

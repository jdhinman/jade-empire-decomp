// Function: je_render_00649e90
// Address:  0x00649e90 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:44:46.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00649e90
/*
 * Notes:
 * CTextBox::SetCaretLine repositions the active text-editing caret to a target line index within a multi-line editable text box, preserving horizontal alignment across differing line widths and scrolling the visible window as needed.
 * 
 * Parameters & Layout:
 * - this (ECX): CTextBox* containing m_pFont (CFontRenderer* at +0x08), m_fCaretX (float at +0x0C), m_nCaretLine (int32_t at +0x10), m_nCaretColumn (int32_t at +0x14), m_fCaretOffsetX (float at +0x18), m_fAlignFactor (float at +0x1C), m_pLines (CTextBoxLine** at +0x24), m_nNumLines (int32_t at +0x28), m_nMaxLines (int32_t at +0x30), m_nFirstVisibleLine (int32_t at +0x44), m_nVisibleLineCount (int32_t at +0x48), and m_fBoxWidth (float at +0x50).
 * - CTextBoxLine stores m_szText (char* at +0x04) and m_fLineWidth (float at +0x14).
 * - nLine ([esp+4]): int32_t target line index.
 * 
 * Algorithm & Side Effects:
 * 1. Rejects nLine < 0 or nLine > m_nNumLines (returns false).
 * 2. When nLine == m_nNumLines (trailing empty line): if m_nNumLines < 1, sets m_nCaretLine = nLine, m_nCaretColumn = 0, m_fCaretOffsetX = 0.0f and returns true. Otherwise verifies that the final line's text is non-empty, ends with '\n', and nLine < m_nMaxLines before setting the same trailing state and returning true.
 * 3. For an existing line (0 <= nLine < m_nNumLines), computes the horizontal alignment indent of the previous line (0.0f if out of range) and the target line via (m_fBoxWidth - pLine->m_fLineWidth) * m_fAlignFactor, sets m_nCaretLine = nLine and m_nCaretColumn = -1, and calls m_pFont->SetCaretFromOffset(&m_fCaretX, pLine->m_szText, (fOldIndent + m_fCaretOffsetX) - fNewIndent, 0).
 * 4. Adjusts m_nFirstVisibleLine if nLine lies above or below the visible viewport [m_nFirstVisibleLine, m_nFirstVisibleLine + m_nVisibleLineCount - 1], and returns true.
 * 
 * Codegen Details:
 * Inlining strlen via <string.h> emits the exact push ebp / byte scan loop, and computing fOldIndent and fNewIndent with the exact x87 fsub/fmul/fadd/fsub st, st(1) stack order matches all 102 instructions on the first compile.
 */

#include <string.h>

struct CTextBoxLine {
    uint32_t m_pad00;
    char* m_szText;
    uint32_t m_pad08[3];
    float m_fLineWidth;
};

class CFontRenderer {
public:
    void SetCaretFromOffset(float* pCaretX, char* szText, float fOffsetX, int32_t nFlags);
};

class CTextBox {
public:
    uint32_t m_pad00[2];
    CFontRenderer* m_pFont;
    float m_fCaretX;
    int32_t m_nCaretLine;
    int32_t m_nCaretColumn;
    float m_fCaretOffsetX;
    float m_fAlignFactor;
    uint32_t m_pad20;
    CTextBoxLine** m_pLines;
    int32_t m_nNumLines;
    uint32_t m_pad2C;
    int32_t m_nMaxLines;
    uint32_t m_pad34[4];
    int32_t m_nFirstVisibleLine;
    int32_t m_nVisibleLineCount;
    uint32_t m_pad4C;
    float m_fBoxWidth;

    bool SetCaretLine(int32_t nLine);
};

bool CTextBox::SetCaretLine(int32_t nLine) {
    if (nLine < 0 || nLine > m_nNumLines) {
        return false;
    }

    if (nLine == m_nNumLines) {
        if (m_nNumLines < 1) {
            m_nCaretLine = nLine;
            m_nCaretColumn = 0;
            m_fCaretOffsetX = 0.0f;
            return true;
        }
        char* szText = m_pLines[m_nNumLines - 1]->m_szText;
        int32_t nLen = strlen(szText);
        if (nLen <= 0 || szText[nLen - 1] != '\n' || nLine >= m_nMaxLines) {
            return false;
        }
        m_nCaretLine = nLine;
        m_nCaretColumn = 0;
        m_fCaretOffsetX = 0.0f;
        return true;
    }

    float fOldIndent;
    if (m_nCaretLine >= 0 && m_nCaretLine < m_nNumLines) {
        fOldIndent = (m_fBoxWidth - m_pLines[m_nCaretLine]->m_fLineWidth) * m_fAlignFactor;
    } else {
        fOldIndent = 0.0f;
    }

    float fNewIndent = (m_fBoxWidth - m_pLines[nLine]->m_fLineWidth) * m_fAlignFactor;
    m_nCaretLine = nLine;
    m_nCaretColumn = -1;
    m_pFont->SetCaretFromOffset(&m_fCaretX, m_pLines[nLine]->m_szText, (fOldIndent + m_fCaretOffsetX) - fNewIndent, 0);

    if (nLine < m_nFirstVisibleLine) {
        m_nFirstVisibleLine = nLine;
    } else if (nLine > m_nFirstVisibleLine + m_nVisibleLineCount - 1) {
        m_nFirstVisibleLine = nLine - m_nVisibleLineCount + 1;
    }

    return true;
}

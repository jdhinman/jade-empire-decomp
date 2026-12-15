// Function: je_render_0064a660
// Address:  0x0064a660 (620 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:43:56.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a660
/*
 * Notes:
 * Iteratively word-wraps and splits overflowing text lines starting at nStartIndex in a BioWare Aurora GUI text display control (CGuiTextDisplay::WrapLinesFromIndex, __thiscall, 1 stack argument, ret 0x4).
 * 
 * Parameters and key fields:
 * - nStartIndex (int): index into m_Lines where wrapping begins; advances by 1 on each wrap iteration.
 * - this+0x2A0 (unsigned char m_bWordWrap): enables multi-line wrapping when non-zero.
 * - this+0x2A4 (CFont* m_pFont): font metrics object providing CalculateLineBreak(pLine, m_nMaxLineWidth, m_bWordWrap), which computes pLine->m_nBreakOffset (+0x0C).
 * - this+0x2C0 (CTextLineArray m_Lines): dynamic array of CTextLine* (m_pElements +0x2C0, m_nNumElements +0x2C4, m_nArraySize +0x2C8) with doubling growth starting at 8.
 * - this+0x2CC (int m_nMaxLines): maximum line count cap; wrapping stops if m_Lines.m_nNumElements == m_nMaxLines.
 * - this+0x2EC (int m_nMaxLineWidth): maximum pixel width per line.
 * 
 * Algorithm and side effects:
 * 1. Measures the current line's string length (inline strlen) and calls m_pFont->CalculateLineBreak.
 * 2. Advances nBreak past an optional single space (' ') and/or newline ('\n').
 * 3. If nBreak == 0 and nLen != 0, returns -1 (line cannot fit even a single character). If nBreak == nLen, m_Lines.m_nNumElements == m_nMaxLines, or m_bWordWrap == 0, returns 0.
 * 4. Otherwise moves the overflow substring [nBreak .. nLen) onto line nLineIndex + 1:
 *    - If nLineIndex + 1 >= m_Lines.m_nNumElements, allocates a new 36-byte CTextLine, copies formatting fields (+0x08, +0x0C, +0x10, +0x14), allocates a new char buffer for the remainder, copies via strncpy, and appends via m_Lines.Add.
 *    - Otherwise reallocates m_Lines[nLineIndex + 1]->m_pszText to prepend the remainder ahead of the existing next-line text via two strncpy calls and deletes the old buffer.
 * 5. Truncates m_Lines[nLineIndex]->m_pszText to [0 .. nBreak) in a newly allocated buffer, deletes the old buffer, and loops on nLineIndex + 1.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /G7):
 * Copying nStartIndex into a local `int nLineIndex` reproduces the prologue `mov esi, [esp+0x24]; mov [esp+0x28], esi; jmp` and 16-byte loop alignment (`lea ecx, [ecx+0x0]`). Combining `if (nBreak == 0 && nLen != 0) return -1;` avoids branchless `neg/sbb` folding and matches the exact `test ebp, ebp; je` + `or eax, -1` epilogue.
 */

#include <string.h>

class CTextLine {
public:
    virtual ~CTextLine() {}

    char* m_pszText;
    int m_nField08;
    int m_nBreakOffset;
    unsigned short m_nField10;
    unsigned short m_nField12;
    int m_nField14;
    int m_nField18;
    int m_nField1C;
    int m_nField20;

    CTextLine() {
        m_pszText = 0;
        m_nField20 = 0;
        m_nField08 = 0;
        m_nBreakOffset = 0;
        m_nField10 = 0;
        m_nField12 = 0;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField1C = 0;
    }
};

class CFont {
public:
    void CalculateLineBreak(CTextLine* pLine, int nMaxWidth, unsigned char bWordWrap);
};

class CTextLineArray {
public:
    CTextLine** m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nNewSize);

    void Add(CTextLine* pLine) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements] = pLine;
        m_nNumElements++;
    }
};

class CGuiTextDisplay {
public:
    unsigned char m_pad00[0x2A0];
    unsigned char m_bWordWrap;
    unsigned char m_pad2A1[0x2A4 - 0x2A1];
    CFont* m_pFont;
    unsigned char m_pad2A8[0x2C0 - 0x2A8];
    CTextLineArray m_Lines;
    int m_nMaxLines;
    unsigned char m_pad2D0[0x2EC - 0x2D0];
    int m_nMaxLineWidth;

    int WrapLinesFromIndex(int nStartIndex);
};

int CGuiTextDisplay::WrapLinesFromIndex(int nStartIndex) {
    int nLineIndex = nStartIndex;
    while (true) {
        CTextLine* pLine = m_Lines.m_pElements[nLineIndex];
        char* pszText = pLine->m_pszText;
        int nLen = (int)strlen(pszText);

        m_pFont->CalculateLineBreak(pLine, m_nMaxLineWidth, m_bWordWrap);

        int nBreak = m_Lines.m_pElements[nLineIndex]->m_nBreakOffset;
        if (pszText[nBreak] == ' ') {
            nBreak++;
        }
        if (pszText[nBreak] == '\n') {
            nBreak++;
        }

        if (nBreak == 0 && nLen != 0) {
            return -1;
        }
        if (nBreak == nLen || m_Lines.m_nNumElements == m_nMaxLines || m_bWordWrap == 0) {
            return 0;
        }

        int nNextIndex = nLineIndex + 1;
        if (m_Lines.m_nNumElements <= nNextIndex) {
            CTextLine* pNewLine = new CTextLine();
            pNewLine->m_nField08 = m_Lines.m_pElements[nLineIndex]->m_nField08;
            pNewLine->m_nBreakOffset = m_Lines.m_pElements[nLineIndex]->m_nBreakOffset;
            pNewLine->m_nField10 = m_Lines.m_pElements[nLineIndex]->m_nField10;
            pNewLine->m_nField14 = m_Lines.m_pElements[nLineIndex]->m_nField14;

            char* pOldText = pNewLine->m_pszText;
            int nRemLen = nLen - nBreak;
            pNewLine->m_pszText = new char[nRemLen + 1];
            pNewLine->m_pszText[nRemLen] = '\0';
            strncpy(pNewLine->m_pszText, pszText + nBreak, nRemLen);
            if (pOldText != 0) {
                delete[] pOldText;
            }
            m_Lines.Add(pNewLine);
        } else {
            CTextLine* pNextLine = m_Lines.m_pElements[nNextIndex];
            int nRemLen = nLen - nBreak;
            char* pOldNext = pNextLine->m_pszText;
            int nOldNextLen = (int)strlen(pOldNext);
            pNextLine->m_pszText = new char[nOldNextLen + nRemLen + 1];
            pNextLine->m_pszText[nOldNextLen + nRemLen] = '\0';
            strncpy(pNextLine->m_pszText, pszText + nBreak, nRemLen);
            strncpy(pNextLine->m_pszText + nRemLen, pOldNext, nOldNextLen);
            if (pOldNext != 0) {
                delete[] pOldNext;
            }
        }

        CTextLine* pCurLine = m_Lines.m_pElements[nLineIndex];
        char* pOldCur = pCurLine->m_pszText;
        pCurLine->m_pszText = new char[nBreak + 1];
        pCurLine->m_pszText[nBreak] = '\0';
        strncpy(pCurLine->m_pszText, pszText, nBreak);
        if (pOldCur != 0) {
            delete[] pOldCur;
        }

        nLineIndex = nNextIndex;
    }
}

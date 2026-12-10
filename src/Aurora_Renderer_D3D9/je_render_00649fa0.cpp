// Function: je_render_00649fa0
// Address:  0x00649fa0 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:33:51.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00649fa0
/*
 * Notes:
 * `CTextListSubWidget::SetCaretColumn` (at `0x00649fa0`, 283 bytes) updates the active horizontal text caret column within an Aurora GUI multi-line text list widget, recursively wrapping across previous or subsequent lines when the requested column underflows `< 0` or overflows past the end (or trailing newline) of the current line, and recomputing glyph caret pixel geometry via the active font.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CTextListSubWidget*`):
 *   - `+0x00`: vtable pointer with `GetCurrentLine()` at `+0xa8` (slot 42), `SetCurrentLine(int32_t)` at `+0xac` (slot 43), and `SetCaretColumn(int32_t)` at `+0xb4` (slot 45).
 *   - `+0x08`: `CTextFont* m_pFont` — font renderer whose `ComputeTextCaret(&m_nCaretInfo, szText, 1000000.0f, 1)` (`0x005d9dd0`) computes visual caret offsets.
 *   - `+0x0c`: `uint32_t m_nCaretInfo` — start of the caret state block (`m_nCurrentLine` at `+0x10`, `m_nCaretColumn` at `+0x14`, `m_nCaretPixelX` at `+0x18`).
 *   - `+0x24`: `CTextLine** m_ppLines` — pointer array of `CTextLine` entries (each storing `char* m_szText` at `+0x04`).
 *   - `+0x28`: `int32_t m_nLineCount` — number of lines currently stored.
 * - `nColumn` (`int32_t`): Desired zero-based character column on the current line (may be negative or exceed line length to wrap).
 * 
 * ### Algorithm & Side Effects
 * 1. If `nColumn < 0`, attempts `SetCurrentLine(GetCurrentLine() - 1)`; if that succeeds, recursively calls `SetCaretColumn(strlen(m_ppLines[m_nCurrentLine]->m_szText) + nColumn)` and returns its result; otherwise returns `false`.
 * 2. If `GetCurrentLine() >= m_nLineCount`, zeroes `m_nCaretPixelX` and `m_nCaretColumn` and returns `true`.
 * 3. Computes `nLen = strlen(szText)` for the current line. If `nColumn > nLen` or `(nColumn == nLen && nColumn > 0 && szText[nColumn - 1] == '\n')`, tries `SetCurrentLine(GetCurrentLine() + 1)` and recursively calls `SetCaretColumn(nColumn - nLineLen)`, or clamps `m_nCaretColumn = nLineLen` if no next line exists. Otherwise sets `m_nCaretColumn = nColumn`.
 * 4. Invokes `m_pFont->ComputeTextCaret(&m_nCaretInfo, m_ppLines[m_nCurrentLine]->m_szText, 1000000.0f, 1)` (`0x49742400`) and returns `true`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2 /Oi` inlines all three `strlen` scans directly as byte-stepping loops (`xor ebx, ebx` held live as the zero comparator across the entire function) and emits dedicated inline epilogues for each early `bool` return (`al`).
 */

#include "je_common.h"
#include <string.h>

class CTextLine {
public:
    uint32_t m_nVtable;
    char* m_szText;
};

class CTextFont {
public:
    void ComputeTextCaret(void* pCaretInfo, const char* szText, float fMaxWidth, int32_t bFlag);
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
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {}
    virtual int32_t GetCurrentLine() { return 0; }
    virtual bool SetCurrentLine(int32_t nLine) { return false; }
    virtual void V2C() {}
    virtual bool SetCaretColumn(int32_t nColumn);

    uint32_t m_nField04;
    CTextFont* m_pFont;
    uint32_t m_nCaretInfo;
    int32_t m_nCurrentLine;
    int32_t m_nCaretColumn;
    int32_t m_nCaretPixelX;
    uint8_t m_pad1C[0x08];
    CTextLine** m_ppLines;
    int32_t m_nLineCount;
};

bool CTextListSubWidget::SetCaretColumn(int32_t nColumn) {
    if (nColumn < 0) {
        if (SetCurrentLine(GetCurrentLine() - 1)) {
            int32_t nLen = (int32_t)strlen(m_ppLines[m_nCurrentLine]->m_szText);
            return SetCaretColumn(nLen + nColumn);
        }
        return false;
    }

    if (GetCurrentLine() >= m_nLineCount) {
        m_nCaretPixelX = 0;
        m_nCaretColumn = 0;
        return true;
    }

    char* szText = m_ppLines[m_nCurrentLine]->m_szText;
    int32_t nLen = (int32_t)strlen(szText);
    if (nColumn > nLen || (nColumn == nLen && nColumn > 0 && szText[nColumn - 1] == '\n')) {
        int32_t nLineLen = (int32_t)strlen(szText);
        if (SetCurrentLine(GetCurrentLine() + 1)) {
            return SetCaretColumn(nColumn - nLineLen);
        }
        m_nCaretColumn = nLineLen;
    } else {
        m_nCaretColumn = nColumn;
    }

    m_pFont->ComputeTextCaret(&m_nCaretInfo, m_ppLines[m_nCurrentLine]->m_szText, 1000000.0f, 1);
    return true;
}

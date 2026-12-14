// Function: je_render_00648a20
// Address:  0x00648a20 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:07:30.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648a20
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer console/text-edit key handler (`CTextEditInput::ProcessKeyEvent`). Synchronizes the enclosing console owner (located at `this - 0x29C` via multiple-inheritance layout), dispatches the key event through virtual slot 27 (`+0x6C`), clamps the caret line and column against the line list, and invokes the font renderer to clamp the caret column if it exceeds the current line's string length.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CTextEditInput` subobject at offset `+0x29C` within `CTextConsoleOwner`.
 *   - `+0x08`: `CTextFontRenderer* m_pFontRenderer` (`ClampCaretColumn` at `0x5D9DD0`).
 *   - `+0x0C`: `int m_nCaretState` (passed by pointer to `ClampCaretColumn`).
 *   - `+0x10`: `int m_nCaretLine`.
 *   - `+0x14`: `int m_nCaretCol`.
 *   - `+0x24`: `STextLineEntry** m_ppLines` (`m_pszText` at entry `+0x04`).
 *   - `+0x28`: `int m_nLineCount`.
 * - `nKeyCode` (`[esp+0x8]` after `push esi`): virtual key code (`ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `((CTextConsoleOwner*)((char*)this - 0x29C))->SyncTextLayout()` (`0x648940`).
 * 2. Calls virtual `ApplyKeyInput(nKeyCode)` (`vtable + 0x6C`).
 * 3. If `m_nCaretLine >= m_nLineCount`, clamps `m_nCaretLine = (m_nLineCount > 0) ? (m_nLineCount - 1) : 0` and sets `m_nCaretCol = 1000000` (`0xF4240`).
 * 4. If `(unsigned int)m_nCaretLine < (unsigned int)m_nLineCount`, measures `strlen(m_ppLines[m_nCaretLine]->m_pszText)`; if strictly less than `m_nCaretCol`, calls `m_pFontRenderer->ClampCaretColumn(&m_nCaretState, pszText, 1000000.0f, 0)`.
 * 5. Returns `1`.
 * 
 * Compiler Codegen Details:
 * - MSVC `/Oi` expands `strlen` inline using `lea edi, [eax+1]; ...; sub eax, edi` with `push edi`/`pop edi` scoped to the inner branch, and encodes `1000000.0f` as `push 0x49742400`.
 */

#include <string.h>

class CTextConsoleOwner {
public:
    void SyncTextLayout();
};

class CTextFontRenderer {
public:
    void ClampCaretColumn(int* pCaretState, const char* pszLine, float fMaxWidth, int nFlags);
};

struct STextLineEntry {
    int m_nFlags;
    const char* m_pszText;
};

class CTextEditInput {
public:
    CTextConsoleOwner* m_pOwnerUnused;
    CTextFontRenderer* m_pFontRenderer;
    int m_nCaretState;
    int m_nCaretLine;
    int m_nCaretCol;
    unsigned char m_pad18[0x0C];
    STextLineEntry** m_ppLines;
    int m_nLineCount;

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26();
    virtual void ApplyKeyInput(int nKeyCode);

    int ProcessKeyEvent(int nKeyCode);
};

int CTextEditInput::ProcessKeyEvent(int nKeyCode) {
    ((CTextConsoleOwner*)((char*)this - 0x29C))->SyncTextLayout();
    ApplyKeyInput(nKeyCode);
    int nLineCount = m_nLineCount;
    if (m_nCaretLine >= nLineCount) {
        m_nCaretLine = (nLineCount > 0) ? (nLineCount - 1) : 0;
        m_nCaretCol = 1000000;
    }
    if ((unsigned int)m_nCaretLine < (unsigned int)nLineCount) {
        const char* pszText = m_ppLines[m_nCaretLine]->m_pszText;
        if ((int)strlen(pszText) < m_nCaretCol) {
            m_pFontRenderer->ClampCaretColumn(&m_nCaretState, pszText, 1000000.0f, 0);
        }
    }
    return 1;
}

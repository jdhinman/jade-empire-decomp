// Function: je_render_0064ab40
// Address:  0x0064ab40 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:20:36.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064ab40
/*
 * Notes:
 * CTextDocumentBase::DeleteChars(int nCount) deletes up to nCount characters starting at the current caret column on the current caret line of a multi-line text document embedded at offset +0x29c inside CTextEditBox. It first validates that m_nCaretLine (+0x10) is within [0, m_nLineCount) (m_nLineCount at +0x28), returning false otherwise. It retrieves the line object from m_ppLines[m_nCaretLine] (+0x24), computes its string length via an inlined byte-scan strlen over pLine->m_szText (+0x04), and clamps nRemove to nLen - m_nCaretCol whenever nLen < m_nCaretCol + nRemove (m_nCaretCol at +0x14). If the entire line is being deleted (nLen == nRemove), it dispatches virtual DeleteLine(m_nCaretLine) at vtable slot 38 (+0x98); otherwise it calls pLine->RemoveChars(m_nCaretCol, nRemove) and notifies the enclosing CTextEditBox via static_cast<CTextEditBox*>(this)->OnLineModified(m_nCaretLine) (adjusting this by -0x29c). Finally, it updates the caret via virtual SetCaretColumn(m_nCaretCol) at vtable slot 45 (+0xb4) and returns true. Copying nCount into a local nRemove before strlen keeps nRemove in edi and m_nCaretLine in ebp under MSVC 7.1.
 */

#include <string.h>

class CTextLine {
public:
    unsigned char m_pad00[0x04];
    const char* m_szText;

    void RemoveChars(int nPos, int nCount);
};

class CEditControlBase {
public:
    virtual void BaseVFunc();
    unsigned char m_pad04[0x298];
};

class CTextEditBox;

class CTextDocumentBase {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void DeleteLine(int nLine);
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void SetCaretColumn(int nCol);

    unsigned char m_pad04[0x0c];
    int m_nCaretLine;
    int m_nCaretCol;
    unsigned char m_pad18[0x0c];
    CTextLine** m_ppLines;
    int m_nLineCount;

    bool DeleteChars(int nCount);
};

class CTextEditBox : public CEditControlBase, public CTextDocumentBase {
public:
    void OnLineModified(int nLine);
};

bool CTextDocumentBase::DeleteChars(int nCount) {
    if (m_nCaretLine < 0 || m_nCaretLine >= m_nLineCount) {
        return false;
    }
    CTextLine* pLine = m_ppLines[m_nCaretLine];
    int nRemove = nCount;
    int nLen = (int)strlen(pLine->m_szText);
    if (nLen < m_nCaretCol + nRemove) {
        nRemove = nLen - m_nCaretCol;
    }
    if (nLen == nRemove) {
        DeleteLine(m_nCaretLine);
    } else {
        pLine->RemoveChars(m_nCaretCol, nRemove);
        static_cast<CTextEditBox*>(this)->OnLineModified(m_nCaretLine);
    }
    SetCaretColumn(m_nCaretCol);
    return true;
}

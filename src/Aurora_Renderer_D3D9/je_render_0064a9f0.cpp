// Function: je_render_0064a9f0
// Address:  0x0064a9f0 (333 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:32:25.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a9f0
/*
 * Notes:
 * CTextEditDocument::InsertText (0x0064a9f0, 333 bytes) inserts a null-terminated text string into a multi-line editable text box at the active caret position, allocating a new CTextLine when appending past the current line count and optionally truncating overflow characters.
 * 
 * Parameters:
 * - this (CTextEditDocument*, ecx): Second base subobject (at offset +0x29C inside CGuiTextEdit) holding m_bAllowOverflow (+0x04), m_nCaretLine (+0x10), m_nCaretCol (+0x14), m_aLines (+0x24: CTextLine** m_pElements, int32_t m_nCount, int32_t m_nAllocated), m_nMaxLines (+0x30), and virtual caret offset accessors at vtable +0xB0 / +0xB4.
 * - szText (const char*): Null-terminated string to insert.
 * 
 * Algorithm & Side Effects:
 * 1. Returns false immediately if m_nCaretLine < 0.
 * 2. When m_nCaretLine >= m_aLines.m_nCount: rejects if m_nCaretLine >= m_nMaxLines (returns false); otherwise allocates a 0x24-byte CTextLine via operator new [0x006b27aa] + CTextLine() [0x00648020], appends it via m_aLines.PushBack [0x0064a210], clamps m_nCaretLine to m_aLines.m_nCount - 1, initializes line text via SetText(szText, strlen(szText)) [0x00648080], notifies the outer CGuiTextEdit (this - 0x29C) via UpdateLine [0x0064a660] and RefreshLayout [0x00649c30], advances the caret offset by strlen(szText), and returns true.
 * 3. Otherwise (existing line): inserts szText at m_nCaretCol via InsertAt [0x00648140], calls UpdateLine, and when !m_bAllowOverflow checks strlen(pLine->m_szText) against pLine->m_nMaxLen (+0x0C) and trims excess tail characters via Erase [0x006481d0]. Refreshes layout, advances caret offset by strlen(szText), and returns true.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /G7 adjusts this by -0x29C via static_cast<CGuiTextEdit*>(this), expands intrinsic strlen to byte-scan loops, omits SEH unwind frames because CTextLine() is non-throwing, and materializes xor eax, eax before storing pLine into [esp+0x10] for the inlined PushBack(CTextLine*) -> PushBackInternal(CTextLine* const&) call.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

extern "C" uint32_t __cdecl strlen(const char* s);
void* __cdecl operator new(uint32_t nSize) throw();

class CTextLine {
public:
    uint8_t m_pad00[0x04];
    char* m_szText;
    uint8_t m_pad08[0x04];
    int32_t m_nMaxLen;
    uint8_t m_pad10[0x14];

    CTextLine() throw();
    void SetText(const char* szText, int32_t nLen);
    void InsertAt(const char* szText, int32_t nLen, int32_t nPos);
    void Erase(int32_t nPos, int32_t nCount);
};

class CTextLineArray {
public:
    CTextLine** m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void PushBackInternal(CTextLine* const& rpLine);
    void PushBack(CTextLine* pLine) { PushBackInternal(pLine); }
};

class CGuiBaseControl {
public:
    virtual void BaseVFunc00();
    uint8_t m_pad04[0x298];
};

class CGuiTextEdit;

class CTextEditDocument {
public:
    uint8_t m_bAllowOverflow;
    uint8_t m_pad05[0x0B];
    int32_t m_nCaretLine;
    int32_t m_nCaretCol;
    uint8_t m_pad18[0x0C];
    CTextLineArray m_aLines;
    int32_t m_nMaxLines;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual int32_t GetCaretOffset();
    virtual void SetCaretOffset(int32_t nOffset);

    bool InsertText(const char* szText);
};

class CGuiTextEdit : public CGuiBaseControl, public CTextEditDocument {
public:
    void UpdateLine(int32_t nLine);
    void RefreshLayout();
};

bool CTextEditDocument::InsertText(const char* szText) {
    if (m_nCaretLine >= 0) {
        if (m_nCaretLine >= m_aLines.m_nCount) {
            if (m_nCaretLine >= m_nMaxLines) {
                return false;
            }

            CTextLine* pLine = new CTextLine();
            m_aLines.PushBack(pLine);
            m_nCaretLine = m_aLines.m_nCount - 1;

            int32_t nLen = (int32_t)strlen(szText);
            m_aLines.m_pElements[m_nCaretLine]->SetText(szText, nLen);

            CGuiTextEdit* pOwner = static_cast<CGuiTextEdit*>(this);
            pOwner->UpdateLine(m_nCaretLine);
            pOwner->RefreshLayout();
            SetCaretOffset(GetCaretOffset() + nLen);
            return true;
        } else {
            int32_t nLen = (int32_t)strlen(szText);
            m_aLines.m_pElements[m_nCaretLine]->InsertAt(szText, nLen, m_nCaretCol);

            CGuiTextEdit* pOwner = static_cast<CGuiTextEdit*>(this);
            pOwner->UpdateLine(m_nCaretLine);

            if (!m_bAllowOverflow) {
                CTextLine* pLine = m_aLines.m_pElements[m_nCaretLine];
                int32_t nCurLen = (int32_t)strlen(pLine->m_szText);
                int32_t nMaxLen = pLine->m_nMaxLen;
                if (nCurLen > nMaxLen) {
                    pLine->Erase(nMaxLen, nCurLen - nMaxLen);
                }
            }

            pOwner->RefreshLayout();
            SetCaretOffset(GetCaretOffset() + nLen);
            return true;
        }
    }
    return false;
}

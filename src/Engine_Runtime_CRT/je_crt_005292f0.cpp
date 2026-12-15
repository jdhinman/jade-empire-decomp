// Function: je_crt_005292f0
// Address:  0x005292f0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:12:06.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005292f0
/*
 * Notes:
 * CGuiLabelText::SetStrRef (0x005292F0, __thiscall, 1 stack arg) assigns a TLK string reference to a GUI label text object, resolves the localized text from the global talk table, and updates the attached GUI control's text renderer.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiLabelText with a 16-byte CExoLocTextString at +0x00 (m_sString +0x00, m_nBufferLength +0x04, m_nLanguageId +0x08, m_nStrRef +0x0C) and CGuiControl* m_pControl at +0x34.
 * - nStrRef: 32-bit TLK ID; -1 (0xFFFFFFFF) exits early without resolving text.
 * - g_pExoBase->m_pTlkTable (+0x10): global CTlkTable with flag m_bUseAlternate (+0x0C).
 * - CGuiControl: m_bWordWrap (+0x0C), m_bAutoResize (+0x10), and CGuiTextRenderer* m_pTextRenderer (+0x58).
 * 
 * Algorithm & Codegen:
 * Stores nStrRef into +0x0C; if != -1, constructs a local CExoLocTextString under MSVC SEH (fs:0), clears m_bUseAlternate via inline CTlkTable::GetString(), fetches the string with (nStrRef, sResolved, 1, 1), and assigns *this = sResolved. If m_pControl and m_pTextRenderer are non-null, calls vtable[0x1C] SetText(CStr()), then re-checks m_pTextRenderer, m_bAutoResize, and m_bWordWrap before calling vtable[0x50] RefreshLayout(-1). CExoBase::GetTlkTable() reproduces MSVC 7.1's eax/ecx load scheduling.
 */

class CExoLocTextString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;
    uint32_t m_nReserved;

    CExoLocTextString();
    ~CExoLocTextString();
    CExoLocTextString& operator=(const CExoLocTextString& sOther);
    const char* CStr();
};

class CTlkTable {
public:
    uint8_t m_pad00[0x0c];
    uint8_t m_bUseAlternate;
    uint8_t m_pad0d[0x03];

    void FetchString(int32_t nStrRef, CExoLocTextString& sOut, int32_t bProcessTokens, int32_t bUseGender);

    void GetString(int32_t nStrRef, CExoLocTextString& sOut, int32_t bProcessTokens, int32_t bUseGender) {
        m_bUseAlternate = 0;
        FetchString(nStrRef, sOut, bProcessTokens, bUseGender);
    }
};

class CExoBase {
public:
    uint8_t m_pad00[0x10];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() {
        return m_pTlkTable;
    }
};

extern CExoBase* g_pExoBase;

class CGuiTextRenderer {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void SetText(const char* pszText);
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
    virtual void RefreshLayout(int32_t nMode);
};

class CGuiControl {
public:
    uint8_t m_pad00[0x0c];
    int32_t m_bWordWrap;
    int32_t m_bAutoResize;
    uint8_t m_pad14[0x44];
    CGuiTextRenderer* m_pTextRenderer;
};

class CGuiLabelText {
public:
    CExoLocTextString m_sText;
    uint8_t m_pad10[0x24];
    CGuiControl* m_pControl;

    void SetStrRef(int32_t nStrRef);
};

void CGuiLabelText::SetStrRef(int32_t nStrRef) {
    m_sText.m_nReserved = nStrRef;
    if (nStrRef == -1) {
        return;
    }

    CExoLocTextString sResolved;
    g_pExoBase->GetTlkTable()->GetString(m_sText.m_nReserved, sResolved, 1, 1);
    m_sText = sResolved;

    if (m_pControl && m_pControl->m_pTextRenderer) {
        m_pControl->m_pTextRenderer->SetText(m_sText.CStr());
        if (m_pControl->m_pTextRenderer && m_pControl->m_bAutoResize && m_pControl->m_bWordWrap) {
            m_pControl->m_pTextRenderer->RefreshLayout(-1);
        }
    }
}

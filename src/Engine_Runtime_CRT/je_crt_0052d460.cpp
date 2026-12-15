// Function: je_crt_0052d460
// Address:  0x0052d460 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:37:54.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d460
/*
 * Notes:
 * GUI options sub-panel focus/selection handler in Engine_Runtime_CRT.cpp (Jade Empire UI options menu subsystem) that updates the parent panel's description box based on which of four embedded option controls is focused.
 * 
 * Signature & Parameters:
 * - __thiscall on CGuiOptionsSubPanel (this in ECX, 2 stack args, ret 0x8, void return).
 * - pControl (arg1, [esp+0x10]): pointer to the focused CGuiControl instance.
 * - nUnused (arg2): unused event parameter preserved by the UI callback ABI.
 * 
 * Key Struct Offsets (CGuiOptionsSubPanel):
 * - +0x028: CGuiParentPanel* m_pParentPanel (virtual slot 0 GetDescriptionBox() returns CGuiDescriptionBox*).
 * - +0x0d4: CGuiControl m_ctrlOption0 (stride 0x2c4; maps to TLK StrRef 0x1fc50 / 130128).
 * - +0x398: CGuiControl m_ctrlOption1 (maps to TLK StrRef 0x1fc51 / 130129).
 * - +0x65c: CGuiControl m_ctrlOption2 (maps to TLK StrRef 0x1fc52 / 130130).
 * - +0x920: CGuiControl m_ctrlOption3 (maps to TLK StrRef 0x1fc53 / 130131).
 * 
 * Algorithm & Codegen:
 * 1. Compares pControl sequentially against the addresses of the four embedded 0x2c4-byte controls; on match, calls m_pParentPanel->GetDescriptionBox()->SetDescriptionStrRef(strRef) and returns via an inlined epilogue.
 * 2. Otherwise constructs a local 12-byte CExoString("") under SEH state 0, passes it to SetDescriptionText(const CExoString&), and destroys it on exit.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nCategory;

    CExoString(const char* szSource);
    ~CExoString();
};

class CGuiControl {
public:
    unsigned char m_data[0x2c4];
};

class CGuiDescriptionBox {
public:
    void SetDescriptionStrRef(int nStrRef);
    void SetDescriptionText(const CExoString& sText);
};

class CGuiParentPanel {
public:
    virtual CGuiDescriptionBox* GetDescriptionBox() = 0;
};

class CGuiOptionsSubPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiParentPanel* m_pParentPanel;
    unsigned char m_pad2c[0xa8];
    CGuiControl m_ctrlOption0;
    CGuiControl m_ctrlOption1;
    CGuiControl m_ctrlOption2;
    CGuiControl m_ctrlOption3;

    void OnControlFocused(CGuiControl* pControl, int nUnused);
};

void CGuiOptionsSubPanel::OnControlFocused(CGuiControl* pControl, int nUnused) {
    if (pControl == &m_ctrlOption0) {
        m_pParentPanel->GetDescriptionBox()->SetDescriptionStrRef(0x1fc50);
        return;
    }
    if (pControl == &m_ctrlOption1) {
        m_pParentPanel->GetDescriptionBox()->SetDescriptionStrRef(0x1fc51);
        return;
    }
    if (pControl == &m_ctrlOption2) {
        m_pParentPanel->GetDescriptionBox()->SetDescriptionStrRef(0x1fc52);
        return;
    }
    if (pControl == &m_ctrlOption3) {
        m_pParentPanel->GetDescriptionBox()->SetDescriptionStrRef(0x1fc53);
        return;
    }

    CExoString sEmpty("");
    m_pParentPanel->GetDescriptionBox()->SetDescriptionText(sEmpty);
}

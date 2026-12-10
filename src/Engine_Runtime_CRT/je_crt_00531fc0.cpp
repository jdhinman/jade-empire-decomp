// Function: je_crt_00531fc0
// Address:  0x00531fc0 (355 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:51:21.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00531fc0
/*
 * Notes:
 * CGuiStyleConfigPanel::RefreshSlotDisplays synchronizes all four style/quick-slot widget groups on the panel (primary icon button, numeric value label, and secondary icon button) from the panel's four SSlotBinding data entries.
 * 
 * Signature & Parameters:
 * - this (ECX): CGuiStyleConfigPanel* holding three 4-element widget arrays at stride 0x1f0 bytes: m_aPrimaryIcons (+0x3b4), m_aValueLabels (+0xc3c), and m_aSecondaryIcons (+0x2800), plus four 0x24-byte SSlotBinding records at m_aBindings (+0x3a9c) each containing int m_nValue (+0x00), CExoString m_sPrimaryIcon (+0x04), and CExoString m_sSecondaryIcon (+0x14).
 * 
 * Algorithm & Side Effects:
 * Updates the four widget slots in fixed display order without branching:
 * 1. Widget slot 0 (+0x3b4 / +0xc3c / +0x2800) <- m_aBindings[2] (+0x3ae4)
 * 2. Widget slot 1 (+0x5a4 / +0xe2c / +0x29f0) <- m_aBindings[3] (+0x3b08)
 * 3. Widget slot 3 (+0x984 / +0x120c / +0x2dd0) <- m_aBindings[0] (+0x3a9c)
 * 4. Widget slot 2 (+0x794 / +0x101c / +0x2be0) <- m_aBindings[1] (+0x3ac0)
 * For each icon widget, constructs a 16-byte CResRef from the binding's CExoString and calls SetTexture(res, 0); for each label widget, calls SetDisplayValue(m_nValue).
 * 
 * Codegen Details:
 * Constructing CResRef res(sName) as a local inside an inline CGuiIconButton::SetTextureByName helper (using non-char storage to avoid /GS) emits a single reused 16-byte stack slot (sub esp, 0x10) with CResRef construction preceding push 0x0 and lea [esp+0x8] across all eight icon calls.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;
};

class CResRef {
public:
    unsigned long m_nData[4];
    CResRef(const CExoString& sName);
};

class CGuiIconButton {
public:
    int m_nPad0[124];
    void SetTexture(const CResRef& res, int bParam);
    void SetTextureByName(const CExoString& sName) {
        CResRef res(sName);
        SetTexture(res, 0);
    }
};

class CGuiValueLabel {
public:
    int m_nPad0[124];
    void SetDisplayValue(int nVal);
};

struct SSlotBinding {
    int m_nValue;
    CExoString m_sPrimaryIcon;
    int m_nPad10;
    CExoString m_sSecondaryIcon;
    int m_nPad20;
};

class CGuiStyleConfigPanel {
public:
    int m_nPad0[237];
    CGuiIconButton m_aPrimaryIcons[4];
    int m_nPadB74[50];
    CGuiValueLabel m_aValueLabels[4];
    int m_nPad13FC[1281];
    CGuiIconButton m_aSecondaryIcons[4];
    int m_nPad2FC0[695];
    SSlotBinding m_aBindings[4];

    void RefreshSlotDisplays();
};

void CGuiStyleConfigPanel::RefreshSlotDisplays() {
    m_aPrimaryIcons[0].SetTextureByName(m_aBindings[2].m_sPrimaryIcon);
    m_aValueLabels[0].SetDisplayValue(m_aBindings[2].m_nValue);
    m_aSecondaryIcons[0].SetTextureByName(m_aBindings[2].m_sSecondaryIcon);

    m_aPrimaryIcons[1].SetTextureByName(m_aBindings[3].m_sPrimaryIcon);
    m_aValueLabels[1].SetDisplayValue(m_aBindings[3].m_nValue);
    m_aSecondaryIcons[1].SetTextureByName(m_aBindings[3].m_sSecondaryIcon);

    m_aPrimaryIcons[3].SetTextureByName(m_aBindings[0].m_sPrimaryIcon);
    m_aValueLabels[3].SetDisplayValue(m_aBindings[0].m_nValue);
    m_aSecondaryIcons[3].SetTextureByName(m_aBindings[0].m_sSecondaryIcon);

    m_aPrimaryIcons[2].SetTextureByName(m_aBindings[1].m_sPrimaryIcon);
    m_aValueLabels[2].SetDisplayValue(m_aBindings[1].m_nValue);
    m_aSecondaryIcons[2].SetTextureByName(m_aBindings[1].m_sSecondaryIcon);
}

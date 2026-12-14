// Function: je_ui_0054a4d0
// Address:  0x0054a4d0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:32:08.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a4d0
/*
 * Notes:
 * CGuiCharGenAttrPanel::InitAttributes initializes the character creation attribute allocation panel from a CCharGenAttributes descriptor (or default minimum values if null). Using the __thiscall convention with one stack parameter pAttributes (ret 0x4), the method stores pAttributes into m_pAttributes at offset +0x41D8.
 * 
 * If pAttributes is non-null, it reads m_nBody (+0x00), m_nSpirit (+0x04), and m_nMind (+0x08), clamping each value to a minimum of 2 via a ternary >= 2 check. If pAttributes is null, all three attributes default to 2. The method then updates the three embedded CGuiSlider controls—m_BodySlider at +0x31DC, m_SpiritSlider at +0x3408, and m_MindSlider at +0x3634—by calling SetValue(val, 0) without triggering change notifications. Next, it computes the remaining unspent attribute pool as 10 - nMind - nSpirit - nBody and stores it in m_nPointsRemaining at offset +0x41C8, selects the first attribute row via SelectAttribute(0), and refreshes the summary display via UpdateCharGenSummary().
 * 
 * Under MSVC 7.1 /O2, leaving nBody/nSpirit/nMind uninitialized before the if/else and using ternary >= 2 clamps keeps the default-2 assignment in the else block and shares the mov edi, 2 tail between the null branch and the m_nMind < 2 branch.
 */

struct CCharGenAttributes {
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
};

class CGuiSlider {
public:
    unsigned char m_pad[0x22c];
    void SetValue(int nVal, int bNotify);
};

extern void __cdecl UpdateCharGenSummary();

class CGuiCharGenAttrPanel {
public:
    unsigned char m_pad0000[0x31dc];
    CGuiSlider m_BodySlider;
    CGuiSlider m_SpiritSlider;
    CGuiSlider m_MindSlider;
    unsigned char m_pad3860[0x968];
    int m_nPointsRemaining;
    unsigned char m_pad41cc[0xc];
    CCharGenAttributes* m_pAttributes;

    void SelectAttribute(int nIndex);
    void InitAttributes(CCharGenAttributes* pAttributes);
};

void CGuiCharGenAttrPanel::InitAttributes(CCharGenAttributes* pAttributes) {
    m_pAttributes = pAttributes;

    int nBody;
    int nSpirit;
    int nMind;

    if (pAttributes) {
        nBody = (pAttributes->m_nBody >= 2) ? pAttributes->m_nBody : 2;
        nSpirit = (pAttributes->m_nSpirit >= 2) ? pAttributes->m_nSpirit : 2;
        nMind = (pAttributes->m_nMind >= 2) ? pAttributes->m_nMind : 2;
    } else {
        nBody = 2;
        nSpirit = 2;
        nMind = 2;
    }

    m_BodySlider.SetValue(nBody, 0);
    m_SpiritSlider.SetValue(nSpirit, 0);
    m_MindSlider.SetValue(nMind, 0);

    m_nPointsRemaining = 10 - nMind - nSpirit - nBody;
    SelectAttribute(0);
    UpdateCharGenSummary();
}

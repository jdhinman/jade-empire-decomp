// Function: je_crt_0055d110
// Address:  0x0055d110 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:41:33.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d110
/*
 * Notes:
 * CGuiStyleTrainPanel::UpdateStyleStatDisplay updates the stat value label, cost label, row highlight alpha, and increment/decrement arrow visibility for a style attribute row on the Style Training (styletrain) GUI panel.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CGuiStyleTrainPanel instance.
 * - +0x2c: m_pFocusedControl (CGuiRowControl*); +0xcd0: m_ctrlStyleRow (+0xfc / +0xdcc: m_fHighlightAlpha).
 * - +0xe88: m_lblStatValue; +0x1a28: m_lblChiCost (CGuiTextField).
 * - +0x35b8 / +0x37a8: m_btnDecrease / m_btnIncrease (bit 1 = m_bVisible).
 * - +0x4d50: m_nBaseStat; +0x4d5c: m_nBaseChiCost; +0x4d68: m_nPendingPoints; +0x4d70: m_nAvailablePoints; +0x4d84: m_vHighlightColor (CVector).
 * 
 * Algorithm and Codegen:
 * When m_nPendingPoints > 0, both labels use m_vHighlightColor; otherwise global g_vDefaultTextColor (0.91f, 0.91f, 0.91f), with MSVC tail-merging the second SetColor call. Both labels are formatted via temporary CExoString(int) values (with EH unwind and inline x87 fnstcw/fldcw/fistp truncation for (int)((float)m_nPendingPoints * -10.0f)). Focus on m_ctrlStyleRow sets m_fHighlightAlpha to 1.0f and enables arrows when points are available/pending; otherwise sets 0.0f and hides both arrows via inline SetVisible(int).
 */

struct CVector {
    float x;
    float y;
    float z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(int nValue);
    ~CExoString();
};

class CGuiTextField {
public:
    void SetColor(const CVector& vColor);
    void SetText(const CExoString& sText);
};

struct CGuiRowControl {
    unsigned char m_pad00[0xfc];
    float m_fHighlightAlpha;
};

struct CGuiArrowButton {
    unsigned int m_bEnabled : 1;
    unsigned int m_bVisible : 1;

    inline void SetVisible(int bVisible) {
        m_bVisible = bVisible;
    }
};

extern CVector g_vDefaultTextColor;

class CGuiStyleTrainPanel {
public:
    unsigned char m_pad0000[0x2c];
    CGuiRowControl* m_pFocusedControl;
    unsigned char m_pad0030[0xca0];
    CGuiRowControl m_ctrlStyleRow;
    unsigned char m_pad0dd0[0xb8];
    CGuiTextField m_lblStatValue;
    unsigned char m_pad0e89[0xb9f];
    CGuiTextField m_lblChiCost;
    unsigned char m_pad1a29[0x1b8f];
    CGuiArrowButton m_btnDecrease;
    unsigned char m_pad35bc[0x1ec];
    CGuiArrowButton m_btnIncrease;
    unsigned char m_pad37ac[0x15a4];
    int m_nBaseStat;
    unsigned char m_pad4d54[0x8];
    int m_nBaseChiCost;
    unsigned char m_pad4d60[0x8];
    int m_nPendingPoints;
    unsigned char m_pad4d6c[0x4];
    int m_nAvailablePoints;
    unsigned char m_pad4d74[0x10];
    CVector m_vHighlightColor;

    void UpdateStyleStatDisplay();
};

void CGuiStyleTrainPanel::UpdateStyleStatDisplay() {
    if (m_nPendingPoints > 0) {
        m_lblStatValue.SetColor(m_vHighlightColor);
        m_lblChiCost.SetColor(m_vHighlightColor);
    } else {
        m_lblStatValue.SetColor(g_vDefaultTextColor);
        m_lblChiCost.SetColor(g_vDefaultTextColor);
    }

    m_lblStatValue.SetText(CExoString(m_nBaseStat + m_nPendingPoints));

    int nCost = m_nBaseChiCost;
    nCost -= (int)((float)m_nPendingPoints * -10.0f);
    m_lblChiCost.SetText(CExoString(nCost));

    int bCanDecrease = 0;
    int bCanIncrease = 0;
    if (m_pFocusedControl == &m_ctrlStyleRow) {
        m_ctrlStyleRow.m_fHighlightAlpha = 1.0f;
        bCanIncrease = (m_nAvailablePoints > 0);
        bCanDecrease = (m_nPendingPoints > 0);
    } else {
        m_ctrlStyleRow.m_fHighlightAlpha = 0.0f;
    }

    m_btnDecrease.SetVisible(bCanDecrease);
    m_btnIncrease.SetVisible(bCanIncrease);
}

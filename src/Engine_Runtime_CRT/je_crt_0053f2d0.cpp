// Function: je_crt_0053f2d0
// Address:  0x0053f2d0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:15:27.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f2d0
/*
 * Notes:
 * CGuiCharGenPanel::SetSpiritDisplay is the second member of the three primary-stat display setters (Body, Spirit, Mind) in the character creation/sheet GUI panel. It formats nStat into a 12-byte stack CExoString under EH state 0, writes it to the Spirit label at +0xe2c via SetText, and stores the stat value at +0xcc0. It then computes the derived Chi pool as (int32_t)((float)(nStat + 10) * scale) using x87 fild/fmul and inline ftol2 truncation, formats the derived value into a scoped CExoString (EH state 1 -> 0) assigned to sVal, updates the Chi label at +0x19cc via SetText, stores the derived integer at +0x1860, and destroys sVal. Modders altering Chi scaling formulas should update this UI display helper alongside the gameplay stat calculation.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(int32_t nVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiCharGenPanel {
public:
    uint8_t m_pad00[0xcc0];
    int32_t m_nStatCC0;
    uint8_t m_padCC4[0x168];
    CGuiLabel m_lblE2C;
    uint8_t m_padE30[0xa30];
    int32_t m_nDerived1860;
    uint8_t m_pad1864[0x168];
    CGuiLabel m_lbl19CC;

    void SetSpiritDisplay(int32_t nStat);
};

void CGuiCharGenPanel::SetSpiritDisplay(int32_t nStat) {
    CExoString sVal(nStat);
    m_lblE2C.SetText(sVal);
    m_nStatCC0 = nStat;
    int32_t nDerived = (int32_t)((float)(nStat + 10) * 5.0f);
    {
        CExoString sTmp(nDerived);
        sVal = sTmp;
    }
    m_lbl19CC.SetText(sVal);
    m_nDerived1860 = nDerived;
}

// Function: je_crt_0053f3b0
// Address:  0x0053f3b0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:16:12.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f3b0
/*
 * Notes:
 * CGuiCharGenPanel::SetMindDisplay is the third member of the three primary-stat display setters (Body, Spirit, Mind) in the character creation/sheet GUI panel. It formats nStat into a 12-byte stack CExoString under EH state 0, writes it to the Mind label at +0x101c via SetText, and stores the stat value at +0xeb0. It then computes the derived Focus pool as (int32_t)((float)(nStat + 10) * scale) using x87 fild/fmul and inline ftol2 truncation, formats the derived value into a scoped CExoString (EH state 1 -> 0) assigned to sVal, updates the Focus label at +0x1bbc via SetText, stores the derived integer at +0x1a50, and destroys sVal. Modders altering Focus scaling formulas should keep this UI display setter synchronized with the gameplay calculation.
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
    uint8_t m_pad00[0xeb0];
    int32_t m_nStatEB0;
    uint8_t m_padEB4[0x168];
    CGuiLabel m_lbl101C;
    uint8_t m_pad1020[0xa30];
    int32_t m_nDerived1A50;
    uint8_t m_pad1A54[0x168];
    CGuiLabel m_lbl1BBC;

    void SetMindDisplay(int32_t nStat);
};

void CGuiCharGenPanel::SetMindDisplay(int32_t nStat) {
    CExoString sVal(nStat);
    m_lbl101C.SetText(sVal);
    m_nStatEB0 = nStat;
    int32_t nDerived = (int32_t)((float)(nStat + 10) * 5.0f);
    {
        CExoString sTmp(nDerived);
        sVal = sTmp;
    }
    m_lbl1BBC.SetText(sVal);
    m_nDerived1A50 = nDerived;
}

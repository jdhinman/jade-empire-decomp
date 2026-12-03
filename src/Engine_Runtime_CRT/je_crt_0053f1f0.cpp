// Function: je_crt_0053f1f0
// Address:  0x0053f1f0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:14:43.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f1f0
/*
 * Notes:
 * CGuiCharGenPanel::SetStatDisplay updates both a primary character stat display and its derived pool display (e.g., Body -> Health) in the character creation/sheet panel. It formats nStat into a 12-byte stack CExoString under EH state 0, updates the primary label at +0xc3c via SetText, and stores nStat at +0xad0. It then computes the derived pool value as (int32_t)((float)(nStat + 10) * scale) using x87 fild/fmul and inline ftol2 truncation, formats the derived value into a scoped CExoString (EH state 1 -> 0) assigned into sVal, updates the derived label at +0x17dc via SetText, stores the derived integer at +0x1670, and destroys sVal. Modders rebalancing Jade Empire stat-to-pool formulas can adjust the +10 base offset or floating-point multiplier here to keep the character creation UI synchronized.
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
    uint8_t m_pad00[0xad0];
    int32_t m_nStatAD0;
    uint8_t m_padAD4[0x168];
    CGuiLabel m_lblC3C;
    uint8_t m_padC40[0xa30];
    int32_t m_nDerived1670;
    uint8_t m_pad1674[0x168];
    CGuiLabel m_lbl17DC;

    void SetStatDisplay(int32_t nStat);
};

void CGuiCharGenPanel::SetStatDisplay(int32_t nStat) {
    CExoString sVal(nStat);
    m_lblC3C.SetText(sVal);
    m_nStatAD0 = nStat;
    int32_t nDerived = (int32_t)((float)(nStat + 10) * 5.0f);
    {
        CExoString sTmp(nDerived);
        sVal = sTmp;
    }
    m_lbl17DC.SetText(sVal);
    m_nDerived1670 = nDerived;
}

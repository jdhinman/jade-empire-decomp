// Function: je_crt_0055f7d0
// Address:  0x0055f7d0 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:34:11.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f7d0
/*
 * Notes:
 * CGuiLevelUpPanel::AdjustSelectedStat handles incrementing or decrementing the currently selected character stat (Body, Spirit, or Mind) during level-up or character creation. It compares the focused control pointer at +0x4d80 against the addresses of three embedded 0x1f0-byte GUI controls at +0xae0, +0xcd0, and +0xec0. For the matching stat counter (+0x4d64, +0x4d68, or +0x4d6c), it adds nDelta; if the result goes negative it clamps the stat to 0, otherwise it subtracts nDelta from the remaining point pool at +0x4d70, and then invokes the corresponding UpdateStat0/1/2 display refresh helper. Finally, it formats m_nPointsLeft into a temporary CExoString under an EH guard (state 0) and passes it to m_lblPoints.SetText (+0x42d8) before destroying the string. Modders modifying level-up stat point rules or caps can hook AdjustSelectedStat to change point costs or clamping behavior.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(int32_t nVal);
    ~CExoString();
};

class CGuiCtrl {
public:
    uint8_t m_pad[0x1f0];
};

class CGuiLabel {
public:
    uint32_t m_pad;
    void SetText(const CExoString& sText);
};

class CGuiLevelUpPanel {
public:
    uint8_t m_pad00[0xae0];
    CGuiCtrl m_btn0;
    CGuiCtrl m_btn1;
    CGuiCtrl m_btn2;
    uint8_t m_pad10B0[0x3228];
    CGuiLabel m_lblPoints;
    uint8_t m_pad42DC[0xa88];
    int32_t m_nStat0;
    int32_t m_nStat1;
    int32_t m_nStat2;
    int32_t m_nPointsLeft;
    uint8_t m_pad4D74[0x0c];
    CGuiCtrl* m_pFocusedCtrl;

    void UpdateStat0();
    void UpdateStat1();
    void UpdateStat2();
    void AdjustSelectedStat(int32_t nDelta);
};

void CGuiLevelUpPanel::AdjustSelectedStat(int32_t nDelta) {
    if (m_pFocusedCtrl == &m_btn0) {
        m_nStat0 += nDelta;
        if (m_nStat0 < 0) {
            m_nStat0 = 0;
        } else {
            m_nPointsLeft -= nDelta;
        }
        UpdateStat0();
    }
    if (m_pFocusedCtrl == &m_btn1) {
        m_nStat1 += nDelta;
        if (m_nStat1 < 0) {
            m_nStat1 = 0;
        } else {
            m_nPointsLeft -= nDelta;
        }
        UpdateStat1();
    }
    if (m_pFocusedCtrl == &m_btn2) {
        m_nStat2 += nDelta;
        if (m_nStat2 < 0) {
            m_nStat2 = 0;
        } else {
            m_nPointsLeft -= nDelta;
        }
        UpdateStat2();
    }
    m_lblPoints.SetText(CExoString(m_nPointsLeft));
}

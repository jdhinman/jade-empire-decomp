// Function: je_crt_0053c520
// Address:  0x0053c520 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:15:11.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c520
/*
 * Notes:
 * CGuiLevelUpPanel::OnControlFocus (VA 0x0053c520, Engine_Runtime_CRT.cpp) handles focus-change notifications for controls inside a character/level-up GUI panel, updating the parent screen's help bar with the corresponding TalkTable string reference and toggling highlight overlays for the primary list control.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGuiLevelUpPanel instance.
 * - pControl ([esp+4]): pointer to the newly focused CGuiControl.
 * - nEventFlags ([esp+8]): focus notification flags (unused).
 * - +0x0028 (CGuiScreenOwner* m_pOwner): owning screen whose vtable+0x00 virtual method returns the CGuiHelpBar*.
 * - +0x0754 (CGuiControl m_ctrlFocusList): primary focusable list control.
 * - +0x1898 and +0x1A88 (two 0x1F0-byte CGuiImage controls m_imgHighlightLeft / m_imgHighlightRight): highlight indicators toggled when m_ctrlFocusList gains focus.
 * - +0x2758, +0x2A1C, +0x2CE0, +0x2FA4, +0x3268 (five contiguous 0x2C4-byte CGuiButton controls m_btnAttributeA..E).
 * 
 * Algorithm & Side Effects:
 * Compares pControl against each of the six embedded control addresses in order (&m_ctrlFocusList, &m_btnAttributeA, &m_btnAttributeC, &m_btnAttributeB, &m_btnAttributeD, &m_btnAttributeE) and calls m_pOwner->GetHelpBar()->SetHelpText(strRef) (0x00560520) with StrRef 0x1FC5B, 0x1FC4E, 0x1FC28, 0x1FC5C, 0x1FC38, or 0x1FCCE respectively. For m_ctrlFocusList, additionally enables both highlight images via SetHighlightState(1, 0, 1) (0x00526c50).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) duplicates the two-instruction epilogue (pop esi; ret 0x8) at the end of every else-if branch rather than jumping to a shared tail, and pushes the immediate StrRef argument before invoking the virtual GetHelpBar() call on m_pOwner.
 */

#include "je_common.h"

class CGuiHelpBar {
public:
    void SetHelpText(uint32_t nStrRef);
};

class CGuiScreenOwner {
public:
    virtual CGuiHelpBar* GetHelpBar();
};

class CGuiControl {
public:
    uint8_t m_nStub;
};

class CGuiButton : public CGuiControl {
public:
    uint8_t m_pad01[0x2C3];
};

class CGuiImage : public CGuiControl {
public:
    uint8_t m_pad01[0x1EF];

    void SetHighlightState(int32_t bVisible, int32_t bImmediate, int32_t bAnimate);
};

class CGuiLevelUpPanel {
public:
    uint8_t m_pad00[0x28];
    CGuiScreenOwner* m_pOwner;
    uint8_t m_pad2C[0x728];
    CGuiControl m_ctrlFocusList;
    uint8_t m_pad755[0x1143];
    CGuiImage m_imgHighlightLeft;
    CGuiImage m_imgHighlightRight;
    uint8_t m_pad1C78[0xAE0];
    CGuiButton m_btnAttributeA;
    CGuiButton m_btnAttributeB;
    CGuiButton m_btnAttributeC;
    CGuiButton m_btnAttributeD;
    CGuiButton m_btnAttributeE;

    void OnControlFocus(CGuiControl* pControl, int32_t nEventFlags);
};

void CGuiLevelUpPanel::OnControlFocus(CGuiControl* pControl, int32_t nEventFlags) {
    if (pControl == &m_ctrlFocusList) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FC5B);
        m_imgHighlightLeft.SetHighlightState(1, 0, 1);
        m_imgHighlightRight.SetHighlightState(1, 0, 1);
    } else if (pControl == &m_btnAttributeA) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FC4E);
    } else if (pControl == &m_btnAttributeC) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FC28);
    } else if (pControl == &m_btnAttributeB) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FC5C);
    } else if (pControl == &m_btnAttributeD) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FC38);
    } else if (pControl == &m_btnAttributeE) {
        m_pOwner->GetHelpBar()->SetHelpText(0x1FCCE);
    }
}

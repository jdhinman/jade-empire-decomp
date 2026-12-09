// Function: je_crt_00560cd0
// Address:  0x00560cd0 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:50:42.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560cd0
/*
 * Notes:
 * Role & Subsystem: CGuiOptionsMenuPanel::OnButtonFocus is a UI focus-change callback on a BioWare Aurora GUI menu panel (containing five contiguous 0x2c4-byte CGuiButton controls) that updates the shared HUD help-bar tooltip text with a localized talk-table string reference whenever one of the panel's five buttons receives focus.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiOptionsMenuPanel instance.
 *   - +0x28: CGuiOwner* m_pGuiOwner (vtable slot 0 is virtual CGuiManager* GetGuiManager()).
 *   - +0x2f90: CGuiButton m_btnPrimary (size 0x2c4; StrRef 0x1fc1b).
 *   - +0x3254: CGuiButton m_btnSecondary (size 0x2c4; StrRef 0x1fc1c).
 *   - +0x3518: CGuiButton m_btnTertiary (size 0x2c4; StrRef 0x1fc1d).
 *   - +0x37dc: CGuiButton m_btnDefault (size 0x2c4; StrRef 0x15a2a, checked first).
 *   - +0x3aa0: CGuiButton m_btnExtra (size 0x2c4; StrRef 0x1fc1e).
 * - pSender ([esp+0x4]): pointer to the focused UI control compared by address against each member button.
 * - nEventParam ([esp+0x8]): unused event parameter cleaned by callee (ret 0x8).
 * - CGuiManager::m_pHudContainer (+0x8c) -> CGuiHudContainer::m_pHelpBar (+0x1a8) -> CGuiHelpBar::SetTextStrRef(uint32_t).
 * 
 * Algorithm & Side Effects:
 * Tests pSender sequentially against &m_btnDefault, &m_btnPrimary, &m_btnSecondary, &m_btnTertiary, and &m_btnExtra. On the matching branch, retrieves the active CGuiManager via m_pGuiOwner->GetGuiManager() and calls CGuiManager::SetHelpBarStrRef(strRef), which null-checks m_pHudContainer->m_pHelpBar before forwarding the StrRef to CGuiHelpBar::SetTextStrRef. Unmatched senders return without side effects.
 * 
 * Compiler Codegen Details:
 * Defining CGuiManager::SetHelpBarStrRef in the same translation unit causes MSVC 7.1 (/O2 /Ob2) to auto-inline the first four calls into OnButtonFocus and then hit its per-caller inline expansion limit on the fifth branch, emitting an out-of-line direct call to SetHelpBarStrRef with push 0x1fc1e hoisted before the virtual GetGuiManager() dispatch.
 */

#include "je_common.h"

struct CGuiHelpBar {
    void SetTextStrRef(uint32_t nStrRef);
};

struct CGuiHudContainer {
    unsigned char m_pad00[0x1a8];
    CGuiHelpBar* m_pHelpBar;
};

struct CGuiManager {
    unsigned char m_pad00[0x8c];
    CGuiHudContainer* m_pHudContainer;

    void SetHelpBarStrRef(uint32_t nStrRef);
};

void CGuiManager::SetHelpBarStrRef(uint32_t nStrRef) {
    CGuiHelpBar* pHelpBar = m_pHudContainer->m_pHelpBar;
    if (pHelpBar != 0) {
        pHelpBar->SetTextStrRef(nStrRef);
    }
}

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager() = 0;
};

struct CGuiButton {
    unsigned char m_pad00[0x2c4];
};

class CGuiOptionsMenuPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pGuiOwner;
    unsigned char m_pad2C[0x2f64];
    CGuiButton m_btnPrimary;    // +0x2f90
    CGuiButton m_btnSecondary;  // +0x3254
    CGuiButton m_btnTertiary;   // +0x3518
    CGuiButton m_btnDefault;    // +0x37dc
    CGuiButton m_btnExtra;      // +0x3aa0

    void OnButtonFocus(void* pSender, int nEventParam);
};

void CGuiOptionsMenuPanel::OnButtonFocus(void* pSender, int nEventParam) {
    if (pSender == &m_btnDefault) {
        m_pGuiOwner->GetGuiManager()->SetHelpBarStrRef(0x15a2a);
    } else if (pSender == &m_btnPrimary) {
        m_pGuiOwner->GetGuiManager()->SetHelpBarStrRef(0x1fc1b);
    } else if (pSender == &m_btnSecondary) {
        m_pGuiOwner->GetGuiManager()->SetHelpBarStrRef(0x1fc1c);
    } else if (pSender == &m_btnTertiary) {
        m_pGuiOwner->GetGuiManager()->SetHelpBarStrRef(0x1fc1d);
    } else if (pSender == &m_btnExtra) {
        m_pGuiOwner->GetGuiManager()->SetHelpBarStrRef(0x1fc1e);
    }
}

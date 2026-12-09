// Function: je_crt_00579570
// Address:  0x00579570 (777 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:26:19.659Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579570
/*
 * Notes:
 * CGuiStyleAssignScreen::OnControlFocused (0x00579570, 777 B) handles focus and selection synchronization across two left-column and three right-column linked CGuiListBox controls plus a reset button, updating contextual help text strings (TLK refs 0x1fc0b..0x1fc12).
 * 
 * Parameters & layout:
 * - this (ECX): CGuiStyleAssignScreen derived from CGuiControl with m_pParent (+0x28), m_pFocusedControl (+0x2c), re-entrancy guard m_bUpdatingFocus (+0xd4), five 0x54c-byte CGuiListBox controls at m_listLeftA (+0x6a8), m_listLeftB (+0xbf4), m_listRightA (+0x1140), m_listRightB (+0x168c), and m_listRightC (+0x1bd8), m_btnReset (+0x2124, 0x2c4 bytes), m_nLeftSelected (+0x23e8), and m_nRightSelected (+0x23ec).
 * - Each CGuiListBox holds int16_t m_nSelectedRow (+0x51e) and int16_t m_nScrollTop (+0x520).
 * - pControl ([esp+0x4]): newly focused control; nEventFlags ([esp+0x8]): unused.
 * 
 * Algorithm & side effects:
 * - Returns immediately if m_bUpdatingFocus is non-zero; otherwise sets it to 1 and clears it before returning.
 * - When pControl == &m_btnReset, selects help text 0x1fc0b (both groups unselected) or 0x1fc0c, and clears selections (-1, 0 via SetSelectedItem 0x00523a40) in any unselected column group.
 * - Otherwise resolves the owning list box via HasParentList (vtable +0x48) and GetListControl (vtable +0x10), updates screen focus via SetFocusedControl (vtable +0x08) if changed, and synchronizes m_nScrollTop/m_nSelectedRow across sibling columns while updating help text via GetHelpHost()->SetHelpText (0x00560520).
 * 
 * Codegen:
 * - Merging both branches into a single trailing m_bUpdatingFocus = 0 via if/else (without an early return) places push ebp at prologue L4 and matches all 215 instructions identically.
 */

#include "je_common.h"

class CGuiHelpHost {
public:
    void SetHelpText(int nStrRef);
};

class CGuiManager {
public:
    virtual CGuiHelpHost* GetHelpHost();
};

class CGuiListBox;

class CGuiControl {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void SetFocusedControl(CGuiControl* pControl, int bFlag);
    virtual void VFunc3();
    virtual CGuiListBox* GetListControl();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual int HasParentList();

    unsigned char m_pad04[0x24];
    CGuiControl* m_pParent;
};

class CGuiListBox : public CGuiControl {
public:
    unsigned char m_pad2C[0x4F2];
    int16_t m_nSelectedRow;    // +0x51E
    int16_t m_nScrollTop;      // +0x520
    unsigned char m_pad522[0x2A];

    void SetSelectedItem(int nIndex, int bNotify);
};

class CGuiButton : public CGuiControl {
public:
    unsigned char m_pad2C[0x298];
};

class CGuiStyleAssignScreen : public CGuiControl {
public:
    CGuiListBox* m_pFocusedControl;     // +0x2C
    unsigned char m_pad30[0xA4];
    int m_bUpdatingFocus;               // +0xD4
    unsigned char m_padD8[0x5D0];
    CGuiListBox m_listLeftA;            // +0x6A8
    CGuiListBox m_listLeftB;            // +0xBF4
    CGuiListBox m_listRightA;           // +0x1140
    CGuiListBox m_listRightB;           // +0x168C
    CGuiListBox m_listRightC;           // +0x1BD8
    CGuiButton m_btnReset;              // +0x2124
    int m_nLeftSelected;                // +0x23E8
    int m_nRightSelected;               // +0x23EC

    void OnControlFocused(CGuiControl* pControl, int nEventFlags);
};

void CGuiStyleAssignScreen::OnControlFocused(CGuiControl* pControl, int nEventFlags) {
    if (m_bUpdatingFocus) {
        return;
    }
    m_bUpdatingFocus = 1;

    if (pControl == &m_btnReset) {
        if (m_nLeftSelected < 0 && m_nRightSelected < 0) {
            ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC0B);
        } else {
            ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC0C);
        }
        if (m_nLeftSelected < 0) {
            m_listLeftA.SetSelectedItem(-1, 0);
            m_listLeftB.SetSelectedItem(-1, 0);
        }
        if (m_nRightSelected < 0) {
            m_listRightC.SetSelectedItem(-1, 0);
            m_listRightA.SetSelectedItem(-1, 0);
            m_listRightB.SetSelectedItem(-1, 0);
        }
    } else {
        CGuiListBox* pTarget;
        if (pControl->HasParentList()) {
            pTarget = pControl->m_pParent->GetListControl();
        } else {
            pTarget = pControl->GetListControl();
        }

        if (pTarget != m_pFocusedControl) {
            SetFocusedControl(pTarget, 0);
        }

        if (pTarget == &m_listLeftA || pTarget == &m_listLeftB) {
            CGuiListBox* pOther = (pTarget == &m_listLeftA) ? &m_listLeftB : &m_listLeftA;
            if (m_nLeftSelected >= 0) {
                ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC0D);
                pTarget->m_nScrollTop = pOther->m_nScrollTop;
                pTarget->SetSelectedItem(pOther->m_nSelectedRow, 0);
            } else {
                pOther->m_nScrollTop = pTarget->m_nScrollTop;
                pOther->SetSelectedItem(pTarget->m_nSelectedRow, 0);
                if (m_nRightSelected >= 0) {
                    ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC0E);
                } else {
                    ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC0F);
                    m_listRightC.SetSelectedItem(-1, 0);
                    m_listRightA.SetSelectedItem(-1, 0);
                    m_listRightB.SetSelectedItem(-1, 0);
                }
            }
        } else if (pTarget == &m_listRightC || pTarget == &m_listRightA || pTarget == &m_listRightB) {
            CGuiListBox* pOther1;
            CGuiListBox* pOther2;
            if (pTarget == &m_listRightC) {
                pOther1 = &m_listRightA;
                pOther2 = &m_listRightB;
            } else {
                pOther1 = &m_listRightC;
                pOther2 = (pTarget == &m_listRightA) ? &m_listRightB : &m_listRightA;
            }
            if (m_nRightSelected >= 0) {
                ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC10);
                pTarget->m_nScrollTop = pOther1->m_nScrollTop;
                pTarget->SetSelectedItem(pOther1->m_nSelectedRow, 0);
            } else {
                pOther1->m_nScrollTop = pTarget->m_nScrollTop;
                pOther1->SetSelectedItem(pTarget->m_nSelectedRow, 0);
                pOther2->m_nScrollTop = pTarget->m_nScrollTop;
                pOther2->SetSelectedItem(pTarget->m_nSelectedRow, 0);
                if (m_nLeftSelected >= 0) {
                    ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC11);
                } else {
                    ((CGuiManager*)m_pParent)->GetHelpHost()->SetHelpText(0x1FC12);
                    m_listLeftA.SetSelectedItem(-1, 0);
                    m_listLeftB.SetSelectedItem(-1, 0);
                }
            }
        }
    }

    m_bUpdatingFocus = 0;
}

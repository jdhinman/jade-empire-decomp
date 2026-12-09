// Function: je_crt_0052dfa0
// Address:  0x0052dfa0 (828 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:21:38.613Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052dfa0
/*
 * Notes:
 * CGuiTabMenu::OnCycleControl (0x0052dfa0, 828 bytes) handles horizontal/directional focus cycling between the primary pane, secondary pane, and four tab controls in Jade Empire's character/skill menu panel.
 * 
 * Parameters & Data Layout:
 * - __thiscall on CGuiTabMenu (2 stack args, ret 0x8): arg1 (nUnused) is unused, arg2 (nDir) specifies cycling direction (+1 for forward/right, -1 for backward/left; other values do nothing).
 * - Embeds six CGuiControl instances (each with a vtable whose slot +0x34 is SetFocused(int) and a focus bit 0x1 at control+0x38):
 *   - m_ctrlTab0 (+0xd4), m_ctrlTab1 (+0x398), m_ctrlTab2 (+0x65c), m_ctrlTab3 (+0x920), spaced 0x2c4 bytes apart.
 *   - m_ctrlPrimary (+0xeac, focus flag at +0xee4) and m_ctrlSecondary (+0x13f8, focus flag at +0x1430).
 * - Panel fields: vtable slot +0x08 is SetFocusControl(CGuiControl*, int), m_nActiveTab (+0xea8, values 2..5 corresponding to tabs 0..3), and m_nMode (+0x2658; value 3 skips the secondary pane).
 * 
 * Algorithm & Side Effects:
 * 1. Determines the currently focused control index nCurrent (0..5) by testing bit 0x1 of m_nFlags across Primary (0), Secondary (1), and Tab0..Tab3 (2..5), defaulting to 0.
 * 2. When nDir == 1 (forward): clears focus on all six controls via SetFocused(0), then switches on nCurrent (5-entry jump table at 0x52e270 + default):
 *    - 0 (Primary): if m_nMode == 3, focuses Tab0; otherwise calls RefreshSecondaryPanel() (0x52d930) and focuses Secondary.
 *    - 1 (Secondary): retains focus on Secondary via SetFocused(1).
 *    - 2..4 (Tab0..Tab2): advances m_nActiveTab to 3..5 and focuses the next tab control.
 *    - default (5, Tab3): wraps m_nActiveTab to 2 and focuses Tab0.
 * 3. When nDir == -1 (backward): clears focus on all six controls, then switches on nCurrent (5-entry jump table at 0x52e284 + default):
 *    - 0 (Primary): retains focus on Primary; 1 (Secondary): moves focus to Primary; 2..5 (Tab0..Tab3): steps m_nActiveTab backward with wrap (2->5, 3->2, 4->3, default/5->4) and focuses the target tab.
 * 
 * Compiler & ABI Details:
 * - MSVC 7.1 /O2 emits a 0-frame prologue (push ecx for spilled nCurrent at [esp+0x10]), CSEs constant 0 into ebp across the initial stores and early SetFocused(0) calls, emits two 5-entry jump tables (cases 0..4 with default handling index 5), and tail-merges shared SetFocused(1) + SetFocusControl(&ctrl, 1) sequences.
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void SetFocused(int bFocused);

    uint8_t m_pad04[0x34];
    uint8_t m_nFlags;
    uint8_t m_pad39[0x28b];
};

class CGuiTabMenu {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(CGuiControl* pCtrl, int bFlag);

    uint8_t m_pad04[0xd0];
    CGuiControl m_ctrlTab0;
    CGuiControl m_ctrlTab1;
    CGuiControl m_ctrlTab2;
    CGuiControl m_ctrlTab3;
    uint8_t m_padbe4[0x2c4];
    int m_nActiveTab;
    CGuiControl m_ctrlPrimary;
    uint8_t m_pad1170[0x288];
    CGuiControl m_ctrlSecondary;
    uint8_t m_pad16bc[0xf9c];
    int m_nMode;

    void RefreshSecondaryPanel();
    void OnCycleControl(int nUnused, int nDir);
};

void CGuiTabMenu::OnCycleControl(int nUnused, int nDir) {
    int nCurrent = 0;
    if (m_ctrlPrimary.m_nFlags & 1) {
        nCurrent = 0;
    } else if (m_ctrlSecondary.m_nFlags & 1) {
        nCurrent = 1;
    } else if (m_ctrlTab0.m_nFlags & 1) {
        nCurrent = 2;
    } else if (m_ctrlTab1.m_nFlags & 1) {
        nCurrent = 3;
    } else if (m_ctrlTab2.m_nFlags & 1) {
        nCurrent = 4;
    } else if (m_ctrlTab3.m_nFlags & 1) {
        nCurrent = 5;
    }

    if (nDir == 1) {
        m_ctrlPrimary.SetFocused(0);
        m_ctrlSecondary.SetFocused(0);
        m_ctrlTab0.SetFocused(0);
        m_ctrlTab1.SetFocused(0);
        m_ctrlTab2.SetFocused(0);
        m_ctrlTab3.SetFocused(0);

        switch (nCurrent) {
        case 0:
            if (m_nMode == 3) {
                m_ctrlTab0.SetFocused(1);
                SetFocusControl(&m_ctrlTab0, 1);
            } else {
                RefreshSecondaryPanel();
                m_ctrlSecondary.SetFocused(1);
                SetFocusControl(&m_ctrlSecondary, 1);
            }
            break;
        case 1:
            m_ctrlSecondary.SetFocused(1);
            break;
        case 2:
            m_nActiveTab = 3;
            m_ctrlTab1.SetFocused(1);
            SetFocusControl(&m_ctrlTab1, 1);
            break;
        case 3:
            m_nActiveTab = 4;
            m_ctrlTab2.SetFocused(1);
            SetFocusControl(&m_ctrlTab2, 1);
            break;
        case 4:
            m_nActiveTab = 5;
            m_ctrlTab3.SetFocused(1);
            SetFocusControl(&m_ctrlTab3, 1);
            break;
        default:
            m_nActiveTab = 2;
            m_ctrlTab0.SetFocused(1);
            SetFocusControl(&m_ctrlTab0, 1);
            break;
        }
    } else if (nDir == -1) {
        m_ctrlPrimary.SetFocused(0);
        m_ctrlSecondary.SetFocused(0);
        m_ctrlTab0.SetFocused(0);
        m_ctrlTab1.SetFocused(0);
        m_ctrlTab2.SetFocused(0);
        m_ctrlTab3.SetFocused(0);

        switch (nCurrent) {
        case 0:
            m_ctrlPrimary.SetFocused(1);
            break;
        case 1:
            m_ctrlPrimary.SetFocused(1);
            SetFocusControl(&m_ctrlPrimary, 1);
            break;
        case 2:
            m_nActiveTab = 5;
            m_ctrlTab3.SetFocused(1);
            SetFocusControl(&m_ctrlTab3, 1);
            break;
        case 3:
            m_nActiveTab = 2;
            m_ctrlTab0.SetFocused(1);
            SetFocusControl(&m_ctrlTab0, 1);
            break;
        case 4:
            m_nActiveTab = 3;
            m_ctrlTab1.SetFocused(1);
            SetFocusControl(&m_ctrlTab1, 1);
            break;
        default:
            m_nActiveTab = 4;
            m_ctrlTab2.SetFocused(1);
            SetFocusControl(&m_ctrlTab2, 1);
            break;
        }
    }
}

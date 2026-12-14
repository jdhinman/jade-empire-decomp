// Function: je_game_00591e60
// Address:  0x00591e60 (512 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:07:37.010Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00591e60
/*
 * Notes:
 * Handles vertical directional navigation (+2 = next, -2 = previous) on an Aurora UI character/detail panel (CUICharacterPanel), cycling active focus across either four controls (when m_Ctrl0 is enabled/visible) or three controls, automatically skipping m_Ctrl3 when its text string is empty.
 * 
 * Class & Layout (CUICharacterPanel):
 * - vtable+0x08: virtual void SetActiveControl(CUIControl* pCtrl, int bFlag).
 * - +0x2C m_pFocusedControl: CUIControl* currently focused control.
 * - +0x398 m_Ctrl0 (flags at +0x3D0; bit 0x02 indicates enabled/visible).
 * - +0x65C m_Ctrl1, +0xD00 m_Ctrl2: always-active sibling controls.
 * - +0x1B78 m_Ctrl3: CUITextControl with CExoString m_sText at +0x1E04 (compared against "" via CExoString::operator== at 0x006538e0).
 * 
 * Algorithm & State Transitions:
 * - Returns immediately if nDir is neither 2 nor -2.
 * - When m_Ctrl0.m_nFlags & 2 is set, cycles focus along [m_Ctrl0 -> m_Ctrl1 -> m_Ctrl2 -> m_Ctrl3] (forward on +2, backward on -2). Whenever focus lands on m_Ctrl3 and m_Ctrl3.m_sText == "", immediately advances past it to m_Ctrl0 (going forward) or m_Ctrl2 (going backward).
 * - When m_Ctrl0.m_nFlags & 2 is clear, cycles focus along [m_Ctrl1 -> m_Ctrl2 -> m_Ctrl3] with the same empty-text skip on m_Ctrl3 (wrapping to m_Ctrl1 forward or m_Ctrl2 backward).
 * - Calls UpdateFocusDisplay() (0x005918f0) after updating the active control.
 * 
 * Compiler Codegen Notes:
 * - Zero local stack frame; MSVC 7.1 hoists the shared push 0x0 argument before the m_Ctrl0 flag branch and tail-duplicates UpdateFocusDisplay() + epilogue into each control transition arm.
 */

struct CExoString {
    int operator==(const char* szOther);
};

struct CUIControl {
    unsigned char m_pad00[0x38];
    unsigned int m_nFlags; // +0x38
};

struct CUITextControl : public CUIControl {
    unsigned char m_pad3C[0x250];
    CExoString m_sText; // +0x28C
};

class CUICharacterPanel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void SetActiveControl(CUIControl* pCtrl, int bFlag); // +0x08

    unsigned char m_pad04[0x28];
    CUIControl* m_pFocusedControl; // +0x2C
    unsigned char m_pad30[0x368];
    CUIControl m_Ctrl0;            // +0x398 (flags at +0x3D0)
    unsigned char m_pad3D4[0x288];
    CUIControl m_Ctrl1;            // +0x65C
    unsigned char m_pad698[0x668];
    CUIControl m_Ctrl2;            // +0xD00
    unsigned char m_padD3C[0xE3C];
    CUITextControl m_Ctrl3;        // +0x1B78 (m_sText at +0x1E04)

    void UpdateFocusDisplay();
    void OnNavigateVertical(int nUnused, int nDir);
};

void CUICharacterPanel::OnNavigateVertical(int nUnused, int nDir) {
    if (nDir != 2 && nDir != -2) {
        return;
    }

    if (m_Ctrl0.m_nFlags & 2) {
        if (m_pFocusedControl == &m_Ctrl0) {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl1, 0);
            } else {
                SetActiveControl(&m_Ctrl3, 0);
                if (m_Ctrl3.m_sText == "") {
                    SetActiveControl(&m_Ctrl2, 0);
                }
            }
        } else if (m_pFocusedControl == &m_Ctrl1) {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl2, 0);
            } else {
                SetActiveControl(&m_Ctrl0, 0);
            }
        } else if (m_pFocusedControl == &m_Ctrl2) {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl3, 0);
                if (m_Ctrl3.m_sText == "") {
                    SetActiveControl(&m_Ctrl0, 0);
                }
            } else {
                SetActiveControl(&m_Ctrl1, 0);
            }
        } else {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl0, 0);
            } else {
                SetActiveControl(&m_Ctrl2, 0);
            }
        }
    } else {
        if (m_pFocusedControl == &m_Ctrl1) {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl2, 0);
            } else {
                SetActiveControl(&m_Ctrl3, 0);
                if (m_Ctrl3.m_sText == "") {
                    SetActiveControl(&m_Ctrl2, 0);
                }
            }
        } else if (m_pFocusedControl == &m_Ctrl2) {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl3, 0);
                if (m_Ctrl3.m_sText == "") {
                    SetActiveControl(&m_Ctrl1, 0);
                }
            } else {
                SetActiveControl(&m_Ctrl1, 0);
            }
        } else {
            if (nDir == 2) {
                SetActiveControl(&m_Ctrl1, 0);
            } else {
                SetActiveControl(&m_Ctrl2, 0);
            }
        }
    }

    UpdateFocusDisplay();
}

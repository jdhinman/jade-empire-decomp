// Function: je_crt_0052db20
// Address:  0x0052db20 (470 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:40:42.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052db20
/*
 * Notes:
 * Handles downward directional navigation input on a six-control Aurora UI inventory/equipment panel (CUIInventoryPanel), transitioning focus between four tab/category buttons and two item list boxes.
 * 
 * Class & Layout (CUIInventoryPanel):
 * - +0x48 m_nPanelFlags (uint32; bit 0x400 at byte +0x49 bit 0x04 indicates list-scroll pass-through).
 * - +0x0D4, +0x398, +0x65C, +0x920: m_Button0..3 (CUIButton, size 0x2C4, focus bit at +0x38 bit 0).
 * - +0xEAC, +0x13F8: m_ListBoxA, m_ListBoxB (CUIListBox, size 0x54C, focus bit at +0x38 bit 0, item count at +0x4F0, signed 16-bit selected index at +0x51E).
 * 
 * Algorithm & State Transitions:
 * - Ignores input codes -2 (0xFFFFFFFE) and -3 (0xFFFFFFFD), returning immediately.
 * - Scans the focus flag (m_nFlags & 1) across m_ListBoxA (0), m_ListBoxB (1), and m_Button0..3 (2..5), defaulting to 0 if none is focused.
 * - Clears focus on all six child controls via virtual SetFocus(0) (vtable+0x34).
 * - If m_ListBoxB (1) or m_ListBoxA (0) was focused: clears panel flag 0x400; if m_nSelectedIndex < m_nItemCount - 1, restores focus on that list box and re-sets flag 0x400 so the list scrolls; otherwise advances to the next section via SelectNextSection() (0x0052d600).
 * - If m_Button0 or m_Button1 (2 or 3) was focused: selects index 0 in m_ListBoxA (or falls back to m_ListBoxB when m_ListBoxA is empty) via SelectItem(0, 1) (0x00523a40), activates it via virtual SetActiveControl(pList, 0) (vtable+0x08), and sets focus.
 * - If m_Button2 or m_Button3 (4 or 5) was focused: selects index 0 in m_ListBoxB, calls SetActiveControl(&m_ListBoxB, 1), and sets focus.
 * 
 * Compiler Codegen Notes:
 * - Zero local stack frame; callee-saved ebp and edi cache &m_ListBoxA and &m_ListBoxB, while ebx holds nFocused and is reused directly as the immediate 1 in the nFocused == 1 branch.
 */

struct CUIControl {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void SetFocus(int bFocused); // +0x34

    unsigned char m_pad04[0x34];
    unsigned int m_nFlags;               // +0x38
};

struct CUIButton : public CUIControl {
    unsigned char m_pad3C[0x288];        // total size 0x2C4
};

struct CUIListBox : public CUIControl {
    unsigned char m_pad3C[0x4B4];
    int m_nItemCount;                    // +0x4F0
    unsigned char m_pad4F4[0x2A];
    short m_nSelectedIndex;              // +0x51E
    unsigned char m_pad520[0x2C];        // total size 0x54C

    void SelectItem(int nIndex, int bNotify);
};

class CUIInventoryPanel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void SetActiveControl(CUIControl* pCtrl, int bFlag); // +0x08

    unsigned char m_pad04[0x44];
    unsigned int m_nPanelFlags;   // +0x48 (bit 0x400 is byte +0x49 bit 0x04)
    unsigned char m_pad4C[0x88];
    CUIButton m_Button0;          // +0x0D4
    CUIButton m_Button1;          // +0x398
    CUIButton m_Button2;          // +0x65C
    CUIButton m_Button3;          // +0x920
    unsigned char m_padBE4[0x2C8];
    CUIListBox m_ListBoxA;        // +0xEAC
    CUIListBox m_ListBoxB;        // +0x13F8

    void SelectNextSection();
    void OnNavigateDown(int nUnused, int nInputCode);
};

void CUIInventoryPanel::OnNavigateDown(int nUnused, int nInputCode) {
    if (nInputCode == -2 || nInputCode == -3) {
        return;
    }

    int nFocused = 0;
    if (m_ListBoxA.m_nFlags & 1) {
        nFocused = 0;
    } else if (m_ListBoxB.m_nFlags & 1) {
        nFocused = 1;
    } else if (m_Button0.m_nFlags & 1) {
        nFocused = 2;
    } else if (m_Button1.m_nFlags & 1) {
        nFocused = 3;
    } else if (m_Button2.m_nFlags & 1) {
        nFocused = 4;
    } else if (m_Button3.m_nFlags & 1) {
        nFocused = 5;
    }

    m_ListBoxA.SetFocus(0);
    m_ListBoxB.SetFocus(0);
    m_Button0.SetFocus(0);
    m_Button1.SetFocus(0);
    m_Button2.SetFocus(0);
    m_Button3.SetFocus(0);

    if (nFocused == 1) {
        m_nPanelFlags &= ~0x400;
        if (m_ListBoxB.m_nSelectedIndex < m_ListBoxB.m_nItemCount - 1) {
            m_ListBoxB.SetFocus(1);
            m_nPanelFlags |= 0x400;
        } else {
            SelectNextSection();
        }
    } else if (nFocused == 0) {
        m_nPanelFlags &= ~0x400;
        if (m_ListBoxA.m_nSelectedIndex < m_ListBoxA.m_nItemCount - 1) {
            m_ListBoxA.SetFocus(1);
            m_nPanelFlags |= 0x400;
        } else {
            SelectNextSection();
        }
    } else if (nFocused == 2 || nFocused == 3) {
        if (m_ListBoxA.m_nItemCount == 0) {
            m_ListBoxB.SelectItem(0, 1);
            SetActiveControl(&m_ListBoxB, 0);
            m_ListBoxB.SetFocus(1);
        } else {
            m_ListBoxA.SelectItem(0, 1);
            SetActiveControl(&m_ListBoxA, 0);
            m_ListBoxA.SetFocus(1);
        }
    } else if (nFocused == 4 || nFocused == 5) {
        m_ListBoxB.SelectItem(0, 1);
        SetActiveControl(&m_ListBoxB, 1);
        m_ListBoxB.SetFocus(1);
    }
}

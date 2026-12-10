// Function: je_crt_0058a310
// Address:  0x0058a310 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:07:33.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058a310
/*
 * Notes:
 * CGuiPanel::OnDirectionInput handles upward directional navigation events on a panel containing a listbox and a footer button control, wrapping focus cleanly between the top of the listbox and the footer button.
 * 
 * Parameters: int nDirX (unused horizontal direction) and int nDirY (vertical direction; only nDirY == 1 is handled).
 * 
 * Key fields on CGuiPanel: m_pFocusedControl (+0x2C), bitfield m_bAllowDefault (bit 10 at +0x48, i.e., bit 2 of byte +0x49), embedded CGuiListBox m_listBox (+0x2C4, with m_nItemCount at +0x7B4 and 16-bit m_nSelectedIndex at +0x7E2), and m_nButtonControl (+0x1790).
 * 
 * Algorithm: when nDirY == 1, it first clears m_bAllowDefault = 0. If m_pFocusedControl points to &m_nButtonControl, it selects the last item in m_listBox via SetSelection(m_listBox.m_nItemCount - 1, 0) and transfers focus via virtual FocusControl(&m_listBox, 0) (vtable +0x08). Otherwise, if m_listBox.m_nSelectedIndex == 0, it wraps focus to FocusControl(&m_nButtonControl, 0); if the listbox is not at index 0, it restores m_bAllowDefault = 1 so normal list scrolling proceeds.
 * 
 * Under MSVC 7.1 /O2, using a 10-bit padding field + 1-bit m_bAllowDefault bitfield at +0x48 emits and BYTE PTR [esi+0x49], 0xFB and or ah, 0x4 / mov [esi+0x48], eax, matching all 38 instructions with zero stack delta.
 */

class CGuiListBox {
public:
    int m_nPad0[316];
    int m_nItemCount;
    int m_nPad4F4[10];
    short m_nPad51C;
    short m_nSelectedIndex;
    int m_nPad520[1003];

    void SetSelection(int nIndex, int bNotify);
};

class CGuiPanel {
public:
    virtual void V00();
    virtual void V04();
    virtual void FocusControl(void* pControl, int nParam);

    int m_nPad4[10];
    void* m_pFocusedControl;
    int m_nPad30[6];
    unsigned int m_nFlagLow : 10;
    unsigned int m_bAllowDefault : 1;
    int m_nPad4C[158];
    CGuiListBox m_listBox;
    int m_nButtonControl;

    void OnDirectionInput(int nDirX, int nDirY);
};

void CGuiPanel::OnDirectionInput(int nDirX, int nDirY) {
    if (nDirY == 1) {
        m_bAllowDefault = 0;
        if (m_pFocusedControl == &m_nButtonControl) {
            m_listBox.SetSelection(m_listBox.m_nItemCount - 1, 0);
            FocusControl(&m_listBox, 0);
        } else if (m_listBox.m_nSelectedIndex == 0) {
            FocusControl(&m_nButtonControl, 0);
        } else {
            m_bAllowDefault = 1;
        }
    }
}

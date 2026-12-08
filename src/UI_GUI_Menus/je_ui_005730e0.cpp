// Function: je_ui_005730e0
// Address:  0x005730e0 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:56:18.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005730e0
/*
 * Notes:
 * sub_005730e0 is the OnEvent handler (void* pSender, int nEvent; __thiscall, ret 8) of the load-game/save-list screen. It reacts to event 1 (click) and 3 (alternate accept). When the focused control (+0x2c) is enabled (vtable slot 4), it clears the screen's 'awaiting confirmation' flag, bit 10 of the flags dword at +0x48. That is the same bit that sub_00579b20 and others clear via a byte op on +0x49, so it is a screen-base-class flag. If a save is selected in the list (list box at +0x810, selection short at list+0x51e = +0xd2e) it sets the flag again, arming a confirmation step. If nothing is selected and the event is a click, it focuses the confirm button at +0x17e0. When the focused control is not enabled, a click on the back button (+0x1d68) selects the last save in the list (item count at list+0x4f0 = +0xd00, minus 1) with notification on, and focuses the list. The list box class (0x54c bytes, count +0x4f0, selection +0x51e, SetSelection = je_crt_00523a40) is shared with the character screen (sub_00579b20).
 */

#define PAD1(a) virtual void Pad##a();

struct CGuiControl
{
    PAD1(a0) PAD1(a1) PAD1(a2) PAD1(a3)
    virtual int IsEnabled();
};

struct CGuiListBox
{
    char  m_aData0[0x4f0];
    int   m_nItemCount;
    char  m_aData1[0x51e - 0x4f4];
    short m_nSelected;
    char  m_aData2[0x54c - 0x520];

    void SetSelection(int nIndex, int bNotify);
};

struct CLoadGameScreen
{
    virtual void Pad0();
    virtual void Pad1();
    virtual void SetFocus(void* pControl, int bSilent);

    char         m_aData0[0x2c - 4];
    CGuiControl* m_pFocusControl;
    char         m_aData1[0x48 - 0x30];
    unsigned int m_nLowFlags : 10;
    unsigned int m_bAwaitingConfirm : 1;
    unsigned int m_nHighFlags : 21;
    char         m_aData2[0x810 - 0x4c];
    CGuiListBox  m_SaveList;
    char         m_aData3[0x17e0 - 0xd5c];
    CGuiControl  m_ConfirmButton;
    char         m_aData4[0x1d68 - 0x17e4];
    CGuiControl  m_BackButton;

    void OnEvent(void* pSender, int nEvent);
};

void CLoadGameScreen::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == 1 || nEvent == 3) {
        if (m_pFocusControl != 0 && m_pFocusControl->IsEnabled() != 0) {
            m_bAwaitingConfirm = 0;
            if (m_SaveList.m_nSelected == 0) {
                if (nEvent == 1) {
                    SetFocus(&m_ConfirmButton, 0);
                }
            } else {
                m_bAwaitingConfirm = 1;
            }
        } else if (nEvent == 1 && m_pFocusControl == &m_BackButton) {
            m_SaveList.SetSelection(m_SaveList.m_nItemCount - 1, 1);
            SetFocus(&m_SaveList, 0);
        }
    }
}

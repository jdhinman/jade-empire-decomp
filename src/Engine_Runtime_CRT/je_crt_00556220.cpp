// Function: je_crt_00556220
// Address:  0x00556220 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:41:33.759Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556220
/*
 * Notes:
 * sub_00556220 is the click handler (OnEvent(void* pSender, int nEvent), __thiscall, ret 8) of a GUI panel that contains five sibling controls, most likely tabs or radio-style buttons, laid out as a contiguous array of 0x2c4-byte control objects starting at this+0xd4 (offsets 0xd4, 0x398, 0x65c, 0x920, 0xbe4). It reacts only to event code 1 (click/activate). It reads the panel's current focus pointer at +0x2c, the same focus field seen in the sibling screens sub_0056fca0, sub_00577bb0 and sub_00579b20, and moves focus to the next control in the cycle 0->1->2->3->4->0. If the focus is not on any of them it defaults to control 0. Focus changes go through the panel's virtual SetFocus at vtable slot 2 (+0x8) with a second argument of 0 (likely 'silent/no sound' or 'no notify'). MSVC compiles most branches as tail jumps through the vtable. This is how keyboard/gamepad 'next tab' cycling works on this screen. Modders can change the cycle order or add a sixth element by patching the compare chain, or intercept focus changes by hooking slot 2 of the panel class.
 */

struct CGuiControl
{
    char m_aData[0x2c4];
};

struct CTabPanel
{
    virtual void Pad0();
    virtual void Pad1();
    virtual void SetFocus(CGuiControl* pControl, int bSilent);

    char         m_aData0[0x2c - 4];
    CGuiControl* m_pFocusControl;
    char         m_aData1[0xd4 - 0x30];
    CGuiControl  m_aTabs[5];

    void OnEvent(void* pSender, int nEvent);
};

void CTabPanel::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == 1) {
        if (m_pFocusControl == &m_aTabs[4]) {
            SetFocus(&m_aTabs[0], 0);
        } else if (m_pFocusControl == &m_aTabs[0]) {
            SetFocus(&m_aTabs[1], 0);
        } else if (m_pFocusControl == &m_aTabs[1]) {
            SetFocus(&m_aTabs[2], 0);
        } else if (m_pFocusControl == &m_aTabs[2]) {
            SetFocus(&m_aTabs[3], 0);
        } else if (m_pFocusControl == &m_aTabs[3]) {
            SetFocus(&m_aTabs[4], 0);
        } else {
            SetFocus(&m_aTabs[0], 0);
        }
    }
}

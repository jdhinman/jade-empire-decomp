// Function: je_crt_0055f520
// Address:  0x0055f520 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:51:17.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f520
/*
 * Notes:
 * sub_0055f520 is the focus-navigation handler (OnEvent(void* pSender, int nEvent), __thiscall, ret 8) of an options/settings panel, triggered by event -1 (likely 'navigate next'/tab, as opposed to 1 = click). It decides where focus goes next and stores that in a 'next focus' pointer at +0x4d80. From button 0 (+0xae0) it goes to button 2 (+0xec0). From button 2 it goes to button 1 (+0xcd0). From button 1 it goes to the value label (+0x47c4) if the slider's value (float at +0x460c) is below 1.0, otherwise to the slider itself (+0x4500), so a slider at zero or minimum is skipped. From any other control it goes to button 0 if that control reports selectable via vtable slot 18 (+0x48). If none apply, the previous next-focus value is kept. It then calls SetFocus(next, 0) (panel vtable slot 2). The three buttons are a contiguous array of 0x1f0-byte button objects. Modders can reorder keyboard/gamepad navigation by editing the stored addresses, or change the slider-skip threshold (the 1.0f constant).
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CGuiControl
{
    PAD10(a)
    PAD1(b0) PAD1(b1) PAD1(b2) PAD1(b3) PAD1(b4) PAD1(b5) PAD1(b6) PAD1(b7)
    virtual int IsSelectable();
};

struct CGuiButton : public CGuiControl
{
    char m_aData[0x1f0 - 4];
};

struct CGuiSlider : public CGuiControl
{
    char m_aData[0x10c - 4];
};

struct COptionsPanel
{
    virtual void Pad0();
    virtual void Pad1();
    virtual void SetFocus(CGuiControl* pControl, int bSilent);

    char         m_aData0[0x2c - 4];
    CGuiControl* m_pFocusControl;
    char         m_aData1[0xae0 - 0x30];
    CGuiButton   m_aButtons[3];
    char         m_aData2[0x4500 - 0x10b0];
    CGuiSlider   m_Slider;
    float        m_fSliderValue;
    char         m_aData3[0x47c4 - 0x4610];
    CGuiControl  m_ValueLabel;
    char         m_aData4[0x4d80 - 0x47c8];
    CGuiControl* m_pNextFocus;

    void OnEvent(void* pSender, int nEvent);
};

void COptionsPanel::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == -1) {
        if (m_pFocusControl == &m_aButtons[0]) {
            m_pNextFocus = &m_aButtons[2];
        } else if (m_pFocusControl == &m_aButtons[1]) {
            if (m_fSliderValue < 1.0f) {
                m_pNextFocus = &m_ValueLabel;
            } else {
                m_pNextFocus = &m_Slider;
            }
        } else if (m_pFocusControl == &m_aButtons[2]) {
            m_pNextFocus = &m_aButtons[1];
        } else if (m_pFocusControl->IsSelectable()) {
            m_pNextFocus = &m_aButtons[0];
        }
        SetFocus(m_pNextFocus, 0);
    }
}

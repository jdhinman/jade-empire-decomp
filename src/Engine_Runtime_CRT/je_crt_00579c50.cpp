// Function: je_crt_00579c50
// Address:  0x00579c50 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:44:50.836Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579c50
/*
 * Notes:
 * SetListBoxEnabledState (0x00579c50, 196 bytes) toggles the enabled/disabled visual and input state of a CGuiListBox and all of its child row widgets.
 * 
 * Parameters:
 * - CGuiListBox* pListBox ([esp+0x4]): Target list box control (bitfields at +0x38, item count at +0x4f0, selected index at +0x51e).
 * - int bEnabled ([esp+0x8]): Non-zero enables the list box (1.0f alpha); zero disables it (0.3f alpha and clears hover/active flags).
 * 
 * Algorithm and side effects:
 * 1. Selects fAlpha = bEnabled ? 1.0f : 0.3f (0x3f800000 vs 0x3e99999a).
 * 2. Iterates i from 0 to pListBox->m_nItemCount - 1, fetching each row's widget via GetListItem(i) (0x00521bd0) -> virtual GetRowWidget() (vtable +0x48):
 *    - For the currently selected row (i == m_nSelectedIndex), if non-null, sets m_bDisabled (bit 6 of +0x2bc) to !bEnabled and invokes m_SubWidget.SetDisabledFlags(!bEnabled, !bEnabled, !bEnabled) (offset +0x1c4, 0x00526c50).
 *    - For all other rows, if non-null, updates m_fBackgroundAlpha (+0x2b8) and m_fTextAlpha (+0x10c) to fAlpha.
 * 3. Updates pListBox->m_bDisabled (bit 2 of +0x38) to !bEnabled, and when disabling clears the 3-bit hover/state field (bits 3..5, mask ~0x38) at +0x38.
 * 
 * Compiler notes:
 * Using the ternary float initialization bEnabled ? 1.0f : 0.3f lets MSVC 7.1 reuse arg2's stack slot [esp+0x14] without allocating a frame, matching all 63 instructions with zero stack delta.
 */

class CGuiSubWidget {
public:
    void SetDisabledFlags(int bFlagA, int bFlagB, int bFlagC);
};

class CGuiRowWidget {
public:
    unsigned char m_pad00[0x10c];
    float m_fTextAlpha;
    unsigned char m_pad110[0xb4];
    CGuiSubWidget m_SubWidget;
    unsigned char m_pad1C5[0xf3];
    float m_fBackgroundAlpha;
    unsigned int m_nPadBits : 6;
    unsigned int m_bDisabled : 1;
};

class CGuiListItem {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual CGuiRowWidget* GetRowWidget();
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_nPadFlags : 2;
    unsigned int m_bDisabled : 1;
    unsigned int m_nHoverFlags : 3;
    unsigned char m_pad3C[0x4b4];
    int m_nItemCount;
    unsigned char m_pad4F4[0x2a];
    short m_nSelectedIndex;

    CGuiListItem* GetListItem(int nIndex);
};

void __stdcall SetListBoxEnabledState(CGuiListBox* pListBox, int bEnabled) {
    float fAlpha = bEnabled ? 1.0f : 0.3f;

    for (int i = 0; i < pListBox->m_nItemCount; ++i) {
        CGuiRowWidget* pWidget = pListBox->GetListItem(i)->GetRowWidget();
        if (i == pListBox->m_nSelectedIndex) {
            if (pWidget) {
                int bDisabled = (bEnabled == 0);
                pWidget->m_bDisabled = bDisabled;
                pWidget->m_SubWidget.SetDisabledFlags(bDisabled, bDisabled, bDisabled);
            }
        } else {
            if (pWidget) {
                pWidget->m_fBackgroundAlpha = fAlpha;
                pWidget->m_fTextAlpha = fAlpha;
            }
        }
    }

    int bDisabled = (bEnabled == 0);
    pListBox->m_bDisabled = bDisabled;
    if (bDisabled) {
        pListBox->m_nHoverFlags = 0;
    }
}

// Function: je_ui_005453a0
// Address:  0x005453a0 (520 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:15:58.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005453a0
/*
 * Notes:
 * CGuiControlsConfigPanel::OnNavigateList handles directional navigation across the paired left/right keybinding listboxes in the Controls Configuration menu (UI_GUI_Menus.cpp).
 * 
 * Parameters & key layout:
 * - nUnused (int32_t): sender/command parameter (ignored).
 * - nDir (int32_t): navigation direction (-1 = down/next, -3 = page/alt down, 1 = up).
 * - Panel offsets: m_pFocusedControl at +0x2C, m_nFlags at +0x48 (bit 10 / 0x400 cleared on navigation), m_lstLeft at +0xD4 (size 0x54C), m_lstRight at +0x620 (size 0x54C), m_btnAction at +0x1AEC, m_lblHelp at +0x2D3C, m_nState at +0x6038.
 * - CGuiListBox offsets: m_nItemCount at +0x4F0, m_nSelectedIndex (int16_t) at +0x51E, m_nScrollOffset (int16_t) at +0x520.
 * 
 * Algorithm & side effects:
 * 1. If m_nState is 7 or 3 (rebinding/locked states), clears flag 0x400 and returns immediately.
 * 2. When nDir is -1 or -3:
 *    - If m_pFocusedControl is non-null and casts to a listbox (vtable +0x10), clears flag 0x400 and compares m_lstLeft.m_nSelectedIndex against m_lstLeft.GetCount() - 1.
 *    - At the last row with nDir == -1, deselects both listboxes (-1) and moves focus to m_btnAction.
 *    - Otherwise, if (nDir == -1 || nDir == 1) and m_nState == 1, clears flag 0x400, scrolls m_lstRight via vtable +0x18 (cmd 13, nDir), and synchronizes m_lstLeft's scroll offset and selected index from m_lstRight.
 *    - If no listbox is focused and nDir == -1, selects row 0 and focuses m_lstRight then m_lstLeft.
 * 3. Updates m_lblHelp: if m_lstRight.m_nSelectedIndex == 15, sets StrRef 0x1FE88; otherwise looks up StrRef 0x1FE59 from g_pStringSystem->m_pTlk (with m_bUseOverride = 0) into a stack CTlkString and sets the help text.
 * 
 * Codegen notes: MSVC 7.1 /O2 /G7. Using inline CGuiListBox::GetCount() emits add ecx, 0xffffffff (instead of sub ecx, 0x1), and routing m_lstLeft through a local CGuiListBox* pointer materializes lea ecx, [esi+0xd4] before writing [ecx+0x520].
 */

typedef int int32_t;
typedef short int16_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    const char* CStr() const;
};

class CTlkString : public CExoString {
public:
    uint32_t m_nExtra;
};

class CTlkTable {
public:
    uint8_t m_aPad0[0x0c];
    uint8_t m_bUseOverride;

    void GetString(int32_t nStrRef, CExoString* pOut, int32_t nFlag1, int32_t nFlag2);
};

class CStringSystem {
public:
    uint8_t m_aPad0[0x10];
    CTlkTable* m_pTlk;
};

extern CStringSystem* g_pStringSystem;

class CGuiListBox;

class CGuiControl {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual CGuiListBox* AsListBox(); // +0x10 (index 4)
    virtual void V5();
    virtual void OnScroll(int32_t nCmd, int32_t nDir); // +0x18 (index 6)
};

class CGuiListBox : public CGuiControl {
public:
    uint8_t m_aPad0[0x4ec];
    int32_t m_nItemCount;      // 0x4f0 (0x5c4 in panel)
    uint8_t m_aPad1[0x2a];
    int16_t m_nSelectedIndex;   // 0x51e (0x5f2 / 0xb3e)
    int16_t m_nScrollOffset;     // 0x520 (0x5f4 / 0xb40)
    uint8_t m_aPad2[0x2a];   // total 0x54c

    void SelectIndex(int32_t nIdx, int32_t bFlag);
    void SetScroll(int16_t nScroll) { m_nScrollOffset = nScroll; }
    int32_t GetCount() const { return m_nItemCount; }
};

class CGuiButton : public CGuiControl {
public:
    uint8_t m_data[0x2c0];
};

class CGuiHelpLabel {
public:
    uint8_t m_data[0x38];
    void SetStrRef(int32_t nStrRef);
    void SetText(const CExoString& sText);
};

class CGuiControlsConfigPanel {
public:
    uint8_t m_aPad004[0x28];
    CGuiControl* m_pFocusedControl;    // 0x002c
    uint8_t m_aPad030[0x18];
    uint32_t m_nFlags;          // 0x0048 (0x49 bit 2 = 0x400)
    uint8_t m_aPad04C[0x88];
    CGuiListBox m_lstLeft;        // 0x00d4..0x061f
    CGuiListBox m_lstRight;       // 0x0620..0x0b6b
    uint8_t m_aPad3[0xf80];
    CGuiButton m_btnAction;         // 0x1aec..0x1daf
    uint8_t m_aPad4[0xf8c];
    CGuiHelpLabel m_lblHelp;      // 0x2d3c..0x2d73
    uint8_t m_aPad5[0x32c4];
    int32_t m_nState;             // 0x6038

    virtual void V0();
    virtual void V1();
    virtual void SetFocusControl(CGuiControl* pControl, int32_t bFlag); // +0x08

    void OnNavigateList(int32_t nUnused, int32_t nDir);
};

void CGuiControlsConfigPanel::OnNavigateList(int32_t nUnused, int32_t nDir) {
    if (m_nState == 7 || m_nState == 3) {
        m_nFlags &= ~0x400;
        return;
    }

    if (nDir == -1 || nDir == -3) {
        if (m_pFocusedControl != 0 && m_pFocusedControl->AsListBox() != 0) {
            m_nFlags &= ~0x400;
            int32_t nLast = m_lstLeft.GetCount() - 1;
            if (m_lstLeft.m_nSelectedIndex == nLast) {
                if (nDir == -1) {
                    m_lstLeft.SelectIndex(-1, 0);
                    m_lstRight.SelectIndex(-1, 0);
                    SetFocusControl(&m_btnAction, 0);
                }
            } else if ((nDir == -1 || nDir == 1) && m_nState == 1) {
                m_nFlags &= ~0x400;
                m_lstRight.OnScroll(13, nDir);
                CGuiListBox* pLeft = &m_lstLeft;
                pLeft->SetScroll(m_lstRight.m_nScrollOffset);
                pLeft->SelectIndex(m_lstRight.m_nSelectedIndex, 0);
            }
        } else if (nDir == -1) {
            m_lstRight.SelectIndex(0, 1);
            SetFocusControl(&m_lstRight, 0);
            m_lstLeft.SelectIndex(0, 1);
            SetFocusControl(&m_lstLeft, 0);
        }
    }

    if (m_lstRight.m_nSelectedIndex == 15) {
        m_lblHelp.SetStrRef(0x1fe88);
    } else {
        CTlkString sText;
        CTlkTable* pTlk = g_pStringSystem->m_pTlk;
        pTlk->m_bUseOverride = 0;
        pTlk->GetString(0x1fe59, &sText, 0, 1);
        m_lblHelp.SetText(sText.CStr());
    }
}

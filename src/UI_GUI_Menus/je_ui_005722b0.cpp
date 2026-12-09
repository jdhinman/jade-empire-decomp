// Function: je_ui_005722b0
// Address:  0x005722b0 (531 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:43:10.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005722b0
/*
 * Notes:
 * CGuiOptionsPanel::OnTabFocused(CGuiControl* pTab, int bUnused) handles focus/tab selection updates for the options panel UI, synchronizing paired left/right option list boxes, updating the description label, positioning left/right selection arrows, and refreshing the corresponding tab button.
 * 
 * Parameters and struct layout:
 * - `this` (`CGuiOptionsPanel*` in `ecx`/`esi`): `m_pParentPanel` (+0x28), tab controls `m_tabControls` (+0x0D4), `m_tabAudio` (+0x398), `m_tabVideo` (+0x65C), arrow controls `m_ctrlLeftArrow` (+0x920) and `m_ctrlRightArrow` (+0xB10) with `m_rcBounds` (+0x04) and `m_nFlags` (+0x38), paired list boxes `m_listLeft` (+0xEF0) and `m_listRight` (+0x143C) with `m_nSelectedIndex` (+0x51E) and `m_nTopIndex` (+0x520), and `m_lblDescription` (+0x1B40).
 * - `pTab` (`CGuiControl*`): the tab control receiving focus.
 * 
 * Algorithm and side effects:
 * 1. Queries `pTab->m_pParent->GetFocusedControl()` (vtable +0x10). When a list box is focused, syncs `m_nTopIndex` and `SetSelectedIndex(nSelected, 0)` onto the opposite list box, fetches the selected `CGuiListItem`, and sets `m_lblDescription` from `g_OptionDescStrRefs[nSelected][nState]`. For state 3 with `g_pApp->m_bFlagA` (+0xED4C) set, overrides with strref `0x1FCEA` or `0x1FCEB` based on `m_bFlagB` (+0xED50).
 * 2. Computes item screen coordinates relative to `m_listRight.m_rcBounds`, repositions `m_ctrlLeftArrow` and `m_ctrlRightArrow` to flank the item, sets visibility bit `0x2` on both, and transfers focus to `m_listLeft`.
 * 3. When no list box is focused, clears `m_lblDescription` using a scoped 12-byte `CGuiString("")` (emitting the single EH state 0/-1 unwind frame), hides both arrows (`&= ~2`), and clears `m_listRight` selection (`-1`).
 * 4. Resolves the active tab button ID (`0x1FC42`/`0x1FC2E`/`0x1FC24`/`0x1FC44`) via `m_pParentPanel->GetControlById` and calls `RefreshControl()`.
 */

#include "je_common.h"

struct CGuiString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CGuiString(const char* sSource);
    ~CGuiString();
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiControl;

struct CGuiPanel {
    virtual CGuiControl* GetControlById(int nId);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void* GetFocusedControl();
};

struct CGuiControl {
    virtual void Unused0();
    virtual void SetBounds(const CGuiRect* pRect);

    CGuiRect m_rcBounds;    // +0x04
    uint8_t m_pad14[0x14];
    CGuiPanel* m_pParent;   // +0x28
    uint8_t m_pad2C[0x0C];
    uint32_t m_nFlags;      // +0x38

    __forceinline CGuiRect GetBounds() const { return m_rcBounds; }
    __forceinline void SetBoundsAndShow(const CGuiRect* pRect) {
        SetBounds(pRect);
        m_nFlags |= 2;
    }
    void RefreshControl();
};

struct CGuiListItem {
    uint8_t m_pad00[0x04];
    CGuiRect m_rcBounds;    // +0x04
    uint8_t m_pad14[0x38];
    int m_nState;           // +0x4C

    __forceinline CGuiRect GetBounds() const { return m_rcBounds; }
};

struct CGuiListBox {
    uint8_t m_pad00[0x04];
    CGuiRect m_rcBounds;    // +0x04
    uint8_t m_pad14[0x50A];
    int16_t m_nSelectedIndex; // +0x51E
    int16_t m_nTopIndex;      // +0x520
    uint8_t m_pad522[0x2A];

    void SetSelectedIndex(int nIndex, int bNotify);
    CGuiListItem* GetItem(int nIndex);
};

struct CGuiLabel {
    uint8_t m_pad00[0x40];

    void SetText(const CGuiString& sText);
    void SetStrRef(uint32_t nStrRef);
};

struct CClientExoApp {
    uint8_t m_pad00[0xED4C];
    int m_bFlagA; // +0xED4C
    int m_bFlagB; // +0xED50
};

extern CClientExoApp* g_pApp;
extern uint32_t g_OptionDescStrRefs[][4];

struct CGuiOptionsPanel {
    virtual void Unused0();
    virtual void Unused1();
    virtual void SetFocusControl(void* pCtrl, int bFlag);

    uint8_t m_pad04[0x24];
    CGuiPanel* m_pParentPanel;  // +0x28
    uint8_t m_pad2C[0xA8];
    CGuiControl m_tabControls;  // +0x0D4
    uint8_t m_pad110[0x288];
    CGuiControl m_tabAudio;     // +0x398
    uint8_t m_pad3D4[0x288];
    CGuiControl m_tabVideo;     // +0x65C
    uint8_t m_pad698[0x288];
    CGuiControl m_ctrlLeftArrow;  // +0x920
    uint8_t m_pad95C[0x1B4];
    CGuiControl m_ctrlRightArrow; // +0xB10
    uint8_t m_padB4C[0x3A4];
    CGuiListBox m_listLeft;       // +0xEF0
    CGuiListBox m_listRight;      // +0x143C
    uint8_t m_pad1988[0x1B8];
    CGuiLabel m_lblDescription;   // +0x1B40

    void OnTabFocused(CGuiControl* pTab, int bUnused);
};

void CGuiOptionsPanel::OnTabFocused(CGuiControl* pTab, int bUnused) {
    CGuiListBox* pFocused = (CGuiListBox*)pTab->m_pParent->GetFocusedControl();
    if (pFocused) {
        int nSelected = pFocused->m_nSelectedIndex;
        CGuiListBox* pOther = (pFocused == &m_listLeft) ? &m_listRight : &m_listLeft;
        pOther->m_nTopIndex = pFocused->m_nTopIndex;
        pOther->SetSelectedIndex(nSelected, 0);

        CGuiListItem* pItem = m_listRight.GetItem(nSelected);
        int nState = pItem->m_nState;
        m_lblDescription.SetStrRef(g_OptionDescStrRefs[nSelected][nState]);

        if (nState == 3 && g_pApp->m_bFlagA != 0) {
            if (g_pApp->m_bFlagB != 0) {
                m_lblDescription.SetStrRef(0x1FCEA);
            } else {
                m_lblDescription.SetStrRef(0x1FCEB);
            }
        }

        CGuiRect rcArrow = m_ctrlLeftArrow.GetBounds();
        CGuiRect rcItem = pItem->GetBounds();
        rcItem.x += m_listRight.m_rcBounds.x;
        rcArrow.y = m_listRight.m_rcBounds.y + rcItem.y;
        rcArrow.x = rcItem.x - rcArrow.w;
        m_ctrlLeftArrow.SetBoundsAndShow(&rcArrow);
        rcArrow.x = rcItem.x + rcItem.w;
        m_ctrlRightArrow.SetBoundsAndShow(&rcArrow);

        SetFocusControl(&m_listLeft, 0);
    } else {
        {
            CGuiString sEmpty("");
            m_lblDescription.SetText(sEmpty);
        }
        m_ctrlLeftArrow.m_nFlags &= ~2;
        m_ctrlRightArrow.m_nFlags &= ~2;
        m_listRight.SetSelectedIndex(-1, 0);
    }

    CGuiControl* pTabBtn;
    if (pTab == &m_tabControls) {
        pTabBtn = m_pParentPanel->GetControlById(0x1FC42);
    } else if (pTab == &m_tabVideo) {
        pTabBtn = m_pParentPanel->GetControlById(0x1FC2E);
    } else if (pTab == &m_tabAudio) {
        pTabBtn = m_pParentPanel->GetControlById(0x1FC24);
    } else {
        pTabBtn = m_pParentPanel->GetControlById(0x1FC44);
    }
    pTabBtn->RefreshControl();
}

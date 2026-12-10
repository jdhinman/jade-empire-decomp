// Function: je_ui_00570070
// Address:  0x00570070 (792 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:09:58.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570070
/*
 * Notes:
 * CGUIGameplayOptionsPanel::OnControlFocusChanged (0x00570070, __thiscall, 792 bytes) handles focus/highlight transitions across the paired option list boxes and navigation buttons in the gameplay options menu panel, synchronizing list selection, updating the option description label and helper bar prompt, and positioning left/right value-cycle arrows around the highlighted option row.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CGUIGameplayOptionsPanel*, ECX -> ESI): `+0x28 m_pParent` (CGUIPanelOwner* whose vtable slot `+0x00` returns the CGUIHelperBar*), `+0x2c4 m_lstLeft` (CGUIListBox, bounds at `+0x2c8`, selected index short at `+0x51e`), `+0x810 m_lstRight` (CGUIListBox), `+0xf14 m_lblDescription` (CGUILabel), `+0x113c m_imgRightArrow` (CGUIImage, flags at `+0x38` = `+0x1174`), `+0x132c m_imgLeftArrow` (CGUIImage, bounds at `+0x1330`, flags at `+0x1364`), plus 5 navigation buttons (`+0x151c m_btnResetDefaults`, `+0x17e0 m_btnBack`, `+0x1aa4 m_btnApply`, `+0x1d68 m_btnControlOptions`, `+0x202c m_btnAudioOptions`).
 * - `pControl` (`[esp+0x44]`, EDI): newly focused CGUIControl*; `nEvent` (`[esp+0x48]`): unused callback event parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Queries `pControl->AsListBox()` (vtable `+0x5c`); if null, falls back to `pControl->m_pParent->AsListBox()` (vtable `+0x10`).
 * 2. If a list box is focused: reads `short nSelected = pList->m_nSelectedIndex`.
 *    - When `pList == &m_lstLeft`, mirrors `nSelected` into `m_lstRight` and redirects panel focus to `&m_lstRight` via vtable `+0x08`.
 *    - When `pList == &m_lstRight`, mirrors `nSelected` into `m_lstLeft`. If `nSelected < 0`, clears `m_lblDescription` with an empty `CExoString` and clears visibility bit `0x2` on both arrow images. Otherwise sets `m_lblDescription` from `g_anOptionDescStrRefs[nSelected]`, sets helper bar prompt `0x1fc46`, computes the screen-space bounds of the selected item in `m_lstLeft`, positions `m_imgLeftArrow` flush left (`item.x - arrow.w`) and `m_imgRightArrow` flush right (`item.x + item.w`) at `item.y`, and sets visibility bit `0x2` on both arrows.
 * 3. If a non-list control is focused: deselects both lists (`-1`), clears the description label and hides both arrows, then matches `pControl` against the 5 menu buttons to display their respective helper bar prompts (`0x1fc6d`, `0x1fc6e`, `0x1fc42`, `0x1fc24`, `0x1fc45`).
 * 
 * Compiler Codegen Notes:
 * - Compiled under MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc` with 0x2c-byte local frame, 2 SEH states (for the two scoped `CExoString sEmpty("")` objects), and shrink-wrapped `ebx`/`ebp` saves inside the list-box and arrow-positioning branches.
 * - Inlining `CGUIControl::ShowAt(const CRect*)` (`SetBounds(pRect); m_nFlags |= 2;`) reproduces the exact `lea ebx, [esi+0x132c]` / `add esi, 0x113c` pointer caching and `ebp` shrink-wrapping for `rcItem.w`.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString(const char* szStr);
    ~CExoString();
};

struct CRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGUIHelperBar {
    void SetPromptByStrRef(int nStrRef);
};

struct CGUIPanelOwner {
    virtual CGUIHelperBar* GetHelperBar();          // +0x00
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void* AsListBox();                      // +0x10
};

struct CGUIControl {
    virtual void VFunc00();
    virtual void SetBounds(const CRect* pRect);     // +0x04
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void* AsListBox();                      // +0x5c

    CRect m_rcBounds;                               // +0x04
    unsigned char m_pad14[0x14];
    CGUIPanelOwner* m_pParent;                      // +0x28
    unsigned char m_pad2C[0x0c];
    unsigned long m_nFlags;                         // +0x38

    __forceinline void ShowAt(const CRect* pRect) {
        SetBounds(pRect);
        m_nFlags |= 2;
    }
};

struct CGUIListItem {
    unsigned char m_pad00[0x04];
    CRect m_rcBounds;                               // +0x04
};

struct CGUIListBox : public CGUIControl {
    unsigned char m_pad3C[0x4e2];
    short m_nSelectedIndex;                         // +0x51e
    unsigned char m_pad520[0x2c];

    void SetSelectedIndex(int nIndex, int bNotify);
    CGUIListItem* GetItem(int nIndex);
};

struct CGUILabel : public CGUIControl {
    unsigned char m_pad3C[0x1ec];

    void SetText(const CExoString& sText);
    void SetTextByStrRef(int nStrRef);
};

struct CGUIImage : public CGUIControl {
    unsigned char m_pad3C[0x1b4];
};

struct CGUIButton : public CGUIControl {
    unsigned char m_pad3C[0x288];
};

extern int g_anOptionDescStrRefs[];

struct CGUIGameplayOptionsPanel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetFocusControl(CGUIControl* pCtrl, int bFlag); // +0x08

    unsigned char m_pad04[0x24];
    CGUIPanelOwner* m_pParent;                      // +0x28
    unsigned char m_pad2C[0x298];
    CGUIListBox m_lstLeft;                          // +0x2c4 (size 0x54c -> 0x810)
    CGUIListBox m_lstRight;                         // +0x810 (size 0x54c -> 0xd5c)
    unsigned char m_padD5C[0x1b8];
    CGUILabel m_lblDescription;                     // +0xf14 (size 0x228 -> 0x113c)
    CGUIImage m_imgRightArrow;                      // +0x113c (size 0x1f0 -> 0x132c)
    CGUIImage m_imgLeftArrow;                       // +0x132c (size 0x1f0 -> 0x151c)
    CGUIButton m_btnResetDefaults;                  // +0x151c (size 0x2c4 -> 0x17e0)
    CGUIButton m_btnBack;                           // +0x17e0 (size 0x2c4 -> 0x1aa4)
    CGUIButton m_btnApply;                          // +0x1aa4 (size 0x2c4 -> 0x1d68)
    CGUIButton m_btnControlOptions;                 // +0x1d68 (size 0x2c4 -> 0x202c)
    CGUIButton m_btnAudioOptions;                   // +0x202c

    void OnControlFocusChanged(CGUIControl* pControl, int nEvent);
};

void CGUIGameplayOptionsPanel::OnControlFocusChanged(CGUIControl* pControl, int nEvent) {
    CGUIListBox* pList = (CGUIListBox*)pControl->AsListBox();
    if (!pList) {
        pList = (CGUIListBox*)pControl->m_pParent->AsListBox();
    }

    if (pList) {
        int nSelected = pList->m_nSelectedIndex;
        if (pList == &m_lstLeft) {
            m_lstRight.SetSelectedIndex(nSelected, 0);
            SetFocusControl(&m_lstRight, 0);
        } else if (pList == &m_lstRight) {
            m_lstLeft.SetSelectedIndex(nSelected, 0);
            if (nSelected < 0) {
                {
                    CExoString sEmpty("");
                    m_lblDescription.SetText(sEmpty);
                }
                m_imgLeftArrow.m_nFlags &= ~2;
                m_imgRightArrow.m_nFlags &= ~2;
            } else {
                m_lblDescription.SetTextByStrRef(g_anOptionDescStrRefs[nSelected]);
                m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc46);
                CRect rcArrow = m_imgLeftArrow.m_rcBounds;
                CRect rcItem = m_lstLeft.GetItem(nSelected)->m_rcBounds;
                rcItem.x += m_lstLeft.m_rcBounds.x;
                rcItem.y += m_lstLeft.m_rcBounds.y;
                rcArrow.y = rcItem.y;
                rcArrow.x = rcItem.x - rcArrow.w;
                m_imgLeftArrow.ShowAt(&rcArrow);
                rcArrow.x = rcItem.x + rcItem.w;
                m_imgRightArrow.ShowAt(&rcArrow);
            }
        }
    } else {
        m_lstRight.SetSelectedIndex(-1, 0);
        m_lstLeft.SetSelectedIndex(-1, 0);
        {
            CExoString sEmpty("");
            m_lblDescription.SetText(sEmpty);
        }
        m_imgLeftArrow.m_nFlags &= ~2;
        m_imgRightArrow.m_nFlags &= ~2;
        if (pControl == &m_btnControlOptions) {
            m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc6d);
        } else if (pControl == &m_btnAudioOptions) {
            m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc6e);
        } else if (pControl == &m_btnBack) {
            m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc42);
        } else if (pControl == &m_btnResetDefaults) {
            m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc24);
        } else if (pControl == &m_btnApply) {
            m_pParent->GetHelperBar()->SetPromptByStrRef(0x1fc45);
        }
    }
}

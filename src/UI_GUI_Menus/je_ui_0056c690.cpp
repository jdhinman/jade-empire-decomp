// Function: je_ui_0056c690
// Address:  0x0056c690 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:54:45.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056c690
/*
 * Notes:
 * CGuiJournalScreen::OnEntrySelected (VA 0x0056c690, 396 bytes, UI_GUI_Menus.cpp) handles selection change events on a journal/lore list screen, populating the description text panel, recomputing wrapped text height, toggling the description listbox scrollbar, and synchronizing the paired secondary list.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CGuiJournalScreen` containing:
 *   - `m_descPanel` (+0xD98, `CGuiBaseControl`, `SetRect` at vtable +0x04),
 *   - `m_descMetrics` (+0xEF4, `ComputeTextHeight` at `0x5277c0`),
 *   - `m_descLabel` (+0xF50, `SetStrRef` at `0x5292f0`),
 *   - `m_descListBox` (+0xF88, `m_rect` at +0xF8C, `m_nScrollBarWidth` at +0x11CC, `m_bScrollVisible` bit 15 at +0x149C / byte +0x149D bit 7),
 *   - `m_secondaryList` (+0x14D4, `m_nSelectedIndex` `short` at +0x19F2, `m_nSelectedSubId` `short` at +0x19F4),
 *   - `m_pEntries` (+0x1E00, 20-byte `CJournalEntry` array with `m_nDescStrRef` at +0x08) and `m_nNumEntries` (+0x1E04).
 * - `pControl` (stack +0x04, EDI) and `nEventType` (stack +0x08, `ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns unless `pControl->GetFocusedOrSelf()` (vtable +0x48) is non-null or `nEventType` is `-1` or `1`.
 * 2. Resolves the owning `CGuiListBoxBase*` and selected `CGuiEntryControl*`; validates `0 <= nIdx < m_nNumEntries` and `nIdx != m_secondaryList.m_nSelectedIndex`.
 * 3. Sets `m_descLabel` talk-table StrRef to `0x1BA20` when `pTarget->m_nTagId == 0xC05D`, else `m_pEntries[nIdx].m_nDescStrRef`.
 * 4. Clears `m_descListBox` (`0x522230`), sizes `m_descPanel` to `m_descListBox.m_rect` minus `m_nScrollBarWidth`, computes text height (`max(1, ComputeTextHeight(-1))`), updates `rc.height`, re-applies `SetRect`, adds `&m_descPanel` via `AddControl` (`0x523dd0`), toggles `m_bScrollVisible` when `nHeight > m_descListBox.m_rect.height`, copies `m_nSelectedSubId`, and calls `m_secondaryList.SelectIndex(nIdx, 0)` (`0x523a40`).
 * 
 * Modding & Codegen Notes:
 * Passing `&m_descPanel` to a `CGuiBaseControl* const&` parameter lets MSVC 7.1 reuse dead stack slot `nEventType` for the temporary pointer while storing `nIdx` in `[esp+0xC]`. Useful for UI/journal font and layout mods.
 */

#include "je_common.h"

struct CGuiRect {
    int left;
    int top;
    int width;
    int height;
};

struct CJournalEntry {
    int m_nField00;
    int m_nField04;
    int m_nDescStrRef;
    int m_nField0C;
    int m_nField10;
};

class CGuiListBoxBase;

class CGuiBaseControl {
public:
    unsigned char m_pad04[0x24];
    CGuiBaseControl* m_pParent;

    virtual void V00();
    virtual void SetRect(const CGuiRect* pRect);
    virtual void V08();
    virtual void V0C();
    virtual CGuiListBoxBase* GetListBox();
    virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44();
    virtual CGuiBaseControl* GetFocusedOrSelf();
};

class CGuiEntryControl : public CGuiBaseControl {
public:
    unsigned char m_pad2C[0x26C];
    int m_nTagId;
};

class CGuiListBoxBase {
public:
    unsigned char m_pad00[0x04];
    CGuiRect m_rect;
    unsigned char m_pad14[0x230];
    int m_nScrollBarWidth;
    unsigned char m_pad248[0x2CC];
    uint32_t m_nFlags0 : 15;
    uint32_t m_bScrollVisible : 1;
    unsigned char m_pad518[0x06];
    short m_nSelectedIndex;
    short m_nSelectedSubId;

    CGuiBaseControl* GetSelectedControl();
    void ClearControls();
    void AddControl(CGuiBaseControl* const& pCtrl, int a2, int a3, int a4, int a5, int a6);
    void SelectIndex(int nIndex, int bNotify);

    void SetScrollVisible(int bVisible) {
        m_bScrollVisible = bVisible ? 1 : 0;
    }
};

class CGuiTextLabel {
public:
    void SetStrRef(int nStrRef);
};

class CGuiTextMetrics {
public:
    int ComputeTextHeight(int nMaxWidth);
};

class CGuiJournalScreen {
public:
    unsigned char m_pad00[0xD98];
    CGuiBaseControl m_descPanel;
    unsigned char m_padDC4[0x130];
    CGuiTextMetrics m_descMetrics;
    unsigned char m_padEF5[0x5B];
    CGuiTextLabel m_descLabel;
    unsigned char m_padF51[0x37];
    CGuiListBoxBase m_descListBox;
    unsigned char m_pad14AC[0x28];
    CGuiListBoxBase m_secondaryList;
    unsigned char m_pad19F8[0x408];
    CJournalEntry* m_pEntries;
    int m_nNumEntries;

    void OnEntrySelected(CGuiBaseControl* pControl, int nEventType);
};

void CGuiJournalScreen::OnEntrySelected(CGuiBaseControl* pControl, int nEventType) {
    if (!pControl->GetFocusedOrSelf() && nEventType != -1 && nEventType != 1) {
        return;
    }

    CGuiListBoxBase* pList = pControl->GetListBox();
    CGuiEntryControl* pTarget;
    if (pList) {
        pTarget = (CGuiEntryControl*)pList->GetSelectedControl()->GetFocusedOrSelf();
    } else {
        pTarget = (CGuiEntryControl*)pControl->GetFocusedOrSelf();
        pList = pTarget->m_pParent->GetListBox();
    }

    int nIdx = pList->m_nSelectedIndex;
    if (nIdx < 0 || nIdx >= m_nNumEntries || nIdx == m_secondaryList.m_nSelectedIndex) {
        return;
    }

    if (pTarget->m_nTagId != 0xC05D) {
        m_descLabel.SetStrRef(m_pEntries[nIdx].m_nDescStrRef);
    } else {
        m_descLabel.SetStrRef(0x1BA20);
    }

    m_descListBox.ClearControls();
    CGuiRect rc = m_descListBox.m_rect;
    rc.width -= m_descListBox.m_nScrollBarWidth;
    m_descPanel.SetRect(&rc);

    int nHeight = m_descMetrics.ComputeTextHeight(-1);
    if (nHeight == 0) {
        nHeight = 1;
    }
    rc.height = nHeight;
    m_descPanel.SetRect(&rc);

    m_descListBox.AddControl(&m_descPanel, 1, 0, 0, 0, 1);

    if (nHeight > m_descListBox.m_rect.height) {
        m_descListBox.SetScrollVisible(1);
    } else {
        m_descListBox.SetScrollVisible(0);
    }

    m_secondaryList.m_nSelectedSubId = pList->m_nSelectedSubId;
    m_secondaryList.SelectIndex(nIdx, 0);
}

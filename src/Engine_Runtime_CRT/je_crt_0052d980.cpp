// Function: je_crt_0052d980
// Address:  0x0052d980 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:32:32.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d980
/*
 * Notes:
 * Cycles keyboard/gamepad UI focus across the category tabs and primary/secondary list widgets on a journal/lore menu screen (`CGuiJournalScreen::CycleFocus`, `0x0052d980`).
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CGuiJournalScreen*`): Screen controller with `SelectWidget(CGuiFocusWidget*, int)` at `vtable[+0x08]`, status flags `m_nScreenFlags` (`+0x49`, bit `0x04` tracks list-focus highlight), four embedded `CGuiFocusWidget` category tabs at `+0xD4`, `+0x398`, `+0x65C`, `+0x920` (stride `0x2C4`), primary list at `+0xEAC`, secondary list at `+0x13F8`, `int m_nPrimaryCount` (`+0x139C`), `short m_nPrimaryItems` (`+0x13CA`), and `short m_nSecondaryItems` (`+0x1916`).
 * - `CGuiFocusWidget` (size `0x2C4`): Virtual `SetFocused(int)` at `vtable[+0x34]`; focus state bit `0x01` at `+0x38`.
 * - `nUnused`, `nAction` (`ret 0x8`): Early-outs when `nAction == 2 || nAction == 3`.
 * 
 * Algorithm & Side Effects:
 * 1. Identifies the currently focused sub-widget index (`0` = primary list, `1` = secondary list, `2..5` = category tabs `0..3`), then calls `SetFocused(0)` on all six widgets.
 * 2. For primary/secondary lists (`0`/`1`), clears bit `0x04` of `m_nScreenFlags`, re-focuses the list and sets bit `0x04` if its item count is positive, or calls `ClearFocusedSelection()` if empty.
 * 3. For category tabs `0..1` (`2`/`3`), selects and focuses the primary list when `m_nPrimaryCount != 0` or falls back to the secondary list; for tabs `2..3` (`4`/`5`), selects and focuses the secondary list.
 */

#include "je_common.h"

class CGuiFocusWidget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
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
    virtual void SetFocused(int bFocused);

    unsigned char m_pad04[0x34];
    unsigned char m_nFlags;
    unsigned char m_pad39[0x28b];
};

class CGuiJournalScreen {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void SelectWidget(CGuiFocusWidget* pWidget, int bSelect) = 0;

    unsigned char m_pad04[0x45];
    unsigned char m_nScreenFlags;
    unsigned char m_pad4a[0x8a];
    CGuiFocusWidget m_aCategoryTabs[4];
    unsigned char m_padbe4[0x2c8];
    CGuiFocusWidget m_oPrimaryList;
    unsigned char m_pad1170[0x22c];
    int m_nPrimaryCount;
    unsigned char m_pad13a0[0x2a];
    short m_nPrimaryItems;
    unsigned char m_pad13cc[0x2c];
    CGuiFocusWidget m_oSecondaryList;
    unsigned char m_pad16bc[0x25a];
    short m_nSecondaryItems;

    void ClearFocusedSelection();
    void CycleFocus(int nUnused, int nAction);
};

void CGuiJournalScreen::CycleFocus(int nUnused, int nAction) {
    if (nAction == 2 || nAction == 3) {
        return;
    }

    int nCurrent = 0;
    if (m_oPrimaryList.m_nFlags & 1) {
        nCurrent = 0;
    } else if (m_oSecondaryList.m_nFlags & 1) {
        nCurrent = 1;
    } else if (m_aCategoryTabs[0].m_nFlags & 1) {
        nCurrent = 2;
    } else if (m_aCategoryTabs[1].m_nFlags & 1) {
        nCurrent = 3;
    } else if (m_aCategoryTabs[2].m_nFlags & 1) {
        nCurrent = 4;
    } else if (m_aCategoryTabs[3].m_nFlags & 1) {
        nCurrent = 5;
    }

    m_oPrimaryList.SetFocused(0);
    m_oSecondaryList.SetFocused(0);
    m_aCategoryTabs[0].SetFocused(0);
    m_aCategoryTabs[1].SetFocused(0);
    m_aCategoryTabs[2].SetFocused(0);
    m_aCategoryTabs[3].SetFocused(0);

    if (nCurrent == 1) {
        m_nScreenFlags &= ~4;
        if (m_nSecondaryItems > 0) {
            m_oSecondaryList.SetFocused(1);
            m_nScreenFlags |= 4;
            return;
        }
        ClearFocusedSelection();
        return;
    }
    if (nCurrent == 0) {
        m_nScreenFlags &= ~4;
        if (m_nPrimaryItems > 0) {
            m_oPrimaryList.SetFocused(1);
            m_nScreenFlags |= 4;
            return;
        }
        ClearFocusedSelection();
        return;
    }
    if (nCurrent == 2 || nCurrent == 3) {
        if (m_nPrimaryCount == 0) {
            SelectWidget(&m_oSecondaryList, 1);
            m_oSecondaryList.SetFocused(1);
            return;
        }
        SelectWidget(&m_oPrimaryList, 1);
        m_oPrimaryList.SetFocused(1);
        return;
    }
    if (nCurrent == 4 || nCurrent == 5) {
        SelectWidget(&m_oSecondaryList, 1);
        m_oSecondaryList.SetFocused(1);
    }
}

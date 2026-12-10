// Function: je_game_005918f0
// Address:  0x005918f0 (312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:27:00.852Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005918f0
/*
 * Notes:
 * CGuiJournalPanel::UpdateDescription refreshes the scrollable description pane for the currently focused journal or lore entry, looking up the entry's description StrRef in the backing 2DA table, measuring wrapped text height, inserting the resized label into the description list, and toggling the scrollbar visibility flag.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiJournalPanel*`, `ecx`):
 *   - `+0x2c`: `CGuiWidget* m_pFocusControl` (virtual `AsEntry()` at `vtable+0x48` returns `CGuiEntryData*` holding `int32_t m_nTableRow` at `+0x4c`).
 *   - `+0xd00`: `CGuiEntryListBox m_EntryList` (`GetSelectedItem()` at `0x521c00`).
 *   - `+0x143c`: `CGuiWidget m_DescLabel` (`SetExtent(CGuiRect*)` at `vtable+0x04`).
 *   - `+0x1598`: `CGuiTextBox m_DescTextBox` (`ComputeTextHeight(-1)` at `0x5277c0`).
 *   - `+0x15f4`: `CGuiTextField m_DescTextField` (`SetStrRef(int32_t)` at `0x5292f0`).
 *   - `+0x162c`: `CGuiDescListBox m_DescList` (`m_Rect` at `+0x04`, `m_nScrollbarWidth` at `+0x244` / `this+0x1870`, `m_nScrollFlags` at `+0x515`, `ClearItems()` at `0x522230`, `InsertItems(...)` at `0x523dd0`).
 *   - `+0x2ad0`: `C2DATable* m_p2daTable` (`GetIntEntry(nRow, 0x13, &nVal)` at `0x658500`).
 * 
 * Algorithm and codegen notes:
 * - Resolves `pEntry` from `m_pFocusControl->AsEntry()` or (when focus is `&m_EntryList`) `m_EntryList.GetSelectedItem()->AsEntry()`, returning early if none.
 * - Clears `m_DescList`, resizes `m_DescLabel` to `m_DescList.m_Rect` minus `m_nScrollbarWidth`, fetches column `0x13` via `C2DATable::GetIntValue` (whose inline `int32_t nVal = -1;` schedules `mov DWORD PTR [esp+0x1c], -1` right after `push edx`), sets the StrRef, clamps measured text height to `>= 1`, inserts `&m_DescLabel`, and updates bit `0x80` of `m_DescList.m_nScrollFlags` via `SetScrollVisible(nHeight > m_DescList.m_Rect.h)`.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

class CGuiEntryData {
public:
    uint8_t m_pad00[0x4c];
    int32_t m_nTableRow;
};

class CGuiWidget {
public:
    virtual void V00() {}
    virtual void SetExtent(CGuiRect* pRect) {}
    virtual void V02() {} virtual void V03() {} virtual void V04() {} virtual void V05() {}
    virtual void V06() {} virtual void V07() {} virtual void V08() {} virtual void V09() {}
    virtual void V0A() {} virtual void V0B() {} virtual void V0C() {} virtual void V0D() {}
    virtual void V0E() {} virtual void V0F() {} virtual void V10() {} virtual void V11() {}
    virtual CGuiEntryData* AsEntry() { return 0; }
};

class CGuiEntryListBox : public CGuiWidget {
public:
    CGuiWidget* GetSelectedItem();
};

class CGuiTextBox {
public:
    int32_t ComputeTextHeight(int32_t nLimit);
};

class CGuiTextField {
public:
    void SetStrRef(int32_t nStrRef);
};

class CGuiDescListBox {
public:
    uint32_t m_nField00;
    CGuiRect m_Rect;
    uint8_t m_pad14[0x230];
    int32_t m_nScrollbarWidth;
    uint8_t m_pad248[0x2cd];
    uint8_t m_nScrollFlags;

    void ClearItems();
    void InsertItems(CGuiWidget** ppItems, int32_t nCount, int32_t a, int32_t b, int32_t c, int32_t d);
    void SetScrollVisible(int32_t bShow) {
        if (bShow) {
            m_nScrollFlags |= 0x80;
        } else {
            m_nScrollFlags &= ~0x80;
        }
    }
};

class C2DATable {
public:
    void GetIntEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
    int32_t GetIntValue(int32_t nRow, int32_t nCol) {
        int32_t nVal = -1;
        GetIntEntry(nRow, nCol, &nVal);
        return nVal;
    }
};

class CGuiJournalPanel {
public:
    uint8_t m_pad00[0x2c];
    CGuiWidget* m_pFocusControl;
    uint8_t m_pad30[0xcd0];
    CGuiEntryListBox m_EntryList;
    uint8_t m_padD04[0x738];
    CGuiWidget m_DescLabel;
    uint8_t m_pad1440[0x158];
    CGuiTextBox m_DescTextBox;
    uint8_t m_pad1599[0x5b];
    CGuiTextField m_DescTextField;
    uint8_t m_pad15F5[0x37];
    CGuiDescListBox m_DescList;
    uint8_t m_pad1B44[0xf8c];
    C2DATable* m_p2daTable;

    void UpdateDescription();
};

void CGuiJournalPanel::UpdateDescription() {
    CGuiWidget* pFocus = m_pFocusControl;
    if (!pFocus) {
        return;
    }

    CGuiEntryData* pEntry;
    if (pFocus->AsEntry()) {
        pEntry = pFocus->AsEntry();
    } else if (pFocus == &m_EntryList && m_EntryList.GetSelectedItem()) {
        pEntry = m_EntryList.GetSelectedItem()->AsEntry();
    } else {
        return;
    }

    if (!pEntry) {
        return;
    }

    m_DescList.ClearItems();
    CGuiRect rect = m_DescList.m_Rect;
    rect.w -= m_DescList.m_nScrollbarWidth;
    m_DescLabel.SetExtent(&rect);

    int32_t nStrRef = m_p2daTable->GetIntValue(pEntry->m_nTableRow, 0x13);
    m_DescTextField.SetStrRef(nStrRef);

    int32_t nHeight = m_DescTextBox.ComputeTextHeight(-1);
    if (!nHeight) {
        nHeight = 1;
    }
    rect.h = nHeight;
    m_DescLabel.SetExtent(&rect);

    CGuiWidget* pItem = &m_DescLabel;
    m_DescList.InsertItems(&pItem, 1, 0, 0, 0, 1);

    if (nHeight > m_DescList.m_Rect.h) {
        m_DescList.SetScrollVisible(1);
    } else {
        m_DescList.SetScrollVisible(0);
    }
}

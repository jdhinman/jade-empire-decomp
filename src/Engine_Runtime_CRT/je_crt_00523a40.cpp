// Function: je_crt_00523a40
// Address:  0x00523a40 (330 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:45:48.743Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523a40
/*
 * Notes:
 * CGuiListBox::SelectItem (0x00523a40, 330 bytes) updates the active selection index in a GUI list box control, transitioning item visual states, synchronizing the attached scrollbar, and optionally dispatching a selection notification to the parent event bus.
 * 
 * Parameters:
 * - this (CGuiListBox*, ecx): List box widget holding m_pParent (+0x28 -> m_pEventBus +0x28), m_scrollBar (+0x238), m_aItems (+0x4F0, CExoArrayList<CGuiListItem*>), m_nListFlags (+0x514), and m_nSelectedIndex (+0x51E, int16_t, -1 when unselected).
 * - nIndex (int32_t): Target zero-based item index to select (or out-of-range/negative to clear selection).
 * - bNotify (int32_t): Nonzero to emit a selection event with the item's m_nTag (+0x49) via NotifySelection [0x0051bf00].
 * 
 * Algorithm & Side Effects:
 * 1. If m_nSelectedIndex == (int16_t)nIndex, returns immediately when nIndex < 0 or when the item has flag 0x20 clear and flag 0x01 set in m_nItemFlags (+0x38).
 * 2. If m_nSelectedIndex != -1, deselects the previously selected item by calling virtual SetItemState(0x1E, 1) (vtable +0x18).
 * 3. If 0 <= nIndex < m_aItems.m_nCount: stores m_nSelectedIndex = (int16_t)nIndex; when neither bit 0x80 nor bit 0x100 is set in m_nListFlags, calls m_scrollBar.SetPosition(m_nSelectedIndex + 1) [0x0051fe20]; activates the new item via SetItemState(0x1D, 1); and if bNotify != 0 notifies m_pParent->m_pEventBus->NotifySelection(m_aItems[m_nSelectedIndex]->GetTag()). Otherwise sets m_nSelectedIndex = -1.
 * 4. Calls UpdateSelectionDisplay() [0x00522610] to refresh layout/rendering.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 /Ob2 inlines CExoArrayList::operator[] (with exobase.h:0x72B bounds assert) at sites 1 and 3 while emitting out-of-line calls to 0x0040a8e0 at sites 2, 4, and 5. Inline GetFlags() and GetTag() getters on CGuiListItem align scratch register allocation across all 98 instructions, and UpdateSelectionDisplay() is tail-duplicated into the bNotify branch.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CAssertLog {
public:
    void AssertFailed(int32_t nLine, const char* szFile, int32_t nCode);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CAssertLog* m_pAssertLog;
};

extern CExoBase* g_pExoBase;

class CGuiEventBus {
public:
    void NotifySelection(uint8_t nTag);
};

struct CGuiParent {
    uint8_t m_pad00[0x28];
    CGuiEventBus* m_pEventBus;
};

class CGuiScrollBar {
public:
    uint8_t m_pad00[0x10];

    void SetPosition(int32_t nPos);
};

class CGuiListItem {
public:
    uint8_t m_pad04[0x34];
    uint32_t m_nItemFlags;
    uint8_t m_pad3C[0x0D];
    uint8_t m_nTag;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void SetItemState(int32_t nState, int32_t bFlag);
    uint32_t GetFlags() const { return m_nItemFlags; }
    uint8_t GetTag() const { return m_nTag; }
};

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIdx) {
        if (nIdx < 0 || nIdx >= m_nCount) {
            g_pExoBase->m_pAssertLog->AssertFailed(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIdx];
    }
};

class CGuiListBox {
public:
    uint8_t m_pad000[0x28];
    CGuiParent* m_pParent;
    uint8_t m_pad02C[0x20C];
    CGuiScrollBar m_scrollBar;
    uint8_t m_pad248[0x2A8];
    CExoArrayList<CGuiListItem*> m_aItems;
    uint8_t m_pad4FC[0x18];
    uint32_t m_nListFlags;
    uint8_t m_pad518[0x06];
    int16_t m_nSelectedIndex;

    void UpdateSelectionDisplay();
    void SelectItem(int32_t nIndex, int32_t bNotify);
};

void CGuiListBox::SelectItem(int32_t nIndex, int32_t bNotify) {
    if (m_nSelectedIndex == (int16_t)nIndex) {
        if (nIndex < 0) {
            return;
        }
        if (!(m_aItems[nIndex]->GetFlags() & 0x20) && (m_aItems[nIndex]->GetFlags() & 0x01)) {
            return;
        }
    }

    if (m_nSelectedIndex != -1) {
        m_aItems[m_nSelectedIndex]->SetItemState(0x1E, 1);
    }

    if (nIndex >= 0 && nIndex < m_aItems.m_nCount) {
        m_nSelectedIndex = (int16_t)nIndex;
        if (!(m_nListFlags & 0x80) && !(m_nListFlags & 0x100)) {
            m_scrollBar.SetPosition(m_nSelectedIndex + 1);
        }
        m_aItems[m_nSelectedIndex]->SetItemState(0x1D, 1);
        if (bNotify) {
            m_pParent->m_pEventBus->NotifySelection(m_aItems[m_nSelectedIndex]->GetTag());
        }
    } else {
        m_nSelectedIndex = -1;
    }

    UpdateSelectionDisplay();
}

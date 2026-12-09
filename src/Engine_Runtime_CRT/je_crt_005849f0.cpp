// Function: je_crt_005849f0
// Address:  0x005849f0 (553 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:17:42.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005849f0
/*
 * Notes:
 * CGuiPanel::RefreshEntryList() rebuilds the scrolling list widget embedded at offset +0x1138 (CGuiListBox) from the entry collection pointer at +0x3FFC (CEntryCollection*), preserving the previously selected row index where possible.
 * 
 * On entry, it constructs two EH-guarded stack CGuiString locals and a CWidgetArray (CExoArrayList<CGuiWidget*>) at EH states 0, 1, and 2, invokes ClearSelection() (0x5836f0), caches the prior int16_t selection index from m_listBox.m_nSelectedIndex (+0x1656), clears the list box via Clear() (0x522230), and caches the prototype style pointer m_listBox.m_pProto (+0x165C).
 * 
 * It then iterates over m_pCollection via GetFirst() (0x4e1ba0) and GetNext() (0x4e1be0), filtering each index with IsVisible(nIndex) (0x4e1ef0). For each visible entry, it creates a row widget via CreateListEntry() (0x584440), registers click handler OnListItemClick (0x583c30) for event 0x1D via SetCallback() (0x521f30), stores the entry's uint16_t ID into widget+0x4C, copies the widget's CGuiRect (+0x04), clamps its height against pProto->m_nMinHeight (+0x10), applies the updated rect via virtual SetRect (vtable +0x04), and appends the widget to the local CWidgetArray (doubling capacity from 16 via Allocate at 0x514680 with debug assert at exobase.h line 0x77C).
 * 
 * Finally, it populates the list box with Populate(&aItems, 1, 0, 1, 1) (0x523c40) and restores selection via SetSelected() (0x523a40): selecting 0 if nPrevSelected is 0 or -1, clamping to aItems.m_nNum - 1 if nPrevSelected >= aItems.m_nNum and aItems.m_nNum > 0, or keeping nPrevSelected otherwise.
 * 
 * Codegen note: Compiled with /G7 and /EHsc (sub esp, 0x40), unwinding CWidgetArray (conditional delete[] on m_pData) and the two CGuiStrings in reverse declaration order.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CGuiString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    CGuiString();
    ~CGuiString();
};

struct CGuiRect {
    int x, y, w, h;
};

struct CGuiPanel;

struct CGuiWidget {
    virtual void Unused00();
    virtual void SetRect(const CGuiRect* pRect); // +0x04

    CGuiRect m_rect;      // +0x04
    uint8_t m_pad14[0x38];
    uint32_t m_nEntryId;  // +0x4C

    void SetCallback(int nEventId, CGuiPanel* pTarget, void (__cdecl *pfnCallback)());
};

struct CWidgetArray {
    int m_nNum;
    int m_nAllocated;
    CGuiWidget** m_pData;

    __forceinline CWidgetArray() : m_nNum(0), m_nAllocated(0), m_pData(0) {}
    __forceinline ~CWidgetArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void Allocate(int nNewCapacity);

    __forceinline void Add(CGuiWidget* pItem) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pDebug->Assert(0x77C, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pData[m_nNum++] = pItem;
    }
};

struct CListProto {
    uint8_t m_pad00[0x10];
    int m_nMinHeight; // +0x10
};

struct CGuiListBox {
    uint8_t m_pad00[0x51E];
    int16_t m_nSelectedIndex; // +0x51E (panel +0x1656)
    uint32_t m_pad520;        // +0x520
    CListProto* m_pProto;     // +0x524 (panel +0x165C)

    void Clear();
    void Populate(CWidgetArray* pItems, int bArg1, int bArg2, int bArg3, int bArg4);
    void SetSelected(int nIndex, int bArg1);
};

struct CStoreEntry {
    uint16_t m_nId; // +0x00
};

struct CEntryCollection {
    CStoreEntry* GetFirst();
    CStoreEntry* GetNext();
    int IsVisible(int nIndex);
};

void __cdecl OnListItemClick();

struct CGuiPanel {
    uint8_t m_pad00[0x1138];
    CGuiListBox m_listBox; // +0x1138
    uint8_t m_pad1660[0x299C];
    CEntryCollection* m_pCollection; // +0x3FFC

    void ClearSelection();
    CGuiWidget* CreateListEntry(CStoreEntry* pEntry);
    void RefreshEntryList();
};

void CGuiPanel::RefreshEntryList() {
    CGuiString sUnused1;
    CGuiString sUnused2;
    CWidgetArray aItems;

    ClearSelection();

    int nPrevSelected = m_listBox.m_nSelectedIndex;
    m_listBox.Clear();
    CListProto* pProto = m_listBox.m_pProto;

    int nIndex = 0;
    CStoreEntry* pEntry = m_pCollection->GetFirst();
    if (!m_pCollection->IsVisible(0)) {
        pEntry = m_pCollection->GetNext();
        nIndex = 1;
    }

    while (pEntry != 0) {
        if (!m_pCollection->IsVisible(nIndex)) {
            pEntry = m_pCollection->GetNext();
        } else {
            CGuiWidget* pWidget = CreateListEntry(pEntry);
            pWidget->SetCallback(0x1D, this, OnListItemClick);
            pWidget->m_nEntryId = pEntry->m_nId;

            CGuiRect rect = pWidget->m_rect;
            if (rect.h < pProto->m_nMinHeight) {
                rect.h = pProto->m_nMinHeight;
            }
            pWidget->SetRect(&rect);

            aItems.Add(pWidget);
            pEntry = m_pCollection->GetNext();
        }
        ++nIndex;
    }

    m_listBox.Populate(&aItems, 1, 0, 1, 1);

    if (nPrevSelected == 0) {
        m_listBox.SetSelected(0, 0);
    } else if (nPrevSelected >= aItems.m_nNum && aItems.m_nNum > 0) {
        m_listBox.SetSelected(aItems.m_nNum - 1, 0);
    } else if (nPrevSelected == -1) {
        m_listBox.SetSelected(0, 0);
    } else {
        m_listBox.SetSelected(nPrevSelected, 0);
    }
}

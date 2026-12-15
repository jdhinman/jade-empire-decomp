// Function: je_crt_00589f90
// Address:  0x00589f90 (421 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:26:08.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589f90
/*
 * Notes:
 * CGuiSlotListPanel::RefreshVisibleSlots synchronizes up to four visible icon and label slot widgets with the currently scrolled-into-view items of an embedded GUI list box.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CGuiSlotListPanel` containing an embedded `CGuiListBox` at `+0x2C4` (`m_nNumItems` at `+0x7B4`), four `0x1F0`-byte `CGuiIconWidget` entries starting at `+0x900`, four `0x1F0`-byte `CGuiLabelWidget` entries starting at `+0x1188` (`m_textField` at `+0x0`), and `CExoArrayList<CListEntry*> m_entries` at `+0x1A58`.
 * - `CGuiSlotControl`: `CGuiExtent` at `+0x04` and `m_nEntryIndex` at `+0x4C`.
 * - `CListEntry`: `CExoResRef m_iconResRef` (16 bytes) at `+0x0C` and `int m_nStackCount` at `+0x1C`.
 * 
 * Algorithm & Side Effects:
 * Iterates `i` from `0` to `m_listBox.m_nNumItems - 1`, stopping once 4 visible slots are filled. For each non-NULL list item with a non-NULL slot control whose `extent.m_nTop + extent.m_nHeight > 0`, it copies `m_entries[nEntryIdx]->m_iconResRef` into a local `CExoResRef` and applies it to `m_slotIcons[nSlot].SetTexture(resRef, 0)`. It then constructs a local `CExoDisplayString`, formats `m_entries[i]->m_nStackCount - 1` when non-negative, assigns it to `m_slotLabels[nSlot].m_textField.SetText`, and advances `nSlot`.
 * 
 * Compiler Codegen:
 * Because both `m_slotIcons` and `m_slotLabels` have stride `0x1F0`, MSVC strength-reduces `&m_slotIcons[nSlot]` to `ebx - 0x888`. Under `/Ob2`, the first two `CExoArrayList::operator[]` calls inline while the third emits an out-of-line call. Named locals `resRef` and `sTemp` match the `lea edx, [esp+...]` address loads and SEH unwind states `0 -> 1 -> 0 -> -1`.
 */

#include <stddef.h>

struct CExoDebug {
    void Assert(int line, const char* file, int condition);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CExoResRef {
    uint32_t m_data[4];
    CExoResRef(const CExoResRef& other);
};

class CExoDisplayString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nId;

    CExoDisplayString();
    CExoDisplayString(int nValue);
    ~CExoDisplayString();
    CExoDisplayString& operator=(const CExoDisplayString& other);
};

struct CListEntry {
    uint8_t m_pad00[0x0c];
    CExoResRef m_iconResRef;
    int m_nStackCount;
};

class CGuiSlotControl {
public:
    uint8_t m_pad00[0x04];
    CGuiExtent m_extent;
    uint8_t m_pad14[0x38];
    int m_nEntryIndex;
};

class CGuiListItem {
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
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual CGuiSlotControl* GetSlotControl();
};

class CGuiListBox {
public:
    uint8_t m_pad000[0x4f0];
    int m_nNumItems;

    CGuiListItem* GetItem(int nIndex);
};

class CGuiIconWidget {
public:
    uint8_t m_pad000[0x1f0];

    void SetTexture(const CExoResRef& resRef, int bFlag);
};

class CGuiTextField {
public:
    void SetText(const CExoDisplayString& sText);
};

class CGuiLabelWidget {
public:
    CGuiTextField m_textField;
    uint8_t m_pad001[0x1ef];
};

class CGuiSlotListPanel {
public:
    uint8_t m_pad0000[0x2c4];
    CGuiListBox m_listBox;
    uint8_t m_pad07b8[0x148];
    CGuiIconWidget m_slotIcons[4];
    uint8_t m_pad10c0[0xc8];
    CGuiLabelWidget m_slotLabels[4];
    uint8_t m_pad1948[0x110];
    CExoArrayList<CListEntry*> m_entries;

    void RefreshVisibleSlots();
};

void CGuiSlotListPanel::RefreshVisibleSlots() {
    int nCount = m_listBox.m_nNumItems;
    int nSlot = 0;

    for (int i = 0; i < nCount; ++i) {
        if (nSlot >= 4) {
            break;
        }

        CGuiListItem* pItem = m_listBox.GetItem(i);
        if (pItem == 0) {
            continue;
        }

        CGuiSlotControl* pControl = pItem->GetSlotControl();
        if (pControl == 0) {
            continue;
        }

        CGuiExtent extent = pControl->m_extent;
        if (extent.m_nTop + extent.m_nHeight <= 0) {
            continue;
        }

        int nEntryIdx = pControl->m_nEntryIndex;
        CExoResRef resRef(m_entries[nEntryIdx]->m_iconResRef);
        m_slotIcons[nSlot].SetTexture(resRef, 0);

        CExoDisplayString sCount;
        if (m_entries[i]->m_nStackCount >= 0) {
            CExoDisplayString sTemp(m_entries[i]->m_nStackCount - 1);
            sCount = sTemp;
        }
        m_slotLabels[nSlot].m_textField.SetText(sCount);
        ++nSlot;
    }
}

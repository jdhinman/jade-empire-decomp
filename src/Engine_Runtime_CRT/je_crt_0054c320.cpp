// Function: je_crt_0054c320
// Address:  0x0054c320 (246 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:02:19.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c320
/*
 * Notes:
 * CGuiSelectionPanel::CommitSelectedItems (UI selection panel / slot assignment subsystem) scans the panel's item array for selected entries and writes the item IDs of the first two selected items into the bound target record.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CGuiSelectionPanel instance.
 *   - +0x2DC: m_aItems (CExoPtrArray<SSelectionItem*> with m_nNumElements at +0x2DC, m_nArraySize at +0x2E0, and m_pElements at +0x2E4).
 *   - +0x1080: m_pTarget (SSelectionTarget*) receiving the primary selected ID at +0x0C and secondary selected ID at +0x10.
 * - SSelectionItem: +0x18 m_nItemId (int32_t), +0x1C m_bSelected (int32_t).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pTarget is null.
 * 2. Initializes nSlot = 1 and caches nCount = m_aItems.m_nNumElements.
 * 3. Iterates i = 0..nCount-1 using bounds-checked CExoPtrArray::operator[] (which asserts via g_pExoBase->m_pExoDebug->Assert at exobase.h line 0x72B on out-of-range access).
 * 4. Whenever m_aItems[i]->m_bSelected is non-zero, dispatches on nSlot: case 1 stores m_aItems[i]->m_nItemId into m_pTarget->m_nPrimaryId (+0x0C); case 2 stores it into m_pTarget->m_nSecondaryId (+0x10); any further selected items leave the target unchanged. Increments nSlot after each selected item.
 * 
 * Compiler Codegen Notes:
 * Inlining the bounds-checked CExoPtrArray::operator[] at all three indexing sites reproduces all three inline assert paths referencing "../commoninclude\\exobase.h" line 0x72B, and the two-case switch on nSlot produces the exact sub eax, 1 / je / sub eax, 1 / jne cascade.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoPtrArray {
public:
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SSelectionItem {
    uint8_t m_pad00[0x18];
    int32_t m_nItemId;
    int32_t m_bSelected;
};

struct SSelectionTarget {
    uint8_t m_pad00[0x0C];
    int32_t m_nPrimaryId;
    int32_t m_nSecondaryId;
};

class CGuiSelectionPanel {
public:
    uint8_t m_pad00[0x2DC];
    CExoPtrArray<SSelectionItem*> m_aItems;
    uint8_t m_pad2E8[0xD98];
    SSelectionTarget* m_pTarget;

    void CommitSelectedItems();
};

void CGuiSelectionPanel::CommitSelectedItems() {
    if (!m_pTarget) {
        return;
    }

    int32_t nSlot = 1;
    int32_t nCount = m_aItems.m_nNumElements;
    for (int32_t i = 0; i < nCount; ++i) {
        if (m_aItems[i]->m_bSelected) {
            switch (nSlot) {
            case 1:
                m_pTarget->m_nPrimaryId = m_aItems[i]->m_nItemId;
                break;
            case 2:
                m_pTarget->m_nSecondaryId = m_aItems[i]->m_nItemId;
                break;
            }
            ++nSlot;
        }
    }
}

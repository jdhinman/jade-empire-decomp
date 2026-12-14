// Function: je_ui_00523b90
// Address:  0x00523b90 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:24:29.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00523b90
/*
 * Notes:
 * CGuiListBox::SetSelectedItem (UI_GUI_Menus.cpp) selects a child item control inside a BioWare Aurora/Odyssey GUI list box / panel container by pointer rather than by integer index. It performs a linear lookup in the container's embedded CExoArrayList of child CGuiControl pointers and forwards the resulting index (or -1 if absent) to CGuiListBox::SetSelectedIndex via a tail call.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CGuiListBox / GUI container instance.
 * - `pItem` (stack +0x4, CGuiControl*): target control pointer to select (or NULL to clear selection via the -1 fallback).
 * - `m_aItems` (+0x4f0, CExoArrayList<CGuiControl*>): standard Aurora dynamic array containing `m_nNum` (+0x4f0, int32_t), `m_nArraySize` (+0x4f4, int32_t), and `m_pElements` (+0x4f8, CGuiControl**).
 * 
 * Algorithm & Edge Cases:
 * - Reads `m_aItems.m_nNum`; if `<= 0`, skips the search loop and yields `-1`.
 * - Iterates `i` from `0` to `m_nNum - 1`, advancing a pointer through `m_aItems.m_pElements` and comparing each entry against `pItem`.
 * - On first match, exits the loop with `i`; if no element matches, sets the index to `-1` (`0xffffffff`).
 * - Tail-calls `SetSelectedIndex(nIndex)`, which validates the index against `m_nSelectedIndex` (+0x51e) and control flags (+0x38).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy /G7) inlines `CExoArrayList::IndexOf`, strength-reduces `m_pElements[i]` into a strided pointer (`add edx, 0x4`) alongside `add eax, 0x1`, restores `edi`/`esi`, overwrites the incoming stack slot `[esp+0x4]` with the resolved index, and emits a direct tail `jmp` to `SetSelectedIndex`.
 */

#include "je_common.h"

class CGuiControl;

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElements;

    int32_t IndexOf(T item) const {
        for (int32_t i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == item) {
                return i;
            }
        }
        return -1;
    }
};

class CGuiListBox {
public:
    unsigned char m_pad000[0x4f0];
    CExoArrayList<CGuiControl*> m_aItems;

    void SetSelectedIndex(int32_t nIndex);
    void SetSelectedItem(CGuiControl* pItem);
};

void CGuiListBox::SetSelectedItem(CGuiControl* pItem) {
    int32_t nIndex = m_aItems.IndexOf(pItem);
    SetSelectedIndex(nIndex);
}

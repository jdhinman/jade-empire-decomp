// Function: je_crt_00578100
// Address:  0x00578100 (469 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:12:16.022Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578100
/*
 * Notes:
 * Subsystem & Purpose: CGuiOptionsControllerPanel::ApplyPresetLayoutA (VA 0x00578100, 469 bytes, 89 instructions, Engine_Runtime_CRT.cpp / Aurora GUI controller options panel `opt_controller`). Applies controller preset layout A (dispatched from tab handler 0x00578530 for control ID 0xB0) by resetting slot assignments via ResetSlots (0x00577e10), binding 8 controller button slots (indices 0, 1, 2, 3, 6, 7, 5, 4) to action items for either alternate control mode (m_nControlMode == 1, category 1 items: 0, 2, 1, 5, 7, 6, 3, 4) or standard control mode (category 0 items: 0, 2, 9, 7, 5, 6, 1, 3), and tail-calling RefreshLayout (0x00577b60) to synchronize the UI.
 * 
 * ABI & Registers: Standard MSVC __thiscall member function with `this` (CGuiOptionsControllerPanel*) passed in ECX, saved in ESI across all 17 calls, 0 stack arguments, and plain sibling tail-call exits (`mov ecx, esi; pop esi; jmp`).
 * 
 * Struct Layout & Callee Relationships:
 * - +0x101C: CQuickSlotEntry m_aSlots[11] (stride 0x2C4 = 708 bytes; m_nAssignedItem int at +0x00, embedded CGuiLabelWidget m_oLabel at +0x240 whose SetStringRef(int) is 0x005292f0; slot 0 label at +0x125C).
 * - +0x3F30: CInventoryEntry m_aCategoryZero[10] (stride 12 bytes, m_nStrRef at +0x00, initialized by 0x00577e10).
 * - +0x3FA8: CInventoryEntry m_aCategoryOne[8] (stride 12 bytes, m_nStrRef at +0x00).
 * - +0x4F88: int m_nControlMode (1 selects category-1 layout; any other value selects category-0 layout).
 * - Callees: ResetSlots (0x00577e10), inlined sibling BindSlotToCategoryItem (0x00578010), CGuiLabelWidget::SetStringRef (0x005292f0), and tail-called RefreshLayout (0x00577b60). Caller: CGuiOptionsControllerPanel tab click handler (0x00578530).
 * 
 * Edge Cases & Invariants: Only 8 of the 11 quick-slots (0..7) are populated by preset A; slots 8..10 retain the reset state (-1 / strref 0xC1) from ResetSlots. Any m_nControlMode != 1 falls through to category 0.
 * 
 * MSVC .NET 2003 Codegen Rationale (/O2 /Ob2 /Oi /Oy /GS /EHsc): Defining the real same-TU sibling helper BindSlotToCategoryItem(int nCategory, int nSlotIndex, int nItemIndex) (0x00578010) using `switch (nCategory)` allows /Ob2 to auto-inline all 16 calls with constant folding of the slot/category/item bounds checks, naturally hoisting both `lea ecx, [esi+0x125c]` and `mov DWORD PTR [esi+0x101c], 0x0` above `jne`, preserving uniform `eax` allocation across all 16 strref loads (including L41 and L49), scheduling `lea ecx, [esi+0x1d6c]` before `push eax` on both branch-final slot-4 calls (L42 and L83), and tail-duplicating the RefreshLayout() sibling jump in both branches for a 100% (89/89) match.
 */

class CGuiLabelWidget {
public:
    void SetStringRef(int nStrRef);
};

struct CQuickSlotEntry {
    int m_nAssignedItem;
    unsigned char m_pad04[0x23C];
    CGuiLabelWidget m_oLabel;
    unsigned char m_pad241[0x83];
};

struct CInventoryEntry {
    int m_nStrRef;
    int m_nParam1;
    int m_nParam2;
};

class CGuiOptionsControllerPanel {
public:
    unsigned char m_pad00[0x101C];
    CQuickSlotEntry m_aSlots[11];
    unsigned char m_pad2E88[0x10A8];
    CInventoryEntry m_aCategoryZero[10];
    CInventoryEntry m_aCategoryOne[8];
    unsigned char m_pad4008[0x4F88 - 0x4008];
    int m_nControlMode;

    void ResetSlots();
    void RefreshLayout();
    void BindSlotToCategoryItem(int nCategory, int nSlotIndex, int nItemIndex);
    void ApplyPresetLayoutA();
};

void CGuiOptionsControllerPanel::BindSlotToCategoryItem(int nCategory, int nSlotIndex, int nItemIndex) {
    if (nSlotIndex < 0 || nSlotIndex > 10) {
        return;
    }
    int nAssigned = -1;
    int nStrRef = 0xC1;
    if (nItemIndex >= 0) {
        switch (nCategory) {
        case 1:
            if (nItemIndex < 8) {
                nAssigned = nItemIndex;
                nStrRef = m_aCategoryOne[nItemIndex].m_nStrRef;
            }
            break;
        case 0:
            if (nItemIndex < 10) {
                nAssigned = nItemIndex;
                nStrRef = m_aCategoryZero[nItemIndex].m_nStrRef;
            }
            break;
        }
    }
    m_aSlots[nSlotIndex].m_nAssignedItem = nAssigned;
    m_aSlots[nSlotIndex].m_oLabel.SetStringRef(nStrRef);
}

void CGuiOptionsControllerPanel::ApplyPresetLayoutA() {
    ResetSlots();
    if (m_nControlMode == 1) {
        BindSlotToCategoryItem(1, 0, 0);
        BindSlotToCategoryItem(1, 1, 2);
        BindSlotToCategoryItem(1, 2, 1);
        BindSlotToCategoryItem(1, 3, 5);
        BindSlotToCategoryItem(1, 6, 7);
        BindSlotToCategoryItem(1, 7, 6);
        BindSlotToCategoryItem(1, 5, 3);
        BindSlotToCategoryItem(1, 4, 4);
    } else {
        BindSlotToCategoryItem(0, 0, 0);
        BindSlotToCategoryItem(0, 1, 2);
        BindSlotToCategoryItem(0, 2, 9);
        BindSlotToCategoryItem(0, 3, 7);
        BindSlotToCategoryItem(0, 6, 5);
        BindSlotToCategoryItem(0, 7, 6);
        BindSlotToCategoryItem(0, 5, 1);
        BindSlotToCategoryItem(0, 4, 3);
    }
    RefreshLayout();
}

// Function: je_crt_00578010
// Address:  0x00578010 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:13:41.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00578010
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora GUI hotbar / quick-slot configuration panel (`CGuiHotbarPanel::BindSlotToCategoryItem` in `Engine_Runtime_CRT.cpp`). Maps a hotbar slot (`0..10`) to an item index from either category `0` (up to 10 entries) or category `1` (up to 8 entries) and updates the slot's label widget string reference.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CGuiHotbarPanel*` in `ecx`; `(int nCategory, int nSlotIndex, int nItemIndex)` on stack (`ret 0xc`).
 * - `+0x101c` (`m_aSlots[11]`, stride `0x2c4` = 708 bytes): each `CQuickSlotEntry` stores `m_nAssignedItem` (`int`) at `+0x00` and an embedded `CGuiLabelWidget` at `+0x240` (`this + 0x125c + slot*0x2c4`) updated via `SetStringRef(int)` (`0x5292f0`).
 * - `+0x3f30` (`m_aCategoryZero[10]`, stride 12 bytes = `0xfcc*4`): category-0 entry table with `m_nStrRef` at `+0x00`.
 * - `+0x3fa8` (`m_aCategoryOne[8]`, stride 12 bytes = `0xfea*4`): category-1 entry table with `m_nStrRef` at `+0x00`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nSlotIndex < 0 || nSlotIndex > 10`.
 * 2. Defaults to unassigned (`nAssigned = -1`, `nStrRef = 0xC1`).
 * 3. If `nItemIndex >= 0`: for `nCategory == 1` with `nItemIndex < 8`, reads `m_aCategoryOne[nItemIndex].m_nStrRef`; for `nCategory == 0` with `nItemIndex < 10`, reads `m_aCategoryZero[nItemIndex].m_nStrRef` (setting `nAssigned = nItemIndex`).
 * 4. Writes `m_aSlots[nSlotIndex].m_nAssignedItem = nAssigned` and calls `SetStringRef(nStrRef)` on the slot's label widget.
 * 
 * Modding & Codegen Notes:
 * Default strref `0xC1` (`193`) displays the empty/unassigned quick-slot caption. MSVC 7.1 expands `nSlotIndex * 708` into shift/subtract/add arithmetic (`(((i<<4)-i)*4 - i) * 3 * 4`) and shrink-wraps `push ebx` inside the `nItemIndex >= 0` check.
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

class CGuiHotbarPanel {
public:
    unsigned char m_pad00[0x101C];
    CQuickSlotEntry m_aSlots[11];
    unsigned char m_pad2E88[0x10A8];
    CInventoryEntry m_aCategoryZero[10];
    CInventoryEntry m_aCategoryOne[8];

    void BindSlotToCategoryItem(int nCategory, int nSlotIndex, int nItemIndex);
};

void CGuiHotbarPanel::BindSlotToCategoryItem(int nCategory, int nSlotIndex, int nItemIndex) {
    if (nSlotIndex < 0 || nSlotIndex > 10) {
        return;
    }
    int nAssigned = -1;
    int nStrRef = 0xC1;
    if (nItemIndex >= 0) {
        if (nCategory == 1) {
            if (nItemIndex < 8) {
                nAssigned = nItemIndex;
                nStrRef = m_aCategoryOne[nItemIndex].m_nStrRef;
            }
        } else if (nCategory == 0) {
            if (nItemIndex < 10) {
                nAssigned = nItemIndex;
                nStrRef = m_aCategoryZero[nItemIndex].m_nStrRef;
            }
        }
    }
    m_aSlots[nSlotIndex].m_nAssignedItem = nAssigned;
    m_aSlots[nSlotIndex].m_oLabel.SetStringRef(nStrRef);
}

// Function: je_ui_004367b0
// Address:  0x004367b0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:44:28.376Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004367b0
/*
 * Notes:
 * CGuiMenuController::GetPageEntryValue (UI_GUI_Menus.cpp, VA 0x004367b0, 76 bytes) retrieves a 32-bit integer value stored at offset +0x40 of a menu entry record belonging to a specific indexed menu page slot. Invoked by the NWScript UI command handler at 0x0048ff20, this __thiscall method accepts two stack parameters: nEntryIndex (int32_t, [esp+0x4]) and nSlotIndex (uint32_t, [esp+0x8]), returning 0 if the requested page slot is out of range or unpopulated.
 * 
 * Struct layout and offsets:
 * - CGuiMenuController (+0x0C): CGuiMenuContainer* m_pContainer.
 * - CGuiMenuContainer (+0x4C): CGuiMenuPageSlot* m_pPageSlots (contiguous array of 0xBC / 188-byte slot descriptors); (+0x50): uint32_t m_nPageSlotCount.
 * - CGuiMenuPageSlot (+0x00): CGuiMenuPage* m_pPage (followed by 0xB8 bytes of per-slot state).
 * - CGuiMenuPage (+0x0C): CGuiMenuEntryTable* m_pEntryTable.
 * - CGuiMenuEntry (+0x40): int32_t m_nEntryValue (within a 0xCC / 204-byte table entry returned by CGuiMenuEntryTable::GetEntry at 0x0046a570).
 * 
 * Algorithm & edge cases:
 * The function first checks m_pContainer->HasMenuPage(nSlotIndex), performing an unsigned bounds check (nSlotIndex < m_nPageSlotCount) and verifying that m_pPageSlots[nSlotIndex].m_pPage is non-null. If either check fails, it immediately returns 0 without touching the entry table. Otherwise it calls m_pContainer->GetMenuPage(nSlotIndex), dereferences m_pEntryTable at +0x0C, invokes CGuiMenuEntryTable::GetEntry(nEntryIndex), and returns the entry's m_nEntryValue at +0x40. Note that m_pContainer, m_pEntryTable, and the returned CGuiMenuEntry* are assumed non-null whenever a page slot is active.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) computes the 188-byte slot stride via shift-and-add (n*3 -> *16 -> -n -> *2 -> *2) and CSE-shares the scaled byte offset across both inlined HasMenuPage and GetMenuPage checks while retaining the second unsigned bounds check. Binding pPage and pTable to locals prevents MSVC from tail-duplicating the GetEntry call across the null/non-null branches of GetMenuPage, matching the merged eax->[eax+0xC]->ecx call sequence exactly.
 */

#include "je_common.h"

struct CGuiMenuEntry {
    uint8_t m_pad00[0x40];
    int32_t m_nEntryValue;
    uint8_t m_pad44[0x88];
};

class CGuiMenuEntryTable {
public:
    CGuiMenuEntry* GetEntry(int32_t nEntryIndex);
};

struct CGuiMenuPage {
    uint8_t m_pad00[0x0C];
    CGuiMenuEntryTable* m_pEntryTable;
};

struct CGuiMenuPageSlot {
    CGuiMenuPage* m_pPage;
    uint8_t m_pad04[0xB8];
};

class CGuiMenuContainer {
public:
    uint8_t m_pad00[0x4C];
    CGuiMenuPageSlot* m_pPageSlots;
    uint32_t m_nPageSlotCount;

    bool HasMenuPage(uint32_t nSlotIndex) const {
        return nSlotIndex < m_nPageSlotCount && m_pPageSlots[nSlotIndex].m_pPage != 0;
    }

    CGuiMenuPage* GetMenuPage(uint32_t nSlotIndex) const {
        if (nSlotIndex < m_nPageSlotCount) {
            return m_pPageSlots[nSlotIndex].m_pPage;
        }
        return 0;
    }
};

class CGuiMenuController {
public:
    uint8_t m_pad00[0x0C];
    CGuiMenuContainer* m_pContainer;

    int32_t GetPageEntryValue(int32_t nEntryIndex, uint32_t nSlotIndex);
};

int32_t CGuiMenuController::GetPageEntryValue(int32_t nEntryIndex, uint32_t nSlotIndex) {
    if (m_pContainer->HasMenuPage(nSlotIndex)) {
        CGuiMenuPage* pPage = m_pContainer->GetMenuPage(nSlotIndex);
        CGuiMenuEntryTable* pTable = pPage->m_pEntryTable;
        return pTable->GetEntry(nEntryIndex)->m_nEntryValue;
    }
    return 0;
}

// Function: je_game_00444e10
// Address:  0x00444e10 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:46:19.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444e10
/*
 * Notes:
 * CGameLogicController::GetSlotEntryProperty (BioWare_GameLogic.cpp, VA 0x00444e10, 76 bytes) retrieves a 32-bit integer property stored at offset +0x3C of a table entry belonging to an indexed slot page. Called by game-logic routines at 0x00446f70 and 0x00447410, this __thiscall method accepts two stack arguments: nEntryIndex (int32_t, [esp+0x4]) and nSlotIndex (uint32_t, [esp+0x8]), returning 0 if the requested slot index is out of range or has no active page.
 * 
 * Struct layout and offsets:
 * - CGameLogicController (+0x0C): CGameSlotContainer* m_pContainer.
 * - CGameSlotContainer (+0x4C): CGameSlotDescriptor* m_pSlots (contiguous array of 0xBC / 188-byte slot descriptors); (+0x50): uint32_t m_nSlotCount.
 * - CGameSlotDescriptor (+0x00): CGameSlotPage* m_pPage (followed by 0xB8 bytes of per-slot state).
 * - CGameSlotPage (+0x0C): CGameEntryTable* m_pEntryTable.
 * - CGameTableEntry (+0x3C): int32_t m_nEntryProperty (within a 0xCC / 204-byte table entry returned by CGameEntryTable::GetEntry at 0x0046a570).
 * 
 * Algorithm & invariants:
 * First calls m_pContainer->HasSlotPage(nSlotIndex), checking unsigned bounds (nSlotIndex < m_nSlotCount) and ensuring m_pSlots[nSlotIndex].m_pPage is non-null. If invalid, it returns 0 directly without accessing the entry table. Otherwise it fetches the page via m_pContainer->GetSlotPage(nSlotIndex), dereferences m_pEntryTable at +0x0C, looks up the entry via CGameEntryTable::GetEntry(nEntryIndex), and returns m_nEntryProperty at +0x3C. Active slot pages are assumed to have non-null m_pEntryTable pointers and valid GetEntry results.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 (/O2), indexing the 188-byte slot array compiles to shift-and-add arithmetic (n*3 -> *16 -> -n -> *2 -> *2) CSE-shared across both inlined bounds checks. Binding pPage and pTable to local pointers suppresses MSVC tail duplication of the GetEntry call across both branches of GetSlotPage, matching the merged eax->[eax+0xC]->ecx call sequence byte-for-byte.
 */

#include "je_common.h"

struct CGameTableEntry {
    uint8_t m_pad00[0x3C];
    int32_t m_nEntryProperty;
    uint8_t m_pad40[0x8C];
};

class CGameEntryTable {
public:
    CGameTableEntry* GetEntry(int32_t nEntryIndex);
};

struct CGameSlotPage {
    uint8_t m_pad00[0x0C];
    CGameEntryTable* m_pEntryTable;
};

struct CGameSlotDescriptor {
    CGameSlotPage* m_pPage;
    uint8_t m_pad04[0xB8];
};

class CGameSlotContainer {
public:
    uint8_t m_pad00[0x4C];
    CGameSlotDescriptor* m_pSlots;
    uint32_t m_nSlotCount;

    bool HasSlotPage(uint32_t nSlotIndex) const {
        return nSlotIndex < m_nSlotCount && m_pSlots[nSlotIndex].m_pPage != 0;
    }

    CGameSlotPage* GetSlotPage(uint32_t nSlotIndex) const {
        if (nSlotIndex < m_nSlotCount) {
            return m_pSlots[nSlotIndex].m_pPage;
        }
        return 0;
    }
};

class CGameLogicController {
public:
    uint8_t m_pad00[0x0C];
    CGameSlotContainer* m_pContainer;

    int32_t GetSlotEntryProperty(int32_t nEntryIndex, uint32_t nSlotIndex);
};

int32_t CGameLogicController::GetSlotEntryProperty(int32_t nEntryIndex, uint32_t nSlotIndex) {
    if (m_pContainer->HasSlotPage(nSlotIndex)) {
        CGameSlotPage* pPage = m_pContainer->GetSlotPage(nSlotIndex);
        CGameEntryTable* pTable = pPage->m_pEntryTable;
        return pTable->GetEntry(nEntryIndex)->m_nEntryProperty;
    }
    return 0;
}

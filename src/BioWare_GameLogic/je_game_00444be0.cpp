// Function: je_game_00444be0
// Address:  0x00444be0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:45:15.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444be0
/*
 * Notes:
 * Role and Subsystem:
 * CGameTableAccessor::GetSlotEntryValue (BioWare_GameLogic.cpp, VA 0x00444be0, called by je_game_00445f70 and je_crt_004bcd90) validates a slot index in the game's slot table, retrieves the slot's table container, queries the specified entry via CTableContainer::GetEntry (0x0046a570), and returns the integer value stored at offset +0x1c.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CGameTableAccessor* with CSlotTable* m_pSlotTable at offset +0x0c.
 * - nEntryIndex ([esp+4], int): entry index forwarded to CTableContainer::GetEntry.
 * - nSlotIndex ([esp+8], unsigned int): zero-based slot index into CSlotTable's 0xbc-byte (188-byte) record array.
 * - CSlotTable layout:
 *   - +0x4c: CSlotRecord* m_pRecords (array of 188-byte CSlotRecord elements; CSlotObject* m_pObject at +0x00).
 *   - +0x50: unsigned int m_nNumRecords (element count).
 * - CSlotObject layout:
 *   - +0x0c: CTableContainer* m_pContainer.
 * - CTableEntry layout (returned by 0x0046a570):
 *   - +0x1c: int m_nValue.
 * 
 * Algorithm and Side Effects:
 * 1. Checks m_pSlotTable->HasSlot(nSlotIndex): verifies nSlotIndex < m_nNumRecords and m_pRecords[nSlotIndex].m_pObject != NULL. If false, returns 0 immediately.
 * 2. Calls m_pSlotTable->GetSlotContainer(nSlotIndex), which calls GetSlotObject(nSlotIndex) (repeating the unsigned bounds check and returning NULL on out-of-range) and dereferences m_pContainer (+0x0c).
 * 3. Invokes CTableContainer::GetEntry(nEntryIndex) (0x0046a570) and returns the 32-bit field at +0x1c of the returned entry.
 * 
 * Edge Cases and Invariants:
 * Out-of-range nSlotIndex or empty slots (m_pObject == NULL) cleanly return 0 without calling GetEntry. Because GetSlotContainer re-runs GetSlotObject's bounds check, the compiler preserves the redundant cmp/jae + xor eax, eax sequence while CSE-reusing the 188-byte stride offset in EAX.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): strength-reduces multiplication by 188 (0xbc) into lea eax,[ecx+ecx*2]; shl eax,4; sub eax,ecx; add eax,eax; add eax,eax, transiently spills ESI around the NULL check, and merges GetSlotObject's ternary into EAX before loading m_pContainer (+0x0c) and moving it to ECX for the __thiscall to 0x0046a570.
 */

#include "je_common.h"

struct CTableEntry {
    unsigned char m_pad00[0x1c];
    int m_nValue;
};

class CTableContainer {
public:
    CTableEntry* GetEntry(int nEntryIndex);
};

struct CSlotObject {
    unsigned char m_pad00[0x0c];
    CTableContainer* m_pContainer;
};

struct CSlotRecord {
    CSlotObject* m_pObject;
    unsigned char m_pad04[0xb8];
};

class CSlotTable {
public:
    unsigned char m_pad00[0x4c];
    CSlotRecord* m_pRecords;
    unsigned int m_nNumRecords;

    bool HasSlot(unsigned int nSlotIndex) {
        return (nSlotIndex < m_nNumRecords) && (m_pRecords[nSlotIndex].m_pObject != 0);
    }

    CSlotObject* GetSlotObject(unsigned int nSlotIndex) {
        return (nSlotIndex < m_nNumRecords) ? m_pRecords[nSlotIndex].m_pObject : 0;
    }

    CTableContainer* GetSlotContainer(unsigned int nSlotIndex) {
        return GetSlotObject(nSlotIndex)->m_pContainer;
    }
};

class CGameTableAccessor {
public:
    unsigned char m_pad00[0x0c];
    CSlotTable* m_pSlotTable;

    int GetSlotEntryValue(int nEntryIndex, unsigned int nSlotIndex);
};

int CGameTableAccessor::GetSlotEntryValue(int nEntryIndex, unsigned int nSlotIndex) {
    if (m_pSlotTable->HasSlot(nSlotIndex)) {
        return m_pSlotTable->GetSlotContainer(nSlotIndex)->GetEntry(nEntryIndex)->m_nValue;
    }
    return 0;
}

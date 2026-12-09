// Function: je_crt_004f1090
// Address:  0x004f1090 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:13:20.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f1090
/*
 * Notes:
 * CPlayerCreature::EquipFromInventory removes an item at `nIndex` from the player's inventory list, attempts to equip it into `nSlot` (applying bonuses if unrestricted or in combat), and returns the item back to inventory if the slot cannot accept it.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CPlayerCreature*` with layout:
 *   - `+0x588`: `int m_bInCombat`
 *   - `+0x998`: embedded `CEquipSlots m_EquipSlots` (`AssignSlot(CEquipItem*, int)`)
 *   - `+0xA10`: embedded `CExoArrayList<CEquipItem*> m_Inventory` (with `operator[]`, `DelIndex`, inline `RemoveAt`, and `Add`)
 * - `nIndex` (stack arg 1) and `nSlot` (stack arg 2): inventory array index and target equipment slot (`ret 0x8`).
 * - `CEquipItem`: exposes `IsCombatRestricted()` and `ApplyBonuses(CPlayerCreature*, int)`.
 * 
 * Algorithm and Side Effects:
 * 1. Extracts `pItem = m_Inventory.RemoveAt(nIndex)` (bounds-checked `operator[]` asserting `exobase.h` line `0x72B` followed by `DelIndex(nIndex)`).
 * 2. If `pItem == 0`, returns `0`.
 * 3. Queries `CanEquipSlot(nSlot)`. If allowed:
 *    - If `!pItem->IsCombatRestricted() || m_bInCombat != 0`, invokes `pItem->ApplyBonuses(this, nSlot)`.
 *    - Assigns `m_EquipSlots.AssignSlot(pItem, nSlot)` and returns `1`.
 * 4. If the slot is ineligible, restores `pItem` via `m_Inventory.Add(pItem)` and returns `0`.
 * 
 * Compiler Notes:
 * Combining same-TU `__declspec(noinline)` `CExoArrayList::Add(const T&)` (interprocedural mod/ref safety) with inline `RemoveAt(nIndex)` delays spilling `pItem` into the dead `nIndex` stack slot (`[esp+0x14]`) until after `DelIndex` and reproduces the exact `ebx`/`ebp`/`esi`/`edi` register coloring across all 61 instructions.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
    T RemoveAt(int nIndex) {
        T tItem = (*this)[nIndex];
        DelIndex(nIndex);
        return tItem;
    }

    __declspec(noinline) void Add(const T& tElem) {
        m_pElement[m_nNum] = tElem;
        m_nNum++;
    }
};

struct CPlayerCreature;

struct CEquipItem {
    int IsCombatRestricted();
    void ApplyBonuses(CPlayerCreature* pOwner, int nSlot);
};

struct CEquipSlots {
    void AssignSlot(CEquipItem* pItem, int nSlot);
};

struct CPlayerCreature {
    uint8_t m_pad00[0x588];
    int m_bInCombat;                          // +0x588
    uint8_t m_pad58C[0x40C];
    CEquipSlots m_EquipSlots;                 // +0x998
    uint8_t m_pad99C[0x74];
    CExoArrayList<CEquipItem*> m_Inventory;   // +0xA10

    int CanEquipSlot(int nSlot);
    int EquipFromInventory(int nIndex, int nSlot);
};

int CPlayerCreature::EquipFromInventory(int nIndex, int nSlot) {
    CEquipItem* pItem = m_Inventory.RemoveAt(nIndex);

    if (pItem != 0) {
        if (CanEquipSlot(nSlot)) {
            if (!pItem->IsCombatRestricted() || m_bInCombat != 0) {
                pItem->ApplyBonuses(this, nSlot);
            }
            m_EquipSlots.AssignSlot(pItem, nSlot);
            return 1;
        }
        m_Inventory.Add(pItem);
    }

    return 0;
}

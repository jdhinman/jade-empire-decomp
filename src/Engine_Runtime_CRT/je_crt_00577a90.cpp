// Function: je_crt_00577a90
// Address:  0x00577a90 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:18:29.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577a90
/*
 * Notes:
 * CInputMappingTable::FindSlotForKey (VA 0x00577a90, 101 bytes, Engine_Runtime_CRT.cpp) performs a reverse lookup in the input/hotkey mapping table to find the slot index associated with a given key/action code within a category.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CInputMappingTable` controller object.
 * - `nKeyCode` (stack +0x04, EDI): Target key/action code to locate.
 * - `nCategory` (stack +0x08, EAX): Mapping category (`1` = 8-slot category, `0` = 10-slot category).
 * 
 * Algorithm & Side Effects:
 * 1. If `nCategory == 1`, loops `i` from `0` to `7`, calling `GetMappedKey(i, 1)` (0x577990). Returns `i` on the first match, or `-1` if absent.
 * 2. Else if `nCategory == 0`, loops `i` from `0` to `9`, calling `GetMappedKey(i, 0)` (0x577990). Returns `i` on the first match, or `-1` if absent.
 * 3. For any other category value, returns `-1` immediately.
 * 
 * Modding & Codegen Notes:
 * In the original binary, `GetMappedKey` (0x577990) is defined earlier in the same TU and preserves `EDX` while clobbering `ECX`, allowing MSVC 7.1's intra-TU register-preservation analysis to keep loop index `i` live in `EDX` across calls while reloading `this` from `ESI` into `ECX` each iteration. Useful for keybinding and hotbar slot remapping mods.
 */

#include "je_common.h"

class CInputMappingTable {
public:
    CInputMappingTable* m_pNext;
    int m_nBaseKey;

    __declspec(noinline) int GetMappedKey(int nSlot, int nCategory);
    int FindSlotForKey(int nKeyCode, int nCategory);
};

__declspec(noinline) int CInputMappingTable::GetMappedKey(int nSlot, int nCategory) {
    CInputMappingTable* p = this;
    while (nCategory > 0) {
        p = p->m_pNext;
        nCategory--;
    }
    return p->m_nBaseKey + nSlot;
}

int CInputMappingTable::FindSlotForKey(int nKeyCode, int nCategory) {
    if (nCategory == 1) {
        for (int i = 0; i < 8; i++) {
            if (GetMappedKey(i, 1) == nKeyCode) {
                return i;
            }
        }
    } else if (nCategory == 0) {
        for (int i = 0; i < 10; i++) {
            if (GetMappedKey(i, 0) == nKeyCode) {
                return i;
            }
        }
    }
    return -1;
}

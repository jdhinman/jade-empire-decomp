// Function: je_game_004b7e90
// Address:  0x004b7e90 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:07.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7e90
/*
 * Notes:
 * CGameCreature::ClearUnusedInventory() is a thin forwarding wrapper on a creature/entity game object that delegates directly to the owned sub-object pointer at offset +0x358 (`m_pInventory->ClearUnusedItems()` at `0x440a50`).
 * 
 * Parameters & Layout:
 * - Calling convention: __thiscall (`this` in `ecx`, 0 stack arguments).
 * - Member layout: `CCreatureInventory* m_pInventory` at offset `+0x358` on `CGameCreature`.
 * 
 * Algorithm & Side Effects:
 * - Loads `m_pInventory` from `[ecx+0x358]` directly into `ecx` (the `this` register for `__thiscall`) without a null check (assumes `m_pInventory` is always initialized during creature construction) and tail-jumps to `0x440a50`, which inspects the internal item/slot list at `+0x14` and performs cleanup.
 * - Compiler codegen (MSVC 7.1 /O2): performs sibling tail-call optimization, reducing the forwarding method to two instructions (`mov ecx, DWORD PTR [ecx+0x358]; jmp <target>`, 11 bytes) with zero stack frame overhead.
 */

struct CCreatureInventory {
    void ClearUnusedItems();
};

class CGameCreature {
public:
    unsigned char m_pad00[0x358];
    CCreatureInventory* m_pInventory;

    void ClearUnusedInventory();
};

void CGameCreature::ClearUnusedInventory() {
    m_pInventory->ClearUnusedItems();
}

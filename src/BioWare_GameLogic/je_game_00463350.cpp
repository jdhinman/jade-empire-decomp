// Function: je_game_00463350
// Address:  0x00463350 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:30.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00463350
/*
 * Notes:
 * CGameCreatureProxy::SetOwnerStatValue (BioWare_GameLogic.cpp, VA 0x00463350, 36 bytes) updates the 32-bit stat field at offset +0x34 of the stats block pointed to by offset +0x524 on the owner object returned by virtual slot 1 (+0x04).
 * 
 * Role & Subsystem:
 * Belongs to the BioWare creature/character game-logic subsystem (`BioWare_GameLogic.cpp`). Provides a null-checked setter on a proxy/controller object that forwards a 32-bit integer value into the owning creature's stats structure (`m_pStats` at +0x524, field at +0x34).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CGameCreatureProxy` instance, saved in `esi` across virtual dispatches.
 * - `nValue` (`[esp+0x4]`, accessed at `[esp+0x8]` after `push esi`, callee-cleaned via `ret 0x4`): 32-bit integer value to write.
 * - `+0x00`: vtable pointer; slot 1 (`+0x04`) is `virtual CCreatureOwner* GetOwner()`.
 * - `CCreatureOwner::m_pStats` (+0x524): pointer to `CCreatureStats` (assumed non-null whenever `GetOwner()` is non-null).
 * - `CCreatureStats::m_nStatValue` (+0x34): target 32-bit field updated with `nValue`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `this->GetOwner()` via `[vtable + 0x4]` and checks `eax != NULL`.
 * 3. If non-null, calls `this->GetOwner()` again, dereferences `[eax+0x524]` into `eax`, loads `nValue` into `ecx`, and stores it at `[eax+0x34]`.
 * 4. Restores `esi` and cleans the 4-byte stack argument (`ret 0x4`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Emits two virtual calls to `[vtable + 0x4]` because `GetOwner()` is invoked directly in both the null check and the dereference without a local cache variable.
 */

struct CCreatureStats {
    unsigned char m_pad00[0x34];
    int m_nStatValue;
};

struct CCreatureOwner {
    unsigned char m_pad000[0x524];
    CCreatureStats* m_pStats;
};

class CGameCreatureProxy {
public:
    virtual void VFunc00();
    virtual CCreatureOwner* GetOwner();

    void SetOwnerStatValue(int nValue);
};

void CGameCreatureProxy::SetOwnerStatValue(int nValue) {
    if (GetOwner() != 0) {
        GetOwner()->m_pStats->m_nStatValue = nValue;
    }
}

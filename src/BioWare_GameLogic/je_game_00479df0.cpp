// Function: je_game_00479df0
// Address:  0x00479df0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:28:41.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479df0
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameCreatureEntity::SetClampedStatValue (BioWare_GameLogic.cpp) updates an integer stat field on a creature entity's stats data object, clamping negative values to zero while guarding against entities that do not have a stats subobject.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX and `int nValue` at `[esp+0x8]` (after saving ESI), returning `void` and cleaning 4 bytes on return (`ret 0x4`).
 * Key offsets and vtable entries:
 * - `CGameCreatureEntity` vtable `+0x7C` (slot 31): `virtual CCharacterStatsData* GetStatsData()`.
 * - `CCharacterStatsData + 0x90` (`int m_nStatValue`): target integer stat field written with `max(nValue, 0)`.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. Calls virtual `GetStatsData()`; if NULL, returns immediately without modifying any state.
 * 2. Calls virtual `GetStatsData()` a second time (since the first pointer is not cached across the null check in source) and writes `nValue` if `nValue > 0`, else `0`, into `pStats->m_nStatValue`.
 * Invariant: `m_nStatValue` is never set to a negative number by this setter.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy with `/G7`) converts the `if (nValue > 0) pStats->m_nStatValue = nValue; else pStats->m_nStatValue = 0;` diamond into a branchless mask (`xor edx, edx; test ecx, ecx; setle dl; sub edx, 1; and edx, ecx`) after the second virtual call, avoiding callee-saved register spills beyond `esi`.
 */

struct CCharacterStatsData {
    uint8_t m_pad00[0x90];
    int m_nStatValue;
};

class CGameCreatureEntity {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30();
    virtual CCharacterStatsData* GetStatsData();

    void SetClampedStatValue(int nValue);
};

void CGameCreatureEntity::SetClampedStatValue(int nValue) {
    if (GetStatsData() != 0) {
        CCharacterStatsData* pStats = GetStatsData();
        if (nValue > 0)
            pStats->m_nStatValue = nValue;
        else
            pStats->m_nStatValue = 0;
    }
}

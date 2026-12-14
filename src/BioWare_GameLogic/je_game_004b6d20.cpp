// Function: je_game_004b6d20
// Address:  0x004b6d20 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:15.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6d20
/*
 * Notes:
 * Subsystem & Role:
 * Creature effect cleanup helper (`CCreature::RemoveTimedEffect`, adjacent to `CRE `, `HeadBone`, `dead`, `ready`, `pause`, `tran`) in `BioWare_GameLogic.cpp` that searches the creature's embedded effect list at offset `+0x1a0` for effect type `0x15` (`21`, wildcard subtype `-1`) and removes it if present.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x1a0` (`m_EffectList`): embedded `CGameEffectList` sub-object.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI`, computes `ESI = &this->m_EffectList` (`ecx + 0x1a0`), pushes `-1` and `0x15`, sets `ECX = ESI`, and calls `CGameEffectList::FindEffect(0x15, -1)` (`0x004e01b0`).
 * 2. If the returned effect pointer in `EAX` is non-null, pushes `EAX`, sets `ECX = ESI`, and calls `CGameEffectList::RemoveEffect(pEffect)` (`0x004e0900`).
 * 3. Restores `ESI` and returns.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, caching `&m_EffectList` in `ESI` across `FindEffect` and `RemoveEffect` emits this exact 13-instruction, 32-byte function with zero stack delta.
 */

class CGameEffectList {
public:
    void* FindEffect(int nEffectType, int nSubType);
    void RemoveEffect(void* pEffect);
};

class CCreature {
public:
    unsigned char m_pad00[0x1a0];
    CGameEffectList m_EffectList;

    void RemoveTimedEffect();
};

void CCreature::RemoveTimedEffect() {
    void* pEffect = m_EffectList.FindEffect(0x15, -1);
    if (pEffect != 0) {
        m_EffectList.RemoveEffect(pEffect);
    }
}

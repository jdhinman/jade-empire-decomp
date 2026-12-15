// Function: je_game_004b87f0
// Address:  0x004b87f0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:32:03.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b87f0
/*
 * Notes:
 * CNWSCreature::SetCombatStyle(uint16_t nStyleId) updates the creature's active combat/stance identifier at offset +0x650 and refreshes its combat controller whenever the value changes (BioWare_GameLogic.cpp, VA 0x004b87f0, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CNWSCreature` instance:
 *   - `+0x008` (`CObjectId m_oidSelf`): 4-byte object identifier wrapper whose default constructor zeroes `m_nId` and whose copy constructor guards self-assignment (`if (this != &other) m_nId = other.m_nId`).
 *   - `+0x620` (`CCombatController* m_pCombatController`): pointer to the creature's combat/action controller subobject.
 *   - `+0x650` (`uint16_t m_nCombatStyleId`): 16-bit style/stance identifier compared and updated by this setter.
 * - `nStyleId` (`[esp+0x4]`, `uint16_t`): new 16-bit style/stance ID.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `m_nCombatStyleId` (`+0x650`) against `nStyleId`; if equal, returns immediately without side effects.
 * 2. Stores `nStyleId` into `m_nCombatStyleId`.
 * 3. Calls `m_pCombatController->SetParticipants(m_oidSelf, CObjectId(), 0)` (VA 0x00436a60), passing `m_oidSelf` and a default-constructed zero `CObjectId` by value, along with flag `0`.
 * 4. Calls `m_pCombatController->Update()` (VA 0x00439880) to recompute controller state after the style change.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` allocates each 4-byte by-value `CObjectId` parameter slot with `push ecx` (dummy stack reservation), initializes the second slot to 0 via the inlined default constructor, and emits the self-check copy sequence (`lea eax, [esi+8]; mov ecx, esp; cmp ecx, eax; je ...`) from `CObjectId`'s copy constructor.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId() : m_nId(0) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCombatController {
public:
    void SetParticipants(CObjectId oidOwner, CObjectId oidTarget, int32_t bForce);
    void Update();
};

class CNWSCreature {
public:
    unsigned char m_pad000[0x8];
    CObjectId m_oidSelf;
    unsigned char m_pad00c[0x614];
    CCombatController* m_pCombatController;
    unsigned char m_pad624[0x2c];
    uint16_t m_nCombatStyleId;

    void SetCombatStyle(uint16_t nStyleId);
};

void CNWSCreature::SetCombatStyle(uint16_t nStyleId) {
    if (m_nCombatStyleId != nStyleId) {
        m_nCombatStyleId = nStyleId;
        m_pCombatController->SetParticipants(m_oidSelf, CObjectId(), 0);
        m_pCombatController->Update();
    }
}

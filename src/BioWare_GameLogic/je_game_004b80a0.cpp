// Function: je_game_004b80a0
// Address:  0x004b80a0 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:22:26.996Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b80a0
/*
 * Notes:
 * Toggles a creature's secondary combat-lock state flag and synchronizes active combat style and stance controllers when the creature is currently in combat (CCreatureObject::SetCombatLockB, __thiscall, parameter int bEnable). This is the direct sibling of SetCombatLockA, writing bEnable into m_bCombatLockB at offset +0x660 instead of +0x65c while keeping identical combat state handling. When m_bInCombat (+0x588) and bEnable are both non-zero, it invokes ClearSpecialChargeA and ResetActiveStance on m_pStyleSlots (+0x620) and sets the stance timer on m_pCombatData (+0x358) to -1.0f (0xbf800000). When m_bInCombat is non-zero and bEnable is zero, it passes m_cObjectId (+0x8) by value into m_pStyleSlots->ResumeCombatForObject. Edge cases: when m_bInCombat is zero, only m_bCombatLockB is updated with no controller side effects. Compiler notes: MSVC 7.1 hoists m_bInCombat into eax before the store to +0x660 and inlines the guarded CObjectId copy constructor onto the outgoing argument slot.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

class CCreatureCombatData {
public:
    void SetStanceTimer(float fTimer);
};

class CCreatureStyleSlots {
public:
    void ClearSpecialChargeA();
    void ResetActiveStance();
    void ResumeCombatForObject(CObjectId cObjectId);
};

class CCreatureObject {
public:
    int m_nPad00[2];
    CObjectId m_cObjectId;
    int m_nPad0C[211];
    CCreatureCombatData* m_pCombatData;
    int m_nPad35C[139];
    int m_bInCombat;
    int m_nPad58C[37];
    CCreatureStyleSlots* m_pStyleSlots;
    int m_nPad624[15];
    int m_bCombatLockB;

    void SetCombatLockB(int bEnable);
};

void CCreatureObject::SetCombatLockB(int bEnable) {
    m_bCombatLockB = bEnable;
    if (m_bInCombat && bEnable) {
        m_pStyleSlots->ClearSpecialChargeA();
        m_pStyleSlots->ResetActiveStance();
        m_pCombatData->SetStanceTimer(-1.0f);
    } else if (m_bInCombat && !bEnable) {
        m_pStyleSlots->ResumeCombatForObject(m_cObjectId);
    }
}

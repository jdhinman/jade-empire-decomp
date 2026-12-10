// Function: je_game_004b8030
// Address:  0x004b8030 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:22:26.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8030
/*
 * Notes:
 * Toggles a creature's first combat-lock state flag and synchronizes active combat style and stance controllers when the creature is currently in combat (CCreatureObject::SetCombatLockA, __thiscall, parameter int bEnable). Stores bEnable into m_bCombatLockA at offset +0x65c and inspects m_bInCombat at offset +0x588. When both m_bInCombat and bEnable are non-zero, it clears the special charge and resets the active stance on m_pStyleSlots (+0x620) and sets the combat data stance timer on m_pCombatData (+0x358) to -1.0f (0xbf800000). When m_bInCombat is non-zero and bEnable is zero, it resumes combat tracking by passing m_cObjectId (+0x8) by value to m_pStyleSlots->ResumeCombatForObject. Edge cases: if m_bInCombat is zero, only m_bCombatLockA is updated and neither controller is touched. Compiler notes: CObjectId defines a non-trivial copy constructor with a self-assignment guard (if (this != &rOther) m_nId = rOther.m_nId), reproducing the exact stack-slot allocation and cmp ecx, eax guard before ResumeCombatForObject.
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
    int m_nPad624[14];
    int m_bCombatLockA;

    void SetCombatLockA(int bEnable);
};

void CCreatureObject::SetCombatLockA(int bEnable) {
    m_bCombatLockA = bEnable;
    if (m_bInCombat && bEnable) {
        m_pStyleSlots->ClearSpecialChargeA();
        m_pStyleSlots->ResetActiveStance();
        m_pCombatData->SetStanceTimer(-1.0f);
    } else if (m_bInCombat && !bEnable) {
        m_pStyleSlots->ResumeCombatForObject(m_cObjectId);
    }
}

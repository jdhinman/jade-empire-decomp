// Function: je_crt_0043b220
// Address:  0x0043b220 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:45:51.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b220
/*
 * Notes:
 * CCombatAI::EvaluateApproachOrEvade (VA 0x0043b220, Engine_Runtime_CRT.cpp) decides whether an AI combatant outside its scaled attack engage range should attempt an evasive maneuver or advance toward its target.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CCombatAI controller; +0x004 CSWSCreature* m_pCreature, +0x080 CCombatMovement* m_pMovement, +0x170 int32_t m_nEvadeChancePercent.
 * - fDistance ([esp+4]): current distance to target (ret 0x4).
 * - CSWSCreature: +0x524 CAttackProfile* m_pAttackProfile (+0x44 float m_fEngageRange), +0x664 int32_t m_nActionState664, +0x668 int32_t m_nActionState668; HasCombatCondition(0x1B) at 0x004b81f0.
 * - g_pAppManager (0x0076c924): +0x20 float m_fCombatRangeScale.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_pAttackProfile is null or if m_fEngageRange * g_pAppManager->m_fCombatRangeScale > fDistance.
 * 2. When m_nActionState664 == -1, m_nActionState668 == 0, (float)m_nEvadeChancePercent > 0.0f, fDistance > 5.0f, and condition 0x1B is absent, rolls RollProbability((float)nChance * 0.01f) (0x00437620); on success initiates StartEvadeMove(-1) (0x0043ac10) and returns.
 * 3. Otherwise commands m_pMovement->MoveTowardTarget(0, 0, fDistance, CVector3(0.0f, 0.0f, 0.0f)) (0x00439030).
 * 
 * Compiler Codegen Notes:
 * Accessing pCreature->m_pAttackProfile->m_fEngageRange without caching a local CAttackProfile* matches Sethi-Ullman evaluation complexity so fld [eax+0x44] precedes mov eax, ds:g_pAppManager; fmul [eax+0x20], aligning the entire downstream scratch register phase. Copying m_nEvadeChancePercent into local nChance reproduces the 4-byte fild spill slot [esp+0x4] (sub esp, 0x10).
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CAttackProfile {
    uint8_t m_pad00[0x44];
    float m_fEngageRange;
};

class CSWSCreature {
public:
    uint8_t m_pad00[0x524];
    CAttackProfile* m_pAttackProfile;
    uint8_t m_pad528[0x13C];
    int32_t m_nActionState664;
    int32_t m_nActionState668;

    int32_t HasCombatCondition(int32_t nConditionId);
};

class CAppManager {
public:
    uint8_t m_pad00[0x20];
    float m_fCombatRangeScale;
};

extern CAppManager* g_pAppManager;

class CCombatMovement {
public:
    void MoveTowardTarget(int32_t nArg1, int32_t nArg2, float fDistance, CVector3 vOffset);
};

class CCombatAI {
public:
    uint32_t m_nReserved00;
    CSWSCreature* m_pCreature;
    uint8_t m_pad08[0x78];
    CCombatMovement* m_pMovement;
    uint8_t m_pad84[0xEC];
    int32_t m_nEvadeChancePercent;

    int32_t RollProbability(float fChance);
    void StartEvadeMove(int32_t nDirection);
    void EvaluateApproachOrEvade(float fDistance);
};

void CCombatAI::EvaluateApproachOrEvade(float fDistance) {
    CSWSCreature* pCreature = m_pCreature;
    if (!pCreature->m_pAttackProfile) {
        return;
    }

    if (pCreature->m_pAttackProfile->m_fEngageRange * g_pAppManager->m_fCombatRangeScale > fDistance) {
        return;
    }

    if (pCreature->m_nActionState664 == -1 &&
        pCreature->m_nActionState668 == 0 &&
        (float)m_nEvadeChancePercent > 0.0f &&
        fDistance > 5.0f &&
        !pCreature->HasCombatCondition(0x1B)) {
        int32_t nChance = m_nEvadeChancePercent;
        if (RollProbability((float)nChance * 0.01f)) {
            StartEvadeMove(-1);
            return;
        }
    }

    m_pMovement->MoveTowardTarget(0, 0, fDistance, CVector3(0.0f, 0.0f, 0.0f));
}

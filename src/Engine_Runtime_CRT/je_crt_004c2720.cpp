// Function: je_crt_004c2720
// Address:  0x004c2720 (592 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:18:07.589Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c2720
/*
 * Notes:
 * CCreatureNode::ReorientTowardsTarget validates combat/animation/modifier guards, resolves the target creature if none was supplied, applies an AI difficulty-scaled reorientation prevention roll when facing a player with modifier `0x1b`, and turns the creature toward the target direction vector (592 bytes, __thiscall with `this` in ECX, 3 stack parameters cleaned via `ret 0xc`).
 * 
 * Key Subsystem & Parameters:
 * - `pTarget` (`[esp+0x20]`): optional `CCreatureNode*` target; if NULL, falls back to `GetPrimaryTargetId()` (`0x408b00`) or `GetSecondaryTargetId()` (`0x436a40`), resolving non-invalid `CObjectId` handles via `g_pGameEngine->GetObjectManager()->GetObjectById(...)`.
 * - `bApplyTurn` (`[esp+0x24]`): boolean flag enabling the final `TurnTowardsVector` call.
 * - `fTurnDuration` (`[esp+0x28]`): turn duration passed to `TurnTowardsVector(vDir, fTurnDuration, 0, 360.0f)`.
 * - Early-exit guards: aborts if `GetStyleContextId()` (vslot `0x11c`) is `5` with combat action (`m_pCombatAI` at `0x358`) in `{0xc8, 0xc9, 0xca}`; if `IsIncapacitated()` (vslot `0xa4`); if `m_modifierList` (`0x678`) has any of modifiers `1`, `0x3a`, `7`, or `0x1b`; or if `GetAnimController()` (vslot `0x7c`) category is `0x20` or `5`.
 * - Player branch: if `IsPlayerControlled()` (vslot `0x28`), aborts on modifier `0x5d`, otherwise copies global default reorientation setting (`0x75b388`) to current setting (`0x75b390`).
 * - AI reorientation prevention: updates target tracking (`m_pCombatAI->UpdateTargetTracking()`), computes `vDir = pTarget->GetPosition() - m_vPosition` (`0x44`), and for non-player creatures targeting the player whose `m_pAIState->m_bPreventReorientEnabled` (`[0x620]+0x10`) is non-zero and whose player target has modifier `(0x1b, 1)`, rolls `(float)difficulty * 20.0f + 30.0f`; on failure logs `"Reorientation prevented\n"` via `OutputDebugStringA` and returns early.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) uses a 12-byte stack frame for the `Vector3` subtraction return buffer, reuses the `pTarget` stack slot for both hidden `CObjectId` return buffers and the `fThreshold` float spill, evaluates `GetObjectManager()` into `edi` ahead of `GetPrimaryTargetId`/`GetSecondaryTargetId`, and caches `m_pAIState` in `ecx` during `fmul`/`fadd` when held in a local pointer.
 */

#include <windows.h>
#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    bool operator!=(const CObjectId& other) const {
        return m_nId != other.m_nId;
    }
    bool operator==(const CObjectId& other) const {
        return m_nId == other.m_nId;
    }
};

extern CObjectId g_oidInvalid;
extern uint32_t g_nDefaultReorientSetting;
extern uint32_t g_nCurrentReorientSetting;

Vector3 operator-(const Vector3& lhs, const Vector3& rhs);

struct CCombatAI {
    int32_t GetCurrentActionId();
    void UpdateTargetTracking();
};

struct CAnimController {
    int32_t GetAnimationCategory();
};

struct CModifierList {
    int32_t HasModifier(int32_t nModifierId);
    int32_t HasModifierFlag(int32_t nModifierId, int32_t nFlag);
};

struct CCreatureAIState {
    uint8_t m_pad00[0x10];
    int32_t m_bPreventReorientEnabled; // 0x10

    int32_t RollPercentChance(float fThreshold);
};

struct CDifficultySettings {
    uint8_t m_pad00[0xb0];
    int32_t m_nDifficultyLevel;        // 0xb0
};

struct CCreatureNode;

struct CObjectManager {
    CCreatureNode* GetObjectById(const CObjectId& oid);
    CCreatureNode* GetPlayerCreature();
};

struct CGameEngine {
    uint8_t m_pad00[0xa0];
    CObjectManager* m_pObjectManager;  // 0xa0
    uint8_t m_padA4[0x14];
    CDifficultySettings* m_pDifficulty; // 0xb8
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
    CDifficultySettings* GetDifficulty() { return m_pDifficulty; }
};

extern CGameEngine* g_pGameEngine;

struct CCreatureNode {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual int32_t IsPlayerControlled(); // 0x28 (slot 10)
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CAnimController* GetAnimController(); // 0x7c (slot 31)
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual int32_t IsIncapacitated(); // 0xa4 (slot 41)
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual int32_t GetStyleContextId(); // 0x11c (slot 71)

    uint8_t m_pad004[0x4];
    CObjectId m_oidSelf;               // 0x008
    uint8_t m_pad00c[0x38];
    Vector3 m_vPosition;               // 0x044
    uint8_t m_pad050[0x308];
    CCombatAI* m_pCombatAI;            // 0x358
    uint8_t m_pad35c[0x2c4];
    CCreatureAIState* m_pAIState;      // 0x620
    uint8_t m_pad624[0x54];
    CModifierList m_modifierList;      // 0x678

    CObjectId GetPrimaryTargetId();
    CObjectId GetSecondaryTargetId();
    const Vector3& GetPosition();
    void TurnTowardsVector(Vector3 vDirection, float fDuration, int32_t bFlag, float fMaxAngle);

    void ReorientTowardsTarget(CCreatureNode* pTarget, int32_t bApplyTurn, float fTurnDuration);
};

void CCreatureNode::ReorientTowardsTarget(CCreatureNode* pTarget, int32_t bApplyTurn, float fTurnDuration) {
    int32_t nContext = GetStyleContextId();
    int32_t nAction = m_pCombatAI->GetCurrentActionId();
    if (nContext == 5 && (nAction == 0xc8 || nAction == 0xc9 || nAction == 0xca)) {
        return;
    }

    if (IsIncapacitated()) {
        return;
    }

    if (m_modifierList.HasModifier(1) ||
        m_modifierList.HasModifier(0x3a) ||
        m_modifierList.HasModifier(7) ||
        m_modifierList.HasModifier(0x1b)) {
        return;
    }

    int32_t nAnimCat = GetAnimController()->GetAnimationCategory();
    if (nAnimCat == 0x20 || nAnimCat == 5) {
        return;
    }

    if (IsPlayerControlled()) {
        if (m_modifierList.HasModifier(0x5d)) {
            return;
        }
        g_nCurrentReorientSetting = g_nDefaultReorientSetting;
    }

    if (pTarget == NULL) {
        if (GetPrimaryTargetId() != g_oidInvalid) {
            pTarget = g_pGameEngine->GetObjectManager()->GetObjectById(GetPrimaryTargetId());
        } else if (GetSecondaryTargetId() != g_oidInvalid) {
            pTarget = g_pGameEngine->GetObjectManager()->GetObjectById(GetSecondaryTargetId());
        } else {
            return;
        }
    }

    m_pCombatAI->UpdateTargetTracking();
    Vector3 vDir = pTarget->GetPosition() - m_vPosition;

    if (!IsPlayerControlled()) {
        CCreatureNode* pPlayer = g_pGameEngine->m_pObjectManager->GetPlayerCreature();
        if (pTarget->m_oidSelf == pPlayer->m_oidSelf) {
            if (m_pAIState->m_bPreventReorientEnabled != 0) {
                if (pPlayer->m_modifierList.HasModifierFlag(0x1b, 1)) {
                    CCreatureAIState* pAI = m_pAIState;
                    float fThreshold = (float)g_pGameEngine->GetDifficulty()->m_nDifficultyLevel * 20.0f + 30.0f;
                    if (!pAI->RollPercentChance(fThreshold)) {
                        OutputDebugStringA("Reorientation prevented\n");
                        return;
                    }
                }
            }
        }
    }

    if (bApplyTurn != 0) {
        TurnTowardsVector(vDir, fTurnDuration, 0, 360.0f);
    }
}

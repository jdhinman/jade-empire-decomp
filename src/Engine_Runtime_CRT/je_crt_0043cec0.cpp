// Function: je_crt_0043cec0
// Address:  0x0043cec0 (703 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:32:08.177Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043cec0
/*
 * Notes:
 * CCreatureAI::EvaluateDefensiveReaction determines whether an AI-controlled creature executes a defensive evasion, counter, block, or counter-approach in response to the current combat state and target attack (703 bytes, __thiscall with `this` in ECX, 0 stack parameters, returning `int32_t` boolean indicating whether a reaction occurred).
 * 
 * Key Subsystem & Fields:
 * - Entry preconditions: requires `m_nDefenseRating` (`0x170`) > 0, `m_fDefenseCooldown` (`0x4c`) > 0.0f, and a non-null `m_pTarget` (`0x0c`).
 * - Branch 1 (evade incoming modifier `0x11` threat): when `m_pOwner` (`0x04`) lacks modifier `0x1b`, `m_pTarget` has modifier `0x11`, `!IsActionBlocked(1)`, and `m_pOwner->m_pCombatAI` (`+0x358`) is not attacking, rolls `(float)GetDefenseRating() * 0.01f`; on success rolls 50% (`0.5f`) to choose `PerformEvadeAction(-3)` or `PerformEvadeAction(-4)` and returns 1.
 * - Branch 2 (stagger/counter recovery): else if owner's combat action category (`0x440ad0`) is `0xa` and `m_pOwner->m_pCombatData->m_bCanCounter` (`[+0x574]+0x58`) is non-zero, rolls `(float)GetDefenseRating() * 0.01f`. On success clears `*m_pStateFlagPtr` (`0x80`), dispatches event `0x18` (`TriggerEvent(0x18, 0, -1, 0x40000000)`), clears the combat queue (`ClearQueue(0, 0)`), and tail-merges into the same 50% `-3`/`-4` evasion choice; on failure resets `m_bCanCounter = 0`.
 * - Branch 3 (react to active melee attack type `0x101`): else if target is attacking in category `0`, retrieves `nAttackIndex` (`0x440a90`) and looks up the move in `g_pGameEngine->m_pRules->m_pStyleTable->m_styleDb` (`[+0xac]->[+0xc]+0x4c`) using `m_pTarget->GetStyleContextId()` (vslot `0x11c`). If `nAttackIndex` is in bounds and `m_nMoveType` (`+0x10`) is `0x101`, computes `fChance = (float)m_nDefenseRating * 0.01f` and rolls `RollChance(fChance)`:
 *   - `m_fTargetDistance` (`0x14`) < `5.0f`: if owner lacks modifier `0x1b` and passes a second `RollChance(fChance)`, clears `*m_pStateFlagPtr` and calls `PerformEvadeAction(-2)`.
 *   - `m_fTargetDistance` < `7.0f`: clears `*m_pStateFlagPtr` and calls `PerformBlockAction(3.0f)`.
 *   - Otherwise: if `m_nCombatStance` (`0xc4`) != `5`, clears `*m_pStateFlagPtr` and calls `PerformCounterApproach()`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) uses a 4-byte stack slot (`push ecx`), keeps `bReacted` in `ebp` (initialized to 0 via `xor ebp, ebp`), spills `GetDefenseRating()` to `[esp+0x8]` before `fild` in Branches 1 and 2 while issuing direct `fild DWORD PTR [esi+0x170]` in Branch 3, shrink-wraps `push ebx; push edi` inside Branch 3, and tail-merges Branch 2's evasion roll into Branch 1.
 */

#include "je_common.h"

struct CCombatAI {
    int32_t IsAttacking();
    int32_t GetActionCategory();
    int32_t GetActiveAttackIndex();
    void ClearQueue(int32_t nArgA, int32_t nArgB);
};

struct CCombatData {
    uint8_t m_pad00[0x58];
    int32_t m_bCanCounter;           // 0x58
};

struct CCreatureObj {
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
    virtual void VSlot10();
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
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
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

    uint8_t m_pad004[0x354];
    CCombatAI* m_pCombatAI;          // 0x358
    uint8_t m_pad35c[0x218];
    CCombatData* m_pCombatData;      // 0x574

    int32_t HasModifier(int32_t nModifierId);
    void TriggerEvent(int32_t nEvent, int32_t nFlag, int32_t nParam, uint32_t nMask);
};

struct CStyleMoveEntry {
    uint8_t m_pad00[0x10];
    int32_t m_nMoveType;             // 0x10
};

struct CStyleMoveSet {
    uint32_t m_nField0;
    int32_t m_nMoveCount;            // 0x04

    CStyleMoveEntry* GetMove(int32_t nIndex);
};

struct CStyleDatabase {
    CStyleMoveSet* GetStyleMoves(int32_t nStyleId);
};

struct CStyleTable {
    uint8_t m_pad00[0x4c];
    CStyleDatabase m_styleDb;        // 0x4c
};

struct CRulesManager {
    uint8_t m_pad00[0xc];
    CStyleTable* m_pStyleTable;      // 0x0c
};

struct CGameEngine {
    uint8_t m_pad00[0xac];
    CRulesManager* m_pRules;         // 0xac
};

extern CGameEngine* g_pGameEngine;

struct CCreatureAI {
    uint8_t m_pad000[0x4];
    CCreatureObj* m_pOwner;          // 0x004
    uint8_t m_pad008[0x4];
    CCreatureObj* m_pTarget;         // 0x00c
    uint8_t m_pad010[0x4];
    float m_fTargetDistance;         // 0x014
    uint8_t m_pad018[0x34];
    float m_fDefenseCooldown;        // 0x04c
    uint8_t m_pad050[0x30];
    int32_t* m_pStateFlagPtr;        // 0x080
    uint8_t m_pad084[0x40];
    int32_t m_nCombatStance;         // 0x0c4
    uint8_t m_pad0c8[0xa8];
    int32_t m_nDefenseRating;        // 0x170

    int32_t GetDefenseRating() const { return m_nDefenseRating; }

    int32_t IsActionBlocked(int32_t nFlag);
    int32_t RollChance(float fChance);
    void PerformEvadeAction(int32_t nDirection);
    void PerformBlockAction(float fDuration);
    void PerformCounterApproach();

    int32_t EvaluateDefensiveReaction();
};

int32_t CCreatureAI::EvaluateDefensiveReaction() {
    int32_t bReacted = 0;

    if (m_nDefenseRating > 0 && m_fDefenseCooldown > 0.0f && m_pTarget != NULL) {
        if (!m_pOwner->HasModifier(0x1b) &&
            m_pTarget->HasModifier(0x11) &&
            !IsActionBlocked(1) &&
            !m_pOwner->m_pCombatAI->IsAttacking())
        {
            if (RollChance((float)GetDefenseRating() * 0.01f)) {
                if (RollChance(0.5f)) {
                    PerformEvadeAction(-3);
                } else {
                    PerformEvadeAction(-4);
                }
                bReacted = 1;
            }
        } else if (m_pOwner->m_pCombatAI->GetActionCategory() == 0xa &&
                   m_pOwner->m_pCombatData->m_bCanCounter != 0)
        {
            if (RollChance((float)GetDefenseRating() * 0.01f)) {
                *m_pStateFlagPtr = 0;
                m_pOwner->TriggerEvent(0x18, 0, -1, 0x40000000);
                m_pOwner->m_pCombatAI->ClearQueue(0, 0);
                if (RollChance(0.5f)) {
                    PerformEvadeAction(-3);
                } else {
                    PerformEvadeAction(-4);
                }
                bReacted = 1;
            } else {
                m_pOwner->m_pCombatData->m_bCanCounter = 0;
            }
        } else if (m_pTarget->m_pCombatAI->IsAttacking() &&
                   m_pTarget->m_pCombatAI->GetActionCategory() == 0)
        {
            int32_t nAttackIndex = m_pTarget->m_pCombatAI->GetActiveAttackIndex();
            CStyleDatabase* pStyleDb = &g_pGameEngine->m_pRules->m_pStyleTable->m_styleDb;
            if (nAttackIndex >= 0 &&
                nAttackIndex < pStyleDb->GetStyleMoves(m_pTarget->GetStyleContextId())->m_nMoveCount &&
                pStyleDb->GetStyleMoves(m_pTarget->GetStyleContextId())->GetMove(nAttackIndex)->m_nMoveType == 0x101)
            {
                float fChance = (float)m_nDefenseRating * 0.01f;
                if (RollChance(fChance)) {
                    if (m_fTargetDistance < 5.0f) {
                        if (!m_pOwner->HasModifier(0x1b) && RollChance(fChance)) {
                            *m_pStateFlagPtr = 0;
                            PerformEvadeAction(-2);
                        }
                        bReacted = 1;
                    } else if (m_fTargetDistance < 7.0f) {
                        *m_pStateFlagPtr = 0;
                        PerformBlockAction(3.0f);
                        bReacted = 1;
                    } else {
                        if (m_nCombatStance != 5) {
                            *m_pStateFlagPtr = 0;
                            PerformCounterApproach();
                        }
                        bReacted = 1;
                    }
                }
            }
        }
    }

    return bReacted;
}

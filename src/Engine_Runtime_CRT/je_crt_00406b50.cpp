// Function: je_crt_00406b50
// Address:  0x00406b50 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:22:56.455Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406b50
/*
 * Notes:
 * CCombatResolver::ResolveCounterExchange (0x00406b50, 179 B) is a __thiscall combat rule evaluator in the Aurora combat resolution subsystem that checks whether an attack triggers a defender counter-reaction or an attacker follow-up response based on style/state attribute bitmasks.
 * 
 * Parameters and layout:
 * - this (ecx): CCombatResolver* exposing GetActorAttribute(CCombatActor*, int) (0x004063c0) and FinalizeResolution(CCombatResolution*) (0x00406420).
 * - pAttacker (arg0), pDefender (arg1): CCombatActor* with m_nObjectId (+0x00) and m_nCombatData (+0x18).
 * - pResult (arg2): CCombatResolution* receiving m_nActorId (+0x00), m_nActionId (+0x04), m_nCombatData (+0x18), and m_nFlags (+0x1C).
 * 
 * Algorithm and edge cases:
 * - Evaluates nAttackerMask = GetActorAttribute(pAttacker, 12) and tests (nAttackerMask & GetActorAttribute(pDefender, 14)) != 0. If non-zero and GetActorAttribute(pDefender, 13) > 0, populates pResult from pDefender (action, object ID, combat data), calls FinalizeResolution(pResult), and returns 1.
 * - Otherwise evaluates nDefenderMask = GetActorAttribute(pDefender, 12) and tests (nDefenderMask & GetActorAttribute(pAttacker, 22)) != 0. If non-zero and GetActorAttribute(pAttacker, 21) > 0, populates pResult from pAttacker, calls FinalizeResolution(pResult), sets bit 0x2 in pResult->m_nFlags, and returns 1.
 * - Returns 0 if neither counter condition yields a positive action ID.
 * 
 * Compiler codegen:
 * - Storing nAttackerMask and nDefenderMask in separate locals before the bitwise AND checks reproduces MSVC 7.1's exact call sequencing, ebp/edi register reuse after pDefender dies, and test reg, eax operand order across all 77 instructions with zero stack frame (ret 0xc).
 */

#include "je_common.h"

struct CCombatActor {
    uint32_t m_nObjectId;      // +0x00
    uint8_t m_pad04[0x14];
    uint32_t m_nCombatData;    // +0x18
};

struct CCombatResolution {
    uint32_t m_nActorId;       // +0x00
    int m_nActionId;           // +0x04
    uint8_t m_pad08[0x10];
    uint32_t m_nCombatData;    // +0x18
    uint32_t m_nFlags;         // +0x1C
};

struct CCombatResolver {
    int GetActorAttribute(CCombatActor* pActor, int nAttrId);
    void FinalizeResolution(CCombatResolution* pResult);
    int ResolveCounterExchange(CCombatActor* pAttacker, CCombatActor* pDefender, CCombatResolution* pResult);
};

int CCombatResolver::ResolveCounterExchange(CCombatActor* pAttacker, CCombatActor* pDefender, CCombatResolution* pResult) {
    int nAttackerMask = GetActorAttribute(pAttacker, 12);
    if ((nAttackerMask & GetActorAttribute(pDefender, 14)) != 0) {
        int nAction = GetActorAttribute(pDefender, 13);
        if (nAction > 0) {
            pResult->m_nActionId = nAction;
            pResult->m_nActorId = pDefender->m_nObjectId;
            pResult->m_nCombatData = pDefender->m_nCombatData;
            FinalizeResolution(pResult);
            return 1;
        }
    }

    int nDefenderMask = GetActorAttribute(pDefender, 12);
    if ((nDefenderMask & GetActorAttribute(pAttacker, 22)) != 0) {
        int nAction = GetActorAttribute(pAttacker, 21);
        if (nAction > 0) {
            pResult->m_nActionId = nAction;
            pResult->m_nActorId = pAttacker->m_nObjectId;
            pResult->m_nCombatData = pAttacker->m_nCombatData;
            FinalizeResolution(pResult);
            pResult->m_nFlags |= 2;
            return 1;
        }
    }

    return 0;
}

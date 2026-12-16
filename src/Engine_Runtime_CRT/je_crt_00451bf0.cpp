// Function: je_crt_00451bf0
// Address:  0x00451bf0 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:53:33.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451bf0
/*
 * Notes:
 * Subsystem & Role: CCutsceneMoveSystem::RemoveCutsceneMove(int nIndex, int bSkipReaction, int bSelectNext) (VA 0x00451bf0, 226 bytes, Engine_Runtime_CRT.cpp / Combat & Cutscene Move Queue) removes a scheduled 64-byte CCutsceneStyleMove entry from the system's CExoArrayList, dispatches or cancels its reaction state, clears the defender's active cutscene move slot and target lock, re-indexes all subsequent active moves, deletes the array entry, and optionally advances to the next queued move.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX -> EDI; 3 stack args cleaned via ret 0xC: nIndex in [esp+0x4] -> EBX, bSkipReaction at [esp+0x8] / post-push [esp+0x14], bSelectNext at [esp+0xC] / post-push [esp+0x18]; returns void). Callee-saved registers EBX, ESI, EDI are preserved.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CCutsceneMoveSystem (+0x00 int m_nCount, +0x04 int m_nCapacity, +0x08 CCutsceneStyleMove* m_pMoves; stride 0x40 bytes, indexed via shl 6).
 * - CCutsceneStyleMove (0x40 bytes): +0x00 CCreature* m_pDefender, +0x04 CCreature* m_pAttacker, +0x0C int m_nMoveType (-10 / 0xFFFFFFF6 denotes special style cancellation), +0x2C int m_bActive.
 * - CCreature: +0x58C CTargetTracker m_targetTracker (SetTarget at 0x0046ff70), +0x620 CCombatState* m_pCombatState (ResetPendingAction at 0x00437900), +0x664 int m_nCutsceneMoveIndex.
 * - Callees: ExecuteReactionParameters (0x00451710, __stdcall taking CCutsceneStyleMove*), CCombatState::ResetPendingAction (0x00437900), CTargetTracker::SetTarget (0x0046ff70, taking by-value CObjectId initialized from g_nInvalidObjectId and bNotify=1), CExoArrayList64::DelIndex (0x004519d0), and CCutsceneMoveSystem::SelectNextMove (0x00451e40). Called by ExecuteNextCutsceneMove (0x00451ce0) and combat/AI teardown paths.
 * 
 * Edge Cases & Invariants: Out-of-range indices (nIndex < 0 or nIndex >= m_nCount) and null resolved slot pointers exit cleanly with no side effects. When bSkipReaction is zero, ExecuteReactionParameters(pMove) runs unconditionally; when non-zero, only m_nMoveType == -10 with a non-null attacker resets m_pCombatState. The trailing re-indexing loop only decrements m_nCutsceneMoveIndex on subsequent moves with m_bActive != 0 and a non-null defender, and guards DelIndex(nIndex) with m_nCount > nIndex in case a callback mutated the queue.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Rationale: Writing the caller's defensive guard if (nIndex < 0 || nIndex > m_nCount) return; immediately before inlined GetCutsceneMove(nIndex) (which checks nIndex < 0 || nIndex >= m_nCount) causes MSVC 7.1 /G7 to branch on nIndex < 0 first (jl L77), then materialize m_nCount into EAX (mov eax, [edi]) because both comparisons share the load (preventing cmp ebx, [edi] folding), and collapse nIndex > eax || nIndex >= eax into a single cmp ebx, eax; jge L77. Constructing CObjectId via MakeInvalidId() with its self-assignment-guarded copy constructor emits the exact cmp eax, ecx; je guard around g_nInvalidObjectId, while /G7 emits add DWORD PTR [eax+0x664], -1 and add ecx, 1 across all 80/80 instructions.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;

struct CObjectId {
    uint32_t m_nId;
    CObjectId() : m_nId(g_nInvalidObjectId) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CTargetTracker {
    void SetTarget(CObjectId targetId, int bNotify);
};

static inline CObjectId MakeInvalidId() {
    CObjectId id;
    return id;
}

struct CCombatState {
    void ResetPendingAction();
};

struct CCreature {
    uint8_t m_pad000[0x58c];
    CTargetTracker m_targetTracker;
    uint8_t m_pad58d[0x93];
    CCombatState* m_pCombatState;
    uint8_t m_pad624[0x40];
    int m_nCutsceneMoveIndex;
};

struct CCutsceneStyleMove {
    CCreature* m_pDefender;
    CCreature* m_pAttacker;
    uint32_t m_nReserved;
    int m_nMoveType;
    uint8_t m_pad10[0x1c];
    int m_bActive;
    uint8_t m_pad30[0x10];
};

struct CCutsceneMoveSystem {
    int m_nCount;
    int m_nCapacity;
    CCutsceneStyleMove* m_pMoves;

    CCutsceneStyleMove* GetCutsceneMove(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            return 0;
        }
        return &m_pMoves[nIndex];
    }

    void ExecuteReactionParameters(CCutsceneStyleMove* pMove);
    void DelIndex(int nIndex);
    void SelectNextMove();

    void RemoveCutsceneMove(int nIndex, int bSkipReaction, int bSelectNext);
};

void CCutsceneMoveSystem::RemoveCutsceneMove(int nIndex, int bSkipReaction, int bSelectNext) {
    if (nIndex < 0 || nIndex > m_nCount) {
        return;
    }

    CCutsceneStyleMove* pMove = GetCutsceneMove(nIndex);
    if (!pMove) {
        return;
    }

    if (!bSkipReaction) {
        ExecuteReactionParameters(pMove);
    } else if (pMove->m_nMoveType == -10 && pMove->m_pAttacker != 0) {
        pMove->m_pAttacker->m_pCombatState->ResetPendingAction();
    }

    if (pMove->m_pDefender != 0) {
        pMove->m_pDefender->m_nCutsceneMoveIndex = -1;
    }

    CCreature* pDefender = pMove->m_pDefender;
    if (pDefender != 0) {
        pDefender->m_targetTracker.SetTarget(MakeInvalidId(), 1);
    }

    for (int i = nIndex + 1; i < m_nCount; ++i) {
        CCutsceneStyleMove* pNext = GetCutsceneMove(i);
        if (pNext && pNext->m_bActive != 0 && pNext->m_pDefender != 0) {
            pNext->m_pDefender->m_nCutsceneMoveIndex--;
        }
    }

    if (m_nCount > nIndex) {
        DelIndex(nIndex);
    }

    if (bSelectNext) {
        SelectNextMove();
    }
}

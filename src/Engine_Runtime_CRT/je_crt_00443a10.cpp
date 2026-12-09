// Function: je_crt_00443a10
// Address:  0x00443a10 (879 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:43:22.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00443a10
/*
 * Notes:
 * CCombatStateMachine::CanPerformAction (VA 0x00443a10, 879 bytes, Engine_Runtime_CRT.cpp) evaluates whether a creature's combat state machine can transition into a requested combat action, resolving status-effect interrupts, knockdown/stagger overrides, combo chaining, and counter-attack cancellation.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CCombatStateMachine*` holding `m_pCreature` (+0x00), `m_nComboDepth` (+0x04), `m_bCanChain` (+0x08), embedded `CCombatMoveQueue m_moveQueue` (+0x14, 11 x 0x40-byte `CCombatMove` slots with `m_nMoveType` at +0x20, `m_bFlag28` at +0x28, and `m_nCurrentIndex` at +0x2c4 / `this+0x2d8`), and `m_bActionCancelled` (+0x334).
 * - `nAction` (`int`, stack +0x04): requested combat action ID (`0` basic attack, `1..2` special, `4` recovery/override, `5..8` directional/evade, `0xa..0xc` stance/block/cancel, `0xe` unconditional bypass, `0x10` aerial/special).
 * - `bForceChain` (`int`, stack +0x08): allows chaining action `0` when `m_nComboDepth > 0` and `m_bCanChain != 0`.
 * 
 * Algorithm & Side Effects:
 * 1. Action `0xe` returns `1` immediately. Rejects (`0`) if `HasEffect(1)` is active unless `nAction == 4`.
 * 2. If the active queued move has `m_nMoveType == 0xc`, rejects non-player creatures unless `nAction == 4`; otherwise cancels the current move (`CancelCurrentMove(1, 0)`) and sets `m_bActionCancelled = 1`.
 * 3. If `nAction == 0xc` and the creature is not knocked down (`!HasEffect(9) && !HasEffect(8)`), cancels the current move and returns `1`.
 * 4. Strips conflicting status effects (`6`, `7`, `0x1b`, `0x18`) via `RemoveEffect(id, 0, -1, 0x40000000)` when `!IsActionLocked()` (returning `0` if effect `0x18` is locked).
 * 5. Enforces combo chaining for `nAction == 0`, allows recovery/evade actions `{4,5,6,7,8}` while knocked down, and rejects disabled creatures (`IsDisabled()`).
 * 6. For action `0xb`, handles counter-attack (`HasEffect(0x2f)` when current move != `0xb`) by clearing `m_moveQueue`, notifying `CCombatManager::m_pTracker->NotifyCounter(oid)`, and calling `OnCounterSuccess()`; if locked, sets combat flag `3` and cancels the move with `(0, 1)` or `(1, 0)` based on `m_nMoveType == 0x11 || m_bFlag28 != 0`.
 * 7. Validates remaining effect `6`, `7`, and `0x1b` allowlists, clears `m_bActionCancelled = 0`, and returns `1`.
 * 
 * Compiler Codegen Notes:
 * The `CObjectId` copy constructor's `if (this != &other)` check reproduces both self-assignment guards when materializing `oid` and passing it by value to `NotifyCounter`, and caching `CCombatManager* pMgr = g_pApp->m_pCombatManager` matches the exact register order across all 302 instructions with zero stack frame.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    inline CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CCreature {
    uint8_t m_pad00[0x8];
    CObjectId m_oidObject;

    inline CObjectId GetObjectId() const {
        return m_oidObject;
    }

    int HasEffect(int nEffectId);
    void RemoveEffect(int nEffectId, int nParam1, int nParam2, int nFlags);
    int IsDisabled();

    __forceinline bool IsKnockedDown() {
        return HasEffect(9) || HasEffect(8);
    }
};

struct CGameWorld {
    CCreature* GetPlayerCreature();
};

struct CCombatTracker {
    void NotifyCounter(CObjectId oid);
};

struct CCombatManager {
    uint8_t m_pad00[0x10];
    CCombatTracker* m_pTracker;
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
    uint8_t m_padA4[0x8];
    CCombatManager* m_pCombatManager;
};

extern CAppBase* g_pApp;

struct CCombatMove {
    uint8_t m_pad00[0x20];
    int m_nMoveType;
    uint8_t m_pad24[0x4];
    int m_bFlag28;
    uint8_t m_pad2c[0x14];
};

struct CCombatMoveQueue {
    CCombatMove m_aMoves[11];
    uint8_t m_pad2c0[0x4];
    int m_nCurrentIndex;

    void Clear();

    inline CCombatMove* GetCurrentMove() {
        return &m_aMoves[m_nCurrentIndex];
    }
};

class CCombatStateMachine {
public:
    CCreature* m_pCreature;
    int m_nComboDepth;
    int m_bCanChain;
    uint8_t m_pad0c[0x8];
    CCombatMoveQueue m_moveQueue;
    uint8_t m_pad2dc[0x58];
    int m_bActionCancelled;

    void CancelCurrentMove(int bFlag1, int bFlag2);
    int IsActionLocked();
    void SetCombatFlag(int nFlag);
    void OnCounterSuccess();

    int CanPerformAction(int nAction, int bForceChain);
};

int CCombatStateMachine::CanPerformAction(int nAction, int bForceChain) {
    if (nAction == 0xe) {
        return 1;
    }

    if (m_pCreature->HasEffect(1) && nAction != 4) {
        return 0;
    }

    if (m_moveQueue.GetCurrentMove()->m_nMoveType == 0xc) {
        if (m_pCreature != g_pApp->m_pWorld->GetPlayerCreature() && nAction != 4) {
            return 0;
        }
        CancelCurrentMove(1, 0);
        m_bActionCancelled = 1;
    }

    if (nAction == 0xc) {
        if (!m_pCreature->IsKnockedDown()) {
            CancelCurrentMove(1, 0);
            return 1;
        }
    }

    if (m_pCreature->HasEffect(6) && nAction != 1) {
        if (!IsActionLocked()) {
            m_pCreature->RemoveEffect(6, 0, -1, 0x40000000);
        }
    }

    if (m_pCreature->HasEffect(7) &&
        nAction != 6 && nAction != 5 && nAction != 8 && nAction != 7 && nAction != 0x10) {
        if (!IsActionLocked()) {
            m_pCreature->RemoveEffect(7, 0, -1, 0x40000000);
        }
    }

    if (m_pCreature->HasEffect(0x1b) && nAction != 0xb) {
        if (!IsActionLocked()) {
            m_pCreature->RemoveEffect(0x1b, 0, -1, 0x40000000);
        }
    }

    if (m_pCreature->HasEffect(0x18) && nAction != 0xa) {
        if (IsActionLocked()) {
            return 0;
        }
        m_pCreature->RemoveEffect(0x18, 0, -1, 0x40000000);
    }

    if (m_nComboDepth > 0 && nAction == 0) {
        if (!bForceChain || !m_bCanChain) {
            return 0;
        }
    }

    if (m_pCreature->IsKnockedDown()) {
        if (nAction == 4 || nAction == 6 || nAction == 5 || nAction == 7 || nAction == 8) {
            m_bActionCancelled = 0;
            return 1;
        }
    }

    if (m_pCreature->IsDisabled()) {
        return 0;
    }

    if (nAction == 0xb) {
        if (m_pCreature->HasEffect(0x2f) && m_moveQueue.GetCurrentMove()->m_nMoveType != 0xb) {
            if (!m_pCreature->IsKnockedDown()) {
                m_moveQueue.Clear();
                CObjectId oid = m_pCreature->GetObjectId();
                CCombatManager* pMgr = g_pApp->m_pCombatManager;
                pMgr->m_pTracker->NotifyCounter(oid);
                OnCounterSuccess();
            }
            return 1;
        }

        if (IsActionLocked()) {
            SetCombatFlag(3);
            if (m_moveQueue.GetCurrentMove()->m_nMoveType != 0x11 &&
                m_moveQueue.GetCurrentMove()->m_bFlag28 == 0) {
                CancelCurrentMove(0, 1);
                return 1;
            }
            CancelCurrentMove(1, 0);
            return 1;
        }

        m_bActionCancelled = 0;
        return 1;
    }

    if (nAction == 6 || nAction == 5 || nAction == 0x10) {
        if (m_pCreature->HasEffect(7)) {
            m_bActionCancelled = 0;
            return 1;
        }
    }

    if (m_pCreature->HasEffect(0x1b)) {
        return 0;
    }

    if (m_pCreature->HasEffect(6)) {
        if (nAction == 1 || nAction == 2 || nAction == 4 || nAction == 8 || nAction == 7) {
            m_bActionCancelled = 0;
            return 1;
        }
    }

    if (m_pCreature->HasEffect(7)) {
        if (nAction == 8 || nAction == 7) {
            m_bActionCancelled = 0;
            return 1;
        }
    }

    if (m_pCreature->HasEffect(6) || m_pCreature->HasEffect(7)) {
        return 0;
    }

    m_bActionCancelled = 0;
    return 1;
}

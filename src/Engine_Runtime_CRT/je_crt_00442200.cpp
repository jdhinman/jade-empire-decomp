// Function: je_crt_00442200
// Address:  0x00442200 (356 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:01:19.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00442200
/*
 * Notes:
 * CCombatController::UpdatePendingAction dispatches the active entry at the head of a creature combat action queue once it reaches ready state 14 (`0x0e`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`CCombatController*`, in `ecx`/`edi`): holds `m_pOwner` (`CGameCreature*`) at `+0x00` and embedded `CCombatActionQueue m_ActionQueue` at `+0x14`.
 * - `CCombatActionQueue`: contains an 11-slot array of 64-byte `SCombatAction` entries at `+0x00` and `m_nCurrentIndex` at `+0x2c4` (`this + 0x2d8`). Each `SCombatAction` stores `m_nType` (`+0x00`), `m_nParam1` (`+0x04`), `m_nParam2` (`+0x08`), `m_nByteParam` (`+0x0c`), `m_nParam4` (`+0x10`), and `m_nState` (`+0x20`).
 * - `CGameCreature`: stores `CObjectId m_oidSelf` at `+0x08` and embedded `CCombatStats m_CombatStats` at `+0x528`.
 * 
 * Algorithm & Side Effects:
 * Returns immediately if the current queued action state is not 14. Otherwise switches on `m_nType` (0..4 via 5-entry jump table):
 * - `case 4`: invokes `TriggerAnimation("ignore", 0)`.
 * - `case 0`: advances `m_ActionQueue`.
 * - `case 1`: if the owner lacks combat states 9 and 8, advances the queue, copies `m_pOwner->m_oidSelf` into a local `CObjectId`, notifies `g_pAppManager->m_pServer->m_pCombatManager`, and resets combo state.
 * - `case 2`: calls `ExecuteCombatMove(m_nParam2, m_nByteParam, m_nParam1, 0)`.
 * - `case 3`: applies style effect `(unsigned short)m_nParam1` with `m_nParam4` on `m_pOwner->m_CombatStats`, sets combat flag 1, and triggers event 44 with duration `2.0f`.
 * 
 * Codegen Notes:
 * Using `CObjectId(const CObjectId&)` with self-copy check, a local `CObjectId oid`, and caching `CServerExoAppInternal* pServer` before `NotifyCombatAction(oid)` reproduces the 4-byte stack frame, jump table, and all 118 instructions exactly.
 */

class CObjectId {
public:
    unsigned long m_nId;

    CObjectId() : m_nId(0x7f000000) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCombatStats {
public:
    void ApplyStyleEffect(unsigned short nEffectId, unsigned long nTarget, int nArg3, int nArg4, int nArg5);
};

class CGameCreature {
public:
    int m_nPad0[2];
    CObjectId m_oidSelf;
    int m_nPadC[327];
    CCombatStats m_CombatStats;

    int HasCombatState(int nState);
    void SetCombatFlag(int nFlag);
    void TriggerCombatEvent(int nEvent, int nArg2, int nArg3, float fDuration);
};

class CCombatManager {
public:
    void NotifyCombatAction(CObjectId oidCreature);
};

class CServerExoAppInternal {
public:
    int m_nPad0[4];
    CCombatManager* m_pCombatManager;
};

class CAppManager {
public:
    int m_nPad0[43];
    CServerExoAppInternal* m_pServer;
};

extern CAppManager* g_pAppManager;

struct SCombatAction {
    int m_nType;
    unsigned long m_nParam1;
    unsigned long m_nParam2;
    unsigned char m_nByteParam;
    unsigned char m_nPadD[3];
    unsigned long m_nParam4;
    int m_nPad14[3];
    int m_nState;
    int m_nPad24[7];
};

class CCombatActionQueue {
public:
    SCombatAction m_aActions[11];
    int m_nCount;
    int m_nCurrentIndex;

    SCombatAction& GetCurrent() { return m_aActions[m_nCurrentIndex]; }
    void Advance();
};

class CCombatController {
public:
    CGameCreature* m_pOwner;
    int m_nPad4[4];
    CCombatActionQueue m_ActionQueue;

    void TriggerAnimation(const char* szAnim, int nFlag);
    void ResetComboState();
    void ExecuteCombatMove(unsigned long nParam2, unsigned char nByteParam, unsigned long nParam1, int nFlag);
    void UpdatePendingAction();
};

void CCombatController::UpdatePendingAction() {
    if (m_ActionQueue.GetCurrent().m_nState != 14) {
        return;
    }

    switch (m_ActionQueue.GetCurrent().m_nType) {
    case 4:
        TriggerAnimation("ignore", 0);
        break;
    case 0:
        m_ActionQueue.Advance();
        break;
    case 1:
    {
        CGameCreature* pOwner = m_pOwner;
        if (!pOwner->HasCombatState(9) && !pOwner->HasCombatState(8)) {
            m_ActionQueue.Advance();
            CObjectId oid(m_pOwner->m_oidSelf);
            CServerExoAppInternal* pServer = g_pAppManager->m_pServer;
            pServer->m_pCombatManager->NotifyCombatAction(oid);
            ResetComboState();
        }
        break;
    }
    case 2:
        ExecuteCombatMove(
            m_ActionQueue.GetCurrent().m_nParam2,
            m_ActionQueue.GetCurrent().m_nByteParam,
            m_ActionQueue.GetCurrent().m_nParam1,
            0);
        break;
    case 3:
        m_pOwner->m_CombatStats.ApplyStyleEffect(
            (unsigned short)m_ActionQueue.GetCurrent().m_nParam1,
            m_ActionQueue.GetCurrent().m_nParam4,
            0, 0, 0);
        m_pOwner->SetCombatFlag(1);
        m_pOwner->TriggerCombatEvent(44, 1, -1, 2.0f);
        break;
    }
}

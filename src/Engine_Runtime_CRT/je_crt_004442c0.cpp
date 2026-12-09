// Function: je_crt_004442c0
// Address:  0x004442c0 (514 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:55:08.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004442c0
/*
 * Notes:
 * CCombatSystem::QueueAttack(int nAttackId, int nMoveCategory, int nDelay, int bKeepGuard) validates creature combat state, handles interruption of any queued pending attack, and enqueues a new CCombatAction into the combat action queue.
 * 
 * Key struct layouts:
 * - CCombatSystem: +0x00 CCombatCreature* m_pCreature; +0x14 CCombatActionQueue m_actionQueue (m_aActions[11] of 0x40-byte CCombatAction entries, +0x2c4 int m_nCurrentIndex).
 * - CCombatAction (0x40 bytes): +0x00 m_nAttackId, +0x08 m_nStyleId, +0x0c uint8_t m_nSubStyle, +0x10 float m_fSpeed, +0x20 m_nMoveCategory, +0x30 m_bQueuedByPlayer.
 * - CCombatCreature: vtable +0x28 IsPlayer(), +0x11c GetActiveStyleId(), +0x124 GetActiveSubStyle(); +0x524 CCombatData* (+0x64 m_bCanAttack); +0x574 CAnimState* (+0x00 m_nState); +0x620 CStatusComponent*.
 * 
 * Algorithm & side effects:
 * 1. Early-outs if status 3 is active, m_pCombatData->m_bCanAttack is zero, state 0x5e is set, or the active queue entry (when m_nAttackId != -1) is uninterruptible per CGameRules::IsUninterruptibleAttack().
 * 2. Searches m_actionQueue for a pending slot of type 2. If found and nDelay <= 0, records its attack ID, sets bHasPending = 1, and calls CancelPendingMove(); if not found, calls ClearMoveState().
 * 3. If the creature is not blocked by states 7 (unless anim state == 0x1b), 0x18, or 1:
 *    - If bHasPending and nMoveCategory != 0xd, notifies CStyleTable::NotifyAttackCancelled() instead of enqueueing.
 *    - Otherwise constructs a CCombatAction on the stack, clears actions when not in state 0x1b, resets CStyleTable::m_nPlayerTimer to 200 (0xc8) for the player, sets combat flag 6 (duration 2.0f), fills attack ID, active style/substyle, category, and player flag, calls EnqueueAction(&action, 0), and notifies cancellation while forcing bKeepGuard = 1 when bHasPending && nMoveCategory == 0xd.
 * 4. Updates combat flag 6 on exit with enable = (bKeepGuard == 0).
 * 
 * Compiler notes:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /GS). CCombatAction uses natural alignment after uint8_t m_nSubStyle (no byte array) to avoid triggering a /GS stack cookie. Inline getters CCombatActionQueue::GetCurrentAttackId/GetCurrentStyleId and CAppManager::GetRules match the exact edi queue-base register allocation and argument evaluation order.
 */

#include "je_common.h"

struct CCombatAction {
    int m_nAttackId;          // +0x00
    int m_nField04;           // +0x04
    uint32_t m_nStyleId;      // +0x08
    uint8_t m_nSubStyle;      // +0x0c (padded to 0x10 by float alignment)
    float m_fSpeed;           // +0x10
    int m_nField14;           // +0x14
    int m_nField18;           // +0x18
    int m_nField1C;           // +0x1c
    int m_nMoveCategory;      // +0x20
    int m_nField24;           // +0x24
    int m_nField28;           // +0x28
    int m_nField2C;           // +0x2c
    int m_bQueuedByPlayer;    // +0x30
    int m_nField34;           // +0x34
    int m_nField38;           // +0x38
    int m_nField3C;           // +0x3c

    CCombatAction();
};

struct CCombatActionQueue {
    CCombatAction m_aActions[11]; // +0x000 (0x2c0 bytes)
    int m_nField2C0;              // +0x2c0
    int m_nCurrentIndex;          // +0x2c4

    int FindActionSlot(int nType);
    int GetCurrentAttackId() { return m_aActions[m_nCurrentIndex].m_nAttackId; }
    uint32_t GetCurrentStyleId() { return m_aActions[m_nCurrentIndex].m_nStyleId; }
};

struct CStatusComponent {
    int CheckStatus(int nStatus);
};

struct CCombatData {
    unsigned char m_pad00[0x64];
    int m_bCanAttack;
};

struct CAnimState {
    int m_nState;
};

struct CCombatCreature {
    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual int IsPlayer();          // +0x28
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual uint32_t GetActiveStyleId();  // +0x11c
    virtual void VFunc120();
    virtual uint8_t GetActiveSubStyle();  // +0x124

    unsigned char m_pad04[0x520];
    CCombatData* m_pCombatData;           // +0x524
    unsigned char m_pad528[0x4c];
    CAnimState* m_pAnimState;             // +0x574
    unsigned char m_pad578[0xa8];
    CStatusComponent* m_pStatus;          // +0x620

    int HasState(int nState);
    void CancelPendingMove();
    void ClearMoveState();
    void SetCombatFlag(int nFlag, int bEnable, int nParam, float fDuration);
};

struct CStyleTable {
    unsigned char m_pad00[0x08];
    int m_nPlayerTimer;

    void NotifyAttackCancelled(int nAttackId, CCombatCreature* pCreature);
};

struct CGameRules {
    unsigned char m_pad00[0x0c];
    CStyleTable* m_pStyleTable;

    int IsUninterruptibleAttack(int nAttackId, uint32_t nStyleId);
};

struct CAppManager {
    unsigned char m_pad00[0xac];
    CGameRules* m_pRules;

    CGameRules* GetRules() { return m_pRules; }
};

extern CAppManager* g_pAppManager;

struct CCombatSystem {
    CCombatCreature* m_pCreature;         // +0x00
    unsigned char m_pad04[0x10];
    CCombatActionQueue m_actionQueue;     // +0x14

    void ClearActions(int bFlag1, int bFlag2);
    void EnqueueAction(CCombatAction* pAction, int bForce);
    void QueueAttack(int nAttackId, int nMoveCategory, int nDelay, int bKeepGuard);
};

void CCombatSystem::QueueAttack(int nAttackId, int nMoveCategory, int nDelay, int bKeepGuard) {
    int bHasPending = 0;
    int nPendingAttackId = -1;

    if (m_pCreature->m_pStatus->CheckStatus(3) != 0) {
        return;
    }
    if (m_pCreature->m_pCombatData->m_bCanAttack == 0) {
        return;
    }
    if (m_pCreature->HasState(0x5e) != 0) {
        return;
    }

    if (m_actionQueue.GetCurrentAttackId() != -1) {
        if (g_pAppManager->GetRules()->IsUninterruptibleAttack(
                m_actionQueue.GetCurrentAttackId(),
                m_actionQueue.GetCurrentStyleId())) {
            return;
        }
    }

    int nSlot = m_actionQueue.FindActionSlot(2);
    if (nSlot != -1) {
        if (nDelay <= 0) {
            nPendingAttackId = m_actionQueue.m_aActions[nSlot].m_nAttackId;
            bHasPending = 1;
            m_pCreature->CancelPendingMove();
        }
    } else {
        m_pCreature->ClearMoveState();
    }

    if ((!m_pCreature->HasState(7) || m_pCreature->m_pAnimState->m_nState == 0x1b)
        && !m_pCreature->HasState(0x18)
        && !m_pCreature->HasState(1)) {
        if (bHasPending && nMoveCategory != 0xd) {
            g_pAppManager->m_pRules->m_pStyleTable->NotifyAttackCancelled(nPendingAttackId, m_pCreature);
        } else {
            CCombatAction action;
            if (!m_pCreature->HasState(0x1b)) {
                ClearActions(1, 0);
            }
            if (m_pCreature->IsPlayer()) {
                g_pAppManager->m_pRules->m_pStyleTable->m_nPlayerTimer = 0xc8;
            }
            m_pCreature->SetCombatFlag(6, 1, -1, 2.0f);

            action.m_nAttackId = nAttackId;
            action.m_nStyleId = m_pCreature->GetActiveStyleId();
            action.m_nSubStyle = m_pCreature->GetActiveSubStyle();
            action.m_bQueuedByPlayer = 1;
            action.m_nMoveCategory = nMoveCategory;
            EnqueueAction(&action, 0);

            if (bHasPending && nMoveCategory == 0xd) {
                g_pAppManager->m_pRules->m_pStyleTable->NotifyAttackCancelled(nPendingAttackId, m_pCreature);
                bKeepGuard = 1;
            }
        }
    }

    m_pCreature->SetCombatFlag(6, bKeepGuard == 0, -1, 2.0f);
}

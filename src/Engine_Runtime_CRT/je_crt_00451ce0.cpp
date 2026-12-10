// Function: je_crt_00451ce0
// Address:  0x00451ce0 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:52:18.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451ce0
/*
 * Notes:
 * CAttackTicketManager::StartAttackTicket (0x00451ce0, 337 B, Engine_Runtime_CRT.cpp) initiates a queued AI combat attack ticket from the manager's 0x40-byte SAttackTicket array (m_pTickets at +0x08, bounded by m_nMaxTickets at +0x00).
 * 
 * Parameters and key fields:
 * - nIndex (int): ticket slot index; if out of bounds (< 0 or >= m_nMaxTickets), or if &m_pTickets[nIndex] or pTicket->m_pAttacker (+0x00) is null, falls through to CancelTicket(nIndex, 1, 1) and returns.
 * - bUseExtraParam (int): when non-zero, forwards pTicket->m_nExtraParam (+0x24) as the fourth argument to CCombatRuleDispatcher::ExecuteAttack; otherwise passes 0.
 * - SAttackTicket layout (0x40 bytes): m_pAttacker (+0x00), m_pTarget (+0x04), m_nAttackId (+0x08), m_nStyleType (+0x0C), m_bPending (+0x20), m_nExtraParam (+0x24), m_bActive (+0x2C).
 * - CGameCreature fields: m_pAI (+0x358), m_nActiveTicketIndex (+0x664), m_bDeferExecution (+0x668), virtual GetCombatParam (+0x11C) and GetCombatSubFlag (+0x124).
 * 
 * Algorithm & side effects:
 * 1. Validates attacker conditions via HasCondition(9) and HasCondition(8), and checks pTarget->IsInSpecialMove() when pTarget is non-null; if any disqualifier holds, cancels the ticket immediately via CancelTicket(nIndex, 1, 1).
 * 2. For special style type -10 (0xFFFFFFF6) with a non-null target, constructs a 0x40-byte stack SAttackEvent (m_nEventType = 0x4A at +0x00, m_nActorParam at +0x08, m_bSubFlag at +0x0C, m_nPriority = 2 at +0x20) and queues it to pTarget->m_pAI->QueueEvent(&ev, 0).
 * 3. Marks pAttacker->m_nActiveTicketIndex = nIndex and pTicket->m_bActive = 1. If the attacker's AI controller is busy or m_bDeferExecution is set, marks pTicket->m_bPending = 1 and defers dispatch.
 * 4. Otherwise dispatches g_pAppManager->m_pCombat->m_pDispatcher->ExecuteAttack(m_nAttackId, m_pAttacker, m_pTarget, param).
 * 
 * Compiler codegen details:
 * - Avoiding byte arrays inside SAttackEvent prevents MSVC 7.1 /GS from inserting a stack security cookie, matching sub esp, 0x44.
 * - Storing the three-way cancel predicate in a local bool bCancel keeps the CancelTicket early-exit block inline at L35, while writing explicit if (!bUseExtraParam) / else calls lets MSVC share the ExecuteAttack call tail via a single push/jmp branch.
 */

struct SAttackEvent {
    int m_nEventType;       // 0x00
    uint32_t m_pad04;       // 0x04
    uint32_t m_nActorParam; // 0x08
    uint8_t m_bSubFlag;     // 0x0C
    uint8_t m_pad0D;
    uint16_t m_pad0E;
    uint32_t m_pad10[4];
    int m_nPriority;        // 0x20
    uint32_t m_pad24[(0x40 - 0x24) / 4];

    SAttackEvent();
};

class CCreatureAIController {
public:
    void QueueEvent(SAttackEvent* pEvent, int nFlag);
    int IsBusy();
};

class CGameCreature {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual void Unused70();
    virtual uint32_t GetCombatParam();  // +0x11C (slot 71)
    virtual void Unused72();
    virtual uint8_t GetCombatSubFlag(); // +0x124 (slot 73)

    uint32_t m_pad04[(0x358 - 0x04) / 4];
    CCreatureAIController* m_pAI; // 0x358
    uint32_t m_pad35C[(0x664 - 0x35C) / 4];
    int m_nActiveTicketIndex;     // 0x664
    int m_bDeferExecution;        // 0x668

    int HasCondition(int nConditionId);
    int IsInSpecialMove();
};

class CCombatRuleDispatcher {
public:
    void ExecuteAttack(int nAttackId, CGameCreature* pAttacker, CGameCreature* pTarget, int nExtraParam);
};

class CCombatSubsystem {
public:
    uint32_t m_pad00[3];
    CCombatRuleDispatcher* m_pDispatcher; // 0x0C
};

class CAppManager {
public:
    uint32_t m_pad00[0xAC / 4];
    CCombatSubsystem* m_pCombat; // 0xAC
};

extern CAppManager* g_pAppManager;

struct SAttackTicket {
    CGameCreature* m_pAttacker; // 0x00
    CGameCreature* m_pTarget;   // 0x04
    int m_nAttackId;            // 0x08
    int m_nStyleType;           // 0x0C
    uint32_t m_pad10[4];
    int m_bPending;             // 0x20
    int m_nExtraParam;          // 0x24
    uint32_t m_pad28;
    int m_bActive;              // 0x2C
    uint32_t m_pad30[4];        // total size = 0x40
};

class CAttackTicketManager {
public:
    int m_nMaxTickets;          // 0x00
    uint32_t m_pad04;
    SAttackTicket* m_pTickets;  // 0x08

    void CancelTicket(int nIndex, int bNotify, int bRelease);
    void StartAttackTicket(int nIndex, int bUseExtraParam);
};

void CAttackTicketManager::StartAttackTicket(int nIndex, int bUseExtraParam)
{
    if (nIndex >= 0 && nIndex < m_nMaxTickets) {
        SAttackTicket* pTicket = &m_pTickets[nIndex];
        if (pTicket != 0) {
            CGameCreature* pAttacker = pTicket->m_pAttacker;
            if (pAttacker != 0) {
                CGameCreature* pTarget = pTicket->m_pTarget;
                bool bCancel = pAttacker->HasCondition(9) || pAttacker->HasCondition(8) || (pTarget != 0 && pTarget->IsInSpecialMove());
                if (bCancel) {
                    CancelTicket(nIndex, 1, 1);
                } else {
                    if (pTicket->m_nStyleType == -10 && pTarget != 0) {
                        SAttackEvent ev;
                        ev.m_nEventType = 0x4A;
                        ev.m_nActorParam = pTarget->GetCombatParam();
                        ev.m_bSubFlag = pTarget->GetCombatSubFlag();
                        ev.m_nPriority = 2;
                        pTarget->m_pAI->QueueEvent(&ev, 0);
                    }

                    pAttacker->m_nActiveTicketIndex = nIndex;
                    pTicket->m_bActive = 1;

                    if ((pAttacker->m_pAI != 0 && pAttacker->m_pAI->IsBusy()) || pAttacker->m_bDeferExecution != 0) {
                        pTicket->m_bPending = 1;
                    } else {
                        if (!bUseExtraParam) {
                            g_pAppManager->m_pCombat->m_pDispatcher->ExecuteAttack(pTicket->m_nAttackId, pTicket->m_pAttacker, pTicket->m_pTarget, 0);
                        } else {
                            g_pAppManager->m_pCombat->m_pDispatcher->ExecuteAttack(pTicket->m_nAttackId, pTicket->m_pAttacker, pTicket->m_pTarget, pTicket->m_nExtraParam);
                        }
                    }
                }
                return;
            }
        }
    }
    CancelTicket(nIndex, 1, 1);
}

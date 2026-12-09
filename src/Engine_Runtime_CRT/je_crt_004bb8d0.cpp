// Function: je_crt_004bb8d0
// Address:  0x004bb8d0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:11:59.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bb8d0
/*
 * Notes:
 * CCreature::IsActionBlocked (0x004bb8d0, 171 bytes, __thiscall, 1 stack arg, ret 0x4) evaluates five conditions (party flag, combat flag, object flag bit 0x20, optional charge limit, and active module cutscene input-blocking) to determine whether the creature is currently blocked from performing an action.
 * 
 * Parameters & object layout:
 * - bCheckCharge (int, [esp+4]): when non-zero, also checks whether m_nCurrentCharge >= GetMaxCharge().
 * - CCreature:
 *   - vtable slot 10 (+0x28): virtual int IsPlayerControlled().
 *   - +0x04: uint8_t m_nObjectFlags (bit 0x20 blocks action).
 *   - +0x4C8: int m_nCurrentCharge; GetMaxCharge() (0x00404e40); HasChargeCondition() (0x004b8920).
 *   - +0x550: CPartyState* m_pPartyState (HasFlag(1) at 0x004fc7f0).
 *   - +0x620: CCombatController* m_pCombat (HasCombatFlag(2) at 0x004382f0).
 * - CModule (via g_pGameApp->GetServer()->GetModule() at 0x00424700): CCutsceneState* m_pCutscene (+0x117C), int m_bBlockInput (+0x50).
 * 
 * Algorithm & side effects:
 * - Returns 1 if any of the following hold (evaluated in order):
 *   1. m_pPartyState->HasFlag(1)
 *   2. m_pCombat->HasCombatFlag(2)
 *   3. (m_nObjectFlags & 0x20) != 0
 *   4. bCheckCharge != 0 && m_nCurrentCharge >= GetMaxCharge()
 *   5. (IsPlayerControlled() || (HasChargeCondition() && GetMaxCharge() > 0)) && m_pCutscene != NULL && m_pCutscene->m_bBlockInput != 0
 * - Otherwise returns 0.
 * 
 * Compiler codegen:
 * - Writing the five conditions as an `if / else if` chain each assigning `bBlocked = 1` causes MSVC 7.1 to merge all five true branches onto a single `mov edi, 1` falling through to `mov eax, edi; pop edi; pop esi; ret 0x4` rather than tail-duplicating `mov eax, 1`.
 */

#include "je_common.h"

struct CCutsceneState {
    uint8_t m_pad00[0x50];
    int m_bBlockInput; // +0x50
};

struct CModule {
    uint8_t m_pad00[0x117C];
    CCutsceneState* m_pCutscene; // +0x117C
};

struct CGameServer {
    CModule* GetModule();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer; // +0xA0

    CGameServer* GetServer() { return m_pServer; }
};

extern CGameApp* g_pGameApp;

struct CPartyState {
    int HasFlag(int nFlag);
};

struct CCombatController {
    int HasCombatFlag(int nFlag);
};

struct CCreature {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual int IsPlayerControlled(); // +0x28 (slot 10)

    uint8_t m_nObjectFlags;           // +0x04
    uint8_t m_pad05[0x4C3];
    int m_nCurrentCharge;             // +0x4C8
    uint8_t m_pad4CC[0x84];
    CPartyState* m_pPartyState;       // +0x550
    uint8_t m_pad554[0xCC];
    CCombatController* m_pCombat;     // +0x620

    int GetMaxCharge();
    int HasChargeCondition();
    int IsActionBlocked(int bCheckCharge);
};

int CCreature::IsActionBlocked(int bCheckCharge) {
    int bBlocked = 0;
    if (m_pPartyState->HasFlag(1)) {
        bBlocked = 1;
    } else if (m_pCombat->HasCombatFlag(2)) {
        bBlocked = 1;
    } else if ((m_nObjectFlags & 0x20) != 0) {
        bBlocked = 1;
    } else if (bCheckCharge != 0 && m_nCurrentCharge >= GetMaxCharge()) {
        bBlocked = 1;
    } else if ((IsPlayerControlled() || (HasChargeCondition() && GetMaxCharge() > 0)) &&
               g_pGameApp->GetServer()->GetModule()->m_pCutscene != 0 &&
               g_pGameApp->GetServer()->GetModule()->m_pCutscene->m_bBlockInput != 0) {
        bBlocked = 1;
    }
    return bBlocked;
}

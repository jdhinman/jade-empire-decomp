// Function: je_crt_00434010
// Address:  0x00434010 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:24:01.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00434010
/*
 * Notes:
 * CPartyManager::RefreshPartyMembers (0x00434010, 165 bytes, __thiscall, 1 stack arg, ret 0x4) iterates through all active module party members, notifies the application controller with each member's object ID, and optionally resets active animation controllers.
 * 
 * Parameters & object layout:
 * - bResetAnim: integer flag; when non-zero, resets any member animation state that has an active controller.
 * - g_pGameApp: CGameServer* m_pServer at +0xA0; NotifyPartyUpdate(CObjectID) accepts a 4-byte CObjectID by value.
 * - CModule: CPartyTable* m_pPartyTable at +0x550 (GetNumMembers(1), GetMember(i, 0)).
 * - CPartyMember: CObjectID m_oidObject at +0x08, CAnimState* m_pAnimState at +0x1B8.
 * - CAnimState: m_pController pointer at +0x00, ResetAnimation(int) method.
 * 
 * Algorithm & side effects:
 * 1. Retrieves the active module via g_pGameApp->m_pServer->GetModule().
 * 2. Loops i from 0 while i < pModule->m_pPartyTable->GetNumMembers(1), re-querying the member count at each iteration.
 * 3. Fetches pMember = GetMember(i, 0); if non-NULL and pMember->m_pAnimState is non-NULL, re-fetches GetMember(i, 0)->m_oidObject and passes it by value to g_pGameApp->NotifyPartyUpdate.
 * 4. If bResetAnim != 0 and pMember->m_pAnimState->m_pController != NULL, calls ResetAnimation(0).
 * 
 * Compiler codegen:
 * - CObjectID's self-assignment guard (`if (this != &rhs) m_nID = rhs.m_nID;`) emits the signature `push ecx; add eax, 8; mov ecx, esp; cmp ecx, eax; je` sequence in the outgoing stack slot.
 * - MSVC 7.1 hoists bResetAnim into EBP immediately before the loop and emits a 3-byte `lea ecx, [ecx+0]` loop-head alignment NOP.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;

    CObjectID() : m_nID(0) {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
    }
};

struct CAnimState {
    void* m_pController; // +0x00

    void ResetAnimation(int nMode);
};

struct CPartyMember {
    uint8_t m_pad00[0x08];
    CObjectID m_oidObject;      // +0x08
    uint8_t m_pad0C[0x1AC];
    CAnimState* m_pAnimState;   // +0x1B8
};

struct CPartyTable {
    int GetNumMembers(int bIncludeInactive);
    CPartyMember* GetMember(int nIndex, int bFlag);
};

struct CModule {
    uint8_t m_pad00[0x550];
    CPartyTable* m_pPartyTable; // +0x550
};

struct CGameServer {
    CModule* GetModule();
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer; // +0xA0

    void NotifyPartyUpdate(CObjectID oidMember);
};

extern CGameApp* g_pGameApp;

struct CPartyManager {
    void RefreshPartyMembers(int bResetAnim);
};

void CPartyManager::RefreshPartyMembers(int bResetAnim) {
    CModule* pModule = g_pGameApp->m_pServer->GetModule();
    for (int i = 0; i < pModule->m_pPartyTable->GetNumMembers(1); ++i) {
        CPartyMember* pMember = pModule->m_pPartyTable->GetMember(i, 0);
        if (pMember != 0 && pMember->m_pAnimState != 0) {
            g_pGameApp->NotifyPartyUpdate(pModule->m_pPartyTable->GetMember(i, 0)->m_oidObject);
            if (bResetAnim != 0 && pMember->m_pAnimState->m_pController != 0) {
                pMember->m_pAnimState->ResetAnimation(0);
            }
        }
    }
}

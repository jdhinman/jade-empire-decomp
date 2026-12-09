// Function: je_game_004ca000
// Address:  0x004ca000 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:53:03.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ca000
/*
 * Notes:
 * CCreatureObject::ApplyPendingEffect (0x004ca000, 170 bytes, __thiscall, 0 stack args, returns int) resolves a creature's queued effect descriptor from the rules effect table, instantiates and configures the corresponding CGameEffect (scaling timed duration by global time scale), binds this creature as creator, and applies it to the descriptor's target.
 * 
 * Object layout & callees:
 * - CCreatureObject: CObjectID m_oidObject (+0x08), int m_nPendingEffectID (+0x664; -1 means none).
 * - CGameApp: float m_fTimeScale (+0x20), CGameServer* m_pServer (+0xA0, via GetServer()), CRulesManager* m_pRules (+0xAC, via GetRules()).
 * - CRulesManager: CEffectTable* m_pEffectTable (+0x14, via GetEffectTable()).
 * - CEffectDescriptor: CEffectTarget* m_pTarget (+0x04), int m_nEffectID (+0x10), int m_nSubType (+0x14), float m_fDuration (+0x18).
 * - CGameEffect: uint8_t m_nDurationFlags (+0x0A, low 3 bits indicate timed duration), float m_fDuration (+0x0C), int m_bActive (+0xEC), SetCreator(const CObjectID&) (0x0050fe80).
 * 
 * Algorithm & side effects:
 * 1. Returns 0 immediately if m_nPendingEffectID == -1.
 * 2. Fetches pDesc = GetRules()->GetEffectTable()->GetDescriptor(m_nPendingEffectID) (0x00451ad0). Returns 0 if pDesc == NULL, m_nEffectID < 0, or m_pTarget == NULL.
 * 3. Marks bApplied = 1 and reads nSubType = pDesc->m_nSubType. If m_nEffectID > 0, calls GetServer()->CreateEffect(m_nEffectID, nSubType) (0x00424c30).
 * 4. If (pEffect->m_nDurationFlags & 7) != 0, sets pEffect->m_fDuration = pDesc->m_fDuration / (g_pGameApp->m_fTimeScale * 1000.0f).
 * 5. Sets pEffect->m_bActive = 1, calls pEffect->SetCreator(m_oidObject), and calls pDesc->m_pTarget->ApplyEffect(pEffect, 0, 0) (0x004c4eb0).
 * 
 * Compiler codegen:
 * - Inline GetRules()/GetEffectTable()/GetServer() getters plus caching nSubType before the `m_nEffectID > 0` check match MSVC 7.1's exact load scheduling (`mov edx, [edi+0x14]` before `jle`) and scratch-register phase across all three g_pGameApp accesses.
 */

#include "je_common.h"

struct CObjectID {
    uint32_t m_nID;
};

struct CGameEffect {
    uint8_t m_pad00[0x0A];
    uint8_t m_nDurationFlags; // +0x0A
    uint8_t m_pad0B;
    float m_fDuration;        // +0x0C
    uint8_t m_pad10[0xDC];
    int m_bActive;            // +0xEC

    void SetCreator(const CObjectID& oidCreator);
};

struct CEffectTarget {
    void ApplyEffect(CGameEffect* pEffect, int nArg2, int nArg3);
};

struct CEffectDescriptor {
    uint8_t m_pad00[0x04];
    CEffectTarget* m_pTarget; // +0x04
    uint8_t m_pad08[0x08];
    int m_nEffectID;          // +0x10
    int m_nSubType;           // +0x14
    float m_fDuration;        // +0x18
};

struct CEffectTable {
    CEffectDescriptor* GetDescriptor(int nEntryID);
};

struct CRulesManager {
    uint8_t m_pad00[0x14];
    CEffectTable* m_pEffectTable; // +0x14

    CEffectTable* GetEffectTable() { return m_pEffectTable; }
};

struct CGameServer {
    CGameEffect* CreateEffect(int nEffectID, int nSubType);
};

struct CGameApp {
    uint8_t m_pad00[0x20];
    float m_fTimeScale;       // +0x20
    uint8_t m_pad24[0x7C];
    CGameServer* m_pServer;   // +0xA0
    uint8_t m_padA4[0x08];
    CRulesManager* m_pRules;  // +0xAC

    CGameServer* GetServer() { return m_pServer; }
    CRulesManager* GetRules() { return m_pRules; }
};

extern CGameApp* g_pGameApp;

struct CCreatureObject {
    uint8_t m_pad00[0x08];
    CObjectID m_oidObject; // +0x08
    uint8_t m_pad0C[0x658];
    int m_nPendingEffectID; // +0x664

    int ApplyPendingEffect();
};

int CCreatureObject::ApplyPendingEffect() {
    int bApplied = 0;
    if (m_nPendingEffectID != -1) {
        CEffectDescriptor* pDesc = g_pGameApp->GetRules()->GetEffectTable()->GetDescriptor(m_nPendingEffectID);
        if (pDesc != 0 && pDesc->m_nEffectID >= 0 && pDesc->m_pTarget != 0) {
            bApplied = 1;
            int nSubType = pDesc->m_nSubType;
            if (pDesc->m_nEffectID > 0) {
                CGameEffect* pEffect = g_pGameApp->GetServer()->CreateEffect(pDesc->m_nEffectID, nSubType);
                if ((pEffect->m_nDurationFlags & 7) != 0) {
                    pEffect->m_fDuration = pDesc->m_fDuration / (g_pGameApp->m_fTimeScale * 1000.0f);
                }
                pEffect->m_bActive = 1;
                pEffect->SetCreator(m_oidObject);
                pDesc->m_pTarget->ApplyEffect(pEffect, 0, 0);
            }
        }
    }
    return bApplied;
}

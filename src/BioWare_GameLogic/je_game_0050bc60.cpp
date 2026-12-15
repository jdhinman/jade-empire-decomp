// Function: je_game_0050bc60
// Address:  0x0050bc60 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:16:33.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050bc60
/*
 * Notes:
 * Role & Subsystem:
 * CGameEffectHandler::OnEffectRemoved(CGameObject* pTarget, CGameEffect* pEffect) (BioWare_GameLogic.cpp, effect handler callback table) handles removal/expiration of a creature-linked gameplay effect. When removed from a valid creature target, it resolves the effect's creator creature via the global object array and resets the creator's combat/action controller state.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (2 stack arguments, callee cleans 8 bytes via ret 0x8; ECX/this is unused in the body).
 * - pTarget ([ESP+0x04]): CGameObject*, queried via virtual slot +0x18 (AsCreature()).
 * - pEffect ([ESP+0x08]): CGameEffect*, containing the creator object ID m_oidCreator at offset +0x18.
 * - Global singleton g_pGameServer: holds CGameObjectArray* m_pObjectArray at offset +0xA0, whose GetCreatureById(const uint32_t*) method resolves an object ID pointer to a CCreature* (checking AsCreature() internally).
 * - CCreature: holds CCreatureCombatController* m_pCombatController at offset +0x358, exposing ResetState(int bForce, int bNotify).
 * - Return value: loads an external constant status code g_nEffectHandlerOk (value 1 in .rdata) into EAX on all paths.
 * 
 * Algorithm, Edge Cases & Side Effects:
 * Guards against NULL pTarget, non-creature targets (AsCreature() == NULL), NULL pEffect, and missing/non-creature creators (GetCreatureById == NULL). Only when all four checks pass does it invoke pCreator->m_pCombatController->ResetState(0, 0). Always returns g_nEffectHandlerOk (1) regardless of whether the reset executed.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oi /Oy) keeps the function completely frameless (no callee-saved registers pushed), loading pTarget directly into ECX for the virtual call at [vtable+0x18], computing &pEffect->m_oidCreator via add eax, 0x18 before pushing, and short-circuiting all four null checks to the shared epilogue (mov eax, ds:<addr>; ret 0x8).
 */

struct CCreatureCombatController {
    void ResetState(int bForce, int bNotify);
};

struct CCreature {
    unsigned char m_pad00[0x358];
    CCreatureCombatController* m_pCombatController;
};

struct CGameObject {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual CCreature* AsCreature();
};

struct CGameEffect {
    unsigned char m_pad00[0x18];
    uint32_t m_oidCreator;
};

struct CGameObjectArray {
    CCreature* GetCreatureById(const uint32_t* pObjectId);
};

struct CGameServer {
    unsigned char m_pad00[0xA0];
    CGameObjectArray* m_pObjectArray;
};

extern CGameServer* g_pGameServer;
extern const int g_nEffectHandlerOk;

struct CGameEffectHandler {
    int OnEffectRemoved(CGameObject* pTarget, CGameEffect* pEffect);
};

int CGameEffectHandler::OnEffectRemoved(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CCreature* pCreator = g_pGameServer->m_pObjectArray->GetCreatureById(&pEffect->m_oidCreator);
        if (pCreator != 0) {
            pCreator->m_pCombatController->ResetState(0, 0);
        }
    }
    return g_nEffectHandlerOk;
}

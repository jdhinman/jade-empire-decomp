// Function: je_game_0050b8e0
// Address:  0x0050b8e0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:26:22.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050b8e0
/*
 * Notes:
 * CEffectHandler::OnRemoveEffect (0x0050b8e0, 114 B) in BioWare_GameLogic.cpp is an Aurora effect-removal callback that cleans up active effect tracking on a target creature and resets linked combat state on the effect's creator actor.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CEffectHandler* handler instance (unused inside the method body).
 * - pTarget (CGameObject*, [esp+4] -> ESI): target game object losing the effect.
 * - pEffect (CGameEffect*, [esp+8] -> EDI): effect descriptor being removed.
 * - CGameObject vtable +0x18: IsCreature() virtual check; +0x28: GetCreatureStats() virtual accessor.
 * - CCreatureStats +0x1214 (int m_nActiveEffectSlot): reset to -1 (0xffffffff); +0x1218 (float m_fEffectDuration): reset to -1.0f (0xbf800000).
 * - CGameEffect +0x18 (unsigned long m_nCreatorId): object ID passed by pointer to CGameEngine::GetActorById (0x004611b0) via g_pAppManager (0x0076c924) -> m_pGameEngine (+0xa0).
 * - CCreatorActor +0x358 (CCombatSubSystem* m_pCombatSub): invokes ClearEffectState(0, 0) (0x00440fd0) when the creator actor still exists.
 * - Return value: loads extern const int g_nEffectRemoveOk (0x006f4e74, value 1).
 * 
 * Algorithm & Side Effects:
 * - Guards pTarget != NULL and pTarget->IsCreature() != 0; if either fails, immediately returns g_nEffectRemoveOk without pushing EDI.
 * - If pEffect != NULL, resets the target creature's active effect slot to -1 and duration to -1.0f, resolves the effect's creator actor by ID, and calls ClearEffectState(0, 0) on the creator's combat subsystem if found.
 * - Always returns g_nEffectRemoveOk.
 * 
 * Compiler Codegen & Modding Notes:
 * - Writing a single return g_nEffectRemoveOk at the bottom of the method causes MSVC 7.1 /O2 to shrink-wrap push edi inside the pTarget/IsCreature guard and automatically duplicate the return epilogue into both the EDI-saved tail (pop edi; pop esi; ret 8) and the early-out tail (pop esi; ret 8), matching all 36 instructions byte-for-byte.
 * - Modders tweaking linked status/stance effects or creator-side combat cleanup when effects expire can hook this callback or adjust the -1/-1.0f reset values.
 */

struct CCreatureStats {
    unsigned char m_pad00[0x1214];
    int m_nActiveEffectSlot;
    float m_fEffectDuration;
};

class CCombatSubSystem {
public:
    void ClearEffectState(int nArg1, int nArg2);
};

struct CCreatorActor {
    unsigned char m_pad00[0x358];
    CCombatSubSystem* m_pCombatSub;
};

struct CGameEffect {
    unsigned char m_pad00[0x18];
    unsigned long m_nCreatorId;
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual int IsCreature() = 0;
    virtual void Pad07() = 0; virtual void Pad08() = 0; virtual void Pad09() = 0;
    virtual CCreatureStats* GetCreatureStats() = 0;
};

class CGameEngine {
public:
    CCreatorActor* GetActorById(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;
extern const int g_nEffectRemoveOk;

class CEffectHandler {
public:
    int OnRemoveEffect(CGameObject* pTarget, CGameEffect* pEffect);
};

int CEffectHandler::OnRemoveEffect(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->IsCreature() != 0) {
        if (pEffect != 0) {
            CCreatureStats* pStats = pTarget->GetCreatureStats();
            pStats->m_nActiveEffectSlot = -1;
            pStats->m_fEffectDuration = -1.0f;

            CCreatorActor* pCreator = g_pAppManager->GetGameEngine()->GetActorById(&pEffect->m_nCreatorId);
            if (pCreator != 0) {
                pCreator->m_pCombatSub->ClearEffectState(0, 0);
            }
        }
    }
    return g_nEffectRemoveOk;
}

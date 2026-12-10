// Function: je_game_004c9430
// Address:  0x004c9430 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:22:00.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c9430
/*
 * Notes:
 * ApplyTimedHitEffect is a BioWare game-logic callback invoked with three cdecl arguments (event type, event parameter, and target CGameEntity pointer) that attaches a short-lived visual or gameplay effect to a valid entity. When the entity pointer is non-null, it calls PrepareForEffect on the entity, then allocates a type-112 (0x70) CGameEffect via g_pAppManager->m_pClientExoApp->CreateEffect(0x70, 0) through the client manager at offset +0xa0. It binds the source object identifier at pEntity+0x08 via SetSourceId, initializes m_fDuration (+0x0c) to 0.25f (0x3e800000) and m_nEffectSubType (+0x2c) to 0, invokes Configure(0, 1), marks m_bActive (+0xec) as 1, and finally registers the effect on the entity via AttachEffect(pEffect, 0, 0). If pEntity is null, the function returns immediately with no side effects. MSVC 7.1 schedules the floating-point immediate store and integer field writes between the argument pushes for Configure and AttachEffect.
 */

struct CGameEffect {
    unsigned int m_pad00[3];
    float m_fDuration;
    unsigned int m_pad10[7];
    unsigned int m_nEffectSubType;
    unsigned int m_pad30[47];
    unsigned int m_bActive;

    void SetSourceId(unsigned int* pObjectId);
    void Configure(int nFlagA, int nFlagB);
};

struct CGameEntity {
    unsigned int m_pad00[2];
    unsigned int m_nObjectId;

    void PrepareForEffect();
    void AttachEffect(CGameEffect* pEffect, int nParamA, int nParamB);
};

struct CClientExoApp {
    CGameEffect* CreateEffect(int nEffectType, int nFlags);
};

struct CAppManager {
    unsigned int m_pad00[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

void ApplyTimedHitEffect(int nEventType, int nEventParam, CGameEntity* pEntity) {
    if (pEntity != 0) {
        pEntity->PrepareForEffect();
        CGameEffect* pEffect = g_pAppManager->m_pClientExoApp->CreateEffect(112, 0);
        pEffect->SetSourceId(&pEntity->m_nObjectId);
        pEffect->m_fDuration = 0.25f;
        pEffect->m_nEffectSubType = 0;
        pEffect->Configure(0, 1);
        pEffect->m_bActive = 1;
        pEntity->AttachEffect(pEffect, 0, 0);
    }
}

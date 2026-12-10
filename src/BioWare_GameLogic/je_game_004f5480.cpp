// Function: je_game_004f5480
// Address:  0x004f5480 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:44:10.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5480
/*
 * Notes:
 * Subsystem: Camera tracking and speed scaling (BioWare_GameLogic / CCameraSpeedController).
 * Role: CCameraSpeedController::ComputeScaledDelta(float fDeltaTime) computes a frame-scaled movement delta using either the tracked target actor's speed scale or, if the target is missing or in state 1, the active player's movement speed.
 * Parameters and struct layout:
 * - this (ecx): CCameraSpeedController with m_fBaseSpeed (+0x14) and m_sTargetTag (+0x24).
 * - fDeltaTime ([esp+0x04]): frame elapsed time scalar.
 * - Global g_pRules -> m_pWorld (+0xA0): exposes FindActorByTag(const void*) and GetPlayerActor() -> m_pMovement (+0x1C8) -> virtual GetBaseSpeed() (+0xFC).
 * - CTrackedActor: m_fSpeedScale (+0x570) and CheckActorState(1).
 * Algorithm and edge cases:
 * Caches m_fBaseSpeed into a local stack slot and looks up pTarget via g_pRules->m_pWorld->FindActorByTag(&m_sTargetTag). If pTarget is non-null and pTarget->CheckActorState(1) == 0, returns fBaseSpeed * pTarget->m_fSpeedScale * fDeltaTime. Otherwise queries the player's movement controller via GetPlayerActor()->m_pMovement->GetBaseSpeed() and returns GetBaseSpeed() * fBaseSpeed * fDeltaTime.
 * Modding hooks and codegen details:
 * Camera speed and cinematic tracking mods can adjust m_fBaseSpeed (+0x14) or actor m_fSpeedScale (+0x570). MSVC 7.1 spills m_fBaseSpeed into a 4-byte slot (`push ecx`), preserves pTarget in esi, and returns the scaled product on x87 ST(0).
 */

#include "je_common.h"

class CPlayerMovement {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8();
    virtual float GetBaseSpeed();
};

class CPlayerActor {
public:
    unsigned char m_pad00[0x1c8];
    CPlayerMovement* m_pMovement;
};

class CTrackedActor {
public:
    unsigned char m_pad00[0x570];
    float m_fSpeedScale;

    int CheckActorState(int nState);
};

class CWorldManager {
public:
    CTrackedActor* FindActorByTag(const void* pTag);
    CPlayerActor* GetPlayerActor();
};

class CGameRules {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CGameRules* g_pRules;

static __forceinline float ComputeDeltaForTag(CWorldManager* pWorld, float fBaseSpeed, const void* pTag, float fDeltaTime) {
    CTrackedActor* pTarget = pWorld->FindActorByTag(pTag);
    if (pTarget != 0 && pTarget->CheckActorState(1) == 0) {
        return fBaseSpeed * pTarget->m_fSpeedScale * fDeltaTime;
    }
    CPlayerActor* pPlayer = g_pRules->m_pWorld->GetPlayerActor();
    return pPlayer->m_pMovement->GetBaseSpeed() * fBaseSpeed * fDeltaTime;
}

class CCameraSpeedController {
public:
    unsigned char m_pad00[0x14];
    float m_fBaseSpeed;
    unsigned char m_pad18[0xc];
    CExoString m_sTargetTag;

    float ComputeScaledDelta(float fDeltaTime);
};

float CCameraSpeedController::ComputeScaledDelta(float fDeltaTime) {
    return ComputeDeltaForTag(g_pRules->m_pWorld, m_fBaseSpeed, &m_sTargetTag, fDeltaTime);
}

// Function: je_game_006909f0
// Address:  0x006909f0 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:12:16.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006909f0
/*
 * Notes:
 * Subsystem & Role:
 * Flying shooter minigame collision detector CShooterCollisionSystem::CheckProjectileCollisions in BioWare_GameLogic.cpp. Iterates over all active entities in the global shooter world, filters for active type-2 target entities and eligible unconsumed projectiles (types 1, 2, or 4), performs sphere intersection testing against each entity's collision volume, and dispatches hit resolution on impact.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CShooterCollisionSystem* spilled to [esp+0x04] across the loop for calling HandleCollision (0x0068E470).
 * - pProjectile ([esp+0x24] after saves): CShooterProjectile* with:
 *   - +0x04: int m_nProjectileType (must be 1, 2, or 4 to collide).
 *   - +0xD8: float m_fHitRadius (sphere radius passed to IntersectsSphere).
 *   - +0xDC: uint8_t m_bHasHit (flag preventing duplicate hits; set to 1 upon impact).
 * - g_pShooterWorld (0x008885D4): CShooterWorld* with int m_nEntityCount at +0x440 and CShooterEntity* m_pEntities at +0x444 (element stride 0x298 = 664 bytes).
 * - CShooterEntity: virtual bool IsInactive() at vtable +0x08 (slot 2), int m_nEntityType at +0x04, and CCollisionVolume* m_pCollisionVolume at +0x2C.
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 to g_pShooterWorld->m_nEntityCount - 1 with byte-offset induction variable stepping by 0x298.
 * 2. Skips entities where IsInactive() is true or m_nEntityType != 2.
 * 3. Checks that pProjectile->m_nProjectileType is 1, 2, or 4 and m_bHasHit == 0.
 * 4. Queries pProjectile->GetPosition(&vPos) into a 12-byte stack Vector3 and calls pEntity->m_pCollisionVolume->IntersectsSphere(&vPos, pProjectile->m_fHitRadius).
 * 5. On intersection, calls HandleCollision(pProjectile, pEntity) and sets pProjectile->m_bHasHit = 1.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /G7 tuning generates add ebp, 1 and add ebx, 0x298 for the dual loop induction variables, spilling this to [esp+0x04] and placing Vector3 vPos at [esp+0x14] across all 58 instructions.
 */

#include "je_common.h"

class CCollisionVolume {
public:
    int IntersectsSphere(Vector3* pCenter, float fRadius);
};

class CShooterEntity {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual bool IsInactive();

    int m_nEntityType;
    unsigned char m_pad08[0x24];
    CCollisionVolume* m_pCollisionVolume;
    unsigned char m_pad30[0x268];
};

struct CShooterWorld {
    unsigned char m_pad00[0x440];
    int m_nEntityCount;
    CShooterEntity* m_pEntities;
};

extern CShooterWorld* g_pShooterWorld;

class CShooterProjectile {
public:
    unsigned char m_pad00[0x4];
    int m_nProjectileType;
    unsigned char m_pad08[0xd0];
    float m_fHitRadius;
    uint8_t m_bHasHit;

    void GetPosition(Vector3* pOutPos);
};

class CShooterCollisionSystem {
public:
    void HandleCollision(CShooterProjectile* pProjectile, CShooterEntity* pEntity);
    void CheckProjectileCollisions(CShooterProjectile* pProjectile);
};

void CShooterCollisionSystem::CheckProjectileCollisions(CShooterProjectile* pProjectile) {
    for (int i = 0; i < g_pShooterWorld->m_nEntityCount; i++) {
        CShooterEntity* pEntity = &g_pShooterWorld->m_pEntities[i];
        if (!pEntity->IsInactive() && pEntity->m_nEntityType == 2) {
            int nType = pProjectile->m_nProjectileType;
            if ((nType == 1 || nType == 2 || nType == 4) && pProjectile->m_bHasHit == 0) {
                Vector3 vPos;
                pProjectile->GetPosition(&vPos);
                if (pEntity->m_pCollisionVolume->IntersectsSphere(&vPos, pProjectile->m_fHitRadius)) {
                    HandleCollision(pProjectile, pEntity);
                    pProjectile->m_bHasHit = 1;
                }
            }
        }
    }
}

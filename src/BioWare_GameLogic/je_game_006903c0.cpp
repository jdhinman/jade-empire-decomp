// Function: je_game_006903c0
// Address:  0x006903c0 (1203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:35.435Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006903c0
/*
 * Notes:
 * Purpose: CFlyerWorld::sub_006903c0 resolves collisions for an active flyer minigame object (pObj, e.g. player ship or projectile) against five world entity pools in sequence: (1) 30 primary enemies at offset +0x0 (stride 0xb6c, iterated via embedded CFlyerEnemyIter at +0x20984..+0x20990 and GetNextEnemy / je_game_0068e4f0), filtered by bFlag against m_pEnemyData->m_nTypeFlag (+0xe4 -> +0x30: < 0 if bFlag, >= 0 otherwise); (2) 30 special-collision entities at +0x16cdc (stride 0xf4, resolved via ResolveSpecialCollision / je_game_0068e470); (3) 20 entities at +0x156a8 (stride 0x11c); (4) 30 entities at +0x1d664 (stride 0xf4); and (5) 50 entities at +0x1a398 (stride 0x104). Key Struct Offsets: CFlyerObject base has vtable (+0x0, with IsProjectile at +0xc, IsPlayer at +0x10, TakeDamage at +0x24), m_nState (+0x4, active when 1, 2, or 4), m_pCollider (+0x2c, tested via je_crt_00453fa0), m_nDamage (+0x4c), and m_nCollisionFlag (+0x50, skipped if == 1 in pools 2-5). Derived layouts include CFlyerProjectile::m_pOwner (+0xe0), CFlyerEnemy::m_pEnemyData (+0xe4, score at +0x2c, type flag at +0x30) and m_pCollidingObj (+0xf0), pool 2-5 entity m_pEntityData (+0xec, score at +0x48), and CFlyerPlayer::m_nHealth (+0x294). ABI & Codegen Rationale: __thiscall member function taking (CFlyerObject* pObj, bool bFlag) with ret 0x8. Inline CFlyerObject::IsCollidable(), GetCollider(), and ApplyDamage() produce exact MSVC 2003 strength reduction (anchoring edi at element +0x4 across pools 2-5), scratch register allocation (eax/ecx at Intersects calls), tail-merged AddScore (je_game_006893d0) calls, and shared player-destruction early-return block (je_game_006823f0). Edge Cases: Pool 1 checks pOwner != NULL before scoring projectile kills and sets/clears m_pCollidingObj around mutual damage, leaving it set if pObj is destroyed and returns early; pools 2-5 omit the pOwner null check and pool 2 delegates player-death handling to je_game_0068e470.
 */

#include "je_common.h"

struct CFlyerCollider {
    int Intersects(CFlyerCollider* pOther, int nMode);
};

struct CFlyerGame {
    void OnPlayerDestroyed();
};

extern CFlyerGame* g_pFlyerGame;

struct CFlyerEnemyData {
    uint8_t pad_00[0x2c];
    int32_t m_nScore;
    int32_t m_nTypeFlag;
};

struct CFlyerEntityData {
    uint8_t pad_00[0x48];
    int32_t m_nScore;
};

struct CFlyerObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual bool IsProjectile();
    virtual bool IsPlayer();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual bool TakeDamage(int32_t nDamage);

    CFlyerCollider* GetCollider() { return m_pCollider; }
    bool IsCollidable() { return m_nState == 1 || m_nState == 2 || m_nState == 4; }
    bool ApplyDamage(int32_t nDamage);

    int32_t m_nState;
    uint8_t pad_08[0x24];
    CFlyerCollider* m_pCollider;
    uint8_t pad_30[0x1c];
    int32_t m_nDamage;
    int32_t m_nCollisionFlag;
};

struct CFlyerProjectile : public CFlyerObject {
    uint8_t pad_54[0x8c];
    CFlyerObject* m_pOwner;
};

struct CFlyerPlayer : public CFlyerObject {
    uint8_t pad_54[0x240];
    int32_t m_nHealth;
    void AddScore(int32_t nScore);
};

inline bool CFlyerObject::ApplyDamage(int32_t nDamage) {
    if (!TakeDamage(nDamage)) {
        return false;
    }
    if (IsPlayer() && ((CFlyerPlayer*)this)->m_nHealth <= 0) {
        g_pFlyerGame->OnPlayerDestroyed();
    }
    return true;
}


struct CFlyerEnemy : public CFlyerObject {
    uint8_t pad_54[0x90];
    CFlyerEnemyData* m_pEnemyData;
    uint8_t pad_e8[0x8];
    CFlyerObject* m_pCollidingObj;
    uint8_t pad_f4[0xa78];
};

struct CFlyerEntity11C : public CFlyerObject {
    uint8_t pad_54[0x98];
    CFlyerEntityData* m_pEntityData;
    uint8_t pad_f0[0x2c];
};

struct CFlyerEntityF4 : public CFlyerObject {
    uint8_t pad_54[0x98];
    CFlyerEntityData* m_pEntityData;
    uint8_t pad_f0[0x4];
};

struct CFlyerEntity104 : public CFlyerObject {
    uint8_t pad_54[0x98];
    CFlyerEntityData* m_pEntityData;
    uint8_t pad_f0[0x14];
};

struct CFlyerEnemyIter {
    CFlyerEnemy* m_pBase;
    int32_t m_nIndex;
    CFlyerEnemy* m_pCurrent;
    int32_t m_nCount;
};

class CFlyerWorld {
public:
    CFlyerEnemy m_aEnemies[30];
    CFlyerEntity11C m_aGroup3[20];
    uint32_t m_pad16cd8;
    CFlyerEntityF4 m_aGroup2[30];
    uint8_t m_pad18974[0x1a24];
    CFlyerEntity104 m_aGroup5[50];
    uint32_t m_pad1d660;
    CFlyerEntityF4 m_aGroup4[30];
    uint8_t m_pad1f2fc[0x1688];
    CFlyerEnemyIter m_enemyIter;

    CFlyerEnemy* GetFirstEnemy() {
        m_enemyIter.m_pBase = m_aEnemies;
        m_enemyIter.m_nIndex = 0;
        m_enemyIter.m_nCount = 30;
        m_enemyIter.m_pCurrent = m_aEnemies;
        return m_enemyIter.m_pCurrent;
    }

    CFlyerEnemy* GetNextEnemy();
    bool ResolveSpecialCollision(CFlyerObject* pA, CFlyerObject* pB);


    void sub_006903c0(CFlyerObject* pObj, bool bFlag);
};

void CFlyerWorld::sub_006903c0(CFlyerObject* pObj, bool bFlag) {
    for (CFlyerEnemy* pEnemy = GetFirstEnemy(); pEnemy != 0; pEnemy = GetNextEnemy()) {
        if (pEnemy->IsCollidable()) {
            if ((bFlag && pEnemy->m_pEnemyData->m_nTypeFlag < 0) ||
                (!bFlag && pEnemy->m_pEnemyData->m_nTypeFlag >= 0)) {
                if (pObj->GetCollider()->Intersects(pEnemy->GetCollider(), 0)) {
                    pEnemy->m_pCollidingObj = pObj;
                    if (pEnemy->ApplyDamage(pObj->m_nDamage)) {
                        if (pObj->IsPlayer()) {
                            ((CFlyerPlayer*)pObj)->AddScore(pEnemy->m_pEnemyData->m_nScore);
                        } else if (pObj->IsProjectile()) {
                            CFlyerObject* pOwner = ((CFlyerProjectile*)pObj)->m_pOwner;
                            if (pOwner != 0 && pOwner->IsPlayer()) {
                                ((CFlyerPlayer*)pOwner)->AddScore(pEnemy->m_pEnemyData->m_nScore);
                            }
                        }
                    }
                    if (pObj->ApplyDamage(pEnemy->m_nDamage)) {
                        return;
                    }
                    pEnemy->m_pCollidingObj = 0;
                }
            }
        }
    }

    for (int32_t i = 0; i < 30; ++i) {
        if (m_aGroup2[i].IsCollidable() && m_aGroup2[i].m_nCollisionFlag != 1) {
            if (pObj->GetCollider()->Intersects(m_aGroup2[i].GetCollider(), 0)) {
                if (ResolveSpecialCollision(pObj, &m_aGroup2[i])) {
                    if (pObj->IsPlayer()) {
                        ((CFlyerPlayer*)pObj)->AddScore(m_aGroup2[i].m_pEntityData->m_nScore);
                    } else if (pObj->IsProjectile()) {
                        CFlyerObject* pOwner = ((CFlyerProjectile*)pObj)->m_pOwner;
                        if (pOwner->IsPlayer()) {
                            ((CFlyerPlayer*)pOwner)->AddScore(m_aGroup2[i].m_pEntityData->m_nScore);
                        }
                    }
                }
                if (ResolveSpecialCollision(&m_aGroup2[i], pObj)) {
                    return;
                }
            }
        }
    }

    for (int32_t i = 0; i < 20; ++i) {
        if (m_aGroup3[i].IsCollidable() && m_aGroup3[i].m_nCollisionFlag != 1) {
            if (pObj->GetCollider()->Intersects(m_aGroup3[i].GetCollider(), 0)) {
                if (m_aGroup3[i].ApplyDamage(pObj->m_nDamage)) {
                    if (pObj->IsPlayer()) {
                        ((CFlyerPlayer*)pObj)->AddScore(m_aGroup3[i].m_pEntityData->m_nScore);
                    } else if (pObj->IsProjectile()) {
                        CFlyerObject* pOwner = ((CFlyerProjectile*)pObj)->m_pOwner;
                        if (pOwner->IsPlayer()) {
                            ((CFlyerPlayer*)pOwner)->AddScore(m_aGroup3[i].m_pEntityData->m_nScore);
                        }
                    }
                }
                if (pObj->ApplyDamage(m_aGroup3[i].m_nDamage)) {
                    return;
                }
            }
        }
    }

    for (int32_t i = 0; i < 30; ++i) {
        if (m_aGroup4[i].IsCollidable() && m_aGroup4[i].m_nCollisionFlag != 1) {
            if (pObj->GetCollider()->Intersects(m_aGroup4[i].GetCollider(), 0)) {
                if (m_aGroup4[i].ApplyDamage(pObj->m_nDamage)) {
                    if (pObj->IsPlayer()) {
                        ((CFlyerPlayer*)pObj)->AddScore(m_aGroup4[i].m_pEntityData->m_nScore);
                    } else if (pObj->IsProjectile()) {
                        CFlyerObject* pOwner = ((CFlyerProjectile*)pObj)->m_pOwner;
                        if (pOwner->IsPlayer()) {
                            ((CFlyerPlayer*)pOwner)->AddScore(m_aGroup4[i].m_pEntityData->m_nScore);
                        }
                    }
                }
                if (pObj->ApplyDamage(m_aGroup4[i].m_nDamage)) {
                    return;
                }
            }
        }
    }

    for (int32_t i = 0; i < 50; ++i) {
        if (m_aGroup5[i].IsCollidable() && m_aGroup5[i].m_nCollisionFlag != 1) {
            if (pObj->GetCollider()->Intersects(m_aGroup5[i].GetCollider(), 0)) {
                if (m_aGroup5[i].ApplyDamage(pObj->m_nDamage)) {
                    if (pObj->IsPlayer()) {
                        ((CFlyerPlayer*)pObj)->AddScore(m_aGroup5[i].m_pEntityData->m_nScore);
                    } else if (pObj->IsProjectile()) {
                        CFlyerObject* pOwner = ((CFlyerProjectile*)pObj)->m_pOwner;
                        if (pOwner->IsPlayer()) {
                            ((CFlyerPlayer*)pOwner)->AddScore(m_aGroup5[i].m_pEntityData->m_nScore);
                        }
                    }
                }
                if (pObj->ApplyDamage(m_aGroup5[i].m_nDamage)) {
                    return;
                }
            }
        }
    }

}

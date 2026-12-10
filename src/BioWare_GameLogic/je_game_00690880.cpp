// Function: je_game_00690880
// Address:  0x00690880 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:14:30.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690880
/*
 * Notes:
 * CMinigameController::CheckEntityCollisions resolves collisions between a target shooter-minigame entity and both the 30-slot projectile pool and the active enemy array in `g_pMinigameWorld`, applying mutual damage and triggering player death when health drops to zero or below.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CMinigameController*`, in `ecx`): holds fixed-size array `CMinigameProjectile m_aProjectiles[30]` (stride `0xf4`) at `+0x1d664`.
 * - `pTarget` (`CMinigameEntity*`, `edi`): base entity (stride `0x298`) with virtuals `IsInactive()` (`+0x08`), `IsPlayer()` (`+0x10`), and `ApplyDamage(int)` (`+0x24`), plus `m_nType` (`+0x04`), `CMinigameCollider* m_pCollider` (`+0x2c`), `m_nDamage` (`+0x4c`), `m_bActive` (`+0x50`), and `m_nHealth` (`+0x294`).
 * - `g_pMinigameWorld` (`0x8885d4`): stores `m_nEnemyCount` at `+0x440` and `CMinigameEntity* m_aEnemies` at `+0x444`, exposing `TestEnemyCollision(CMinigameEntity*, int)` and `TriggerPlayerDeath()`.
 * 
 * Algorithm & Side Effects:
 * 1. Iterates all 30 projectile slots; for active slots (`m_bActive == 1`) of type `1`, `2`, or `4` whose collider overlaps `pTarget->GetCollider()`, applies `pTarget->m_nDamage` to the projectile (checking player death) and applies the projectile damage to `pTarget` (checking player death and returning early if hit).
 * 2. Iterates `0 .. g_pMinigameWorld->m_nEnemyCount - 1`; for active type-`2` enemies when `pTarget->m_nType` is `1`, `2`, or `4` and `TestEnemyCollision(pTarget, i)` succeeds, applies mutual damage and returns early if `pTarget` was hit.
 * 
 * Codegen Notes:
 * Using direct `m_aProjectiles[i]` indexing anchors the loop induction variable at `+0x1d668` (`m_nType`), and exposing `GetCollider()` as an inline accessor resolves the `edi`/`ebx` register-coloring tie to match all 125 instructions at 100%.
 */

class CMinigameCollider {
public:
    int TestOverlap(CMinigameCollider* pOther, int nFlag);
};

class CMinigameEntity {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual bool IsInactive();
    virtual void VSlot3();
    virtual bool IsPlayer();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual bool ApplyDamage(int nDamage);

    int m_nType;
    int m_nPad8[9];
    CMinigameCollider* m_pCollider;
    CMinigameCollider* GetCollider() { return m_pCollider; }
    int m_nPad30[7];
    int m_nDamage;
    int m_bActive;
    int m_nPad54[144];
    int m_nHealth;
};

class CMinigameProjectile {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual bool IsInactive();
    virtual void VSlot3();
    virtual bool IsPlayer();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual bool ApplyDamage(int nDamage);

    int m_nType;
    int m_nPad8[9];
    CMinigameCollider* m_pCollider;
    CMinigameCollider* GetCollider() { return m_pCollider; }
    int m_nPad30[7];
    int m_nDamage;
    int m_bActive;
    int m_nPad54[40];
};

class CMinigameWorld {
public:
    int m_nPad0[272];
    int m_nEnemyCount;
    CMinigameEntity* m_aEnemies;

    int TestEnemyCollision(CMinigameEntity* pEntity, int nEnemyIndex);
    void TriggerPlayerDeath();
};

extern CMinigameWorld* g_pMinigameWorld;

class CMinigameController {
public:
    int m_nPad0[30105];
    CMinigameProjectile m_aProjectiles[30];

    void CheckEntityCollisions(CMinigameEntity* pTarget);
};

static inline bool ApplyHitAndCheck(CMinigameEntity* pVictim, int nDamage) {
    if (pVictim->ApplyDamage(nDamage)) {
        if (pVictim->IsPlayer() && pVictim->m_nHealth <= 0) {
            g_pMinigameWorld->TriggerPlayerDeath();
        }
        return true;
    }
    return false;
}

void CMinigameController::CheckEntityCollisions(CMinigameEntity* pTarget) {
    for (int i = 0; i < 30; ++i) {
        if ((m_aProjectiles[i].m_nType == 1 || m_aProjectiles[i].m_nType == 2 || m_aProjectiles[i].m_nType == 4) &&
            m_aProjectiles[i].m_bActive == 1) {
            if (pTarget->GetCollider()->TestOverlap(m_aProjectiles[i].GetCollider(), 0)) {
                ApplyHitAndCheck((CMinigameEntity*)&m_aProjectiles[i], pTarget->m_nDamage);
                if (ApplyHitAndCheck(pTarget, m_aProjectiles[i].m_nDamage)) {
                    return;
                }
            }
        }
    }

    for (int i = 0; i < g_pMinigameWorld->m_nEnemyCount; ++i) {
        CMinigameEntity* pEnemy = &g_pMinigameWorld->m_aEnemies[i];
        if (!pEnemy->IsInactive() && pEnemy->m_nType == 2 &&
            (pTarget->m_nType == 1 || pTarget->m_nType == 2 || pTarget->m_nType == 4)) {
            if (g_pMinigameWorld->TestEnemyCollision(pTarget, i)) {
                ApplyHitAndCheck(pEnemy, pTarget->m_nDamage);
                if (ApplyHitAndCheck(pTarget, pEnemy->m_nDamage)) {
                    return;
                }
            }
        }
    }
}

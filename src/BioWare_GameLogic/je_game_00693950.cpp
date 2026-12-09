// Function: je_game_00693950
// Address:  0x00693950 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:20:42.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693950
/*
 * Notes:
 * Updates an entity's forward auto-fire behavior in the Jade Empire shooter minigame (`CShooterEntity::UpdateAutoFire`, `BioWare_GameLogic.cpp`, `__thiscall`, 0 stack args, returns `0`).
 * 
 * Key structs & offsets:
 * - `CShooterEntity`: `+0xd0` team/faction `m_nTeam`, `+0xf4` weapon template parameter key `m_nWeaponKey`, `+0xf8` projectile parameter key `m_nProjectileKey`, `+0x118` embedded `CShooterParamTable m_params`, `+0x160` cooldown accumulator `float m_fFireTimer`, `+0x16c` integer counter `m_nShotsFired`.
 * - `g_pShooterGame` (`0x008885d4`): global shooter minigame controller with `CShooterProjectileManager m_projectileManager` at `+0x448` and `CShooterWeaponTemplate* m_pWeaponTemplates` at `+0x20dbc` (each template is 132 = `0x84` bytes, indexed via `(idx << 5) + idx` scaled by 4, with `float m_fFireDelay` at `+0x50`).
 * - `CShooterProjectile`: vtable at `+0x00` (slot 10 / `+0x28` is `OnSpawn(CShooterEntity*, int)`), `Vector3 m_vDirection` at `+0x40..+0x4b`.
 * 
 * Algorithm & side effects:
 * 1. Queries the entity's current position into local `vPos` via `GetPosition(&vPos)` (`0x00685c00`) and initializes the fire direction `vDir` to `(0.0f, 1.0f, 0.0f)`.
 * 2. Looks up the weapon template index via `m_params.GetIntParam(m_nWeaponKey, 1)` (`0x00687f30`) and exits early returning `0` if `pWeapons[idx].m_fFireDelay > m_fFireTimer`.
 * 3. Spawns a projectile via `m_projectileManager.SpawnProjectile(m_params.GetIntParam(m_nProjectileKey, 1), &vPos, 1, m_nTeam)` (`0x00690f10`).
 * 4. When a projectile is allocated, resets `m_fFireTimer = 0.0f`, writes `vDir` into `pProj->m_vDirection`, invokes virtual `pProj->OnSpawn(this, 0)`, and increments `m_nShotsFired`.
 * 
 * Compiler codegen notes:
 * - Caching `pWeapons` and `pMgr` in locals forces MSVC 7.1 `/O2 /G7` to allocate `EBX` across both `GetIntParam` calls and emits `add DWORD PTR [esi+0x16c], 1` along with `fld; fcomp; fnstsw ax; test ah, 0x41; je` for the `>` guard.
 */

#include "je_common.h"

struct CShooterWeaponTemplate {
    uint8_t m_aPad00[0x50];
    float m_fFireDelay;
    uint8_t m_aPad54[0x30]; // total 0x84 bytes (33 * 4)
};

struct CShooterEntity;

struct CShooterProjectile {
    uint8_t m_aPad04[0x3c]; // +0x04..+0x3f
    Vector3 m_vDirection;   // +0x40..+0x4b

    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void OnSpawn(CShooterEntity* pOwner, int nFlag); // +0x28
};

struct CShooterProjectileManager {
    CShooterProjectile* SpawnProjectile(int nType, Vector3* pPos, int bFlag, int nTeam);
};

struct CShooterGame {
    uint8_t m_aPad00[0x448];
    CShooterProjectileManager m_projectileManager;
    uint8_t m_aPad449[0x20973];
    CShooterWeaponTemplate* m_pWeaponTemplates; // +0x20dbc
};

extern CShooterGame* g_pShooterGame;

struct CShooterParamTable {
    int GetIntParam(int nKey, int nDefault);
};

struct CShooterEntity {
    uint8_t m_aPad00[0xd0];
    int m_nTeam;                // +0xd0
    uint8_t m_aPadD4[0x20];
    int m_nWeaponKey;           // +0xf4
    int m_nProjectileKey;       // +0xf8
    uint8_t m_aPadFC[0x1c];
    CShooterParamTable m_params;// +0x118
    uint8_t m_aPad119[0x47];
    float m_fFireTimer;         // +0x160
    uint8_t m_aPad164[0x08];
    int m_nShotsFired;          // +0x16c

    void GetPosition(Vector3* pOutPos);
    int UpdateAutoFire();
};

int CShooterEntity::UpdateAutoFire()
{
    Vector3 vPos;
    GetPosition(&vPos);

    Vector3 vDir;
    vDir.x = 0.0f;
    vDir.y = 1.0f;
    vDir.z = 0.0f;

    CShooterWeaponTemplate* pWeapons = g_pShooterGame->m_pWeaponTemplates;
    if (pWeapons[m_params.GetIntParam(m_nWeaponKey, 1)].m_fFireDelay > m_fFireTimer) {
        return 0;
    }

    CShooterProjectileManager* pMgr = &g_pShooterGame->m_projectileManager;
    CShooterProjectile* pProj = pMgr->SpawnProjectile(
        m_params.GetIntParam(m_nProjectileKey, 1),
        &vPos,
        1,
        m_nTeam);
    if (pProj) {
        m_fFireTimer = 0.0f;
        pProj->m_vDirection = vDir;
        pProj->OnSpawn(this, 0);
        m_nShotsFired++;
    }

    return 0;
}

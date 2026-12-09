// Function: je_game_006936b0
// Address:  0x006936b0 (664 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:37:41.703Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006936b0
/*
 * Notes:
 * Subsystem & Role:
 * CPlayerShip::FirePrimaryWeapon (VA 0x006936b0, 664 bytes, __thiscall, 0 stack args) handles primary weapon firing for the flyer shoot-em-up minigame. It checks weapon fire-rate cooldown, spawns a forward center projectile, spawns +/-15-degree spread side projectiles if triple-shot is enabled for the active weapon, and triggers the fire sound effect.
 * 
 * Struct Layouts & Key Offsets:
 * - CPlayerShip (this in ECX):
 *   - +0xd0 (int): m_nFaction, forwarded to projectile spawning.
 *   - +0xf4 (int): m_nWeaponSlot, active weapon slot index.
 *   - +0x118 (CWeaponInventory): embedded inventory queried via GetWeaponId(m_nWeaponSlot, 0) (0x00687f30).
 *   - +0x14c (CSoundEmitter*): m_pSound (vtable +0x30 PlaySound(int)).
 *   - +0x150 (int): m_nFireSoundId (-1 if unassigned).
 *   - +0x15c (float): m_fFireTimer, compared against weapon fire interval and cleared to 0.0f on shot spawn.
 *   - +0x16c (int): m_nShotsFired, incremented when the center projectile spawns.
 * - CFlyerGame (global pointer at 0x008885d4):
 *   - +0x448 (CProjectilePool): accessed via GetProjectilePool(), spawns via SpawnProjectile (0x00690f10).
 *   - +0x20dbc (CWeaponDef*): array of 0x84-byte (132-byte, 33*4) weapon definitions (+0x4c int m_bTripleShot, +0x50 float m_fFireInterval).
 * - CProjectile: +0x10 CSceneNode* m_pVisualNode (vtable +0xa0 ApplyRotation(Quaternion) taking and returning Quaternion by value), +0x40 Vector3 m_vDirection; vtable +0x28 OnSpawn(this, 0), +0x2c SetActive(1).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes three direction vectors: center (0, 1, 0), left (-0.26, 0.966, 0), right (+0.26, 0.966, 0), and queries ship position via GetPosition() (0x00685c00).
 * 2. Looks up the active weapon definition and returns 0 early if m_fFireInterval > m_fFireTimer.
 * 3. Spawns the center projectile; if non-null, resets m_fFireTimer to 0.0f, assigns vDirCenter, calls SetActive(1) and OnSpawn(this, 0), and increments m_nShotsFired.
 * 4. If m_bTripleShot is non-zero, spawns left and right projectiles, assigns vDirLeft/vDirRight, rotates their visual nodes by EulerToQuaternion(+/-15.0f, 0, 0) (0x005c4cc0), and activates/initializes both.
 * 5. Plays m_nFireSoundId if m_pSound != 0 and m_nFireSoundId != -1, then returns 0.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2). Caching CSceneNode* pNode = pLeft->m_pVisualNode before EulerToQuaternion spills pNode into the 4-byte slot at local +0x00, expanding the frame to 0x40 bytes while overlaying the 16-byte Quaternion temporaries across the dead 12-byte Vector3 direction slots.
 */

#include "je_common.h"

extern Quaternion EulerToQuaternion(float fYaw, float fPitch, float fRoll);

struct CSceneNode {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual Quaternion ApplyRotation(Quaternion q); // +0xa0
};

struct CPlayerShip;

struct CProjectile {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24();
    virtual void OnSpawn(CPlayerShip* pOwner, int nFlags); // +0x28
    virtual void SetActive(int bActive);                   // +0x2c

    unsigned char m_pad04[0x0c];
    CSceneNode* m_pVisualNode; // +0x10
    unsigned char m_pad14[0x2c];
    Vector3 m_vDirection;      // +0x40

    CSceneNode* GetVisualNode() { return m_pVisualNode; }
};

struct CWeaponDef {
    unsigned char m_pad00[0x4c];
    int m_bTripleShot;     // +0x4c
    float m_fFireInterval; // +0x50
    unsigned char m_pad54[0x30]; // total 0x84
};

struct CProjectilePool {
    CProjectile* SpawnProjectile(int nWeaponId, Vector3* pPos, int bPlayer, int nFaction);
};

struct CFlyerGame {
    unsigned char m_pad00[0x448];
    CProjectilePool m_projectilePool; // +0x448
    unsigned char m_pad449[0x20973];
    CWeaponDef* m_pWeaponDefs;        // +0x20dbc

    CProjectilePool* GetProjectilePool() { return &m_projectilePool; }
};

extern CFlyerGame* g_pFlyerGame;

struct CWeaponInventory {
    int GetWeaponId(int nSlot, int nIndex);
};

struct CSoundEmitter {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void PlaySound(int nSoundId); // +0x30
};

struct CPlayerShip {
    unsigned char m_pad00[0xd0];
    int m_nFaction;            // +0xd0
    unsigned char m_padD4[0x20];
    int m_nWeaponSlot;         // +0xf4
    unsigned char m_padF8[0x20];
    CWeaponInventory m_weapons;// +0x118
    unsigned char m_pad119[0x33];
    CSoundEmitter* m_pSound;   // +0x14c
    int m_nFireSoundId;        // +0x150
    unsigned char m_pad154[0x08];
    float m_fFireTimer;        // +0x15c
    unsigned char m_pad160[0x0c];
    int m_nShotsFired;         // +0x16c

    Vector3 GetPosition();
    int FirePrimaryWeapon();
};

int CPlayerShip::FirePrimaryWeapon() {
    Vector3 vDirCenter = { 0.0f, 1.0f, 0.0f };
    Vector3 vDirLeft = { -0.26f, 0.966f, 0.0f };
    Vector3 vDirRight = { 0.26f, 0.966f, 0.0f };
    Vector3 vPos = GetPosition();

    CWeaponDef* pDefs = g_pFlyerGame->m_pWeaponDefs;
    if (pDefs[m_weapons.GetWeaponId(m_nWeaponSlot, 0)].m_fFireInterval > m_fFireTimer) {
        return 0;
    }

    CProjectile* pCenter = g_pFlyerGame->GetProjectilePool()->SpawnProjectile(
        m_weapons.GetWeaponId(m_nWeaponSlot, 0), &vPos, 1, m_nFaction);
    if (pCenter != 0) {
        m_fFireTimer = 0.0f;
        pCenter->m_vDirection = vDirCenter;
        pCenter->SetActive(1);
        pCenter->OnSpawn(this, 0);
        m_nShotsFired++;
    }

    if (pDefs[m_weapons.GetWeaponId(m_nWeaponSlot, 0)].m_bTripleShot != 0) {
        CProjectile* pLeft = g_pFlyerGame->GetProjectilePool()->SpawnProjectile(
            m_weapons.GetWeaponId(m_nWeaponSlot, 0), &vPos, 1, m_nFaction);
        if (pLeft != 0) {
            pLeft->m_vDirection = vDirLeft;
            CSceneNode* pNode = pLeft->m_pVisualNode;
            pNode->ApplyRotation(EulerToQuaternion(15.0f, 0.0f, 0.0f));
            pLeft->SetActive(1);
            pLeft->OnSpawn(this, 0);
        }

        CProjectile* pRight = g_pFlyerGame->GetProjectilePool()->SpawnProjectile(
            m_weapons.GetWeaponId(m_nWeaponSlot, 0), &vPos, 1, m_nFaction);
        if (pRight != 0) {
            pRight->m_vDirection = vDirRight;
            CSceneNode* pNode = pRight->m_pVisualNode;
            pNode->ApplyRotation(EulerToQuaternion(-15.0f, 0.0f, 0.0f));
            pRight->SetActive(1);
            pRight->OnSpawn(this, 0);
        }
    }

    if (m_pSound != 0 && m_nFireSoundId != -1) {
        m_pSound->PlaySound(m_nFireSoundId);
    }

    return 0;
}

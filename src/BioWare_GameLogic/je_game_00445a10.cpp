// Function: je_game_00445a10
// Address:  0x00445a10 (938 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:14:36.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00445a10
/*
 * Notes:
 * CCombatCD::RegisterAttack (from ccombatcd.cpp) registers an active combat move or projectile attack for collision detection against nearby creatures, placeables, and the player character.
 * 
 * Parameters & Key Structures:
 * - `this` (`CCombatCD*`): Combat collision detection manager owning `QueueTargetCollisions` and `QueuePlayerCollision`.
 * - `oidSource` (`CObjectId`, 4B with self-assignment-guarded copy constructor `if (this != &other) m_id = other.m_id;`): Object ID of the attacking creature or projectile.
 * - `nMoveId` (`int`): Combat move identifier within the active martial style's move table (`CCombatStyle::m_pMoveTable` at `+0xc`).
 * - `nAttackIndex` (`int`): Attack/segment index forwarded to the collision queues.
 * - `nStyleId` (`uint32_t`): Unsigned index into `CStyleTable::m_pEntries` (`+0x4c`, 188-byte `0xbc` stride entries, count at `+0x50`).
 * - `bFlag` (`bool`): 1-byte boolean flag stored in queued collision records (`+0x1f4` in `QueuePlayerCollision`).
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nStyleId` against `CCombatRules::m_pStyleTable->GetStyle(nStyleId)` and checks `CCombatMove::m_bBroadcastable` (`+0x3c`); returns early if invalid or non-colliding.
 * 2. Resolves `pAttacker` (`GetObjectById(&oidSource)->AsCreature()`) and `pPlayer` (`GetPlayerCreature()`). Computes `fRange` as `7.4f` (`0x40eccccd`) if `pAttacker->HasEffect(0x1b)` is active, else `GetMoveRange(nMoveId, nStyleId) + 2.4f`, then caches `fRangeSq = fRange * fRange`.
 * 3. If `pAttacker` is non-null: queries `GetCurrentArea()->FindObjectsInRadius(&pAttacker->m_vPosition, 2, fRange, &pObjects, 1)` (creatures) and queues them via `QueueTargetCollisions`; checks squared distance `(pAttacker->m_vPosition - pPlayer->m_vPosition).LengthSquared() < fRangeSq` to invoke `QueuePlayerCollision`; then repeats the spatial query with object type `9` (placeables/props).
 * 4. Re-resolves `oidSource` as `CProjectile*` (`AsProjectile()`, vtable `+0x3c`). If non-null, repeats the same type-2 query (`&pProj->m_vPosition`), player squared-distance check (`pProj->GetPosition() - pPlayer->m_vPosition`), and type-9 query.
 * 
 * Codegen Details:
 * Using BioWare's inline `CAppBase::GetWorld()` and `CAppBase::GetCombatRules()` accessors alongside `bool bFlag` (preventing `bFlag` from competing with `nAttackIndex` for `ebx`) and a copy-constructed `GameVec3` with uninitialized `vDiff` assignment reproduces the exact 0x24-byte frame, default `/O2` 188-byte stride shift-add arithmetic, and all 306 instructions verbatim.
 */

#include "je_common.h"

struct GameVec3 {
    float x, y, z;

    inline GameVec3() {}
    inline GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    inline GameVec3(const GameVec3& o) : x(o.x), y(o.y), z(o.z) {}

    inline GameVec3 operator-(const GameVec3& rhs) const {
        return GameVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    inline float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};

struct CObjectId {
    uint32_t m_id;

    inline CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_id = other.m_id;
        }
    }
};

struct CCombatMove {
    uint8_t m_pad00[0x3c];
    int m_bBroadcastable;
};

struct CMoveTable {
    CCombatMove* GetMove(int nMoveId);
};

struct CCombatStyle {
    uint8_t m_pad00[0xc];
    CMoveTable* m_pMoveTable;
};

struct CStyleEntry {
    CCombatStyle* m_pStyle;
    uint8_t m_pad04[0xb8];
};

struct CStyleTable {
    uint8_t m_pad00[0x4c];
    CStyleEntry* m_pEntries;
    uint32_t m_nCount;

    inline CCombatStyle* GetStyle(uint32_t nStyleId) {
        if (nStyleId < m_nCount) {
            return m_pEntries[nStyleId].m_pStyle;
        }
        return 0;
    }
};

struct CCombatRules {
    uint8_t m_pad00[0xc];
    CStyleTable* m_pStyleTable;

    float GetMoveRange(int nMoveId, uint32_t nStyleId);
};

class CCreature {
public:
    uint8_t m_pad00[0x44];
    GameVec3 m_vPosition;

    int HasEffect(int nEffectId);
};

class CProjectile {
public:
    uint8_t m_pad00[0x44];
    GameVec3 m_vPosition;

    const GameVec3& GetPosition();
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0c() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CCreature* AsCreature() = 0;
    virtual void VFunc1c() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2c() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual CProjectile* AsProjectile() = 0;
};

struct CGameArea {
    uint32_t FindObjectsInRadius(GameVec3* pCenter, int nObjType, float fRadius, CObjectId** ppOutObjects, int bIncludeHidden);
};

struct CGameWorld {
    CGameArea* GetCurrentArea();
    CCreature* GetPlayerCreature();
    CGameObject* GetObjectById(CObjectId* pId);
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
    inline CGameWorld* GetWorld() { return m_pWorld; }
    uint8_t m_padA4[0x8];
    CCombatRules* m_pCombatRules;
    inline CCombatRules* GetCombatRules() { return m_pCombatRules; }
};

extern CAppBase* g_pApp;

class CCombatCD {
public:
    void QueueTargetCollisions(CObjectId oidSource, uint32_t nCount, CObjectId* pObjects, int nMoveId, int nAttackIndex, uint32_t nStyleId, bool bFlag);
    void QueuePlayerCollision(CObjectId oidSource, int nMoveId, int nAttackIndex, uint32_t nStyleId, bool bFlag);

    void RegisterAttack(CObjectId oidSource, int nMoveId, int nAttackIndex, uint32_t nStyleId, bool bFlag);
};

void CCombatCD::RegisterAttack(CObjectId oidSource, int nMoveId, int nAttackIndex, uint32_t nStyleId, bool bFlag) {
    CCombatRules* pRules = g_pApp->m_pCombatRules;
    if (!pRules->m_pStyleTable->GetStyle(nStyleId)) {
        return;
    }

    CCombatMove* pMove = pRules->m_pStyleTable->GetStyle(nStyleId)->m_pMoveTable->GetMove(nMoveId);
    if (!pMove->m_bBroadcastable) {
        return;
    }

    CCreature* pAttacker = g_pApp->GetWorld()->GetObjectById(&oidSource)->AsCreature();
    CCreature* pPlayer = g_pApp->GetWorld()->GetPlayerCreature();

    float fRange;
    if (pAttacker->HasEffect(0x1b)) {
        fRange = 7.4f;
    } else {
        fRange = g_pApp->GetCombatRules()->GetMoveRange(nMoveId, nStyleId) + 2.4f;
    }
    float fRangeSq = fRange * fRange;

    if (pAttacker) {
        CObjectId* pObjects = 0;
        uint32_t nCount = g_pApp->GetWorld()->GetCurrentArea()->FindObjectsInRadius(&pAttacker->m_vPosition, 2, fRange, &pObjects, 1);
        if (nCount) {
            QueueTargetCollisions(oidSource, nCount, pObjects, nMoveId, nAttackIndex, nStyleId, bFlag);
        }
        if (pPlayer) {
            GameVec3 vDiff;
            vDiff = pAttacker->m_vPosition - pPlayer->m_vPosition;
            if (vDiff.LengthSquared() < fRangeSq) {
                QueuePlayerCollision(oidSource, nMoveId, nAttackIndex, nStyleId, bFlag);
            }
        }
        pObjects = 0;
        nCount = g_pApp->GetWorld()->GetCurrentArea()->FindObjectsInRadius(&pAttacker->m_vPosition, 9, fRange, &pObjects, 1);
        if (nCount) {
            QueueTargetCollisions(oidSource, nCount, pObjects, nMoveId, nAttackIndex, nStyleId, bFlag);
        }
    }

    CProjectile* pProj = g_pApp->GetWorld()->GetObjectById(&oidSource)->AsProjectile();
    if (pProj) {
        CObjectId* pObjects = 0;
        uint32_t nCount = g_pApp->GetWorld()->GetCurrentArea()->FindObjectsInRadius(&pProj->m_vPosition, 2, fRange, &pObjects, 1);
        if (nCount) {
            QueueTargetCollisions(oidSource, nCount, pObjects, nMoveId, nAttackIndex, nStyleId, bFlag);
        }
        if (pPlayer) {
            GameVec3 vDiff;
            vDiff = pProj->GetPosition() - pPlayer->m_vPosition;
            if (vDiff.LengthSquared() < fRangeSq) {
                QueuePlayerCollision(oidSource, nMoveId, nAttackIndex, nStyleId, bFlag);
            }
        }
        pObjects = 0;
        nCount = g_pApp->GetWorld()->GetCurrentArea()->FindObjectsInRadius(&pProj->m_vPosition, 9, fRange, &pObjects, 1);
        if (nCount) {
            QueueTargetCollisions(oidSource, nCount, pObjects, nMoveId, nAttackIndex, nStyleId, bFlag);
        }
    }
}

// Function: je_crt_00438f10
// Address:  0x00438f10 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:39:42.701Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438f10
/*
 * Notes:
 * `CCombatReactionHelper::UpdateReaction` (at `0x00438f10`, 285 bytes) evaluates a combat actor's latest queued action and target focus state to either trigger a combat alert on the engine or redirect the active combat focus toward a live nearby opponent.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CCombatReactionHelper*`):
 *   - `+0x04`: `CCreatureObject* m_pCreature` — tracked creature holding its `CObjectId m_oid` at `+0x08` and current health `float m_fHealth` at `+0x48c`.
 *   - `+0x80`: `CActionArray* m_pActions` — bounds-checked dynamic array (`m_nCount` at `+0x00`, `m_pData` at `+0x08`, `sizeof(CActionEntry) = 0x18`, `m_nType` at `+0x04`) asserting via `exobase.h` line `0x72b` (`0x006531f0`) when out of bounds.
 * - `g_pGameEngine` (`0x0076c924`):
 *   - `+0xa0`: `CObjectManager* m_pObjectManager` — provides `GetPlayerCreature()` (`0x00424700`).
 *   - `+0xeb88`: `CObjectId m_oidFocusedTarget` — currently focused combat target ID (`CObjectId` copy constructor performs a `this != &other` guard).
 *   - `SetCombatAlert(1, 0)` (`0x0040bbc0`) and `SetFocusedTarget(CObjectId)` (`0x0040b870`).
 * 
 * ### Algorithm & Side Effects
 * 1. Returns immediately if `m_pCreature` is null.
 * 2. Reads `nLastType = m_pActions->GetActionType(m_pActions->m_nCount - 1)` (returning `-1` if the array is empty).
 * 3. Compares `g_pGameEngine->m_oidFocusedTarget` against `m_pCreature->m_oid`:
 *    - If equal: calls `g_pGameEngine->SetCombatAlert(1, 0)` unless `nLastType == 5` and `(float)rand() * (1.0f / 32767.0f) > 0.1f` (`0x006e2480` = `3.05185e-5f`, `0x006e2f38` = `0.1f`).
 *    - Otherwise, if `m_pCreature->m_fHealth > 0.0`, fetches `pPlayer = GetPlayerCreature()`, and if `m_oidFocusedTarget == pPlayer->m_oid` and `CheckProximity(0.3f)` (`0x00437620`) returns non-zero, calls `g_pGameEngine->SetFocusedTarget(m_pCreature->m_oid)`.
 * 
 * ### Compiler Codegen Notes
 * Checking `nIndex >= m_nCount || nIndex < 0` inside inlined `CActionArray::operator[]` lets MSVC 7.1 `/O2` fold away the redundant upper-bound check after `nLastIdx < m_nCount` in `GetActionType`, while `CObjectId`'s self-assignment-guarded copy constructor produces the exact `cmp reg, addr; je` sequences at L30, L67, and L83.
 */

#include "je_common.h"

extern "C" int32_t __cdecl rand();

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CActionEntry {
    uint32_t m_nField00;
    int32_t m_nType;
    uint8_t m_pad08[0x10];
};

class CActionArray {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    CActionEntry* m_pData;

    __forceinline CActionEntry& operator[](int32_t nIndex) {
        if (nIndex >= m_nCount || nIndex < 0) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }

    __forceinline int32_t GetActionType(int32_t nIndex) {
        if (nIndex > -1 && nIndex < m_nCount) {
            return (*this)[nIndex].m_nType;
        }
        return -1;
    }
};

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCreatureObject {
public:
    uint8_t m_pad00[0x08];
    CObjectId m_oid;
    uint8_t m_pad0C[0x480];
    float m_fHealth;
};

class CObjectManager {
public:
    CCreatureObject* GetPlayerCreature();
};

class CGameEngine {
public:
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager;
    uint8_t m_padA4[0xEAE4];
    CObjectId m_oidFocusedTarget;

    void SetCombatAlert(int32_t nFlag1, int32_t nFlag2);
    void SetFocusedTarget(CObjectId oidTarget);
};

extern CGameEngine* g_pGameEngine;

class CCombatReactionHelper {
public:
    uint32_t m_nField00;
    CCreatureObject* m_pCreature;
    uint8_t m_pad08[0x78];
    CActionArray* m_pActions;

    int32_t CheckProximity(float fThreshold);
    void UpdateReaction();
};

void CCombatReactionHelper::UpdateReaction() {
    if (!m_pCreature) {
        return;
    }

    int32_t nLastType = m_pActions->GetActionType(m_pActions->m_nCount - 1);

    CObjectId oidFocused = g_pGameEngine->m_oidFocusedTarget;
    if (oidFocused.m_nId == m_pCreature->m_oid.m_nId) {
        if (nLastType != 5 || (float)rand() * (1.0f / 32767.0f) <= 0.1f) {
            g_pGameEngine->SetCombatAlert(1, 0);
        }
    } else if (m_pCreature->m_fHealth > 0.0) {
        CCreatureObject* pPlayer = g_pGameEngine->m_pObjectManager->GetPlayerCreature();
        CObjectId oidCur = g_pGameEngine->m_oidFocusedTarget;
        if (oidCur.m_nId == pPlayer->m_oid.m_nId && CheckProximity(0.3f)) {
            g_pGameEngine->SetFocusedTarget(m_pCreature->m_oid);
        }
    }
}

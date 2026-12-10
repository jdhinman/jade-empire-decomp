// Function: je_crt_00438210
// Address:  0x00438210 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:06:11.019Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438210
/*
 * Notes:
 * CCombatActionCheck::EnsureFacingTarget (combat AI / target orientation gating subsystem) verifies that a creature is facing closely enough toward its current combat target before allowing an attack action to proceed, issuing a turn command if the angle exceeds ~30.7 degrees.
 * 
 * Parameters & Key Struct Offsets:
 * - pCreature ([esp+0x24] after prologue): CServerCreature* whose orientation is validated.
 *   - +0x44: Vector m_vPosition (x, y, z).
 *   - +0x50: Vector m_vOrientation (facing direction vector).
 *   - +0x58C: CCombatTargetState m_targetState providing GetCurrentTarget() (hidden-sret CObjectId).
 *   - virtual +0x28: IsDeadOrExcluded().
 * 
 * Algorithm & Side Effects:
 * 1. Queries pCreature->m_targetState.GetCurrentTarget() and resolves the target via CServerExoApp::GetCreatureById(oidTarget).
 * 2. If the target is null or IsDeadOrExcluded() returns non-zero, returns 1 (no turn required).
 * 3. Computes vToTarget = pTarget->m_vPosition - pCreature->m_vPosition, normalizes both a copy of pCreature->m_vOrientation and vToTarget, and computes their 3D dot product.
 * 4. If the dot product is strictly less than 0.86f (cos ~30.7 deg), invokes pCreature->TurnToFaceTarget(pTarget, 1, 0) and returns 0 to defer the combat action. Otherwise returns 1.
 * 
 * Compiler Codegen Notes:
 * Caching CServerExoApp* pServer reproduces the mov ecx, ds:g_pAppManager; mov ecx, [ecx+0xa0] load order, CObjectId's copy constructor forces hidden-sret reuse of the dead pCreature argument slot [esp+0x24], and an inline DotNormalized(Vector vA, Vector& vB) helper reproduces the exact x87/mov instruction scheduling between vToTarget and vA copy plus the exact (z*z + x*x) + y*y x87 evaluation order.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;

    void Normalize();
};

inline float DotNormalized(Vector vA, Vector& vB) {
    vA.Normalize();
    vB.Normalize();
    return vA.y * vB.y + (vA.z * vB.z + vA.x * vB.x);
}

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCombatTargetState {
public:
    CObjectId GetCurrentTarget();
};

class CServerCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09();
    virtual int32_t IsDeadOrExcluded();

    uint8_t m_pad04[0x40];
    Vector m_vPosition;
    Vector m_vOrientation;
    uint8_t m_pad5C[0x530];
    CCombatTargetState m_targetState;

    void TurnToFaceTarget(CServerCreature* pTarget, int32_t bImmediate, int32_t bFlags);
};

class CServerExoApp {
public:
    CServerCreature* GetCreatureById(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CCombatActionCheck {
public:
    int32_t EnsureFacingTarget(CServerCreature* pCreature);
};

int32_t CCombatActionCheck::EnsureFacingTarget(CServerCreature* pCreature) {
    CObjectId oidTarget = pCreature->m_targetState.GetCurrentTarget();
    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    CServerCreature* pTarget = pServer->GetCreatureById(oidTarget);
    if (!pTarget || pTarget->IsDeadOrExcluded()) {
        return 1;
    }

    Vector vToTarget;
    vToTarget.x = pTarget->m_vPosition.x - pCreature->m_vPosition.x;
    vToTarget.y = pTarget->m_vPosition.y - pCreature->m_vPosition.y;
    vToTarget.z = pTarget->m_vPosition.z - pCreature->m_vPosition.z;

    if (DotNormalized(pCreature->m_vOrientation, vToTarget) < 0.86f) {
        pCreature->TurnToFaceTarget(pTarget, 1, 0);
        return 0;
    }

    return 1;
}

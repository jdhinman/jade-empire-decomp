// Function: je_game_004d95c0
// Address:  0x004d95c0 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:06:48.124Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d95c0
/*
 * Notes:
 * CCombatController::SetCombatTarget (BioWare_GameLogic.cpp, 0x004d95c0, 292 bytes) validates a candidate combat target object ID, turns the owning creature toward the target when a direct path check fails, and records the new active target OID (or resets to OBJECT_INVALID).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCombatController* instance:
 *   - +0x00: m_pOwner (CGameObject*) owning creature object with self OID at +0x08 (m_oidSelf) and virtual GetAI() at vtable +0x18.
 *   - +0x54: m_oidTarget (uint32_t) active combat target OID.
 * - CGameObject virtuals: GetAI (+0x18), IsValidTarget (+0x5C), IsAlive (+0x94).
 * - oidTarget (uint32_t): candidate target object ID.
 * 
 * Algorithm & Side Effects:
 * Rejects OBJECT_INVALID (g_oidInvalid) or self-targeting (oidTarget == m_pOwner->m_oidSelf). Resolves pTarget through g_pAppManager->GetObjectArray()->GetObjectById(&oidLookup). Verifies pTarget is non-null, pTarget->IsAlive(), m_pOwner->GetAI() is non-null, and pTarget->IsValidTarget(). If m_pOwner->GetAI()->HasClearPathTo(oidTarget, 1000.0f, 0) returns 0, computes horizontal delta vDelta = SubtractVec3(pTarget->GetPosition(), m_pOwner->GetPosition()) with z zeroed, normalizes vDelta = NormalizeVector(vDelta), and calls m_pOwner->GetAI()->TurnInDirection(vDelta, 0, 0, 15.0f). Stores m_oidTarget = oidTarget and returns; if any validation fails, sets m_oidTarget = g_oidInvalid.
 * 
 * Compiler Codegen Notes:
 * Using the inline accessor CAppManager::GetObjectArray() with a local oidLookup preserves oidTarget in ebx while scheduling mov [esp+0x28], ebx before mov ecx, [ecx+0xA0], and reassigning vDelta = NormalizeVector(vDelta) reproduces the exact 0x18-byte frame and double struct copy from eax.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

extern CFloatVec3 __cdecl SubtractVec3(const CFloatVec3& a, const CFloatVec3& b);
extern CFloatVec3 __cdecl NormalizeVector(const CFloatVec3& v);

class CCreatureAI {
public:
    int32_t HasClearPathTo(uint32_t oidTarget, float fMaxDist, int32_t bFlag);
    void TurnInDirection(CFloatVec3 vDir, int32_t nArg2, int32_t nArg3, float fSpeed);
};

class CGameObject {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {}
    virtual CCreatureAI* GetAI() { return 0; }
    virtual void V07() {} virtual void V08() {} virtual void V09() {} virtual void V0A() {}
    virtual void V0B() {} virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void V0F() {} virtual void V10() {} virtual void V11() {} virtual void V12() {}
    virtual void V13() {} virtual void V14() {} virtual void V15() {} virtual void V16() {}
    virtual int32_t IsValidTarget() { return 0; }
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {}
    virtual int32_t IsAlive() { return 0; }

    uint32_t m_nField04;
    uint32_t m_oidSelf;

    const CFloatVec3& GetPosition();
};

class CObjectArray {
public:
    CGameObject* GetObjectById(uint32_t* pOid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_oidInvalid;

class CCombatController {
public:
    CGameObject* m_pOwner;
    uint8_t m_pad04[0x50];
    uint32_t m_oidTarget;

    void SetCombatTarget(uint32_t oidTarget);
};

void CCombatController::SetCombatTarget(uint32_t oidTarget) {
    if (oidTarget != g_oidInvalid && oidTarget != m_pOwner->m_oidSelf) {
        uint32_t oidLookup = oidTarget;
        CGameObject* pTarget = g_pAppManager->GetObjectArray()->GetObjectById(&oidLookup);
        if (pTarget && pTarget->IsAlive() && m_pOwner->GetAI() && pTarget->IsValidTarget()) {
            if (!m_pOwner->GetAI()->HasClearPathTo(oidTarget, 1000.0f, 0)) {
                CFloatVec3 vDelta = SubtractVec3(pTarget->GetPosition(), m_pOwner->GetPosition());
                vDelta.z = 0.0f;
                vDelta = NormalizeVector(vDelta);
                m_pOwner->GetAI()->TurnInDirection(vDelta, 0, 0, 15.0f);
            }
            m_oidTarget = oidTarget;
            return;
        }
    }
    m_oidTarget = g_oidInvalid;
}

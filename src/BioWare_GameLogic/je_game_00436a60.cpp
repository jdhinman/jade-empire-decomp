// Function: je_game_00436a60
// Address:  0x00436a60 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:07:53.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436a60
/*
 * Notes:
 * CCombatPairMetrics::Initialize (combat system / creature engagement metrics subsystem) binds an attacker/target creature pair and attack type to a combat metrics record and calculates their surface-to-surface (edge-to-edge) separation distance.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCombatPairMetrics instance.
 *   - +0x04: m_pAttacker (CServerCreature*).
 *   - +0x0C: m_pTarget (CServerCreature*).
 *   - +0x10: m_nAttackType (uint32_t).
 *   - +0x14: m_fEdgeDistance (float, center distance minus both creatures' bounding radii).
 * - oidAttacker ([esp+0x18]), oidTarget ([esp+0x1C]), nAttackType ([esp+0x20]): object IDs and attack classification (callee cleans 12 bytes via ret 0xC).
 * - CServerCreature: +0x44 Vector m_vPosition, virtual +0xDC GetBoundingRadius().
 * 
 * Algorithm & Side Effects:
 * 1. Resolves oidAttacker via CServerExoApp::GetGameObject and checks AsCreature() (virtual +0x18); returns 0 if null, otherwise stores m_pAttacker (+0x04).
 * 2. Resolves oidTarget similarly; returns 0 if null or not a creature (note m_pAttacker already written), otherwise stores m_pTarget (+0x0C) and m_nAttackType (+0x10).
 * 3. Computes m_fEdgeDistance = VectorMagnitude(m_pAttacker->m_vPosition - m_pTarget->m_vPosition) - m_pAttacker->GetBoundingRadius() - m_pTarget->GetBoundingRadius() and returns 1.
 * 
 * Compiler Codegen Notes:
 * An inline Vector::operator- returning Vector(x - o.x, y - o.y, z - o.z) evaluates components right-to-left (z, y, x) into the 12-byte stack temporary via RVO, while chaining VectorMagnitude and both virtual GetBoundingRadius() subtractions in a single expression causes MSVC to shrink-wrap push ebx, cache m_pAttacker/m_pTarget in edi/ebx across calls, and reuse the dead nAttackType parameter slot [esp+0x24] for the intermediate distance.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
};

float VectorMagnitude(const Vector& v);

struct CObjectId {
    uint32_t m_nId;
};

class CServerCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54();
    virtual float GetBoundingRadius();

    uint8_t m_pad04[0x40];
    Vector m_vPosition;
};

class CGameObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05();
    virtual CServerCreature* AsCreature();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;

    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CCombatPairMetrics {
public:
    uint32_t m_pad00;
    CServerCreature* m_pAttacker;
    uint32_t m_pad08;
    CServerCreature* m_pTarget;
    uint32_t m_nAttackType;
    float m_fEdgeDistance;

    int32_t Initialize(CObjectId oidAttacker, CObjectId oidTarget, uint32_t nAttackType);
};

int32_t CCombatPairMetrics::Initialize(CObjectId oidAttacker, CObjectId oidTarget, uint32_t nAttackType) {
    CGameObject* pAttackerObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidAttacker);
    if (!pAttackerObj || !pAttackerObj->AsCreature()) {
        return 0;
    }
    m_pAttacker = pAttackerObj->AsCreature();

    CGameObject* pTargetObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);
    if (!pTargetObj || !pTargetObj->AsCreature()) {
        return 0;
    }
    m_pTarget = pTargetObj->AsCreature();
    m_nAttackType = nAttackType;

    m_fEdgeDistance = VectorMagnitude(m_pAttacker->m_vPosition - m_pTarget->m_vPosition)
                    - m_pAttacker->GetBoundingRadius()
                    - m_pTarget->GetBoundingRadius();
    return 1;
}

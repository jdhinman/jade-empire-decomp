// Function: je_crt_00438650
// Address:  0x00438650 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:42:30.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438650
/*
 * Notes:
 * CCombatSightChecker::HasClearLineOfSight (Engine_Runtime_CRT.cpp, 0x00438650, 298 bytes) checks whether an enabled sight-checker between a source creature and target creature has an unobstructed line-of-sight ray between their eye-height world positions.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCombatSightChecker* instance:
 *   - +0x04: m_pSource (CCreatureObject*) observer creature.
 *   - +0x0C: m_pTarget (CCreatureObject*) observed target creature.
 *   - +0x150: m_bEnabled (int32_t) must be non-zero to perform the raycast.
 * - CCreatureObject layout: vtable +0xDC virtual GetCollisionRadius(); m_oidSelf (+0x08, 4-byte CObjectId with self-checking copy ctor); m_vPosition (+0x44, CFloatVec3); m_pHeightComp (+0x524, CHeightComponent* with GetEyeOffset()).
 * - CRayResult (0x6C bytes, constructed via CRayResult::CRayResult): m_nField58 (+0x58, cleared to 0), m_nRayFlags (+0x60, set to 2).
 * 
 * Algorithm & Side Effects:
 * Initializes bClear = 0. If m_bEnabled, m_pSource, m_pSource->m_pHeightComp, m_pTarget, and m_pTarget->m_pHeightComp are all non-null, adds each creature's GetEyeOffset() to its world position Z, constructs a CRayResult with m_nRayFlags = 2 and m_nField58 = 0, queries m_pSource->GetCollisionRadius(), and invokes g_pAppManager->GetModule()->GetAreaCollision()->CastSightRay(&vStart, &vEnd, &fRadius, fSrcEye, &rayResult, m_pSource->m_oidSelf, 0). Sets bClear = 1 when CastSightRay returns 1, and returns bClear.
 * 
 * Compiler Codegen Notes:
 * Using scalar uint32_t fields in CRayResult avoids /GS stack cookies, declaring int32_t bClear = 0 causes MSVC 7.1 (/O2) to hold 0 in edi (push edi / xor edi, edi) across all null checks and arguments, and CAppManager::GetModule() orders the module lookup before argument pushes across all 83 instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

struct CRayResult {
    uint32_t m_f00, m_f04, m_f08, m_f0C;
    uint32_t m_f10, m_f14, m_f18, m_f1C;
    uint32_t m_f20, m_f24, m_f28, m_f2C;
    uint32_t m_f30, m_f34, m_f38, m_f3C;
    uint32_t m_f40, m_f44, m_f48, m_f4C;
    uint32_t m_f50, m_f54;
    uint32_t m_nField58;
    uint32_t m_nField5C;
    uint32_t m_nRayFlags;
    uint32_t m_f64, m_f68;

    CRayResult();
};

class CHeightComponent {
public:
    float GetEyeOffset();
};

class CCreatureObject {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {}
    virtual float GetCollisionRadius() { return 0.0f; }

    uint32_t m_nField04;
    CObjectId m_oidSelf;
    uint8_t m_pad0C[0x38];
    CFloatVec3 m_vPosition;
    uint8_t m_pad50[0x4D4];
    CHeightComponent* m_pHeightComp;
};

class CAreaCollision {
public:
    int32_t CastSightRay(const CFloatVec3* pStart, const CFloatVec3* pEnd, float* pOutRadius, float fEyeHeight, CRayResult* pResult, CObjectId oidIgnore, int32_t nZero);
};

class CClientModule {
public:
    CAreaCollision* GetAreaCollision();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CClientModule* m_pModule;

    CClientModule* GetModule() { return m_pModule; }
};

extern CAppManager* g_pAppManager;

class CCombatSightChecker {
public:
    uint32_t m_nField00;
    CCreatureObject* m_pSource;
    uint32_t m_nField08;
    CCreatureObject* m_pTarget;
    uint8_t m_pad10[0x140];
    int32_t m_bEnabled;

    int32_t HasClearLineOfSight();
};

int32_t CCombatSightChecker::HasClearLineOfSight() {
    int32_t bClear = 0;
    if (m_bEnabled && m_pSource && m_pSource->m_pHeightComp && m_pTarget && m_pTarget->m_pHeightComp) {
        float fSrcEye = m_pSource->m_pHeightComp->GetEyeOffset();
        CFloatVec3 vStart = m_pSource->m_vPosition;
        vStart.z += fSrcEye;

        CFloatVec3 vEnd = m_pTarget->m_vPosition;
        vEnd.z += m_pTarget->m_pHeightComp->GetEyeOffset();

        CRayResult rayResult;
        rayResult.m_nRayFlags = 2;
        rayResult.m_nField58 = 0;

        float fRadius = m_pSource->GetCollisionRadius();
        if (g_pAppManager->GetModule()->GetAreaCollision()->CastSightRay(
                &vStart, &vEnd, &fRadius, fSrcEye, &rayResult, m_pSource->m_oidSelf, 0) == 1) {
            bClear = 1;
        }
    }

    return bClear;
}

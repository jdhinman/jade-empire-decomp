// Function: je_game_00687940
// Address:  0x00687940 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:54:12.431Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687940
/*
 * Notes:
 * CProjectileActor::UpdateProjectile (BioWare_GameLogic.cpp, 0x00687940, 273 bytes) advances an active airborne projectile actor each simulation tick, accounting for slow-motion focus time dilation and ceiling expiration bounds.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CProjectileActor* instance:
 *   - vtable +0x24 (slot 9): virtual void OnExpire(float fParam) invoked with 2.0f when the projectile exceeds the vertical world boundary.
 *   - +0x04: m_nState (int32_t) flight state (advances position when state is 1, 2, or 4).
 *   - +0x08: m_fSpeed (float) scalar travel speed.
 *   - +0x10: m_pRenderNode (CRenderNode*) scene node providing virtual SetPosition (vtable +0x9C) and GetPosition (vtable +0xAC).
 *   - +0x40: m_vDirection (CFloatVec3) travel direction vector.
 *   - +0x50: m_nSlowMoAffected (int32_t) flag equal to 1 when time-dilation compensation applies.
 * - g_pGameRules (CGameRules*): global rules singleton containing m_bSlowMotion (+0x314), m_fTimeScale (+0x320), and m_fMaxZ (+0x20E4C).
 * - fDeltaTime (float): elapsed frame delta in seconds.
 * 
 * Algorithm & Side Effects:
 * Calls BaseUpdate(fDeltaTime). If global slow-motion is enabled and m_nSlowMoAffected == 1, divides fDeltaTime by g_pGameRules->m_fTimeScale so the projectile keeps its intended real-time speed. In active flight states (1, 2, or 4), computes vStep = (m_vDirection * fDeltaTime) * m_fSpeed, adds it to m_pRenderNode->GetPosition(), commits the new position via SetPosition(vNewPos), and triggers virtual OnExpire(2.0f) if vNewPos.z exceeds g_pGameRules->m_fMaxZ + 5.0f.
 * 
 * Compiler Codegen Notes:
 * Defining CFloatVec3::operator*(float) const as a member operator lets MSVC 7.1 (/O2) spill m_fSpeed once into the argument stack slot and emit three direct fmul DWORD PTR [esp+0x34] instructions without an extra fld/fmul/fstp sequence on the y component.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CFloatVec3 operator*(float s) const { return CFloatVec3(x * s, y * s, z * s); }
};

inline CFloatVec3 operator+(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

class CRenderNode {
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
    virtual void V24() {} virtual void V25() {} virtual void V26() {}
    virtual CFloatVec3 SetPosition(CFloatVec3 vPos) { return vPos; }
    virtual void V28() {} virtual void V29() {} virtual void V2A() {}
    virtual CFloatVec3 GetPosition() { return CFloatVec3(); }
};

class CGameRules {
public:
    uint8_t m_pad00[0x314];
    uint8_t m_bSlowMotion;
    uint8_t m_pad315[0x0B];
    float m_fTimeScale;
    uint8_t m_pad324[0x20B28];
    float m_fMaxZ;
};

extern CGameRules* g_pGameRules;

class CProjectileActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {}
    virtual void OnExpire(float fParam) {}

    int32_t m_nState;
    float m_fSpeed;
    uint32_t m_nField0C;
    CRenderNode* m_pRenderNode;
    uint8_t m_pad14[0x2C];
    CFloatVec3 m_vDirection;
    uint32_t m_nField4C;
    int32_t m_nSlowMoAffected;

    void BaseUpdate(float fDeltaTime);
    void UpdateProjectile(float fDeltaTime);
};

void CProjectileActor::UpdateProjectile(float fDeltaTime) {
    BaseUpdate(fDeltaTime);
    if (g_pGameRules->m_bSlowMotion && m_nSlowMoAffected == 1) {
        fDeltaTime /= g_pGameRules->m_fTimeScale;
    }
    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        CFloatVec3 vStep = (m_vDirection * fDeltaTime) * m_fSpeed;
        CFloatVec3 vNewPos = vStep + m_pRenderNode->GetPosition();
        m_pRenderNode->SetPosition(vNewPos);
        if (g_pGameRules->m_fMaxZ + 5.0f < vNewPos.z) {
            OnExpire(2.0f);
        }
    }
}

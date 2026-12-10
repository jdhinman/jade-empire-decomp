// Function: je_game_0068b780
// Address:  0x0068b780 (282 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:51:36.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b780
/*
 * Notes:
 * CProjectileEffect::LaunchProjectile (BioWare_GameLogic.cpp, 0x0068b780, 282 bytes) initializes and launches a directional projectile visual effect from a start world position toward a target endpoint.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CProjectileEffect* instance:
 *   - +0x0C: m_fSpawnOffset (float) backward pull-back distance applied along the normalized travel direction when placing the initial render node.
 *   - +0x10: m_pRenderNode (CRenderNode*) scene node whose vtable slot +0x9C (index 39) is SetPosition(CFloatVec3) returning a CFloatVec3 by value.
 *   - +0x40: m_vDirection (CFloatVec3) normalized unit vector from *pStart toward *pEnd.
 *   - +0x150: m_vTargetPos (CFloatVec3) cached world-space destination point.
 *   - +0x15C: m_nField15C (uint32_t) flight progress/state counter cleared to 0 on launch.
 *   - +0x164: m_fBestDist (float) closest distance tracker initialized to FLT_MAX (3.4028234663852886e+38f).
 * - nVfxId, pStart, pEnd, nArg4, nArg5, nArg6: effect resource ID, start/end CFloatVec3 pointers, and forwarding launch flags passed to LoadBaseEffect.
 * 
 * Algorithm & Side Effects:
 * Delegates base visual asset instantiation to LoadBaseEffect(nVfxId, pStart, nArg4, nArg5, nArg6). When loading succeeds (non-zero return), computes the normalized displacement NormalizeVector(*pEnd - *pStart) into m_vDirection, copies *pEnd into m_vTargetPos, resets m_nField15C to 0 and m_fBestDist to FLT_MAX, positions m_pRenderNode at *pStart - m_vDirection * m_fSpawnOffset via virtual SetPosition, and returns 1. Returns 0 without mutating projectile trajectory state if LoadBaseEffect fails.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) preserves the positive if (LoadBaseEffect(...)) control flow with early tail return 0, inlines CFloatVec3 operator- and operator*, allocates hidden sret temporaries for NormalizeVector and virtual SetPosition on a 0x4C-byte frame, and emits x87 fld/fsub/fmul/fstp sequences directly into stack-passed vector arguments.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CFloatVec3 operator*(const CFloatVec3& v, float s) {
    return CFloatVec3(v.x * s, v.y * s, v.z * s);
}

extern CFloatVec3 __cdecl NormalizeVector(const CFloatVec3& v);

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
};

class CProjectileEffect {
public:
    uint8_t m_pad00[0x0C];
    float m_fSpawnOffset;
    CRenderNode* m_pRenderNode;
    uint8_t m_pad14[0x2C];
    CFloatVec3 m_vDirection;
    uint8_t m_pad4C[0x104];
    CFloatVec3 m_vTargetPos;
    uint32_t m_nField15C;
    uint32_t m_nField160;
    float m_fBestDist;

    int32_t LoadBaseEffect(int32_t nVfxId, const CFloatVec3* pStart, uint32_t nArg4, uint32_t nArg5, uint32_t nArg6);
    int32_t LaunchProjectile(int32_t nVfxId, const CFloatVec3* pStart, const CFloatVec3* pEnd, uint32_t nArg4, uint32_t nArg5, uint32_t nArg6);
};

int32_t CProjectileEffect::LaunchProjectile(int32_t nVfxId, const CFloatVec3* pStart, const CFloatVec3* pEnd, uint32_t nArg4, uint32_t nArg5, uint32_t nArg6) {
    if (LoadBaseEffect(nVfxId, pStart, nArg4, nArg5, nArg6)) {
        m_vDirection = NormalizeVector(*pEnd - *pStart);
        m_vTargetPos = *pEnd;
        m_nField15C = 0;
        m_fBestDist = 3.4028234663852886e+38f;
        m_pRenderNode->SetPosition(*pStart - m_vDirection * m_fSpawnOffset);
        return 1;
    }

    return 0;
}

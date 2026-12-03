// Function: je_render_00635390
// Address:  0x00635390 (1142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:30.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00635390
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp particle collision, bounce, and surface-rest resolution method (VA 0x00635390, 1142 bytes, 325 instructions, __thiscall ret 0x10, 0x34-byte local frame) on a ParticleEmitter object (this in ECX). Resets the emitter's cached CollisionInfo structure at [this+0x230] (clearing its CExoArrayList ignore list count at +0x50 and setting query flags (2, 0)), then conditionally appends particle->m_nIgnoreObject (+0x70) to the CExoArrayList at [CollisionInfo+0x4c] when [EmitterData+0xdc] ([this+0x4]+0xdc) and the ignore object ID are non-zero. Performs a segment line-check from *prevPos to particle->m_vPos (+0x08) via the global CollisionWorld vtable slot +0x34; if no hit occurs, returns immediately. On impact, computes full step and hit segment lengths via VectorMagnitude (0x005c09a0); when both full distance and dt are strictly positive, linearly interpolates particle->m_vVel (+0x5c) toward average step velocity (pos - prevPos) / dt (0x004185c0) by distHit / distFull, then snaps particle->m_vPos to hitPos. If m_fBounce ([this+0xa8]) is non-zero, decomposes velocity along the surface normal [CollisionInfo+0x84], reflects the normal component by -m_fBounce while damping the tangential component by 0.75f, and returns early if the post-bounce squared speed is not less than 0.5f. Otherwise (zero bounce or slow post-bounce speed), marks the particle at rest ([particle+0x68] = 1), zeroes m_vVel, aligns particle->m_qOrientation (+0x34) from (0, 0, 1) to the hit normal via 0x005c14d0, copies the hit normal into particle->m_vNormal (+0x44), offsets particle->m_vPos by 0.02f along the normal to prevent Z-fighting, and sets *outKill = 1 if the hit surface check (0x005d4fb0 on [CollisionInfo+0x78], 0) returns false. ABI/codegen notes: non-POD AuroraQuat constructors trigger MSVC 2003 memberwise dword copy via lea ecx,[ebp+0x34]; inline AuroraVec3::Dot reproduces both dot-product x87 memory-operand sequences and !(speedSq < 0.5f) yields exact fcomp/fnstsw/test ah,0x5/jp branching.
 */

#include "je_common.h"

struct AuroraVec3 {
    float x, y, z;

    AuroraVec3() {}
    AuroraVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    AuroraVec3 operator+(const AuroraVec3& rhs) const {
        return AuroraVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    AuroraVec3 operator-(const AuroraVec3& rhs) const {
        return AuroraVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    AuroraVec3 operator*(float s) const {
        return AuroraVec3(x * s, y * s, z * s);
    }
    AuroraVec3& operator+=(const AuroraVec3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    float Dot(const AuroraVec3& rhs) const {
        return z * rhs.z + y * rhs.y + rhs.x * x;
    }
};

struct AuroraQuat { float x, y, z, w; AuroraQuat() {} AuroraQuat(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };

extern float __cdecl VectorMagnitude(const AuroraVec3& v);
extern AuroraVec3 __cdecl operator/(const AuroraVec3& v, float s);
extern AuroraQuat __cdecl QuaternionFromVectors(AuroraVec3 from, AuroraVec3 to);
extern bool __cdecl CheckHitSurface(uint32_t surfaceId, int32_t flags);

template <typename T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t size);

    void Add(T val) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num] = val;
        num++;
    }
};

struct CollisionInfo {
    uint8_t m_pad00[0x4c];
    CExoArrayList<uint32_t> m_ignoreList;
    uint8_t m_pad58[0x20];
    uint32_t m_nHitSurface;
    uint8_t m_pad7c[0x08];
    AuroraVec3 m_vHitNormal;

    void Reset();
    void ClearState();
    void SetQueryFlags(int32_t flags, int32_t mode);
};

struct EmitterData {
    uint8_t m_pad00[0xdc];
    uint8_t m_bIgnoreOwner;
};

struct Particle {
    uint32_t m_pad00[2];
    AuroraVec3 m_vPos;
    uint8_t m_pad14[0x20];
    AuroraQuat m_qOrientation;
    AuroraVec3 m_vNormal;
    uint8_t m_pad50[0x0c];
    AuroraVec3 m_vVel;
    uint8_t m_bAtRest;
    uint8_t m_pad69[0x07];
    uint32_t m_nIgnoreObject;
};

struct CollisionWorld {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual int32_t LineCheck(AuroraVec3 start, AuroraVec3 end, AuroraVec3* outHitPos, CollisionInfo* info);
};

extern CollisionWorld* g_pCollisionWorld;

struct ParticleEmitter {
    uint32_t m_pad00;
    EmitterData* m_pEmitterData;
    uint8_t m_pad08[0xa0];
    float m_fBounce;
    uint8_t m_padac[0x184];
    CollisionInfo* m_pCollision;

    void sub_00635390(Particle* particle, const AuroraVec3* prevPos, float dt, uint8_t* outKill);
};

void ParticleEmitter::sub_00635390(Particle* particle, const AuroraVec3* prevPos, float dt, uint8_t* outKill) {
    EmitterData* pData = m_pEmitterData;
    AuroraVec3 hitPos(0.0f, 0.0f, 0.0f);
    m_pCollision->Reset();
    m_pCollision->m_ignoreList.num = 0;
    m_pCollision->ClearState();
    m_pCollision->SetQueryFlags(2, 0);

    if (pData->m_bIgnoreOwner != 0 && particle->m_nIgnoreObject != 0) {
        m_pCollision->m_ignoreList.Add(particle->m_nIgnoreObject);
    }

    if (!g_pCollisionWorld->LineCheck(*prevPos, particle->m_vPos, &hitPos, m_pCollision)) {
        return;
    }

    float distFull = VectorMagnitude(particle->m_vPos - *prevPos);
    float distHit = VectorMagnitude(hitPos - *prevPos);
    if (distFull > 0.0f && dt > 0.0f) {
        float ratio = distHit / distFull;
        AuroraVec3 avgVel = (particle->m_vPos - *prevPos) / dt;
        particle->m_vVel = (particle->m_vVel - avgVel) * ratio + avgVel;
    }

    particle->m_vPos = hitPos;

    if (m_fBounce != 0.0f) {
        float dot = particle->m_vVel.Dot(m_pCollision->m_vHitNormal);
        AuroraVec3 vNormalVel = m_pCollision->m_vHitNormal * dot;
        AuroraVec3 vBounce = vNormalVel * (-m_fBounce);
        particle->m_vVel = (particle->m_vVel - vNormalVel) * 0.75f + vBounce;
        if (!(particle->m_vVel.Dot(particle->m_vVel) < 0.5f)) {
            return;
        }
    }

    particle->m_bAtRest = 1;
    particle->m_vVel = AuroraVec3(0.0f, 0.0f, 0.0f);
    particle->m_qOrientation = QuaternionFromVectors(AuroraVec3(0.0f, 0.0f, 1.0f), m_pCollision->m_vHitNormal);
    particle->m_vNormal = m_pCollision->m_vHitNormal;
    particle->m_vPos += m_pCollision->m_vHitNormal * 0.02f;
    if (!CheckHitSurface(m_pCollision->m_nHitSurface, 0)) {
        *outKill = 1;
    }
}

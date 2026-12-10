// Function: je_render_00634090
// Address:  0x00634090 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:24:29.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00634090
/*
 * Notes:
 * CParticleSystem::UpdateParticleBlend performs exponential-decay linear interpolation on active particle 3D vectors whenever `m_nBlendMode == 6` (offset +0x130). The `__thiscall` method takes one unused 4-byte stack parameter (`ret 0x4`) and returns immediately if the blend mode does not equal 6.
 * 
 * When active, it computes a frame-rate-independent exponential decay weight from the timestep `m_fStepTime` (float at offset +0xe8): `fWeight = 1.0f - (float)pow(2.0, (double)(m_fStepTime * -0.5f))` (invoking CRT intrinsic `_CIpow` at 0x006b3710 with double constant 2.0 at 0x006e37a0 and float -0.5f at 0x006e379c) and its complement `fInvWeight = 1.0f - fWeight`. If `m_nParticleCount > 0` (offset +0x1c4), it loops over each `CBlendParticle*` pointer in `m_ppParticles` (offset +0x1c0) and updates `pParticle->m_vCurrent` (offset +0x14) toward `pParticle->m_vTarget` (offset +0x08) via `pParticle->m_vCurrent = pParticle->m_vCurrent * fWeight + pParticle->m_vTarget * fInvWeight`.
 * 
 * Under MSVC 7.1 `/O2`, constructor-return RVO on `CFloatVec3::operator*` and `operator+` produces the exact 0x2c-byte local frame (two 4-byte weights plus three 12-byte vector temporaries), evaluates `m_vTarget * fInvWeight` first and `m_vCurrent * fWeight` second before summing componentwise, and matches all 57 instructions byte-for-byte.
 */

#include "je_common.h"
#include <math.h>

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CFloatVec3 operator+(const CFloatVec3& rhs) const {
        return CFloatVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    CFloatVec3 operator*(float fScale) const {
        return CFloatVec3(fScale * x, fScale * y, fScale * z);
    }
};

struct CBlendParticle {
    uint32_t m_pad00[2];
    CFloatVec3 m_vTarget;
    CFloatVec3 m_vCurrent;
};

class CParticleSystem {
public:
    uint8_t m_pad00[0xE8];
    float m_fStepTime;
    uint8_t m_padEC[0x44];
    int32_t m_nBlendMode;
    uint8_t m_pad134[0x8C];
    CBlendParticle** m_ppParticles;
    int32_t m_nParticleCount;

    void UpdateParticleBlend(int32_t nUnused);
};

void CParticleSystem::UpdateParticleBlend(int32_t nUnused) {
    if (m_nBlendMode == 6) {
        float fWeight = 1.0f - (float)pow(2.0, (double)(m_fStepTime * -0.5f));
        float fInvWeight = 1.0f - fWeight;

        for (int32_t i = 0; i < m_nParticleCount; ++i) {
            CBlendParticle* pParticle = m_ppParticles[i];
            pParticle->m_vCurrent = pParticle->m_vCurrent * fWeight + pParticle->m_vTarget * fInvWeight;
        }
    }
}

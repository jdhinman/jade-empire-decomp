// Function: je_render_00630da0
// Address:  0x00630da0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:01:26.934Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630da0
/*
 * Notes:
 * CParticleEmitter::ApplyEmitterDelta (VA 0x00630da0, Aurora_Renderer_D3D9.cpp) is a __thiscall (1 stack arg, ret 0x4) particle-emitter helper that translates both the current and previous world positions of a linked particle by the emitter's per-frame displacement vector.
 * 
 * Struct Layout:
 * - CParticleEmitter+0x16c: CVector m_vCurPos (current emitter world position).
 * - CParticleEmitter+0x178: CVector m_vPrevPos (previous emitter world position).
 * - CParticle+0x08: CVector m_vPos (particle current position).
 * - CParticle+0x14: CVector m_vPrevPos (particle previous position).
 * 
 * Parameters:
 * - pParticle (esp+0x4): CParticle* whose position pair is updated in place.
 * 
 * Algorithm & Side Effects:
 * Computes vDelta = m_vCurPos - m_vPrevPos and adds vDelta component-wise to both pParticle->m_vPos and pParticle->m_vPrevPos so particles locked to the emitter frame move with it without introducing spurious velocity trails.
 * 
 * Codegen Notes:
 * Matches 28/28 instructions (sub esp, 0xc, stack_delta=0) on the first pass under MSVC 7.1 (/O2 /Ob2), keeping vDelta.x and vDelta.y on the x87 stack while spilling vDelta.z to [esp+0x8].
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    inline CVector& operator+=(const CVector& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

static inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CParticle {
    unsigned char m_pad00[0x08];
    CVector m_vPos;
    CVector m_vPrevPos;
};

class CParticleEmitter {
public:
    unsigned char m_pad00[0x16c];
    CVector m_vCurPos;
    CVector m_vPrevPos;

    void ApplyEmitterDelta(CParticle* pParticle);
};

void CParticleEmitter::ApplyEmitterDelta(CParticle* pParticle) {
    CVector vDelta = m_vCurPos - m_vPrevPos;
    pParticle->m_vPos += vDelta;
    pParticle->m_vPrevPos += vDelta;
}

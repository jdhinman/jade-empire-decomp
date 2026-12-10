// Function: je_render_005f3a50
// Address:  0x005f3a50 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:26:51.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3a50
/*
 * Notes:
 * CWaterMesh::Update (VA 0x005f3a50, 393 bytes, Aurora_Renderer_D3D9.cpp) advances per-frame animation timers, procedural wave parameters, flow displacement, and active surface ripples for an Aurora D3D9 water mesh.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CWaterMesh` object (`m_ripples` array list at +0x0C with 24-byte `CWaterRipple` elements whose `m_fLifeRemaining` sits at +0x10; `m_vFlowVelocity` at +0x18; `m_vFrameDisplacement` at +0x24; `m_fPhaseA` at +0x84C; `m_fPhaseB` at +0x850; `m_fTimeA` at +0x854; `m_fTimeB` at +0x858; `m_fCyclePeriod` at +0x85C).
 * - `fDeltaTime` (stack +0x04, `ret 0x4`): Frame delta time in seconds.
 * - Global wave modulation scalars: `g_fWaveFreqScale` (0x75ed7c) and `g_fWaveAmpScale` (0x75ed80).
 * 
 * Algorithm & Side Effects:
 * 1. Increments `m_fTimeA` and `m_fTimeB` by `fDeltaTime`, wrapping `m_fTimeA` modulo `m_fCyclePeriod` and `m_fTimeB` modulo `m_fCyclePeriod / g_fWaveFreqScale`.
 * 2. When `m_fTimeB` wraps, rolls `rand() * (1.0f / 32768.0f)`; if above threshold, randomizes `g_fWaveFreqScale` in `[0.5, 1.5)` and `g_fWaveAmpScale` in `[1.0, 2.0)`.
 * 3. Updates normalized phases `m_fPhaseA`, `m_fPhaseB` and computes `m_vFrameDisplacement = m_vFlowVelocity * fDeltaTime`.
 * 4. Iterates `m_ripples`, decrementing each ripple's `m_fLifeRemaining` by `fDeltaTime` and calling `RemoveAt(i)` (0x5f32d0) when `< 0.0f`.
 * 
 * Modding & Codegen Notes:
 * Accessing elements through inline `GetData()` reproduces MSVC 7.1's exact `[edx+ebx*1+0x10]` SIB addressing order. Graphics mods can tune wave frequencies, flow speed, or ripple lifetimes here.
 */

#include "je_common.h"
#include <stdlib.h>

struct CWaterRipple {
    float m_fPosX;
    float m_fPosY;
    float m_fPosZ;
    float m_fRadius;
    float m_fLifeRemaining;
    float m_fMaxLife;
};

struct CWaterRippleList {
    CWaterRipple* m_pElements;
    int m_nNum;
    int m_nArraySize;

    void RemoveAt(int nIndex);
    CWaterRipple* GetData() { return m_pElements; }
};

struct CWaterVec3 {
    float x, y, z;

    CWaterVec3 operator*(float fScalar) const {
        CWaterVec3 v;
        v.x = x * fScalar;
        v.y = y * fScalar;
        v.z = z * fScalar;
        return v;
    }
};

extern float g_fWaveFreqScale;
extern float g_fWaveAmpScale;

class CWaterMesh {
public:
    unsigned char m_pad00[0x0C];
    CWaterRippleList m_ripples;
    CWaterVec3 m_vFlowVelocity;
    CWaterVec3 m_vFrameDisplacement;
    unsigned char m_pad30[0x81C];
    float m_fPhaseA;
    float m_fPhaseB;
    float m_fTimeA;
    float m_fTimeB;
    float m_fCyclePeriod;

    void Update(float fDeltaTime);
};

void CWaterMesh::Update(float fDeltaTime) {
    m_fTimeA += fDeltaTime;
    m_fTimeB += fDeltaTime;

    if (m_fTimeA > m_fCyclePeriod) {
        m_fTimeA -= m_fCyclePeriod;
    }
    if (m_fTimeB > m_fCyclePeriod / g_fWaveFreqScale) {
        m_fTimeB -= m_fCyclePeriod / g_fWaveFreqScale;
        if ((float)rand() * (1.0f / 32768.0f) > 0.5) {
            g_fWaveFreqScale = (float)rand() * (1.0f / 32768.0f) + 0.5f;
            g_fWaveAmpScale = (float)rand() * (1.0f / 32768.0f) + 1.0f;
        }
    }

    m_fPhaseA = m_fTimeA / m_fCyclePeriod;
    m_fPhaseB = m_fTimeB / (m_fCyclePeriod / g_fWaveFreqScale);
    m_vFrameDisplacement = m_vFlowVelocity * fDeltaTime;

    for (int i = 0; i < m_ripples.m_nNum; i++) {
        m_ripples.GetData()[i].m_fLifeRemaining -= fDeltaTime;
        if (m_ripples.GetData()[i].m_fLifeRemaining < 0.0f) {
            m_ripples.RemoveAt(i);
            i--;
        }
    }
}

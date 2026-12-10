// Function: je_crt_0049c800
// Address:  0x0049c800 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:23:34.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c800
/*
 * Notes:
 * CFloatInterpolator::Update (gameplay / scalar parameter interpolation subsystem) advances a scalar float tween by fDeltaTime, clamps normalized progress t to [0, 1], evaluates the interpolated float via either a custom easing callback or the virtual default interpolator, and invokes the apply callback.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CFloatInterpolator instance (scalar specialization of the same interpolator template as CVectorInterpolator).
 *   - virtual +0x14: EvaluateDefault(const float& fStart, const float& fEnd, float fT).
 *   - +0x04: float m_fStart; +0x08: float m_fEnd.
 *   - +0x0C: float m_fElapsed; +0x10: float m_fInvDuration (reciprocal of duration; 0.0f triggers immediate completion).
 *   - +0x14: void (*m_pfnApply)(float, void*) cdecl callback applying the interpolated float.
 *   - +0x18: float (*m_pfnEase)(const float&, const float&, float) optional cdecl easing function.
 *   - +0x1C: void* m_pUserData passed to m_pfnApply.
 * - fDeltaTime ([esp+0x8] after push ecx): elapsed frame delta (callee cleans 4 bytes via ret 0x4). Returns clamped t in st(0).
 * 
 * Algorithm & Side Effects:
 * 1. Adds fDeltaTime to m_fElapsed. If m_fInvDuration == 0.0f, sets fT = 1.0f; otherwise computes fT = m_fElapsed * m_fInvDuration and clamps into [0, 1].
 * 2. If m_pfnEase is null, evaluates fVal = EvaluateDefault(m_fStart, m_fEnd, fT) and calls m_pfnApply(fVal, m_pUserData); otherwise evaluates fVal = m_pfnEase(m_fStart, m_fEnd, fT) and calls m_pfnApply(fVal, m_pUserData).
 * 3. Returns the clamped fT.
 * 
 * Compiler Codegen Notes:
 * Storing the evaluated float into a local float fVal in both branches before calling m_pfnApply causes MSVC to hoist the shared push fT and push &m_fEnd instructions above the null-check branch and merge both cdecl argument cleanups into add esp, 0x14 on the m_pfnEase path.
 */

#include "je_common.h"

class CFloatInterpolator {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04();
    virtual float EvaluateDefault(const float& fStart, const float& fEnd, float fT);

    float m_fStart;
    float m_fEnd;
    float m_fElapsed;
    float m_fInvDuration;
    void (*m_pfnApply)(float fValue, void* pUserData);
    float (*m_pfnEase)(const float& fStart, const float& fEnd, float fT);
    void* m_pUserData;

    float Update(float fDeltaTime);
};

inline float ClampUnit(float fVal) {
    if (1.0f < fVal) {
        return 1.0f;
    }
    if (0.0f > fVal) {
        return 0.0f;
    }
    return fVal;
}

float CFloatInterpolator::Update(float fDeltaTime) {
    m_fElapsed += fDeltaTime;
    float fT;
    if (m_fInvDuration == 0.0f) {
        fT = 1.0f;
    } else {
        fT = m_fElapsed * m_fInvDuration;
        if (0.0f > fT) {
            fT = 0.0f;
        } else {
            fT = ClampUnit(fT);
        }
    }

    if (!m_pfnEase) {
        float fVal = EvaluateDefault(m_fStart, m_fEnd, fT);
        m_pfnApply(fVal, m_pUserData);
    } else {
        float fVal = m_pfnEase(m_fStart, m_fEnd, fT);
        m_pfnApply(fVal, m_pUserData);
    }

    return fT;
}

// Function: je_game_00468150
// Address:  0x00468150 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:22:41.392Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00468150
/*
 * Notes:
 * CVectorInterpolator::Update (gameplay / camera & parameter interpolation subsystem) advances a 3D vector tween by fDeltaTime, clamps normalized progress t to [0, 1], evaluates the interpolated Vector via either a custom easing callback or the virtual default interpolator, and invokes the apply callback.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CVectorInterpolator instance.
 *   - virtual +0x10: EvaluateDefault(Vector& vOut, const Vector& vStart, const Vector& vEnd, float fT).
 *   - +0x04: Vector m_vStart; +0x10: Vector m_vEnd.
 *   - +0x1C: float m_fElapsed; +0x20: float m_fInvDuration (reciprocal of tween duration; 0.0f triggers immediate completion).
 *   - +0x24: void (*m_pfnApply)(Vector, void*) cdecl callback applying the interpolated value.
 *   - +0x28: Vector (*m_pfnEase)(const Vector&, const Vector&, float) optional cdecl easing function.
 *   - +0x2C: void* m_pUserData passed to m_pfnApply.
 * - fDeltaTime ([esp+0x4] on entry): elapsed frame delta (callee cleans 4 bytes via ret 0x4). Returns clamped t in st(0).
 * 
 * Algorithm & Side Effects:
 * 1. Adds fDeltaTime to m_fElapsed. If m_fInvDuration == 0.0f, sets fT = 1.0f; otherwise computes fT = m_fElapsed * m_fInvDuration and clamps into [0, 1].
 * 2. If m_pfnEase is null, calls virtual EvaluateDefault(vVal, m_vStart, m_vEnd, fT) and passes vVal by value to m_pfnApply(vVal, m_pUserData). Otherwise passes the hidden-sret result of m_pfnEase(m_vStart, m_vEnd, fT) directly to m_pfnApply.
 * 3. Returns the clamped fT.
 * 
 * Compiler Codegen Notes:
 * Using constant-on-LHS comparisons (0.0f > fT, 1.0f < fT) via ClampUnit reproduces the exact fld const; fcomp [esp+0x14] sequence, and declaring EvaluateDefault with an out Vector& parameter while m_pfnEase returns Vector by value causes MSVC to hoist all 4 shared argument pushes above the null-check branch.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

class CVectorInterpolator {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void EvaluateDefault(Vector& vOut, const Vector& vStart, const Vector& vEnd, float fT);

    Vector m_vStart;
    Vector m_vEnd;
    float m_fElapsed;
    float m_fInvDuration;
    void (*m_pfnApply)(Vector vValue, void* pUserData);
    Vector (*m_pfnEase)(const Vector& vStart, const Vector& vEnd, float fT);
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

float CVectorInterpolator::Update(float fDeltaTime) {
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
        Vector vVal;
        EvaluateDefault(vVal, m_vStart, m_vEnd, fT);
        m_pfnApply(vVal, m_pUserData);
    } else {
        m_pfnApply(m_pfnEase(m_vStart, m_vEnd, fT), m_pUserData);
    }

    return fT;
}

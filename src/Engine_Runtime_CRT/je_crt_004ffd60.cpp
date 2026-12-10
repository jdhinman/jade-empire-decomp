// Function: je_crt_004ffd60
// Address:  0x004ffd60 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:52:30.508Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffd60
/*
 * Notes:
 * CFloatInterpolator::Update advances a scalar time-based interpolator by fDeltaTime, clamps normalized progress t to [0.0, 1.0], evaluates the interpolated value via either a virtual evaluator or a custom cdecl function pointer, invokes the user apply callback, and returns t.
 * 
 * Parameters & Layout:
 * - this (ECX): CFloatInterpolator* with vtable (+0x00, virtual Evaluate at +0x14), m_fStartValue (float at +0x04), m_fEndValue (float at +0x08), m_fElapsedTime (float at +0x0C), m_fInvDuration (float at +0x10), m_pfnApplyCallback (cdecl void(*)(float, void*) at +0x14), m_pfnCustomEval (cdecl float(*)(float*, float*, float) at +0x18), and m_pUserData (void* at +0x1C).
 * - fDeltaTime ([esp+4]): float time increment in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pUserData is null, returns 1.0f immediately without modifying state.
 * 2. Adds fDeltaTime to m_fElapsedTime. If m_fInvDuration == 0.0f, sets fT = 1.0f; otherwise computes fT = m_fElapsedTime * m_fInvDuration, clamps negative values to 0.0f, and clamps to [0.0f, 1.0f] via ClampFloat.
 * 3. If m_pfnCustomEval is null, calls virtual Evaluate(&m_fStartValue, &m_fEndValue, fT); otherwise calls m_pfnCustomEval(&m_fStartValue, &m_fEndValue, fT).
 * 4. Invokes m_pfnApplyCallback(fVal, m_pUserData) and returns fT in st(0).
 * 
 * Codegen Details:
 * Ordering float comparisons with constants on the left (0.0f > fT, 1.0f < fT) produces the exact fld const / fcomp [esp+0xc] / test ah, 0x41; je and test ah, 0x5; jp sequence, and calling m_pfnApplyCallback(fVal, m_pUserData); return fT; in each branch matches all 79 instructions including the hoisted shared argument pushes and merged add esp, 0x14 cleanup.
 */

static inline float ClampFloat(float fVal, float fMin, float fMax) {
    if (fMax < fVal) {
        return fMax;
    }
    if (fMin > fVal) {
        return fMin;
    }
    return fVal;
}

class CFloatInterpolator {
public:
    float m_fStartValue;
    float m_fEndValue;
    float m_fElapsedTime;
    float m_fInvDuration;
    void (*m_pfnApplyCallback)(float fValue, void* pUserData);
    float (*m_pfnCustomEval)(float* pStart, float* pEnd, float fT);
    void* m_pUserData;

    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual float Evaluate(float* pStart, float* pEnd, float fT) = 0;

    float Update(float fDeltaTime);
};

float CFloatInterpolator::Update(float fDeltaTime) {
    if (!m_pUserData) {
        return 1.0f;
    }

    m_fElapsedTime += fDeltaTime;
    float fT;
    if (m_fInvDuration == 0.0f) {
        fT = 1.0f;
    } else {
        fT = m_fElapsedTime * m_fInvDuration;
        if (0.0f > fT) {
            fT = 0.0f;
        } else {
            fT = ClampFloat(fT, 0.0f, 1.0f);
        }
    }

    if (!m_pfnCustomEval) {
        float fVal = Evaluate(&m_fStartValue, &m_fEndValue, fT);
        m_pfnApplyCallback(fVal, m_pUserData);
        return fT;
    }
    float fVal = m_pfnCustomEval(&m_fStartValue, &m_fEndValue, fT);
    m_pfnApplyCallback(fVal, m_pUserData);
    return fT;
}

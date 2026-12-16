// Function: je_anim_004554b0
// Address:  0x004554b0 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:13:42.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004554b0
/*
 * Notes:
 * CEngineAnimation::DoInterpolation (388 bytes, from `.\cengineanimation.cpp` line 513) evaluates an active scalar engine animation based on elapsed world time, applies the configured easing/blend curve, updates `m_fCurrentValue`, and dispatches `ApplyValue`.
 * 
 * Parameters and struct layout:
 * - `this` (`CEngineAnimation*` in `ecx`):
 *   - `+0x04`: `m_nBlendType` (`unsigned char`): `0` = linear, `1` = quadratic ease-in (`t^2`), `2` = square-root ease-out (`sqrt(t)`), `3` = sinusoidal ease-in-out (`(sin(pi*t - pi/2) + 1) * 0.5`).
 *   - `+0x08 / +0x0c`: `m_nStartDay / m_nStartTime` (`unsigned int`).
 *   - `+0x10 / +0x14`: `m_nEndDay / m_nEndTime` (`unsigned int`).
 *   - `+0x1c`: `m_bFinished` (`int`), set to `1` once `fRatio >= 1.0f` or duration is zero.
 *   - `+0x20 / +0x24 / +0x28`: `m_fStartValue`, `m_fCurrentValue`, `m_fEndValue` (`float`).
 * - Globals: `g_pAppManager->m_pWorldTimer` (`+0xd0`, `m_nTicksPerDay` at `+0x38`) and `g_pExoBase->m_pDebug` (`+0x08`).
 * 
 * Algorithm and side effects:
 * 1. Queries current world time via `GetWorldTime`, then computes elapsed and total duration via `SubtractWorldTimes` and converts both to unsigned tick counts using `m_nTicksPerDay`.
 * 2. If total duration is zero or `elapsed / total >= 1.0f`, clamps `fRatio = 1.0f` and sets `m_bFinished = 1`.
 * 3. Transforms `fRatio` through the 4-case `m_nBlendType` switch; logs `"Invalid Blendtype in DoInterpolation()"` via `CExoDebug::AssertFail` if `m_nBlendType > 3`.
 * 4. Computes `m_fCurrentValue = (m_fEndValue - m_fStartValue) * fRatio + fStart`, calls `ApplyValue(m_fCurrentValue)`, and returns `m_fCurrentValue`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2 /Oi` emits a 4-entry direct jump table for `m_nBlendType`, inline x87 `fsqrt` and `fsin`, and unsigned-int-to-float bias correction (`+0x4f800000` when sign bit is set).
 */

#include <math.h>

struct CWorldTimer {
    unsigned char m_pad00[0x38];
    unsigned int m_nTicksPerDay;

    void GetWorldTime(unsigned int* pDay, unsigned int* pTime);
    void SubtractWorldTimes(
        unsigned int nDayA, unsigned int nTimeA,
        unsigned int nDayB, unsigned int nTimeB,
        unsigned int* pOutDay, unsigned int* pOutTime
    );
};

struct CAppManager {
    unsigned char m_pad00[0xd0];
    CWorldTimer* m_pWorldTimer;
};

struct CExoDebug {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

struct CEngineAnimation {
    unsigned char m_pad00[0x4];
    unsigned char m_nBlendType;   // +0x04
    unsigned char m_pad05[0x3];
    unsigned int m_nStartDay;     // +0x08
    unsigned int m_nStartTime;    // +0x0c
    unsigned int m_nEndDay;       // +0x10
    unsigned int m_nEndTime;      // +0x14
    unsigned char m_pad18[0x4];
    int m_bFinished;              // +0x1c
    float m_fStartValue;          // +0x20
    float m_fCurrentValue;        // +0x24
    float m_fEndValue;            // +0x28

    void ApplyValue(float fVal);
    float DoInterpolation();
};

float CEngineAnimation::DoInterpolation() {
    float fStart = m_fStartValue;
    unsigned int nCurDay, nCurTime;
    g_pAppManager->m_pWorldTimer->GetWorldTime(&nCurDay, &nCurTime);

    unsigned int nElapsedDay, nElapsedTime;
    g_pAppManager->m_pWorldTimer->SubtractWorldTimes(
        nCurDay, nCurTime, m_nStartDay, m_nStartTime, &nElapsedDay, &nElapsedTime
    );

    unsigned int nDurDay, nDurTime;
    g_pAppManager->m_pWorldTimer->SubtractWorldTimes(
        m_nEndDay, m_nEndTime, m_nStartDay, m_nStartTime, &nDurDay, &nDurTime
    );

    unsigned int nTicksPerDay = g_pAppManager->m_pWorldTimer->m_nTicksPerDay;
    unsigned int nTotalTicks = nTicksPerDay * nDurDay + nDurTime;
    float fRatio;
    if (nTotalTicks == 0) {
        fRatio = 1.0f;
        m_bFinished = 1;
    } else {
        unsigned int nElapsedTicks = nTicksPerDay * nElapsedDay + nElapsedTime;
        fRatio = (float)nElapsedTicks / (float)nTotalTicks;
        if (fRatio >= 1.0f) {
            fRatio = 1.0f;
            m_bFinished = 1;
        }
    }

    switch (m_nBlendType) {
        case 0:
            break;
        case 1:
            fRatio = fRatio * fRatio;
            break;
        case 2:
            fRatio = (float)sqrt(fRatio);
            break;
        case 3:
            fRatio = ((float)sin(fRatio * 3.1415927f - 1.5707964f) + 1.0f) * 0.5f;
            break;
        default:
            if (m_nBlendType > 3) {
                g_pExoBase->m_pDebug->AssertFail(513, ".\\cengineanimation.cpp", "Invalid Blendtype in DoInterpolation()");
            }
            break;
    }

    float fVal = (m_fEndValue - m_fStartValue) * fRatio + fStart;
    m_fCurrentValue = fVal;
    ApplyValue(fVal);
    return m_fCurrentValue;
}

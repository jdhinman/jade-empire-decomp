// Function: je_crt_00510ed0
// Address:  0x00510ed0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:29:28.549Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00510ed0
/*
 * Notes:
 * CCurve2D::SamplePair evaluates a pair of 1D animation curve channels (X and Y) at a given timestamp and returns whether the 2D curve is still active (either looping or before the end time of at least one channel).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 3 stack args `ret 0xC`, saved in `esi`): `CCurve2D*` containing two 16-byte `CCurveChannel` members (`m_curveX` at `+0x0`, `m_curveY` at `+0x10`) and `int m_bLoop` at `+0x20`.
 * - `CCurveChannel`: stores `unsigned int m_nFlags` (+0x0), `float* m_pTimes` (+0x4), `int m_nCount` (+0x8), and `int m_nCapacity` (+0xC), with `float Sample(float fTime, int bLoop)` (`0x510a00`) and inline `float GetKeyTime(int nIndex)`.
 * - `fTime` (`[esp+0x4]`, cached in `edi`), `pfOutX` (`[esp+0x8]`), `pfOutY` (`[esp+0xC]`): evaluation time and output pointers.
 * 
 * Algorithm and Side Effects:
 * 1. Evaluates `*pfOutX = m_curveX.Sample(fTime, m_bLoop)` and `*pfOutY = m_curveY.Sample(fTime, m_bLoop)`.
 * 2. Returns `1` if `m_bLoop` is non-zero, `fTime < m_curveX.GetKeyTime(m_curveX.m_nCount - 1)`, or `fTime < m_curveY.GetKeyTime(m_curveY.m_nCount - 1)`. Otherwise returns `0`.
 * 
 * Edge Cases and Compiler Details:
 * - Passing `m_curveY.m_nCount - 1` into inline `CCurveChannel::GetKeyTime(int)` reproduces the distinct `[esi+0x18]` load and `[ebx+0x8]` bounds comparison on `m_curveY` (whereas `m_curveX` CSEs both at `[esi+0x8]`), aligning all `ebx`/`esi`/`edi` allocations and both x87 `fcompp; fnstsw ax; test ah, 0x5; jnp` comparisons.
 */

struct CCurveChannel {
    unsigned int m_nFlags;
    float* m_pTimes;
    int m_nCount;
    int m_nCapacity;

    float Sample(float fTime, int bLoop);

    float GetKeyTime(int nIndex) {
        if (nIndex >= 0 && nIndex < m_nCount) {
            return m_pTimes[nIndex];
        }
        return 0.0f;
    }
};

class CCurve2D {
public:
    CCurveChannel m_curveX;
    CCurveChannel m_curveY;
    int m_bLoop;

    int SamplePair(float fTime, float* pfOutX, float* pfOutY);
};

int CCurve2D::SamplePair(float fTime, float* pfOutX, float* pfOutY) {
    *pfOutX = m_curveX.Sample(fTime, m_bLoop);
    *pfOutY = m_curveY.Sample(fTime, m_bLoop);
    if (m_bLoop || fTime < m_curveX.GetKeyTime(m_curveX.m_nCount - 1) || fTime < m_curveY.GetKeyTime(m_curveY.m_nCount - 1)) {
        return 1;
    }
    return 0;
}

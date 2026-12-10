// Function: je_game_00510a00
// Address:  0x00510a00 (306 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:13:34.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510a00
/*
 * Notes:
 * CKeyframeCurve::Evaluate (0x00510A00, 306 bytes, BioWare_GameLogic.cpp) evaluates a piecewise-linear floating-point keyframe curve at time fTime with optional periodic wrapping and cached segment-index lookup.
 * 
 * Parameters & Key Offsets:
 * - this (CKeyframeCurve*, ecx): keyframe curve descriptor.
 *   - +0x0000 m_pValues (float*): keyframe output values array.
 *   - +0x0004 m_pTimes (float*): strictly increasing keyframe timestamp array.
 *   - +0x0008 m_nCount (int32_t): number of keyframes.
 *   - +0x000C m_nLastIndex (int32_t): cached starting segment index updated on each lookup for O(1) sequential playback.
 * - fTime (float, [esp+0xC]): sample timestamp.
 * - bLoop (int32_t, [esp+0x10]): non-zero to wrap fTime modulo m_pTimes[m_nCount - 1] via repeated subtraction; zero to return 0.0f when fTime exceeds the curve duration.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0.0f if m_pTimes or m_pValues is null.
 * 2. If bLoop != 0, subtracts m_pTimes[m_nCount - 1] from fTime while fTime > m_pTimes[m_nCount - 1]; otherwise returns 0.0f if fTime > m_pTimes[m_nCount - 1].
 * 3. Scans forward from m_nLastIndex to m_nCount - 2 for the segment satisfying fTime >= m_pTimes[i] && fTime < m_pTimes[i + 1], then wraps to scan [0, m_nLastIndex) if not yet found, updating m_nLastIndex on match.
 * 4. Returns 0.0f if no interval matches; otherwise linearly interpolates between m_pValues[m_nLastIndex] and m_pValues[m_nLastIndex + 1].
 * 
 * Codegen Details:
 * - Indexing directly via m_nLastIndex (without a local nIdx copy) lets MSVC 7.1 CSE-hoist m_nLastIndex * 4 via two add ecx, ecx instructions and address both arrays as [ecx+ebx*1] and [ecx+ebp*1], matching all 113 instructions exactly.
 */

typedef signed int int32_t;

class CKeyframeCurve {
public:
    float* m_pValues;
    float* m_pTimes;
    int32_t m_nCount;
    int32_t m_nLastIndex;

    float Evaluate(float fTime, int32_t bLoop);
};

float CKeyframeCurve::Evaluate(float fTime, int32_t bLoop) {
    if (!m_pTimes || !m_pValues) {
        return 0.0f;
    }

    if (bLoop) {
        while (fTime > m_pTimes[m_nCount - 1]) {
            fTime -= m_pTimes[m_nCount - 1];
        }
    } else if (fTime > m_pTimes[m_nCount - 1]) {
        return 0.0f;
    }

    int32_t bFound = 0;
    for (int32_t i = m_nLastIndex; i < m_nCount - 1 && !bFound; i++) {
        if (fTime >= m_pTimes[i] && fTime < m_pTimes[i + 1]) {
            bFound = 1;
            m_nLastIndex = i;
        }
    }

    for (int32_t i = 0; i < m_nLastIndex && !bFound; i++) {
        if (fTime >= m_pTimes[i] && fTime < m_pTimes[i + 1]) {
            bFound = 1;
            m_nLastIndex = i;
        }
    }

    if (!bFound) {
        return 0.0f;
    }

    return ((fTime - m_pTimes[m_nLastIndex]) / (m_pTimes[m_nLastIndex + 1] - m_pTimes[m_nLastIndex])) * (m_pValues[m_nLastIndex + 1] - m_pValues[m_nLastIndex]) + m_pValues[m_nLastIndex];
}

// Function: je_game_0041f850
// Address:  0x0041f850 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:21:39.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f850
/*
 * Notes:
 * Advances a time-based interpolation track by fDeltaTime seconds and returns the incremental eased weight delta across the [m_fElapsedTime, m_fElapsedTime + fDeltaTime] interval.
 * 
 * Class & Fields (CInterpolationTrack):
 * - +0x58 (m_nInterpolationType): int selecting the easing curve (1 = sine ease-out, 2 = quadratic ease-in, 3 = square-root ease-out, default/0 = linear).
 * - +0x5C (m_fElapsedTime): float tracking cumulative elapsed time along the track; incremented by fDeltaTime at the end of every branch.
 * - +0x60 (m_fTotalDuration): float total duration of the interpolation interval (assumed non-zero by caller).
 * 
 * Algorithm & Easing Curves:
 * - Normalized endpoints are computed via a shared reciprocal fInvDuration = 1.0f / m_fTotalDuration, yielding fNewT = (m_fElapsedTime + fDeltaTime) * fInvDuration and fOldT = m_fElapsedTime * fInvDuration.
 * - Case 1 (Sine): returns sin(fNewT * PI/2) - sin(fOldT * PI/2) using the single-precision PI/2 constant 1.5707964f (0x3FC90FDB) and inline x87 fsin intrinsics.
 * - Case 2 (Quadratic): returns fNewT*fNewT - fOldT*fOldT, spilling fNewT to the 4-byte stack slot allocated by push ecx.
 * - Case 3 (Square-Root): returns sqrt(fNewT) - sqrt(fOldT) using inline x87 fsqrt intrinsics.
 * - Default (Linear): returns fDeltaTime / m_fTotalDuration directly.
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 lowers the 3-case switch into chained sub eax, 1 / je comparisons and tail-duplicates the post-switch m_fElapsedTime += fDeltaTime; return fResult; epilogue into all four branches.
 */

#include <math.h>

class CInterpolationTrack {
public:
    unsigned char m_pad00[0x58];
    int m_nInterpolationType;
    float m_fElapsedTime;
    float m_fTotalDuration;

    float AdvanceInterpolationWeight(float fDeltaTime);
};

float CInterpolationTrack::AdvanceInterpolationWeight(float fDeltaTime) {
    float fResult;
    switch (m_nInterpolationType) {
    case 1: {
        float fInvDuration = 1.0f / m_fTotalDuration;
        float fNewT = (m_fElapsedTime + fDeltaTime) * fInvDuration;
        float fOldT = m_fElapsedTime * fInvDuration;
        fResult = (float)(sin(fNewT * 1.5707964f) - sin(fOldT * 1.5707964f));
        break;
    }
    case 2: {
        float fInvDuration = 1.0f / m_fTotalDuration;
        float fNewT = (m_fElapsedTime + fDeltaTime) * fInvDuration;
        float fOldT = m_fElapsedTime * fInvDuration;
        fResult = fNewT * fNewT - fOldT * fOldT;
        break;
    }
    case 3: {
        float fInvDuration = 1.0f / m_fTotalDuration;
        float fNewT = (m_fElapsedTime + fDeltaTime) * fInvDuration;
        float fOldT = m_fElapsedTime * fInvDuration;
        fResult = (float)(sqrt(fNewT) - sqrt(fOldT));
        break;
    }
    default:
        fResult = fDeltaTime / m_fTotalDuration;
        break;
    }

    m_fElapsedTime += fDeltaTime;
    return fResult;
}

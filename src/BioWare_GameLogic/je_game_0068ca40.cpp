// Function: je_game_0068ca40
// Address:  0x0068ca40 (418 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:40:52.115Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068ca40
/*
 * Notes:
 * Subsystem: Minigame Spline Track Arc-Length Parameterization (BioWare_GameLogic.cpp).
 * Role: Precomputes the cumulative travel-time table (`m_pArcLengths`) and total duration (`m_fTotalTime`) for a cubic spline track used in the Flyer minigame by numerically integrating 12 sub-intervals per spline segment and dividing by track speed (`m_fSpeed`).
 * 
 * Parameters & Key Struct Offsets (`CMGTrack*` in `ecx`):
 * - `+0x08`: `float m_fSpeed` (constant traversal speed used to convert geometric arc length into elapsed time).
 * - `+0x154`: `float m_fTotalTime` (total track duration, copied from the final entry `m_pArcLengths[m_nControlPoints - 1]`).
 * - `+0x168`: `int m_nSplineType` (spline basis mode queried by same-TU `EvaluateBasis` at `0x68b5b0`).
 * - `+0x16c`: `int m_nControlPoints` (total spline control points, including endpoint padding; valid segments span `i = 2 .. m_nControlPoints - 2`).
 * - `+0x170`: `float* m_pArcLengths` (output cumulative time array of length `m_nControlPoints`).
 * - `+0x174`: `CVector3* m_pControlPoints` (12-byte control-point array).
 * 
 * Algorithm & Codegen Details:
 * Zeroes `m_pArcLengths[0]` and `m_pArcLengths[1]` and seeds `vPrev = (m_pControlPoints[1].x, m_pControlPoints[1].y, 0.0f)`. For each interior control segment `i` in `[2, m_nControlPoints - 1)`, samples `j = 0..12` (`fT = j / 12.0f`), accumulates the 2D spline point `(fX, fY)` over `k = -2..1` via `EvaluateBasis(k, fT) * m_pControlPoints[i + k]`, adds `VectorMagnitude(&(vPrev - (fX, fY, 0)))` (`0x5c09a0`) into `fSegLen`, and advances `vPrev`. Because `EvaluateBasis` (`0x68b5b0`) resides in the same TU and uses a 4-way jump table without clobbering `ecx` or `edx`, MSVC 7.1 (`/O2 /G7`) keeps `this` in `ecx` and `k` in `edx` across both basis calls inside the inner loop. Finally sets `m_pArcLengths[n - 1] = m_pArcLengths[n - 2]` and copies it to `m_fTotalTime`. Modders editing Flyer pacing or custom spline tracks can adjust `m_fSpeed` (`+0x08`) before calling `ComputeArcLengths`.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

extern "C" float VectorMagnitude(const CVector3* pVec);

class CMGTrack {
public:
    unsigned char m_pad00[0x8];
    float m_fSpeed;                   // +0x08
    unsigned char m_pad0c[0x148];
    float m_fTotalTime;               // +0x154
    unsigned char m_pad158[0x10];
    int m_nSplineType;                // +0x168
    int m_nControlPoints;             // +0x16c
    float* m_pArcLengths;             // +0x170
    CVector3* m_pControlPoints;       // +0x174

    __declspec(noinline) float EvaluateBasis(int nBasis, float fT);
    void ComputeArcLengths();
};

__declspec(noinline) float CMGTrack::EvaluateBasis(int nBasis, float fT) {
    if (m_nSplineType == 0) {
        switch (nBasis) {
            case -2: return fT * fT;
            case -1: return fT + 1.0f;
            case 0:  return fT - 1.0f;
            case 1:  return fT * 2.0f;
        }
    }
    return 0.0f;
}

void CMGTrack::ComputeArcLengths() {
    m_pArcLengths[0] = 0.0f;
    m_pArcLengths[1] = 0.0f;

    CVector3 vPrev;
    vPrev.x = m_pControlPoints[1].x;
    vPrev.y = m_pControlPoints[1].y;
    vPrev.z = 0.0f;

    for (int i = 2; i < m_nControlPoints - 1; i++) {
        float fSegLen = 0.0f;
        for (int j = 0; j <= 12; j++) {
            float fT = (float)j / 12.0f;
            float fX = 0.0f;
            float fY = 0.0f;
            for (int k = -2; k <= 1; k++) {
                fX += EvaluateBasis(k, fT) * m_pControlPoints[i + k].x;
                fY += EvaluateBasis(k, fT) * m_pControlPoints[i + k].y;
            }
            CVector3 vDiff;
            vDiff.x = vPrev.x - fX;
            vDiff.y = vPrev.y - fY;
            vDiff.z = vPrev.z;
            fSegLen += VectorMagnitude(&vDiff);
            CVector3 vCur;
            vCur.x = fX;
            vCur.y = fY;
            vCur.z = 0.0f;
            vPrev = vCur;
        }
        m_pArcLengths[i] = m_pArcLengths[i - 1] + fSegLen / m_fSpeed;
    }

    m_pArcLengths[m_nControlPoints - 1] = m_pArcLengths[m_nControlPoints - 2];
    m_fTotalTime = m_pArcLengths[m_nControlPoints - 1];
}

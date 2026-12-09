// Function: je_game_0068cbf0
// Address:  0x0068cbf0 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:16:32.661Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068cbf0
/*
 * Notes:
 * Member function CSplinePath::EvaluateAtTime(float fTime) in the spline/camera-or-water path subsystem (0x0068cbf0, 200 bytes, __thiscall returning CVector3 by hidden sret pointer, 0x0c-byte local frame, /G7 tuning).
 * 
 * Role and Algorithm:
 * Evaluates a cubic spline curve in XY at parameter fTime and returns a CVector3 whose X and Y come from the spline (with vertical offset m_fOffsetY at offset 0x158 added to Y) and whose Z is taken from the global world water height g_pWorldState->m_fWaterHeight (0x008885d4 -> offset 0x20E4C).
 * 1. Zero-initializes vResult.x and vResult.y and locates the upper knot index nSeg = FindSegment(fTime) + 1 (0x0068b500).
 * 2. Computes normalized segment parameter fT = (fTime - m_pKnots[nSeg - 1]) / (m_pKnots[nSeg] - m_pKnots[nSeg - 1]) using m_pKnots (offset 0x170).
 * 3. Sums four control points for k = -2..1 from m_pControlPoints[nSeg + k] (offset 0x174, 12-byte CVector3 stride), weighting x and y by EvalBasis(k, fT) (0x0068b5b0).
 * 4. Adds m_fOffsetY to vResult.y, assigns vResult.z = g_pWorldState->m_fWaterHeight, and copies vResult into the hidden sret pointer.
 * 
 * Compiler Codegen Notes:
 * Defining CSplinePath::EvalBasis as a same-TU __declspec(noinline) method with a 4-case switch matches 0x0068b5b0's exact interprocedural register-kill set (clobbering eax while preserving ecx and edx), allowing MSVC 7.1 (/G7) to keep k in edx and skip reloading ecx before the second EvalBasis call.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CWorldState {
    unsigned char m_pad00[0x20e4c];
    float m_fWaterHeight;
};

extern CWorldState* g_pWorldState;

class CSplinePath {
public:
    unsigned char m_pad00[0x158];
    float m_fOffsetY;
    unsigned char m_pad15C[0xc];
    int m_nSplineType;
    unsigned char m_pad16C[0x4];
    float* m_pKnots;
    CVector3* m_pControlPoints;

    int FindSegment(float fTime);
    __declspec(noinline) float EvalBasis(int nOffset, float fT);
    CVector3 EvaluateAtTime(float fTime);
};

__declspec(noinline) float CSplinePath::EvalBasis(int nOffset, float fT) {
    if (m_nSplineType == 0) {
        switch (nOffset) {
            case -2: return (2.0f - fT) * fT * 0.5f;
            case -1: return fT * 3.0f;
            case 0: return fT * 2.0f;
            case 1: return fT * 1.0f;
        }
    }
    return 0.0f;
}

CVector3 CSplinePath::EvaluateAtTime(float fTime) {
    CVector3 vResult;
    vResult.x = 0.0f;
    vResult.y = 0.0f;

    int nSeg = FindSegment(fTime) + 1;
    float fT = (fTime - m_pKnots[nSeg - 1]) / (m_pKnots[nSeg] - m_pKnots[nSeg - 1]);

    for (int k = -2; k <= 1; ++k) {
        vResult.x += EvalBasis(k, fT) * m_pControlPoints[nSeg + k].x;
        vResult.y += EvalBasis(k, fT) * m_pControlPoints[nSeg + k].y;
    }

    vResult.y += m_fOffsetY;
    vResult.z = g_pWorldState->m_fWaterHeight;
    return vResult;
}

// Function: je_game_0068b390
// Address:  0x0068b390 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:05:07.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b390
/*
 * Notes:
 * CSplinePath::SetControlPoint updates a control point in a Catmull-Rom / B-spline waypoint array from a scene node position and extrapolates the phantom boundary control points at both ends of the curve.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CSplinePath*`, in `ecx`/`esi`): holds `m_nNumPoints` at `+0x16c` and the contiguous `CVector* m_pPoints` array at `+0x174` (matching a `CExoArrayList<CVector>` layout where index `0` and `m_nNumPoints - 1` are phantom boundary points).
 * - `nIndex` (`int`, `edi`): logical spline knot index (mapped to array slot `nIndex + 1`).
 * - `pNode` (`void*`, `ebx`): handle passed to `GetSplineNodePosition(pNode, 0)` which returns a 12-byte `CVector` by value.
 * 
 * Algorithm & Side Effects:
 * 1. If `nIndex == 1`, writes `m_pPoints[2] = GetSplineNodePosition(pNode, 0)` and linearly reflects the leading phantom point `m_pPoints[0] = m_pPoints[1] - (m_pPoints[2] - m_pPoints[1])`.
 * 2. Regardless of the first branch, checks if `nIndex == m_nNumPoints - 3`. If so, writes `m_pPoints[nIndex + 1] = GetSplineNodePosition(pNode, 0)` and linearly extrapolates the trailing phantom point `m_pPoints[nIndex + 2] = m_pPoints[nIndex + 1] + (m_pPoints[nIndex + 1] - m_pPoints[nIndex])`. Otherwise, writes `m_pPoints[nIndex + 1] = GetSplineNodePosition(pNode, 0)`.
 * 
 * Codegen Notes:
 * Defining `CVector(float, float, float)` with inline member `operator+`/`operator-` (no custom `operator=`) and factoring the intermediate difference into a local `CVector vDiff` reproduces the exact 24-byte stack frame and all 116 instructions including all 33 x87 FP operations.
 */

struct CVector {
    float x;
    float y;
    float z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator+(const CVector& rhs) const {
        return CVector(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

extern "C" CVector GetSplineNodePosition(void* pNode, int nFlag);

class CSplinePath {
public:
    int m_nPad0[91];
    int m_nNumPoints;
    int m_nPad170;
    CVector* m_pPoints;

    void SetControlPoint(int nIndex, void* pNode);
};

void CSplinePath::SetControlPoint(int nIndex, void* pNode) {
    if (nIndex == 1) {
        m_pPoints[2] = GetSplineNodePosition(pNode, 0);
        CVector vDiff = m_pPoints[2] - m_pPoints[1];
        m_pPoints[0] = m_pPoints[1] - vDiff;
    }
    if (nIndex == m_nNumPoints - 3) {
        m_pPoints[nIndex + 1] = GetSplineNodePosition(pNode, 0);
        CVector vDiff = m_pPoints[nIndex + 1] - m_pPoints[nIndex];
        m_pPoints[nIndex + 2] = m_pPoints[nIndex + 1] + vDiff;
    } else {
        m_pPoints[nIndex + 1] = GetSplineNodePosition(pNode, 0);
    }
}

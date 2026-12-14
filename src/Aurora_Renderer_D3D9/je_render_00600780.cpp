// Function: je_render_00600780
// Address:  0x00600780 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:59:21.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00600780
/*
 * Notes:
 * Computes a unit-length vector perpendicular to two input 3D vectors (`ComputeNormalizedCross`), falling back to an arbitrary perpendicular vector when the cross product is near-degenerate.
 * 
 * Parameters:
 * - `pOut` (`Vector*`): Output vector receiving the normalized cross product or fallback perpendicular.
 * - `vA` (`const Vector&`): First input 3D vector (also used for the fallback perpendicular).
 * - `vB` (`const Vector&`): Second input 3D vector.
 * 
 * Algorithm & Side Effects:
 * 1. Computes `*pOut = CrossProduct(vA, vB)` (`0x5c0c00`).
 * 2. Evaluates `fLen = VectorLength(*pOut)` (`0x5c09a0`) and compares against the epsilon threshold `1e-5f` (`0x3727c5ac`).
 * 3. If `fLen >= 1e-5f`, normalizes `*pOut` in place via `*pOut /= fLen` (`0x5c0cc0`).
 * 4. Otherwise (when `vA` and `vB` are collinear or near-zero), assigns `*pOut = ComputePerpendicular(vA)` (`0x5c42b0`) to guarantee a valid orthogonal axis.
 */

struct Vector {
    float x, y, z;

    Vector& operator/=(float fVal);
};

Vector CrossProduct(const Vector& a, const Vector& b);
float VectorLength(const Vector& v);
Vector ComputePerpendicular(const Vector& v);

void ComputeNormalizedCross(Vector* pOut, const Vector& vA, const Vector& vB) {
    *pOut = CrossProduct(vA, vB);
    float fLen = VectorLength(*pOut);
    if (fLen >= 0.00001f) {
        *pOut /= fLen;
    } else {
        *pOut = ComputePerpendicular(vA);
    }
}

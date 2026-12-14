// Function: je_render_00404ad0
// Address:  0x00404ad0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:33:01.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404ad0
/*
 * Notes:
 * Spline endpoint evaluation helper CSplineCurve::EvaluateCurveSpan(Vector3* pOut, float fParam) in Aurora_Renderer_D3D9.cpp at VA 0x00404AD0 (41 bytes).
 * 
 * Role & Subsystem:
 * Computes an interpolated 3D position or span metric between the first control point of the initial cubic curve segment and the terminal control point of the last active segment in a multi-segment spline/curve object (called from gameplay/camera logic at 0x0041EC40).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): pointer to a CSplineCurve instance:
 *   - `+0x000..+0x17F` (CSplineSegment m_aSegments[8]): array of 48-byte (`0x30`) cubic segments, each holding four 12-byte `Vector3` control points (`m_vPoint0` at +0x00, `m_vPoint1` at +0x0C, `m_vPoint2` at +0x18, `m_vPoint3` at +0x24).
 *   - `+0x1A0` (int m_nSegmentCount): number of active segments in the curve.
 * - `pOut` ([esp+0x4]): output `Vector3*` receiving the evaluated point.
 * - `fParam` ([esp+0x8], total 8 bytes cleaned via `ret 0x8`): interpolation/evaluation parameter.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes `fParam` from `[esp+0x8]`.
 * 2. Loads `m_nSegmentCount` from `[ecx+0x1A0]`, multiplies by 48 (`lea edx, [eax+eax*2]; shl edx, 4`), and computes `&m_aSegments[m_nSegmentCount - 1].m_vPoint3` via `lea eax, [edx+ecx-0xC]` (since `(n - 1) * 48 + 36 == n * 48 - 12`).
 * 3. Pushes the end-point pointer, `&m_aSegments[0].m_vPoint0` (which equals `this` in ECX), and `pOut` (reloaded from `[esp+0x10]`), then calls `InterpolateSegmentEndpoints` (0x005D5260, `__cdecl`, returning `float` in `ST(0)`).
 * 4. Discards the unused float return value with `fstp st(0)`, cleans the 16-byte `__cdecl` argument frame (`add esp, 0x10`), and returns via `ret 0x8`.
 * 
 * Edge Cases & Codegen Notes:
 * - Assumes `m_nSegmentCount >= 1`; no bounds check is emitted.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), using no stack frame or callee-saved registers and folding the `-1` index adjustment with the `+0x24` member offset into a single `-0xC` displacement.
 */

#include "je_common.h"

struct CSplineSegment {
    Vector3 m_vPoint0;
    Vector3 m_vPoint1;
    Vector3 m_vPoint2;
    Vector3 m_vPoint3;
};

extern float InterpolateSegmentEndpoints(Vector3* pOut, const Vector3* pStart, const Vector3* pEnd, float fParam);

class CSplineCurve {
public:
    CSplineSegment m_aSegments[8];
    unsigned char m_pad180[0x20];
    int m_nSegmentCount;

    void EvaluateCurveSpan(Vector3* pOut, float fParam);
};

void CSplineCurve::EvaluateCurveSpan(Vector3* pOut, float fParam) {
    InterpolateSegmentEndpoints(pOut, &m_aSegments[0].m_vPoint0, &m_aSegments[m_nSegmentCount - 1].m_vPoint3, fParam);
}

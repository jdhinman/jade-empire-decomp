// Function: je_game_0068b5b0
// Address:  0x0068b5b0 (460 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:11:10.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b5b0
/*
 * Notes:
 * CSplineCurve::EvalBasis (460 bytes, including jump tables) evaluates the cubic spline blending basis function for a given control-point offset `nControlIdx` in `[-2, 1]` and segment parameter `fT` in `[0, 1]`.
 * 
 * Parameters and struct layout:
 * - `this` (`CSplineCurve*` in `ecx`):
 *   - `+0x168`: `m_nSplineType` (`int`): `0` selects Catmull-Rom interpolating spline basis; `1` selects uniform cubic B-spline approximating basis.
 * - `nControlIdx` (`int`, `[esp+0x4]`): relative control-point index in `{-2, -1, 0, 1}` corresponding to the four cubic basis polynomials.
 * - `fT` (`float`, `[esp+0x8]`): normalized curve parameter along the segment.
 * 
 * Algorithm and side effects:
 * - Pure read-only evaluation returning the scalar basis weight in `st(0)`.
 * - For `m_nSplineType == 0` (Catmull-Rom, scaled by `0.5f`):
 *   - `-2`: `0.5f * (((2 - t) * t - 1) * t)` = `0.5 * (-t^3 + 2t^2 - t)`
 *   - `-1`: `0.5f * ((3t - 5) * t^2 + 2)` = `0.5 * (3t^3 - 5t^2 + 2)`
 *   - `0`: `0.5f * (((4 - 3t) * t + 1) * t)` = `0.5 * (-3t^3 + 4t^2 + t)`
 *   - `1`: `0.5f * ((t - 1) * t^2)` = `0.5 * (t^3 - t^2)`
 * - For `m_nSplineType == 1` (Uniform Cubic B-Spline, scaled by `1/6`):
 *   - `-2`: `(1/6) * ((((3 - t) * t - 3) * t) + 1)` = `(1 - t)^3 / 6`
 *   - `-1`: `(1/6) * ((3t - 6) * t^2 + 4)` = `(3t^3 - 6t^2 + 4) / 6`
 *   - `0`: `(1/6) * (((3 - 3t) * t + 3) * t + 1)` = `(-3t^3 + 3t^2 + 3t + 1) / 6`
 *   - `1`: `(1/6) * t^3`
 * - Returns `0.0f` for any unsupported `m_nSplineType` or out-of-range `nControlIdx`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` emits two 4-entry direct jump tables (`add eax, 2; cmp eax, 3; ja default; jmp [eax*4 + table]`) with Horner-form x87 evaluation and inline `ret 0x8` per case.
 */

struct CSplineCurve {
    unsigned char m_pad00[0x168];
    int m_nSplineType;

    float EvalBasis(int nControlIdx, float fT);
};

float CSplineCurve::EvalBasis(int nControlIdx, float fT) {
    if (m_nSplineType == 0) {
        switch (nControlIdx) {
            case -2:
                return (((2.0f - fT) * fT - 1.0f) * fT) * 0.5f;
            case -1:
                return (((fT * 3.0f - 5.0f) * fT) * fT + 2.0f) * 0.5f;
            case 0:
                return (((4.0f - fT * 3.0f) * fT + 1.0f) * fT) * 0.5f;
            case 1:
                return (((fT - 1.0f) * fT) * fT) * 0.5f;
        }
    } else if (m_nSplineType == 1) {
        switch (nControlIdx) {
            case -2:
                return ((((3.0f - fT) * fT - 3.0f) * fT) + 1.0f) * (1.0f / 6.0f);
            case -1:
                return (((fT * 3.0f - 6.0f) * fT) * fT + 4.0f) * (1.0f / 6.0f);
            case 0:
                return ((((3.0f - fT * 3.0f) * fT + 3.0f) * fT) + 1.0f) * (1.0f / 6.0f);
            case 1:
                return ((fT * fT) * fT) * (1.0f / 6.0f);
        }
    }
    return 0.0f;
}

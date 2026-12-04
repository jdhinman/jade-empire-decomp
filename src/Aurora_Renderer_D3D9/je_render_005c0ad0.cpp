// Function: je_render_005c0ad0
// Address:  0x005c0ad0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:48:17.963Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0ad0
/*
 * Notes:
 * Aurora engine 3D vector normalization helper (`NormalizeVector`) in `Aurora_Renderer_D3D9.cpp` (125 bytes, `__cdecl`, taking `CVector* pOut` and `const CVector* pIn`). Computes the squared Euclidean norm `x*x + y*y + z*z` in x87 registers and passes it as a `double` to the TU-local fast square-root helper (`0x005c0320`). If the resulting magnitude is not strictly greater than zero (`length <= 0.0`), writes the fallback unit X-axis vector `(1.0f, 0.0f, 0.0f)` into `*pOut` using integer zero stores for `y` and `z` and `0x3f800000` for `x`, avoiding division by zero on degenerate normals or zero-length displacement vectors. Otherwise computes the reciprocal scalar `float fInvLen = s_fOne / length` (using a static `1.0f` constant so MSVC 7.1 emits `fld dword; fdiv st, st(1)`), and scales `pIn->z`, `pIn->y`, and `pIn->x` into `pOut`.
 * 
 * Used across animation, gameplay, and D3D9 rendering paths (`0x00415360`, `0x00420730`, `0x00431720`, `0x00432170`, `0x004327f0`, `0x00433000`). Note for modders/engine hooks: because `0x005c0320` is defined in the same translation unit and clobbers only `eax`/`ecx`, MSVC 7.1 relies on intra-TU register-preservation analysis to keep `pIn` live in `edx` across the `call 0x005c0320` boundary; hooking `0x005c0320` with a trampoline that clobbers `edx` will corrupt `pIn` and crash callers.
 */

#include "je_common.h"

struct AABBVec3 {
    float x, y, z;
    AABBVec3() {}
    AABBVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

static double __cdecl FastSqrt(double dVal);

AABBVec3 __cdecl NormalizeVector(const AABBVec3& v) {
    float x = v.x;
    float y = v.y;
    float z = v.z;
    double dLen = FastSqrt((double)(z * z + y * y + x * x));
    if (dLen < 0.000001) {
        return AABBVec3(1.0f, 0.0f, 0.0f);
    }
    static float s_fOne = 1.0f;
    float fInvLen = (float)(s_fOne / dLen);
    return AABBVec3(v.x * fInvLen, v.y * fInvLen, v.z * fInvLen);
}

static double __cdecl FastSqrt(double dVal) {
    union { double d; uint32_t u[2]; } conv;
    conv.d = dVal;
    double dHalf = 0.5 * dVal;
    conv.u[1] = (0xbfcd4600u - conv.u[1]) >> 1;
    double y = conv.d;
    y = y * (1.5 - dHalf * y * y);
    y = y * (1.5 - dHalf * y * y);
    y = y * (1.5 - dHalf * y * y);
    y = y * (1.5 - dHalf * y * y);
    return dVal * y;
}

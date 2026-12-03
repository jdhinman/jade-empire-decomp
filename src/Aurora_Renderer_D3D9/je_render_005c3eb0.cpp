// Function: je_render_005c3eb0
// Address:  0x005c3eb0 (553 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:34.314Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3eb0
/*
 * Notes:
 * Transforms an axis-aligned bounding box (AABB) given by (inMin, inMax) by a 3x3 row-major linear transformation matrix (row-vector convention v * M) into a new enclosing AABB (outMin, outMax) using sign-based corner selection (Arvo's method for the linear 3x3 part, without translation). Struct layout: Matrix3 holds float m[3][3] with row 0 at offsets +0x00/+0x04/+0x08, row 1 at +0x0C/+0x10/+0x14, and row 2 at +0x18/+0x1C/+0x20 (12-byte row stride); Vector3 holds {x, y, z} at +0x00/+0x04/+0x08. ABI & codegen: ECX is overwritten before read and the epilogue uses plain ret, confirming a 5-argument __cdecl signature (const Matrix3* mat, const Vector3* inMin, const Vector3* inMax, Vector3* outMin, Vector3* outMax). Copying *inMin and *inMax into a stack-allocated Vector3 bounds[2] (24 bytes, matching sub esp, 0x18) enables safe in-place transformation when output pointers alias input pointers. For each output column c in {0,1,2}, MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) emits fcomp 0.0f / fnstsw ax / test ah, 0x1 to compute sign indices s0, s1, s2 in {0, 1}, strength-reduces bounds[1 - s] to (&bounds[1].comp) - (s * 12), delays loading outMin into ebx until after computing outMax->x, temporarily pushes/pops ebp during the y-axis calculation due to register pressure with both outMin and outMax live, and reuses edi for the z-axis min calculation once outMax->z is stored. Edge cases: aliasing outMin/outMax with inMin/inMax is safe because inputs are copied up front; negative scales, reflections, and degenerate zero rows produce valid min/max bounds; NaN matrix elements fail >= 0.0f and select index 0; callers must add any translation vector separately.
 */

#include "je_common.h"

struct Matrix3 {
    float m[3][3];
};

void __cdecl sub_005c3eb0(const Matrix3* mat, const Vector3* inMin, const Vector3* inMax, Vector3* outMin, Vector3* outMax)
{
    Vector3 bounds[2];
    bounds[0] = *inMin;
    bounds[1] = *inMax;

    int s0 = (mat->m[0][0] >= 0.0f) ? 1 : 0;
    int s1 = (mat->m[1][0] >= 0.0f) ? 1 : 0;
    int s2 = (mat->m[2][0] >= 0.0f) ? 1 : 0;
    outMax->x = bounds[s0].x * mat->m[0][0] + bounds[s1].y * mat->m[1][0] + bounds[s2].z * mat->m[2][0];
    outMin->x = bounds[1 - s0].x * mat->m[0][0] + bounds[1 - s1].y * mat->m[1][0] + bounds[1 - s2].z * mat->m[2][0];

    s0 = (mat->m[0][1] >= 0.0f) ? 1 : 0;
    s1 = (mat->m[1][1] >= 0.0f) ? 1 : 0;
    s2 = (mat->m[2][1] >= 0.0f) ? 1 : 0;
    outMax->y = bounds[s0].x * mat->m[0][1] + bounds[s1].y * mat->m[1][1] + bounds[s2].z * mat->m[2][1];
    outMin->y = bounds[1 - s0].x * mat->m[0][1] + bounds[1 - s1].y * mat->m[1][1] + bounds[1 - s2].z * mat->m[2][1];

    s0 = (mat->m[0][2] >= 0.0f) ? 1 : 0;
    s1 = (mat->m[1][2] >= 0.0f) ? 1 : 0;
    s2 = (mat->m[2][2] >= 0.0f) ? 1 : 0;
    outMax->z = bounds[s0].x * mat->m[0][2] + bounds[s1].y * mat->m[1][2] + bounds[s2].z * mat->m[2][2];
    outMin->z = bounds[1 - s0].x * mat->m[0][2] + bounds[1 - s1].y * mat->m[1][2] + bounds[1 - s2].z * mat->m[2][2];
}

// Function: je_render_005c0c00
// Address:  0x005c0c00 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:49:22.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0c00
/*
 * Notes:
 * Computes the right-handed 3D vector cross product (out = lhs x rhs) for the Aurora/Odyssey D3D9 renderer. Because all three component determinants are evaluated onto the x87 register stack prior to writing to *out, the function is safe for in-place aliasing calls such as CrossProduct(&v, &v, &axis). Modders extending camera basis construction, tangent-space normal generation, or particle billboard orientation can call this helper directly with Vector3 pointers without staging an intermediate buffer.
 */

#include "je_common.h"

void __cdecl sub_005c0c00(Vector3* out, const Vector3* lhs, const Vector3* rhs) {
    float crossZ = lhs->x * rhs->y - lhs->y * rhs->x;
    float crossY = lhs->z * rhs->x - rhs->z * lhs->x;
    float crossX = lhs->y * rhs->z - lhs->z * rhs->y;
    out->x = crossX;
    out->y = crossY;
    out->z = crossZ;
}

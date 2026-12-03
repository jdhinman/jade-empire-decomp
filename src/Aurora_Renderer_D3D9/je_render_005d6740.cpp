// Function: je_render_005d6740
// Address:  0x005d6740 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:40.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d6740
/*
 * Notes:
 * Computes the total squared Euclidean distance from a 3D query point to a planar polygon/face by decomposing the distance orthogonally via the Pythagorean theorem into a perpendicular plane component and an in-plane boundary component. Parameters (__cdecl, 4 stack args, returning float in ST(0)): point ([esp+0x4], const Vector3*: x at +0x0, y at +0x4, z at +0x8), face ([esp+0x8], const PlaneFace*: origin/reference vertex Vector3 at +0x0..+0x8), normal ([esp+0xc], const Vector3*: unnormalized plane normal at +0x0..+0x8), and userData ([esp+0x10], forwarded opaque context/face descriptor). First computes diff = *point - face->origin, dot = Dot(diff, *normal), and planeDistSq = Sqr(dot) / Dot(*normal, *normal), handling non-unit plane normals directly. Then invokes the __thiscall member PlaneFace::je_render_005d5760(point, &isInside, &inPlaneDistSq, userData) with face in ECX (callee cleans 0x10 bytes). Under MSVC .NET 2003 /O2 /Oy, the dead parameter stack slots [esp+0x4], [esp+0x8], and [esp+0xc] are reused for isInside, planeDistSq, and inPlaneDistSq respectively, so the function needs zero local stack allocation. Using an inline Sqr(dot) helper matches the exact x87 stack layout and push eax interleaving at instruction 29. If isInside is nonzero (point projects inside the face), returns 0.0f + planeDistSq; otherwise returns inPlaneDistSq + planeDistSq. Edge case: a degenerate zero-length normal produces a 0/0 or x/0 IEEE 754 NaN/Inf result because no zero-length guard is present; callers must supply a non-zero normal.
 */

#include "je_common.h"

static inline float Sqr(float x) {
    return x * x;
}

struct PlaneFace {
    Vector3 origin;
    void je_render_005d5760(const Vector3* point, bool* isInside, float* outDistSq, void* userData) const;
};

float __cdecl sub_005d6740(const Vector3* point, const PlaneFace* face, const Vector3* normal, void* userData) {
    float inPlaneDistSq;
    Vector3 diff;
    diff.x = point->x - face->origin.x;
    diff.y = point->y - face->origin.y;
    diff.z = point->z - face->origin.z;
    float dot = diff.x * normal->x + diff.y * normal->y + diff.z * normal->z;
    float planeDistSq = Sqr(dot) / (normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    bool isInside;
    face->je_render_005d5760(point, &isInside, &inPlaneDistSq, userData);
    return (isInside ? 0.0f : inPlaneDistSq) + planeDistSq;
}

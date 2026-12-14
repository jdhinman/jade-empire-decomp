// Function: je_render_006320e0
// Address:  0x006320e0 (369 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:30:38.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006320e0
/*
 * Notes:
 * Projects a 3D target vector vTarget onto the plane spanned by two orthonormal basis axes (vAxis1, vAxis2), rotating the basis in-plane so vOutAligned points along the normalized projection and vOutPerp is orthogonal to it, returning the magnitude of the projection (fLen).
 * 
 * Parameters (__stdcall, ret 0x14):
 * - vOutPerp (Vector& at [esp+0x28]): output basis vector perpendicular to the projection in the (vAxis1, vAxis2) plane.
 * - vOutAligned (Vector& at [esp+0x2C]): output basis vector aligned with the projection of vTarget onto the plane.
 * - vTarget (const Vector& at [esp+0x30]): input 3D vector to project.
 * - vAxis1 (const Vector& at [esp+0x34]): first orthonormal plane basis vector.
 * - vAxis2 (const Vector& at [esp+0x38]): second orthonormal plane basis vector.
 * 
 * Algorithm & Edge Cases:
 * - Computes planar coordinates fDot1 = DotProduct(vTarget, vAxis1) and fDot2 = DotProduct(vTarget, vAxis2), and projection length fLen = (float)sqrt(fDot1*fDot1 + fDot2*fDot2) via inline x87 fsqrt.
 * - Degenerate projection guard: compares fLen against the double-precision threshold 1e-5 (0x3EE4F8B588E368F1). When fLen <= 1e-5 (vTarget nearly orthogonal to the plane), falls back to vOutAligned = vAxis2 and vOutPerp = vAxis1 without normalizing.
 * - Standard path: normalizes (fDot1, fDot2) in place by fLen (MSVC strength-reduces both divisions into a single 1.0f / fLen reciprocal) and rotates the basis: vOutAligned = vAxis1*fDot1 + vAxis2*fDot2 and vOutPerp = vAxis1*fDot2 - vAxis2*fDot1. Returns fLen in st(0).
 * 
 * Compiler Codegen Notes:
 * - Reusing fDot1 and fDot2 in place causes MSVC 7.1 to map fDot1 to [esp+0x38] and fDot2 to [esp+0x34] (reused across vOutAligned and vOutPerp).
 * - Accumulating fDot2 via z, then += y, then += x prevents MSVC's commutative-add canonicalizer from reordering the z*z and y*y terms relative to fDot1.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector operator*(const Vector& a, float s) {
    return Vector(a.x * s, a.y * s, a.z * s);
}

inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + (a.y * b.y + a.z * b.z);
}

float __stdcall ProjectOntoPlaneBasis(
    Vector& vOutPerp,
    Vector& vOutAligned,
    const Vector& vTarget,
    const Vector& vAxis1,
    const Vector& vAxis2)
{
    float fDot1 = DotProduct(vTarget, vAxis1);
    float fDot2 = vTarget.z * vAxis2.z;
    fDot2 += vTarget.y * vAxis2.y;
    fDot2 += vTarget.x * vAxis2.x;
    float fLen = (float)sqrt(fDot1 * fDot1 + fDot2 * fDot2);

    if (fLen > 0.00001) {
        fDot1 /= fLen;
        fDot2 /= fLen;
        vOutAligned = vAxis1 * fDot1 + vAxis2 * fDot2;
        vOutPerp = vAxis1 * fDot2 - vAxis2 * fDot1;
    } else {
        vOutAligned = vAxis2;
        vOutPerp = vAxis1;
    }

    return fLen;
}

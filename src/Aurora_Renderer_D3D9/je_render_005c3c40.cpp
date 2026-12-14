// Function: je_render_005c3c40
// Address:  0x005c3c40 (422 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:23:35.685Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3c40
/*
 * Notes:
 * RotateVectorAroundAxis (0x005c3c40, 422 B) in Aurora_Renderer_D3D9.cpp rotates a 3D vector around an arbitrary axis by a given angle in radians using Rodrigues' rotation formula, returning the resulting Vector3 by value (via a hidden sret pointer at [esp+0x40] returned in eax).
 * 
 * Parameters:
 * - vVec (const Vector3&): input 3D vector to rotate.
 * - vAxis (const Vector3&): rotation axis vector (normalized internally; need not be unit length).
 * - fAngle (float): rotation angle in radians.
 * 
 * Algorithm & Side Effects:
 * 1. Computes the unit axis vUnitAxis = vAxis / vAxis.Magnitude() using external Vector3::operator/(float) at 0x004185c0.
 * 2. Computes the orthogonal cross-product basis vector vCross = VectorCross(vUnitAxis, vVec) and checks its length against the double-precision threshold 1e-6 (0x006e4ec0). If vCross.Magnitude() <= 1e-6 (vVec is parallel or anti-parallel to vAxis, or zero), returns vVec unchanged without calling trig functions.
 * 3. Otherwise computes the in-plane perpendicular basis vector vPerp = VectorCross(vCross, vUnitAxis) (equal to vVec - dot(vUnitAxis, vVec) * vUnitAxis).
 * 4. Evaluates and returns vUnitAxis * VectorDot(vUnitAxis, vVec) + vPerp * (float)cos(fAngle) + vCross * (float)sin(fAngle).
 * 
 * Compiler Codegen Notes:
 * Copying x, y, z into local floats inside Vector3::Magnitude() makes MSVC 7.1 preload [eax], [eax+4], [eax+8] onto the x87 stack in x-y-z order before squaring in z-y-x order and calling inline fsqrt. Evaluating the three Rodrigues terms in a single chained operator+ expression reproduces the exact right-to-left fsin, fcos, dot-product, and 0x3c-byte stack layout.
 */

#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    float Magnitude() const {
        float fx = x;
        float fy = y;
        float fz = z;
        return (float)sqrt(fz * fz + fy * fy + fx * fx);
    }

    Vector3 operator+(const Vector3& rhs) const {
        return Vector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    Vector3 operator*(float fScale) const {
        return Vector3(x * fScale, y * fScale, z * fScale);
    }
};

extern Vector3 operator/(const Vector3& v, float fDiv);

static inline float VectorDot(const Vector3& a, const Vector3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

static inline Vector3 VectorCross(const Vector3& a, const Vector3& b) {
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x);
}

Vector3 RotateVectorAroundAxis(const Vector3& vVec, const Vector3& vAxis, float fAngle) {
    Vector3 vUnitAxis = vAxis / vAxis.Magnitude();
    Vector3 vCross = VectorCross(vUnitAxis, vVec);
    if (vCross.Magnitude() <= 1e-6) {
        return vVec;
    }
    Vector3 vPerp = VectorCross(vCross, vUnitAxis);
    return vUnitAxis * VectorDot(vUnitAxis, vVec) + vPerp * (float)cos(fAngle) + vCross * (float)sin(fAngle);
}

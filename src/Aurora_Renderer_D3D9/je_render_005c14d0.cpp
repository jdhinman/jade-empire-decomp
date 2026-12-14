// Function: je_render_005c14d0
// Address:  0x005c14d0 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:27:30.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c14d0
/*
 * Notes:
 * Computes the shortest-arc rotation Quaternion (w at +0x00, x at +0x04, y at +0x08, z at +0x0C) that rotates 3D direction vector vFrom onto vTo, returning the result by value via sret.
 * 
 * Parameters:
 * - vFrom (Vector passed by value at [esp+0x14]): source direction vector, normalized in place.
 * - vTo (Vector passed by value at [esp+0x20]): destination direction vector, normalized in place.
 * 
 * Algorithm & Edge Cases:
 * - Maintains a function-local static Quaternion s_qResult (default-constructed once via guard bit at 0x76f348 with z=0, y=0, x=0, w=1.0f).
 * - Normalizes both by-value vector parameters via Vector::Normalize() (0x005c0a70).
 * - Computes vCross = CrossProduct(vFrom, vTo) and fDot = DotProduct(vFrom, vTo).
 * - Antiparallel singularity guard: if fDot <= -1.0f (180-degree opposing vectors), returns the fixed 180-degree X-axis rotation Quaternion(0.0f, 1.0f, 0.0f, 0.0f) directly into the caller sret slot.
 * - Standard shortest-arc formula: computes fS = (float)sqrt((fDot + 1.0f) * 2.0f) via inline x87 fadd st(0), st and fsqrt, stores s_qResult.x/y/z = vCross.(x/y/z) / fS and s_qResult.w = fS * 0.5f, and returns s_qResult.
 * 
 * Compiler Codegen Notes:
 * - Writing three divisions by fS causes MSVC 7.1 to strength-reduce them into a single reciprocal 1.0f / fS held in st(0), consuming it on the third component via fmul DWORD PTR [esp+0x08] without a redundant fstp st(0).
 * - Initializing z, y, x, w inside the Quaternion() constructor body reproduces the exact static-init store order (0x76f344 down to 0x76f338).
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

inline Vector CrossProduct(const Vector& a, const Vector& b) {
    return Vector(a.y * b.z - a.z * b.y,
                  a.z * b.x - a.x * b.z,
                  a.x * b.y - a.y * b.x);
}

inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Quaternion ShortestArcQuaternion(Vector vFrom, Vector vTo) {
    static Quaternion s_qResult;

    vFrom.Normalize();
    vTo.Normalize();

    Vector vCross = CrossProduct(vFrom, vTo);
    float fDot = DotProduct(vFrom, vTo);

    if (fDot <= -1.0f) {
        return Quaternion(0.0f, 1.0f, 0.0f, 0.0f);
    }

    float fS = (float)sqrt((fDot + 1.0f) * 2.0f);
    s_qResult.x = vCross.x / fS;
    s_qResult.y = vCross.y / fS;
    s_qResult.z = vCross.z / fS;
    s_qResult.w = fS * 0.5f;
    return s_qResult;
}

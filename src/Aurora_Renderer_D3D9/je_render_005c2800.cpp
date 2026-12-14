// Function: je_render_005c2800
// Address:  0x005c2800 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:26:26.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2800
/*
 * Notes:
 * Tests whether a 3D line segment [vStart, vEnd] intersects an open sphere centered at vCenter with radius fRadius, returning 1 on intersection and 0 otherwise.
 * 
 * Parameters:
 * - vStart (const Vector& at [esp+0x1C]): segment start point (x, y, z floats).
 * - vEnd (const Vector& at [esp+0x20]): segment end point.
 * - vCenter (const Vector& at [esp+0x24]): sphere center point.
 * - fRadius (float at [esp+0x28]): sphere radius threshold.
 * 
 * Algorithm & Edge Cases:
 * - Computes segment direction vDir = vEnd - vStart and squared length fLenSq = DotProduct(vDir, vDir).
 * - Degenerate segment guard: if fLenSq < 1e-9 (double-precision epsilon 0x3E112E0BE826D695), returns 0 immediately without dividing by zero.
 * - Projects vCenter onto the supporting line: fT = DotProduct(vCenter - vStart, vDir) / fLenSq.
 * - Clamps fT to the closed segment parameter range [0.0f, 1.0f] via literal-on-left comparisons (0.0f > fT, 1.0f < fT), then computes the closest segment point vClosest = vStart + vDir * fT.
 * - Evaluates Euclidean distance (vClosest - vCenter).Length() using inline x87 fsqrt and returns 1 if strictly less than fRadius, else 0.
 * 
 * Compiler Codegen Notes:
 * - Inlined Vector arithmetic operators (+, -, *, DotProduct) and z*z+y*y+x*x Length() reproduce the exact 0x18-byte stack layout (vDir at [esp+0x00], vClosest at [esp+0x0C]) and x87 register-stack scheduling.
 * - Writing 0.0f > fT and 1.0f < fT with the constant on the left causes MSVC 7.1 to emit fld const / fcomp st(1) instead of fcom const.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    float Length() const {
        float fx = x;
        float fy = y;
        float fz = z;
        return (float)sqrt(fz * fz + fy * fy + fx * fx);
    }
};

inline Vector operator-(const Vector& a, const Vector& b) {
    return Vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vector operator+(const Vector& a, const Vector& b) {
    return Vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector operator*(const Vector& a, float s) {
    return Vector(a.x * s, a.y * s, a.z * s);
}

inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int IntersectSegmentSphere(const Vector& vStart, const Vector& vEnd, const Vector& vCenter, float fRadius) {
    Vector vDir = vEnd - vStart;
    float fLenSq = DotProduct(vDir, vDir);
    if (fLenSq < 1e-9) {
        return 0;
    }

    Vector vToCenter = vCenter - vStart;
    float fT = DotProduct(vToCenter, vDir) / fLenSq;

    if (0.0f > fT) {
        fT = 0.0f;
    } else {
        if (1.0f < fT) {
            fT = 1.0f;
        }
        if (0.0f > fT) {
            fT = 0.0f;
        }
    }

    Vector vClosest = vStart + vDir * fT;
    Vector vDiff = vClosest - vCenter;
    if (vDiff.Length() < fRadius) {
        return 1;
    }
    return 0;
}

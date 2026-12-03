// Function: je_render_005d62a0
// Address:  0x005d62a0 (1180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:29.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d62a0
/*
 * Notes:
 * Computes the squared Euclidean distance between two 3D line segments [seg1Start, seg1End] and [seg2Start, seg2End] using Dan Sunday's 3D segment-to-segment closest-points algorithm, and optionally outputs the closest point on each segment to outPoint1 and outPoint2. ABI & Signature: __cdecl free function taking four const Vector& endpoints (offsets +0x04..+0x10; Vector layout is float x at +0x0, float y at +0x4, float z at +0x8) and two optional Vector* outputs (+0x14 outPoint1, +0x18 outPoint2), returning the squared distance as float in x87 ST(0). Degenerate Handling: Computes direction vectors u = seg1End - seg1Start and v = seg2End - seg2Start. If v is the exact zero vector (all three components == 0.0f), delegates to PointToSegmentDistanceSq (je_render_005d5260) with (seg2Start, seg1Start, seg1End, outPoint1) and copies seg2Start into *outPoint2 if non-null; symmetrically, if u is zero, delegates with (seg1Start, seg2Start, seg2End, outPoint2) and copies seg1Start into *outPoint1 if non-null. Edge Cases & Engine Quirk: Unlike the reference Dan Sunday algorithm, the parallel-segment guard checks exact D == 0.0f (rather than a small epsilon) and omits sD = 1.0f in the parallel branch (leaving sD == D == 0.0f unless overridden by tN clamping), and performs sc = sN / sD and tc = tN / tD unconditionally without a near-zero numerator guard. Additionally, in the non-degenerate path both outPoint1 and outPoint2 must be non-null to write either closest point. Codegen Rationale: A 3-float Vector constructor enables MSVC .NET 2003 RVO on u, v, and w while preserving temporary-copy assignment when overwriting w = w + (u * sc) - (v * tc) and writing *outPoint1 / *outPoint2; parenthesizing Dot as x*o.x + (y*o.y + z*o.z) matches the exact x87 faddp evaluation order across all six dot products.
 */

#include "je_common.h"

struct Vector {
    float x, y, z;
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector operator+(const Vector& o) const { return Vector(x + o.x, y + o.y, z + o.z); }
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    Vector operator*(float s) const { return Vector(x * s, y * s, z * s); }
    float Dot(const Vector& o) const { return x * o.x + (y * o.y + z * o.z); }
};

extern float __cdecl PointToSegmentDistanceSq(const Vector& pt, const Vector& segStart, const Vector& segEnd, Vector* outClosest);

float __cdecl sub_005d62a0(
    const Vector& seg1Start,
    const Vector& seg1End,
    const Vector& seg2Start,
    const Vector& seg2End,
    Vector* outPoint1,
    Vector* outPoint2)
{
    Vector u = seg1End - seg1Start;
    Vector v = seg2End - seg2Start;

    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) {
        float distSq = PointToSegmentDistanceSq(seg2Start, seg1Start, seg1End, outPoint1);
        if (outPoint2) {
            *outPoint2 = seg2Start;
        }
        return distSq;
    }
    if (u.x == 0.0f && u.y == 0.0f && u.z == 0.0f) {
        float distSq = PointToSegmentDistanceSq(seg1Start, seg2Start, seg2End, outPoint2);
        if (outPoint1) {
            *outPoint1 = seg1Start;
        }
        return distSq;
    }

    Vector w = seg1Start - seg2Start;
    float a = u.Dot(u);
    float b = u.Dot(v);
    float c = v.Dot(v);
    float d = w.Dot(u);
    float e = w.Dot(v);
    float D = a * c - b * b;
    float sN, sD = D;
    float tN, tD = D;

    if (D == 0.0f) {
        sN = 0.0f;
        tN = e;
        tD = c;
    } else {
        sN = (b * e - c * d);
        tN = (a * e - b * d);
        if (sN < 0.0f) {
            sN = 0.0f;
            tN = e;
            tD = c;
        } else if (sN > sD) {
            sN = sD;
            tN = e + b;
            tD = c;
        }
    }

    if (tN < 0.0f) {
        tN = 0.0f;
        if (-d < 0.0f) {
            sN = 0.0f;
        } else if (-d > a) {
            sN = sD;
        } else {
            sN = -d;
            sD = a;
        }
    } else if (tN > tD) {
        tN = tD;
        if ((-d + b) < 0.0f) {
            sN = 0.0f;
        } else if ((-d + b) > a) {
            sN = sD;
        } else {
            sN = (-d + b);
            sD = a;
        }
    }

    float sc = sN / sD;
    float tc = tN / tD;

    w = w + (u * sc) - (v * tc);
    float distSq = w.Dot(w);

    if (outPoint1 && outPoint2) {
        *outPoint1 = seg1Start + (u * sc);
        *outPoint2 = seg2Start + (v * tc);
    }
    return distSq;
}

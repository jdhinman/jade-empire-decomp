// Function: je_render_005c0520
// Address:  0x005c0520 (1079 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:18.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0520
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl capsule/swept-sphere vs AABB broad-phase separating-plane rejection test (VA 0x005C0520, 1079 bytes, 281 instructions, plain ret, 0x34-byte stack frame). Signature: bool sub_005c0520(const Vec3& p0, const Vec3& p1, float radius, const Vec3& boxMin, const Vec3& boxMax), with stack arguments at [esp+0x38]=p0, [esp+0x3c]=p1, [esp+0x40]=radius, [esp+0x44]=boxMin, [esp+0x48]=boxMax. First translates both segment endpoints relative to boxMin (v0 = p0 - boxMin at [esp+0x00..0x08], v1 = p1 - boxMin at [esp+0x0c..0x14]) and tests the three negative axis-aligned face planes with outward normals (0,0,-1), (0,-1,0), and (-1,0,0) offset by radius; if both endpoints satisfy dot(v, normal) - radius >= 0.0f (tested via x87 fcomp/fnstsw/test ah,1), the capsule lies completely outside that face plane and the function returns false. Otherwise it re-translates v0 and v1 relative to boxMax and tests the three positive face planes (0,0,1), (0,1,0), and (1,0,0) in Z-Y-X order, returning true if no separating face plane was found. Codegen notes for MSVC .NET 2003 (/O2 /Ob2): the 0x34-byte frame arises from v0 (-0x34), v1 (-0x28, overlaid with the first operator- temp), 12-byte Vec3 temporaries (-0x1c), and a 16-byte Plane { Vec3 normal; float dist; } at -0x10 whose dist field at [esp+0x30] is copy-propagated directly to [esp+0x40] and dead-store eliminated. Zero-initializing Vec3() ensures v1 is ordered before the subtraction temporary so x87 fmul canonicalization matches fld normal / fmul v across all six planes. Note that this is a conservative 6-face AABB rejection test (equivalent to testing the segment against the Minkowski-expanded box [boxMin-r, boxMax+r]) and does not test corner/edge bevels, so a capsule passing near a box corner within the expanded box but farther than radius from the corner returns true.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct Plane {
    Vec3 normal;
    float dist;
    Plane(const Vec3& n, float d) : normal(n), dist(d) {}
    float Distance(const Vec3& v) const {
        return v.x * normal.x + v.y * normal.y + v.z * normal.z - dist;
    }
};

bool sub_005c0520(const Vec3& p0, const Vec3& p1, float radius, const Vec3& boxMin, const Vec3& boxMax) {
    Vec3 v0, v1;
    v0 = p0 - boxMin;
    v1 = p1 - boxMin;

    { Plane p(Vec3(0.0f, 0.0f, -1.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }
    { Plane p(Vec3(0.0f, -1.0f, 0.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }
    { Plane p(Vec3(-1.0f, 0.0f, 0.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }

    v0 = p0 - boxMax;
    v1 = p1 - boxMax;

    { Plane p(Vec3(0.0f, 0.0f, 1.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }
    { Plane p(Vec3(0.0f, 1.0f, 0.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }
    { Plane p(Vec3(1.0f, 0.0f, 0.0f), radius); if (p.Distance(v0) >= 0.0f && p.Distance(v1) >= 0.0f) return false; }

    return true;
}

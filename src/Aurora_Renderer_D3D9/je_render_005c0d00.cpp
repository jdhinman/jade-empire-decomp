// Function: je_render_005c0d00
// Address:  0x005c0d00 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:58:06.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0d00
/*
 * Notes:
 * LinePlaneIntersection (Aurora_Renderer_D3D9.cpp, 0x005c0d00, 271 bytes) computes the 3D intersection point between an infinite line passing through vStart and vEnd and a plane defined by normal vNormal and signed offset fPlaneD (dot(vNormal, P) + fPlaneD = 0).
 * 
 * Parameters & Types:
 * - vNormal (const CFloatVec3&): plane normal vector (not required to be unit length since it cancels out in the ratio).
 * - fPlaneD (float): plane equation constant D in N.P + D = 0.
 * - vStart (const CFloatVec3&): starting point of the line segment.
 * - vEnd (const CFloatVec3&): ending point of the line segment.
 * - Return value (CFloatVec3, via hidden sret pointer): intersection point vStart + (vEnd - vStart) * fT.
 * 
 * Algorithm & Edge Cases:
 * Computes direction vector vDir = vEnd - vStart into a function-local static CFloatVec3 (one-time guard initialized to (0,0,0)). Evaluates denominator fDenom = dot(vDir, vNormal). If fDenom != 0.0f, computes parametric t = -(dot(vNormal, vStart) + fPlaneD) / fDenom; otherwise (line parallel to plane) leaves fT = 0.0f so the function safely falls back to returning vStart.
 * 
 * Compiler Codegen Notes:
 * The function-local static CFloatVec3 vDir(0.0f, 0.0f, 0.0f) causes MSVC 7.1 (/O2) to emit the characteristic guard-bit test (mov cl, guard; test al, cl; or guard, eax) zeroing the three static floats on first invocation, followed by 50 x87 floating-point operations matching all 73 instructions on a 0x0C-byte stack frame.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CFloatVec3 operator+(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CFloatVec3 operator*(const CFloatVec3& v, float s) {
    return CFloatVec3(v.x * s, v.y * s, v.z * s);
}

inline float DotProduct(const CFloatVec3& a, const CFloatVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

CFloatVec3 __cdecl LinePlaneIntersection(const CFloatVec3& vNormal, float fPlaneD, const CFloatVec3& vStart, const CFloatVec3& vEnd) {
    static CFloatVec3 vDir(0.0f, 0.0f, 0.0f);
    vDir = vEnd - vStart;

    float fDenom = DotProduct(vDir, vNormal);
    float fT = 0.0f;
    if (fDenom != 0.0f) {
        fT = -(DotProduct(vNormal, vStart) + fPlaneD) / fDenom;
    }

    return vStart + vDir * fT;
}

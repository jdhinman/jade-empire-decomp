// Function: je_render_005c0e50
// Address:  0x005c0e50 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:01:05.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0e50
/*
 * Notes:
 * ProjectPointOntoLine (Aurora_Renderer_D3D9.cpp, 0x005c0e50, 289 bytes) orthogonally projects a 3D world point onto an infinite line passing through vStart and vEnd, returning the closest point on that line.
 * 
 * Parameters & Types:
 * - vStart (const CFloatVec3&): starting anchor point of the line.
 * - vEnd (const CFloatVec3&): second point defining the line direction.
 * - vPoint (const CFloatVec3&): arbitrary 3D query point to project onto the line.
 * - Return value (CFloatVec3, via hidden sret pointer): projected point vStart + vDir * fT.
 * 
 * Algorithm & Edge Cases:
 * Computes the direction vector vDir = vEnd - vStart into a function-local static CFloatVec3 (one-time guard initialized to (0,0,0)). Evaluates squared segment length fT = dot(vDir, vDir). If fT != 0.0f, replaces fT with dot(vDir, vPoint - vStart) / fT; if the line is degenerate (vStart == vEnd so fT == 0.0f), fT remains 0.0f and the function safely returns vStart without dividing by zero.
 * 
 * Compiler Codegen Notes:
 * Sister function to LinePlaneIntersection (0x005c0d00) sharing the identical static CFloatVec3 vDir(0.0f, 0.0f, 0.0f) guard idiom. Reusing a single float fT for both the squared length check and the projected parameter lets MSVC 7.1 (/O2) keep fT live on the x87 register stack (emitting fdivrp st(4), st followed by three fstp st(0) pops) with zero stack spill and matching all 77 instructions (54 FP ops).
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

CFloatVec3 __cdecl ProjectPointOntoLine(const CFloatVec3& vStart, const CFloatVec3& vEnd, const CFloatVec3& vPoint) {
    static CFloatVec3 vDir(0.0f, 0.0f, 0.0f);
    vDir = vEnd - vStart;

    float fT = DotProduct(vDir, vDir);
    if (fT != 0.0f) {
        fT = DotProduct(vDir, vPoint - vStart) / fT;
    }

    return vStart + vDir * fT;
}

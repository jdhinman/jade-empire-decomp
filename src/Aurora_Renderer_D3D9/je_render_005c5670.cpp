// Function: je_render_005c5670
// Address:  0x005c5670 (665 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:20:25.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c5670
/*
 * Notes:
 * EvaluateCubicBezier evaluates a 3D cubic Bezier curve at parameter fT using the three-stage de Casteljau subdivision algorithm in Aurora Engine spline/render math utilities.
 * 
 * Signature & Parameters (__cdecl, hidden sret):
 * - Return value (GameVec3 via hidden sret pointer at [esp+0x4c]): interpolated 3D point on the cubic Bezier curve.
 * - vStart (const GameVec3& at [esp+0x50]): curve start endpoint (P0).
 * - vEnd (const GameVec3& at [esp+0x54]): curve end endpoint (P3). Note the Aurora parameter ordering puts both endpoints before the two interior control points.
 * - vCtrl1 (const GameVec3& at [esp+0x58]): first interior control point (P1).
 * - vCtrl2 (const GameVec3& at [esp+0x5c]): second interior control point (P2).
 * - fT (float at [esp+0x60]): interpolation parameter (nominally in [0.0f, 1.0f], not clamped).
 * 
 * Algorithm & Edge Cases:
 * - Computes fInvT = 1.0f - fT once and keeps it live on the x87 stack throughout all six linear interpolations.
 * - Stage 1 computes three intermediate points in GameVec3 aPts[3]:
 *   - aPts[0] = vStart * fInvT + vCtrl1 * fT
 *   - aPts[1] = vCtrl1 * fInvT + vCtrl2 * fT
 *   - aPts[2] = vCtrl2 * fInvT + vEnd * fT
 * - Stage 2 reduces in-place to two points:
 *   - aPts[0] = aPts[0] * fInvT + aPts[1] * fT
 *   - aPts[1] = aPts[1] * fInvT + aPts[2] * fT
 * - Stage 3 computes the final interpolated point vRes = aPts[0] * fInvT + aPts[1] * fT and returns it by value into the caller's hidden sret buffer.
 * - Straight-line branchless code (0 branches, 0 calls); pure computation with no global state or side effects.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x48-byte stack frame with no callee-saved registers pushed.
 * - Declaring GameVec3 aPts[3] contiguously places the three working vectors at [esp+0x24], [esp+0x30], and [esp+0x3c], leaving [esp+0x00..0x20] for the three inlined operator* /operator+ temporaries.
 * - Returning via a named local GameVec3 vRes = ...; return vRes; triggers the exact final copy through [esp+0x00..0x08] into the hidden sret pointer across all 198 instructions (665 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline GameVec3 operator+(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

inline GameVec3 operator*(float s, const GameVec3& v) {
    return GameVec3(s * v.x, s * v.y, s * v.z);
}

GameVec3 __cdecl EvaluateCubicBezier(const GameVec3& vStart, const GameVec3& vEnd, const GameVec3& vCtrl1, const GameVec3& vCtrl2, float fT) {
    float fInvT = 1.0f - fT;
    GameVec3 aPts[3];
    aPts[0] = vStart * fInvT + vCtrl1 * fT;
    aPts[1] = vCtrl1 * fInvT + vCtrl2 * fT;
    aPts[2] = vCtrl2 * fInvT + vEnd * fT;
    aPts[0] = aPts[0] * fInvT + aPts[1] * fT;
    aPts[1] = aPts[1] * fInvT + aPts[2] * fT;
    GameVec3 vRes = aPts[0] * fInvT + aPts[1] * fT;
    return vRes;
}

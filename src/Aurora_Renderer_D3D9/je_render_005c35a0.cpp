// Function: je_render_005c35a0
// Address:  0x005c35a0 (1012 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:25:11.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c35a0
/*
 * Notes:
 * ClosestPointOnTriangle projects a coplanar 3D query point onto a triangle's interior or nearest boundary edge/vertex for Aurora Engine collision and walkmesh/render geometry queries.
 * 
 * Signature & Parameters (__cdecl, hidden sret):
 * - Return value (GameVec3 via hidden sret pointer at [esp+0x40]): closest point on or inside the triangle.
 * - vPoint (const GameVec3& at [esp+0x44]): query point (assumed projected onto the triangle's supporting plane).
 * - pVerts (const GameVec3* at [esp+0x48]): pointer to an array of three ordered triangle vertices pVerts[0..2] (36 bytes).
 * - vNormal (const GameVec3& at [esp+0x4c]): unit surface normal of the triangle.
 * 
 * Algorithm & Edge Cases:
 * 1. Computes the three directed triangle edges into GameVec3 aEdges[3]: pVerts[1] - pVerts[0], pVerts[2] - pVerts[1], and pVerts[0] - pVerts[2].
 * 2. Evaluates the signed edge-side values aCrossDot[i] = dot(cross(aEdges[i], vPoint - pVerts[i]), vNormal) for i = 0, 1, 2. If all three values are >= 0.0f, the point lies inside (or on) the triangle and vPoint is returned directly.
 * 3. Otherwise selects the edge index nEdge with the minimum (most negative) aCrossDot[i].
 * 4. Computes fEdgeLenSq = dot(aEdges[nEdge], aEdges[nEdge]), outward in-plane edge normal vEdgeNormal = cross(vNormal, aEdges[nEdge]), and projects vPoint onto the edge line via vOffset = (vEdgeNormal * dot(vEdgeNormal, vPoint)) / fEdgeLenSq (guarding against zero division by returning vOffset unchanged when fEdgeLenSq == 0.0f) and vProj = vPoint - vOffset.
 * 5. Clamps vProj against the edge endpoints using fDiffLenSq = dot(vProj - pVerts[nEdge], vProj - pVerts[nEdge]): returns pVerts[nEdge] if fDiffLenSq < 0.0f (a benign unreachable guard for non-NaN floats), returns pVerts[(nEdge + 1) % 3] if fDiffLenSq > fEdgeLenSq, and otherwise returns vProj.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x3c-byte stack frame with lazy pushes of esi (entry), ebx (outside path), and edi (edge projection).
 * - Using free inline operator-(const GameVec3&, const GameVec3&) together with member operator*(float) and guarded operator/(float) reproduces the exact x87 dot-product reassociation across all 340 instructions (1,012 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}



    GameVec3 operator*(float s) const {
        return GameVec3(x * s, y * s, z * s);
    }

    GameVec3 operator/(float s) const {
        if (s != 0.0f) {
            float fInv = 1.0f / s;
            return GameVec3(x * fInv, y * fInv, z * fInv);
        }
        return *this;
    }
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline GameVec3 VecCross(const GameVec3& a, const GameVec3& b) {
    return GameVec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline float VecDot(const GameVec3& a, const GameVec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

GameVec3 __cdecl ClosestPointOnTriangle(const GameVec3& vPoint, const GameVec3* pVerts, const GameVec3& vNormal) {
    GameVec3 aEdges[3];
    aEdges[0] = pVerts[1] - pVerts[0];
    aEdges[1] = pVerts[2] - pVerts[1];
    aEdges[2] = pVerts[0] - pVerts[2];

    float aCrossDot[3];
    aCrossDot[0] = VecDot(VecCross(aEdges[0], vPoint - pVerts[0]), vNormal);
    aCrossDot[1] = VecDot(VecCross(aEdges[1], vPoint - pVerts[1]), vNormal);
    aCrossDot[2] = VecDot(VecCross(aEdges[2], vPoint - pVerts[2]), vNormal);

    if (aCrossDot[0] >= 0.0f && aCrossDot[1] >= 0.0f && aCrossDot[2] >= 0.0f) {
        return vPoint;
    }

    int nEdge = 0;
    for (int i = 1; i < 3; ++i) {
        if (aCrossDot[i] < aCrossDot[nEdge]) {
            nEdge = i;
        }
    }

    float fEdgeLenSq = VecDot(aEdges[nEdge], aEdges[nEdge]);
    GameVec3 vEdgeNormal = VecCross(vNormal, aEdges[nEdge]);
    GameVec3 vOffset = (vEdgeNormal * VecDot(vEdgeNormal, vPoint)) / fEdgeLenSq;
    GameVec3 vProj = vPoint - vOffset;

    GameVec3 vDiff = vProj - pVerts[nEdge];
    float fDiffLenSq = VecDot(vDiff, vDiff);
    if (fDiffLenSq < 0.0f) {
        return pVerts[nEdge];
    }
    if (fDiffLenSq > fEdgeLenSq) {
        return pVerts[(nEdge + 1) % 3];
    }
    return vProj;
}

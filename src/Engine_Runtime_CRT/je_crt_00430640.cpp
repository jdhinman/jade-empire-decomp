// Function: je_crt_00430640
// Address:  0x00430640 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:53:02.834Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430640
/*
 * Notes:
 * SelectTriangleBaseEdge (Engine_Runtime_CRT.cpp, 0x00430640, 278 bytes) selects the edge of a 3D triangle opposite the vertex closest to the triangle's centroid and forwards those two endpoint vertices to EmitTriangleLongestEdge.
 * 
 * Parameters & Types:
 * - aVerts (const CFloatVec3*): array of 3 triangle corner vertices (each 12 bytes: float x, y, z).
 * - pOut (void*): output context pointer passed through to EmitTriangleLongestEdge.
 * 
 * Algorithm & Side Effects:
 * 1. Computes the triangle centroid vCenter = DivideVec3(aVerts[0] + aVerts[1] + aVerts[2], 3.0f).
 * 2. Loops i = 0..2 computing Euclidean distance aDist[i] = Vec3Length(aVerts[i] - vCenter) from each vertex to the centroid.
 * 3. Identifies the vertex with minimum distance to the centroid (which lies opposite the longest / primary base edge):
 *    - If aDist[0] < aDist[1] && aDist[0] < aDist[2], emits edge (&aVerts[1], &aVerts[2]).
 *    - Else if aDist[1] < aDist[2], emits edge (&aVerts[0], &aVerts[2]).
 *    - Otherwise emits edge (&aVerts[0], &aVerts[1]).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) preserves the 3-iteration loop over aDist[3] (keeping the stack array un-scalarized due to the indexed store), inlines CFloatVec3 operator+ and operator-, allocates sret temporaries for DivideVec3 and temporary vectors on the stack, and emits x87 fcomp + fnstsw ax + test ah, 0x05 / jp for strict float less-than comparisons with tail-merged call argument setup to EmitTriangleLongestEdge.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator+(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern CFloatVec3 __cdecl DivideVec3(const CFloatVec3& v, float fDiv);
extern float __cdecl Vec3Length(const CFloatVec3& v);
extern void __cdecl EmitTriangleLongestEdge(const CFloatVec3* pA, const CFloatVec3* pB, void* pOut);

void __cdecl SelectTriangleBaseEdge(const CFloatVec3* aVerts, void* pOut) {
    CFloatVec3 vCenter = DivideVec3(aVerts[0] + aVerts[1] + aVerts[2], 3.0f);
    float aDist[3];

    for (int32_t i = 0; i < 3; ++i) {
        aDist[i] = Vec3Length(aVerts[i] - vCenter);
    }

    if (aDist[0] < aDist[1] && aDist[0] < aDist[2]) {
        EmitTriangleLongestEdge(&aVerts[1], &aVerts[2], pOut);
    } else if (aDist[1] < aDist[2]) {
        EmitTriangleLongestEdge(&aVerts[0], &aVerts[2], pOut);
    } else {
        EmitTriangleLongestEdge(&aVerts[0], &aVerts[1], pOut);
    }
}

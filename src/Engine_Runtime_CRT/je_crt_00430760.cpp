// Function: je_crt_00430760
// Address:  0x00430760 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:06:54.710Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430760
/*
 * Notes:
 * CPathTriangleTester::IsPointInTriangle (navigation / geometry collision subsystem) tests whether a 3D query point lies inside a triangle, falling back to a degenerate-triangle handler when the triangle's area approaches zero.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CPathTriangleTester instance (preserved in ebp for IsPointSameSide calls).
 * - pTri ([esp+0x38] after prologue): pointer to 3 contiguous 12-byte Vector vertices (pTri[0] at +0x00, pTri[1] at +0x0C, pTri[2] at +0x18).
 * - pUnused ([esp+0x3C]): unused parameter (callee cleans 12 bytes via ret 0xC).
 * - pPoint ([esp+0x40]): const Vector* query point.
 * 
 * Algorithm & Side Effects:
 * 1. Computes triangle edges vEdgeAC = pTri[2] - pTri[0] and vEdgeAB = pTri[1] - pTri[0], then computes the unnormalized normal vNormal = VectorCrossProduct(vEdgeAB, vEdgeAC).
 * 2. Evaluates VectorLengthSquared(&vNormal). If strictly less than 1.0e-10f (0x2EDBE6FF, indicating collinear/degenerate vertices), delegates to IsPointInDegenerateTriangle(pTri, pPoint) and returns its result.
 * 3. For non-degenerate triangles, runs three cyclic same-side half-space checks via IsPointSameSide(pPoint, A, B, C), IsPointSameSide(pPoint, B, C, A), and IsPointSameSide(pPoint, C, A, B). Returns 1 if all three pass, otherwise 0.
 * 
 * Compiler Codegen Notes:
 * Caching const Vector* pC = &pTri[2] before const Vector* pB = &pTri[1] binds pC to edi and pB to ebx, reproducing the exact [edi+4/8] and [ebx+0/4/8] float loads and all three IsPointSameSide argument push sequences with a 0x24-byte stack frame.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

extern "C" {
void VectorCrossProduct(Vector* pOut, const Vector* pA, const Vector* pB);
float VectorLengthSquared(const Vector* pVec);
int32_t IsPointInDegenerateTriangle(const Vector* pTri, const Vector* pPoint);
}

class CPathTriangleTester {
public:
    int32_t IsPointSameSide(const Vector* pPoint, const Vector* pEdgeStart, const Vector* pEdgeEnd, const Vector* pRefVertex);
    int32_t IsPointInTriangle(const Vector* pTri, void* pUnused, const Vector* pPoint);
};

int32_t CPathTriangleTester::IsPointInTriangle(const Vector* pTri, void* pUnused, const Vector* pPoint) {
    const Vector* pC = &pTri[2];
    const Vector* pB = &pTri[1];

    Vector vEdgeAC;
    vEdgeAC.x = pC->x - pTri[0].x;
    vEdgeAC.y = pC->y - pTri[0].y;
    vEdgeAC.z = pC->z - pTri[0].z;

    Vector vEdgeAB;
    vEdgeAB.x = pB->x - pTri[0].x;
    vEdgeAB.y = pB->y - pTri[0].y;
    vEdgeAB.z = pB->z - pTri[0].z;

    Vector vNormal;
    VectorCrossProduct(&vNormal, &vEdgeAB, &vEdgeAC);

    if (VectorLengthSquared(&vNormal) < 1.0e-10f) {
        return IsPointInDegenerateTriangle(pTri, pPoint);
    }

    if (IsPointSameSide(pPoint, &pTri[0], pB, pC) &&
        IsPointSameSide(pPoint, pB, pC, &pTri[0]) &&
        IsPointSameSide(pPoint, pC, &pTri[0], pB)) {
        return 1;
    }

    return 0;
}

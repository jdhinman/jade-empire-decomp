// Function: je_crt_004301f0
// Address:  0x004301f0 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:38:12.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004301f0
/*
 * Notes:
 * TestTriangleAABBOverlap (0x004301f0, 262 bytes) performs a six-plane separating-axis broadphase test to determine whether a 3D triangle can possibly overlap an axis-aligned bounding box.
 * 
 * Parameters (stdcall, ret 0xC):
 * - pTri (const SVector3*): pointer to an array of 3 triangle vertices (v0 at +0x00..+0x08, v1 at +0x0C..+0x14, v2 at +0x18..+0x20).
 * - pMin (const SVector3*): minimum corner (x, y, z) of the axis-aligned bounding box.
 * - pMax (const SVector3*): maximum corner (x, y, z) of the axis-aligned bounding box.
 * 
 * Algorithm and side effects:
 * 1. Tests all three triangle vertices against the six AABB slab planes in Z, X, Y axis order (max plane then min plane per axis):
 *    - Z > pMax->z (all 3) or Z < pMin->z (all 3) -> returns 0 (separated).
 *    - X > pMax->x (all 3) or X < pMin->x (all 3) -> returns 0 (separated).
 *    - Y > pMax->y (all 3) or Y < pMin->y (all 3) -> returns 0 (separated).
 * 2. If no axis separates all three vertices outside the box, returns 1 (triangle bounding box overlaps the AABB).
 * 3. Pure read-only geometry predicate with no side effects or memory allocations.
 * 
 * Codegen notes: MSVC 7.1 keeps pTri in ecx, pMax in esi, and pMin in edx, emitting fcomp + fnstsw ax + test ah, 0x41 (for >) and test ah, 0x5 (for <) across all 18 comparisons with a single shared return-0 epilogue before the return-1 epilogue.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;
};

int32_t __stdcall TestTriangleAABBOverlap(const SVector3* pTri, const SVector3* pMin, const SVector3* pMax) {
    if (pTri[0].z > pMax->z && pTri[1].z > pMax->z && pTri[2].z > pMax->z) {
        return 0;
    }
    if (pTri[0].z < pMin->z && pTri[1].z < pMin->z && pTri[2].z < pMin->z) {
        return 0;
    }
    if (pTri[0].x > pMax->x && pTri[1].x > pMax->x && pTri[2].x > pMax->x) {
        return 0;
    }
    if (pTri[0].x < pMin->x && pTri[1].x < pMin->x && pTri[2].x < pMin->x) {
        return 0;
    }
    if (pTri[0].y > pMax->y && pTri[1].y > pMax->y && pTri[2].y > pMax->y) {
        return 0;
    }
    if (pTri[0].y < pMin->y && pTri[1].y < pMin->y && pTri[2].y < pMin->y) {
        return 0;
    }
    return 1;
}

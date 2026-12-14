// Function: je_render_005c0480
// Address:  0x005c0480 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:02:02.994Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0480
/*
 * Notes:
 * BoxPlaneMinSignedDistance (VA 0x005c0480, Aurora_Renderer_D3D9.cpp) is a __cdecl frustum/plane culling helper that computes the minimum signed distance from an axis-aligned bounding box (AABB) to a 3D plane by selecting the box's negative extreme vertex (n-vertex) along the plane normal.
 * 
 * Parameters & Return Value:
 * - pMin (esp+0x4): const CVector* minimum corner of the AABB.
 * - pMax (esp+0x8): const CVector* maximum corner of the AABB.
 * - pPlane (esp+0xc): const CPlane* (float nx, ny, nz, d).
 * - Returns float in st(0): dot(nVertex, plane.normal) + plane.d.
 * 
 * Algorithm & Edge Cases:
 * For each axis i in {x, y, z}, selects pMin->i when pPlane->ni > 0.0f and pMax->i otherwise (fcomp 0.0f; test ah, 0x41; jne), forming the corner of the AABB with the smallest signed distance to the plane. Evaluates fy*ny + fz*nz + fx*nx + d and returns it on the x87 stack.
 * 
 * Codegen Notes:
 * Matches 39/39 instructions (stack_delta=0) on the first pass under MSVC 7.1 (/O2), keeping all three selected corner coordinates on the x87 stack and performing fxch/fmul/faddp in exact target order.
 */

struct CVector {
    float x;
    float y;
    float z;
};

struct CPlane {
    float nx;
    float ny;
    float nz;
    float d;
};

float BoxPlaneMinSignedDistance(const CVector* pMin, const CVector* pMax, const CPlane* pPlane) {
    float fx = (pPlane->nx > 0.0f) ? pMin->x : pMax->x;
    float fy = (pPlane->ny > 0.0f) ? pMin->y : pMax->y;
    float fz = (pPlane->nz > 0.0f) ? pMin->z : pMax->z;
    return fy * pPlane->ny + fz * pPlane->nz + fx * pPlane->nx + pPlane->d;
}

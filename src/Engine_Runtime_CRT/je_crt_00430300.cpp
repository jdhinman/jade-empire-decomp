// Function: je_crt_00430300
// Address:  0x00430300 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:46:09.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430300
/*
 * Notes:
 * TriangleOverlapsBox2D (`__stdcall`, `ret 0xc`) performs a fast 2D XY separating-axis broad-phase overlap test between a 3-vertex 3D triangle (`const CFloatVec3* pVertices`, stride 12 bytes at offsets `+0x00`, `+0x0c`, `+0x18`) and an axis-aligned 2D bounding box defined by `pBoxMin` (`x` at `+0x00`, `y` at `+0x04`) and `pBoxMax` (`x` at `+0x00`, `y` at `+0x04`).
 * 
 * It rejects the triangle (returning 0) if all three vertices lie strictly outside any one of the four box half-planes:
 * 1. All three `x > pBoxMax->x` (`fcomp [esi]; test ah, 0x41`)
 * 2. All three `x < pBoxMin->x` (`fcomp [edx]; test ah, 0x5`)
 * 3. All three `y > pBoxMax->y` (`fcomp [esi+0x4]; test ah, 0x41`)
 * 4. All three `y < pBoxMin->y` (`fcomp [edx+0x4]; test ah, 0x5`)
 * 
 * If the triangle is not strictly separated along either the X or Y axis, it returns 1 (indicating potential overlap with the 2D region, typically used in walkmesh/quadtree triangle culling). Under MSVC 7.1 `/O2`, the four sequential `if (a && b && c) return 0;` statements short-circuit directly to the shared `xor eax, eax` exit or final `mov eax, 1` epilogue with zero local stack frame, matching all 70 instructions identically.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

int32_t __stdcall TriangleOverlapsBox2D(const CFloatVec3* pVertices, const CFloatVec3* pBoxMin, const CFloatVec3* pBoxMax) {
    if (pVertices[0].x > pBoxMax->x && pVertices[1].x > pBoxMax->x && pVertices[2].x > pBoxMax->x) {
        return 0;
    }
    if (pVertices[0].x < pBoxMin->x && pVertices[1].x < pBoxMin->x && pVertices[2].x < pBoxMin->x) {
        return 0;
    }
    if (pVertices[0].y > pBoxMax->y && pVertices[1].y > pBoxMax->y && pVertices[2].y > pBoxMax->y) {
        return 0;
    }
    if (pVertices[0].y < pBoxMin->y && pVertices[1].y < pBoxMin->y && pVertices[2].y < pBoxMin->y) {
        return 0;
    }
    return 1;
}

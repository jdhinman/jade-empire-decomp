// Function: je_render_005c1e70
// Address:  0x005c1e70 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-27T06:10:10.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1e70
/*
 * Notes:
 * Aurora Engine 3D Cohen-Sutherland AABB outcode classifier (`ComputeOutcode`) in `Aurora_Renderer_D3D9.cpp` (130 bytes, `__cdecl`, taking `pPoint`, `pBoxMin`, `pBoxMax`, and `unsigned char* pOutcode`). Classifies `pPoint` against the six faces of the axis-aligned bounding box `[pBoxMin, pBoxMax]` and writes the 6-bit region mask directly into `*pOutcode`:
 * - Bit 5 (`0x20`): `pPoint->x < pBoxMin->x` (`-X` outside)
 * - Bit 4 (`0x10`): `pPoint->x > pBoxMax->x` (`+X` outside)
 * - Bit 3 (`0x08`): `pPoint->y < pBoxMin->y` (`-Y` outside)
 * - Bit 2 (`0x04`): `pPoint->y > pBoxMax->y` (`+Y` outside)
 * - Bit 1 (`0x02`): `pPoint->z < pBoxMin->z` (`-Z` outside)
 * - Bit 0 (`0x01`): `pPoint->z > pBoxMax->z` (`+Z` outside)
 * 
 * A result of `0` means `pPoint` lies inside or on the boundary of the AABB. Each axis pair is evaluated with `if / else if`, assuming `pBoxMin <= pBoxMax` on every axis. Writing directly to `*pOutcode` (rather than a local accumulator) matches MSVC 7.1's `mov byte [edx], 0x20/0x10` and cross-jumped `or al, 0x8/0x4` codegen. Called by `IntersectSegmentAABB` (`0x005c2320`) and its swept/expanded sibling (`0x005c1f00`).
 */

#include "je_common.h"

void sub_005c1e70(const Vector3* point, const Vector3* boxMin, const Vector3* boxMax, uint8_t* outCode) {
    *outCode = 0;
    if (point->x < boxMin->x) {
        *outCode = 0x20;
    } else if (point->x > boxMax->x) {
        *outCode = 0x10;
    }
    if (point->y < boxMin->y) {
        *outCode |= 0x08;
    } else if (point->y > boxMax->y) {
        *outCode |= 0x04;
    }
    if (point->z < boxMin->z) {
        *outCode |= 0x02;
    } else if (point->z > boxMax->z) {
        *outCode |= 0x01;
    }
}

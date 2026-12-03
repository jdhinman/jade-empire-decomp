// Function: je_render_005c1e70
// Address:  0x005c1e70 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:10.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1e70
/*
 * Notes:
 * Purpose: Computes a 6-bit 3D Cohen-Sutherland clip/region outcode for a 3D point against an axis-aligned bounding box (AABB) in Aurora_Renderer_D3D9.cpp (VA 0x005c1e70, 130 bytes). Bit layout written to `*outCode`: bit 5 (0x20) = x < boxMin.x, bit 4 (0x10) = x > boxMax.x, bit 3 (0x08) = y < boxMin.y, bit 2 (0x04) = y > boxMax.y, bit 1 (0x02) = z < boxMin.z, bit 0 (0x01) = z > boxMax.z. Struct offsets: `Vector3` layout (+0x00 float x, +0x04 float y, +0x08 float z) for `point` (ECX), `boxMin` (ESI), and `boxMax` (EDI), plus `uint8_t* outCode` (EDX). Calling convention: 32-bit x86 __cdecl taking four pointer arguments on the stack and returning void with caller-cleaned stack (`ret`). VC7.1 codegen idioms: MSVC .NET 2003 (/O2 /Oy) emits x87 `fld`/`fcomp` with `fnstsw ax` + `test ah, 0x5; jp` for `<` and `test ah, 0x41; jne` for `>`, folds the shared `mov [edx], al` store across the Y-axis else-if branches, and emits an early epilogue on the Z-min branch.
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

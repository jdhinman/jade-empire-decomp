// Function: je_render_0061d410
// Address:  0x0061d410 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:27:43.520Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d410
/*
 * Notes:
 * Subsystem & Role:
 * 3D vector proximity / equality predicate in Aurora_Renderer_D3D9.cpp (AreVectorsClose, __cdecl, 2 const Vector3& arguments, returns int 1/0). Tests whether two 3D vectors lie within a Euclidean distance of 0.001 units (squared epsilon 1e-6f), used by mesh/geometry deduplication and spatial queries.
 * 
 * Parameters & Key Offsets:
 * - vA (stack +0x4): First const Vector3& (x at +0x00, y at +0x04, z at +0x08).
 * - vB (stack +0x8): Second const Vector3& (x at +0x00, y at +0x04, z at +0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Computes component differences dx = vA.x - vB.x, dy = vA.y - vB.y, dz = vA.z - vB.z.
 * 2. Evaluates squared Euclidean distance dz*dz + dy*dy + dx*dx and compares strictly less than 1e-6f (0x358637BD).
 * 3. Returns 1 if strictly within epsilon, or 0 otherwise (including NaN/unordered inputs). Pure read-only math predicate.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) computes dx, dy, dz onto the x87 FPU stack without spilling, squares and sums them in reverse order (dz^2 + dy^2 + dx^2), compares against 1e-6f via fcomp + fnstsw ax + test ah, 0x5 + jp, and drains the three cached delta values with interleaved fstp st(0) instructions before returning 1 or 0.
 */

#include "je_common.h"

int AreVectorsClose(const Vector3& vA, const Vector3& vB) {
    float dx = vA.x - vB.x;
    float dy = vA.y - vB.y;
    float dz = vA.z - vB.z;
    if (dz * dz + dy * dy + dx * dx < 1e-6f) {
        return 1;
    }
    return 0;
}

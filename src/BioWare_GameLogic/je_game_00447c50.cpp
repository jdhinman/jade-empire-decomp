// Function: je_game_00447c50
// Address:  0x00447c50 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:40.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447c50
/*
 * Notes:
 * Purpose: Classifies the relative orientation between two 3D vectors (dirA and dirB, typically normalized facing/direction vectors in Jade Empire game logic, called by je_game_00448560) into four integer quadrant codes (0, 1, 2, or 3).
 * 
 * ABI & Stack Layout: Uses __stdcall with 24 bytes of stack arguments (ret 0x18): Vector3 dirA at [esp+0x04..0x0C] (x, y, z) and Vector3 dirB at [esp+0x10..0x18] (x, y, z). Returns an int code in eax and performs all floating-point arithmetic on the x87 FPU stack without allocating local stack space.
 * 
 * Logic & Constants: First computes the 3D dot product via an inlined DotProduct(const Vector3&, const Vector3&) helper. If 0.0f <= dot < 0.7071068 (cos(45 deg)), returns 1. If -1.0f <= dot < -0.7071068 (-cos(45 deg), rear 90-degree cone), returns 0. Otherwise computes the 2D horizontal cross product (dirA.x * dirB.y - dirA.y * dirB.x) and returns 2 when negative or 3 when non-negative.
 * 
 * Codegen Rationale: Passing dirA and dirB by const reference into the inlined DotProduct helper causes MSVC .NET 2003 (/O2) to mark both by-value stack structs as address-taken, which preserves exact x87 fld/fmul operand scheduling across both the dot product (dirB.z*dirA.z + dirB.x*dirA.x + dirA.y*dirB.y) and the cross product (dirA.x*dirB.y - dirA.y*dirB.x). Using double literals 0.7071068 and -0.7071068 produces QWORD PTR fcom/fcomp instructions, while 0.0f and -1.0f produce DWORD PTR comparisons.
 * 
 * Edge Cases: Vectors with dot >= 0.7071068, dot in [-0.7071068, 0.0f), or dot < -1.0f (e.g. unnormalized inputs, which take the explicit fstp st(0) cleanup path) fall through to the XY cross-product check; exact zero cross product or NaN comparisons resolve to 3.
 */

#include "je_common.h"

// Computes the 3D dot product of two vectors.
static inline float DotProduct(const Vector3& dirA, const Vector3& dirB) {
    return dirA.y * dirB.y + dirA.x * dirB.x + dirA.z * dirB.z;
}

// Classifies relative orientation between two 3D direction vectors into codes 0..3.
int __stdcall sub_00447c50(Vector3 dirA, Vector3 dirB) {
    float dot = DotProduct(dirA, dirB);
    if (dot >= 0.0f && dot < 0.7071068) {
        return 1;
    }
    if (dot >= -1.0f && dot < -0.7071068) {
        return 0;
    }
    if (dirB.y * dirA.x - dirB.x * dirA.y < 0.0f) {
        return 2;
    }
    return 3;
}

// Function: je_render_005c2930
// Address:  0x005c2930 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:24:37.452Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2930
/*
 * Notes:
 * operator==(const Vector3&, const Vector3&) (0x005c2930) performs exact component-wise floating-point equality comparison between two 3D vectors in the Aurora engine math/renderer subsystem.
 * 
 * Subsystem & Layout:
 * Used across renderer, game logic, and AI subsystems (called from 0x00404b00, 0x0040eb80, 0x00420a30, 0x00423ac0, 0x00425660, 0x00426640) to test whether two Vector3 coordinates, normals, or directions are identical. Vector3 is a 12-byte packed struct of three IEEE-754 single-precision floats:
 * - +0x00 x: X component
 * - +0x04 y: Y component
 * - +0x08 z: Z component
 * 
 * Parameters & Return:
 * - lhs ([esp+0x4]): const Vector3& left-hand operand (__cdecl)
 * - rhs ([esp+0x8]): const Vector3& right-hand operand (__cdecl)
 * - Returns int32_t (EAX): 1 if x, y, and z are all equal, 0 otherwise.
 * 
 * Algorithm & Edge Cases:
 * Short-circuits in order (x, y, z) using exact IEEE-754 comparison (no epsilon tolerance). Consequently, +0.0f == -0.0f evaluates to 1, while any NaN component causes the unordered comparison to branch out and return 0.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) loads rhs into ECX and lhs into EDX, pushing rhs component before lhs component onto the x87 stack and testing equality via fucompp / fnstsw ax / test ah, 0x44 / jp to a shared xor eax, eax epilogue. Plain ret confirms __cdecl free-function linkage.
 */

#include "je_common.h"

int32_t operator==(const Vector3& lhs, const Vector3& rhs) {
    if (lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z) {
        return 1;
    }
    return 0;
}

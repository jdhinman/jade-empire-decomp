// Function: je_crt_0055bb00
// Address:  0x0055bb00 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:37:19.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bb00
/*
 * Notes:
 * operator!=(const CAuroraQuaternion&, const CAuroraQuaternion&) performs a component-wise floating-point inequality comparison between two four-component structures (laid out as w, x, y, z floats at offsets +0x0, +0x4, +0x8, +0xc), returning 1 if any component differs and 0 if all four match.
 * 
 * Parameters & Struct Layout:
 * - `lhs` (`const CAuroraQuaternion&`, `[esp+0x4]`, loaded into `EDX`): First 16-byte four-float operand.
 * - `rhs` (`const CAuroraQuaternion&`, `[esp+0x8]`, loaded into `ECX`): Second 16-byte four-float operand.
 * - Layout (`CAuroraQuaternion`, 16 bytes):
 *   - `+0x00` (`float w`): Scalar component (compared last).
 *   - `+0x04` (`float x`): First vector component (compared first).
 *   - `+0x08` (`float y`): Second vector component (compared second).
 *   - `+0x0c` (`float z`): Third vector component (compared third).
 * 
 * Algorithm & Edge Cases:
 * 1. Short-circuits in order `x`, `y`, `z`, `w`, performing an unordered x87 floating-point comparison (`fucompp`) for each pair.
 * 2. Because `fucompp` followed by `test ah, 0x44; jp` branches on both inequality (`C3=0, C2=0`) and NaN (`C3=1, C2=1`), any NaN component properly evaluates as unequal and returns `1`.
 * 3. If all four pairs compare equal (including `+0.0f == -0.0f`), returns `0` (`xor eax, eax; ret`).
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `__cdecl` `operator!=` returning `int` loads `rhs` into `ecx` and `lhs` into `edx`, pushes `rhs.<comp>` then `lhs.<comp>` onto the x87 stack, and emits four identical `fucompp; fnstsw ax; test ah, 0x44; jp` sequences sharing a single `mov eax, 1; ret` epilogue.
 */

#include "je_common.h"

struct CAuroraQuaternion {
    float w;
    float x;
    float y;
    float z;
};

int operator!=(const CAuroraQuaternion& lhs, const CAuroraQuaternion& rhs) {
    if (lhs.x != rhs.x || lhs.y != rhs.y || lhs.z != rhs.z || lhs.w != rhs.w) {
        return 1;
    }
    return 0;
}

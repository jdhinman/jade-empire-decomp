// Function: je_render_00402ce0
// Address:  0x00402ce0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:55:59.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402ce0
/*
 * Notes:
 * BioWare Aurora Engine 3D vector math helper (Aurora_Renderer_D3D9.cpp, VA 0x00402ce0, 37 bytes): free binary subtraction operator `Vector operator-(const Vector& lhs, const Vector& rhs)`.
 * 
 * Parameters & Layout:
 * - Hidden return-value pointer (`Vector*` out, `[esp+0x04]`): caller-allocated 12-byte `Vector` storage returned in `eax` per the MSVC x86 `__cdecl` aggregate-return convention for structs larger than 8 bytes.
 * - `const Vector& lhs` (`[esp+0x08]`): pointer to minuend 3D vector (`float x` +0x00, `float y` +0x04, `float z` +0x08).
 * - `const Vector& rhs` (`[esp+0x0c]`): pointer to subtrahend 3D vector (`float x` +0x00, `float y` +0x04, `float z` +0x08).
 * 
 * Algorithm & Side Effects:
 * - Computes the component-wise difference `(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z)` and writes it directly into the caller's return slot without modifying either input vector.
 * - Pure math helper with no global state changes, branches, or helper calls. Safe if the return slot aliases `lhs` or `rhs`, because all three subtractions execute on the x87 FPU stack before any write to `[eax]`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Inlining `Vector::Vector(float, float, float)` evaluates arguments right-to-left (`z`, `y`, `x`): loads `lhs` into `eax` and `rhs` into `ecx`, executes `fld [eax+8]; fsub [ecx+8]`, `fld [eax+4]; fsub [ecx+4]`, and `fld [eax]`, reloads the hidden return pointer into `eax` prior to `fsub [ecx]`, then stores `x`, `y`, `z` via `fstp [eax]`, `fstp [eax+4]`, `fstp [eax+8]`.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

Vector operator-(const Vector& lhs, const Vector& rhs) {
    return Vector(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

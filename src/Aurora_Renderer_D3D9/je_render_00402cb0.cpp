// Function: je_render_00402cb0
// Address:  0x00402cb0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:55:53.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402cb0
/*
 * Notes:
 * BioWare Aurora Engine 3D vector math helper (Aurora_Renderer_D3D9.cpp, VA 0x00402cb0, 37 bytes): free binary addition operator `Vector operator+(const Vector& lhs, const Vector& rhs)`.
 * 
 * Parameters & Layout:
 * - Hidden return-value pointer (`Vector*` out, `[esp+0x04]`): caller-allocated 12-byte `Vector` storage returned in `eax` per the MSVC x86 `__cdecl` aggregate-return convention for structs larger than 8 bytes.
 * - `const Vector& lhs` (`[esp+0x08]`): pointer to left-hand 3D vector (`float x` +0x00, `float y` +0x04, `float z` +0x08).
 * - `const Vector& rhs` (`[esp+0x0c]`): pointer to right-hand 3D vector (`float x` +0x00, `float y` +0x04, `float z` +0x08).
 * 
 * Algorithm & Side Effects:
 * - Computes the component-wise vector sum `(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z)` and writes it into the caller's return slot without modifying either input.
 * - Pure math helper with no global state mutations, branches, or external calls. Aliasing-safe when the return slot overlaps `lhs` or `rhs`, because all three additions complete on the x87 FPU stack prior to any store to `[eax]`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Inlining `Vector::Vector(float, float, float)` evaluates arguments right-to-left (`z`, `y`, `x`): loads `lhs` into `eax` and `rhs` into `ecx`, pushes `fld [eax+8]; fadd [ecx+8]`, `fld [eax+4]; fadd [ecx+4]`, and `fld [eax]`, reloads the return pointer into `eax` before `fadd [ecx]`, then pops `ST(0..2)` into `[eax]`, `[eax+4]`, `[eax+8]`.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

Vector operator+(const Vector& lhs, const Vector& rhs) {
    return Vector(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

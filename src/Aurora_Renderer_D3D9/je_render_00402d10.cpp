// Function: je_render_00402d10
// Address:  0x00402d10 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:56:07.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402d10
/*
 * Notes:
 * BioWare Aurora Engine 3D vector math helper (Aurora_Renderer_D3D9.cpp, VA 0x00402d10, 37 bytes): free scalar-right multiplication operator `Vector operator*(const Vector& vec, float scalar)`.
 * 
 * Parameters & Layout:
 * - Hidden return-value pointer (`Vector*` out, `[esp+0x04]`): caller-allocated 12-byte `Vector` storage returned in `eax` per the MSVC x86 `__cdecl` aggregate-return convention for structs larger than 8 bytes.
 * - `const Vector& vec` (`[esp+0x08]`): pointer to source 3D vector (`float x` +0x00, `float y` +0x04, `float z` +0x08).
 * - `float scalar` (`[esp+0x0c]`): 32-bit IEEE-754 single-precision scale factor.
 * 
 * Algorithm & Side Effects:
 * - Computes the component-wise scaled vector `(vec.x * scalar, vec.y * scalar, vec.z * scalar)` and writes it into the caller's return slot without mutating `vec`.
 * - Pure math helper with no global state mutations, branches, or external calls. Safe even when the caller aliases the return destination with `vec`, because all three multiplications complete on the x87 FPU stack before any store to `[eax]`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Inlining `Vector::Vector(float, float, float)` evaluates constructor arguments right-to-left (`z`, `y`, `x`): loads `vec` into `eax`, pushes three `fld [esp+0xc]; fmul [eax+offset]` products onto the x87 stack (`ST(2)=z`, `ST(1)=y`, `ST(0)=x`), reloads the hidden return pointer into `eax`, and pops them sequentially with `fstp [eax]`, `fstp [eax+4]`, `fstp [eax+8]`.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

Vector operator*(const Vector& vec, float scalar) {
    return Vector(scalar * vec.x, scalar * vec.y, scalar * vec.z);
}

// Function: je_game_0040eb50
// Address:  0x0040eb50 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:55:20.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040eb50
/*
 * Notes:
 * BioWare Aurora Engine 3D vector math helper (BioWare_GameLogic.cpp, VA 0x0040eb50, 37 bytes): free scalar-left multiplication operator `Vector operator*(float scalar, const Vector& vec)`.
 * 
 * Parameters & Layout:
 * - Hidden return-value pointer (`Vector*` out, `[esp+0x04]`): caller-allocated 12-byte `Vector` storage returned in `eax` per the MSVC x86 `__cdecl` aggregate-return convention for structs larger than 8 bytes.
 * - `float scalar` (`[esp+0x08]`): 32-bit IEEE-754 single-precision scale factor.
 * - `const Vector& vec` (`[esp+0x0c]`): pointer to source 3D vector with fields `float x` (+0x00), `float y` (+0x04), `float z` (+0x08).
 * 
 * Algorithm & Side Effects:
 * - Computes the component-wise scaled vector `(scalar * vec.x, scalar * vec.y, scalar * vec.z)` and writes it directly into the caller's return slot without mutating `vec`.
 * - Pure math helper with no global state mutations, branches, or helper calls. Safe even when the caller aliases the return destination with `vec`, because all three products are computed on the x87 FPU stack before any store to `[eax]` executes.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Inlining `Vector::Vector(float, float, float)` evaluates constructor arguments right-to-left (`z`, `y`, `x`), pushing three `fld [esp+0x8]; fmul [eax+offset]` results onto the x87 stack (`ST(2)=z`, `ST(1)=y`, `ST(0)=x`), then reloads the hidden return pointer into `eax` and pops them in order with `fstp [eax]`, `fstp [eax+4]`, `fstp [eax+8]`.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

Vector operator*(float scalar, const Vector& vec) {
    return Vector(scalar * vec.x, scalar * vec.y, scalar * vec.z);
}

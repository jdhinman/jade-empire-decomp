// Function: je_game_004185c0
// Address:  0x004185c0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:49:38.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004185c0
/*
 * Notes:
 * Scalar-division operator `Vector operator/(const Vector& v, float f)` in BioWare's Aurora/Odyssey 3D math layer (`BioWare_GameLogic.cpp`), used by game logic and animation routines to scale and normalize 3D vectors.
 * 
 * ABI and layout: Free `__cdecl` function returning a 12-byte `Vector` (`float x` at `+0x0`, `float y` at `+0x4`, `float z` at `+0x8`) by value via MSVC's hidden return-slot pointer at `[esp+0x4]` (returned in `eax`). Takes `const Vector& v` at `[esp+0x8]` and scalar divisor `float f` at `[esp+0xc]`.
 * 
 * Algorithm and edge cases: Guards against division by zero via `f != 0.0f` (`fucompp`, `fnstsw ax`, `test ah, 0x44`, `jnp`). When non-zero, computes a single reciprocal `inv = 1.0f / f` and returns `Vector(v.x * inv, v.y * inv, v.z * inv)`. When `f == 0.0f`, returns an unmodified copy of `v` with no side effects.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, right-to-left constructor argument evaluation computes `z`, `y`, `x` products in order, spilling `inv` to `[esp+0xc]` via `fst` and reloading it twice before storing `x, y, z` with `fstp`. The zero-divisor `return v;` emits the implicit 12-byte copy using `push esi` into the hidden return slot.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}
};

Vector operator/(const Vector& v, float f) {
    if (f != 0.0f) {
        float inv = 1.0f / f;
        return Vector(v.x * inv, v.y * inv, v.z * inv);
    }
    return v;
}

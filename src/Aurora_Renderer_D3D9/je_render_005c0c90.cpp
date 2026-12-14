// Function: je_render_005c0c90
// Address:  0x005c0c90 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:03.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0c90
/*
 * Notes:
 * Subsystem & Role:
 * In-place 3D vector scalar multiplication operator (`CAurVector3::operator*=`) in `Aurora_Renderer_D3D9.cpp` that scales each component (`x`, `y`, `z`) of `*this` by `fScale` and returns `*this`.
 * 
 * Parameters & Struct Layout:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, `float fScale` at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning `this` in `EAX`):
 * - `+0x00` (`x`), `+0x04` (`y`), `+0x08` (`z`): three 32-bit IEEE-754 floats.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `fScale` onto the x87 stack (`fld DWORD PTR [esp+0x4]`) and moves `this` (`ECX`) into `EAX`.
 * 2. Multiplies each component (`x`, `y`, `z`) by `fScale` via `fld`/`fmul`/`fstp`.
 * 3. Returns `this` in `EAX` via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * Writing `c = fScale * c;` (loading `fScale` before multiplying by `this->c`) causes MSVC 7.1 `/O2 /Oy` to emit `fld [esp+0x4]; mov eax, ecx; fmul [eax]; fstp [eax]` for all three components, matching all 11 instructions (33 bytes) with zero stack delta.
 */

struct CAurVector3 {
    float x;
    float y;
    float z;

    CAurVector3& operator*=(float fScale);
};

CAurVector3& CAurVector3::operator*=(float fScale) {
    x = fScale * x;
    y = fScale * y;
    z = fScale * z;
    return *this;
}

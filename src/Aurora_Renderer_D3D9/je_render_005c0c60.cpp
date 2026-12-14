// Function: je_render_005c0c60
// Address:  0x005c0c60 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:35:02.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0c60
/*
 * Notes:
 * Subsystem & Role:
 * In-place 3D vector subtraction operator (`CAurVector3::operator-=`) in `Aurora_Renderer_D3D9.cpp` that subtracts each component (`x`, `y`, `z`) of `rOther` from `*this` and returns `*this`.
 * 
 * Parameters & Struct Layout:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, `const CAurVector3& rOther` at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning `this` in `EAX`):
 * - `+0x00` (`x`), `+0x04` (`y`), `+0x08` (`z`): three 32-bit IEEE-754 floats.
 * 
 * Algorithm & Side Effects:
 * 1. Copies `this` (`ECX`) into `EAX` and loads `rOther` into `ECX`.
 * 2. Uses x87 FPU (`fld`/`fsub`/`fstp`) sequentially for `x`, `y`, and `z`: `this->c = this->c - rOther.c`.
 * 3. Returns `this` in `EAX` via `ret 0x4`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, componentwise `x -= rOther.x; y -= rOther.y; z -= rOther.z; return *this;` emits this exact 12-instruction, 33-byte x87 sequence with zero stack delta.
 */

struct CAurVector3 {
    float x;
    float y;
    float z;

    CAurVector3& operator-=(const CAurVector3& rOther);
};

CAurVector3& CAurVector3::operator-=(const CAurVector3& rOther) {
    x -= rOther.x;
    y -= rOther.y;
    z -= rOther.z;
    return *this;
}

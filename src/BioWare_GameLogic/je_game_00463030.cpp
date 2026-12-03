// Function: je_game_00463030
// Address:  0x00463030 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:53.974Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00463030
/*
 * Notes:
 * Purpose: `sub_00463030` (`je_game_00463030`) performs uniform scalar multiplication on a 24-byte composite math structure (`Box`, consisting of two 12-byte 3D float vectors such as min/max bounds or origin/direction) and returns the scaled copy by value (`Box(box.a * scale, box.b * scale)`).
 * 
 * Struct Layout & Offsets (24 bytes / `0x18`):
 * - `+0x00`: `Vec3 a` (`float x` at `+0x00`, `float y` at `+0x04`, `float z` at `+0x08`)
 * - `+0x0c`: `Vec3 b` (`float x` at `+0x0c`, `float y` at `+0x10`, `float z` at `+0x14`)
 * 
 * ABI & Calling Convention:
 * - Despite the initial hint suggesting `__thiscall`/`__fastcall`, `ECX` is never read as an input; instruction 5 executes `xor ecx, ecx` before any use of `ECX`, and the function terminates with plain caller-cleanup `ret`.
 * - It is a `__cdecl` free function returning a 24-byte non-POD struct by value via a hidden sret pointer at `[esp+0x1c]` (returned in `EAX`), with `const Box& box` at `[esp+0x20]` and `float scale` at `[esp+0x24]`, plus `0x18` bytes of local stack storage (`[esp+0x00..0x0b]` for temporary `a * scale`, `[esp+0x0c..0x17]` for temporary `b * scale`).
 * 
 * Codegen Rationale (MSVC .NET 2003 `/O2 /Ob2`):
 * - Right-to-left argument evaluation of `Box(box.a * scale, box.b * scale)` computes `box.b * scale` into `[esp+0x0c..0x14]` first and `box.a * scale` into `[esp+0x00..0x08]` second.
 * - Writing `s * v.x` in `operator*(const Vec3&, float)` emits `fld DWORD PTR [esp+0x24]` followed by `fmul DWORD PTR [eax+offset]`, matching the exact x87 operand order.
 * - `Vec3`'s zero-initializing default constructor (`x(0.0f), y(0.0f), z(0.0f)`) combined with `Box(const Vec3& va, const Vec3& vb)` assigning `a = va; b = vb;` in its constructor body (rather than a member initializer list) explains the seemingly redundant zero-stores (`mov [eax+0..0x14], ecx`) emitted immediately prior to copying both stack temporaries into the sret object.
 * 
 * Edge Cases:
 * - Aliasing-safe: if the caller's hidden return destination aliases the input `box` (`sret == &box`), all six input floats are read and multiplied into stack temporaries before the destination is zeroed and written.
 * - IEEE-754 special values (`-0.0f`, `NaN`, `Inf`) follow standard x87 single-precision multiply/store semantics (`fld`/`fmul`/`fstp`).
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline Vec3 operator*(const Vec3& v, float s) {
    return Vec3(s * v.x, s * v.y, s * v.z);
}

struct Box {
    Vec3 a;
    Vec3 b;
    Box(const Vec3& va, const Vec3& vb) {
        a = va;
        b = vb;
    }
};

Box sub_00463030(const Box& box, float scale) {
    return Box(box.a * scale, box.b * scale);
}

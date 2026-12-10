// Function: je_game_0040eba0
// Address:  0x0040eba0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:14:35.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0040eba0
/*
 * Notes:
 * `CQuaternion::ToRotationMatrix` (at `0x0040eba0`, 241 bytes) converts a unit quaternion `(w, x, y, z)` into an equivalent 3x3 orthogonal rotation matrix `CMatrix3x3`, returned by value via hidden sret pointer (`__thiscall`, `ret 4`).
 * 
 * ### Parameters & Key Types
 * - `this` (`const CQuaternion*`, `ecx`): 16-byte unit quaternion storing scalar part `w` at `+0x00` and imaginary vector `(x, y, z)` at `+0x04`, `+0x08`, `+0x0c`.
 * - Return value (`CMatrix3x3`, hidden sret pointer at `[esp+0x1c]`, returned in `eax`): 36-byte row-major 3x3 float matrix `m[9]` constructed via a 9-float constructor `CMatrix3x3(m0, m1, m2, m3, m4, m5, m6, m7, m8)`.
 * 
 * ### Algorithm & Side Effects
 * Evaluates the standard unit-quaternion-to-rotation-matrix entries:
 * - Row 0: `1 - 2(z^2 + y^2)`, `2(wz + yx)`, `2(zx - wy)`
 * - Row 1: `2(yx - wz)`, `1 - 2(z^2 + x^2)`, `2(wx + zy)`
 * - Row 2: `2(wy + zx)`, `2(zy - wx)`, `1 - 2(x^2 + y^2)`
 * 
 * Pure `const` method with no side effects outside writing the 9 floats into the caller-supplied `CMatrix3x3` return buffer.
 * 
 * ### Compiler Codegen Notes
 * Because C++ evaluates the nine arguments to `CMatrix3x3(...)` right-to-left (`m8` down to `m0`), MSVC 7.1 `/O2` computes `m8`, `m7`, `m6`, `m5`, `m4`, `m3`, `m2` directly onto the 8-deep x87 stack while CSE-spilling the six reusable quadratic/cross products (`x^2`, `y^2`, `z^2`, `zy`, `wx`, `zx`, `wy`, `yx`, `wz`) into a 24-byte (`sub esp, 0x18`) frame. To avoid x87 overflow on the 8th value (`m1`), MSVC spills `m1` to `[esp+0x10]`, evaluates `m0` on top of stack, copies `m1` via integer register `ecx`, and pops `m0`, `m2..m8` in order via eight consecutive `fstp DWORD PTR [eax+...]` instructions.
 */

#include "je_common.h"

struct CMatrix3x3 {
    float m[9];

    CMatrix3x3() {}
    CMatrix3x3(float m0, float m1, float m2,
               float m3, float m4, float m5,
               float m6, float m7, float m8) {
        m[0] = m0;
        m[1] = m1;
        m[2] = m2;
        m[3] = m3;
        m[4] = m4;
        m[5] = m5;
        m[6] = m6;
        m[7] = m7;
        m[8] = m8;
    }
};

class CQuaternion {
public:
    float w;
    float x;
    float y;
    float z;

    CMatrix3x3 ToRotationMatrix() const;
};

CMatrix3x3 CQuaternion::ToRotationMatrix() const {
    return CMatrix3x3(
        1.0f - 2.0f * (z * z + y * y),
        2.0f * (w * z + y * x),
        2.0f * (z * x - w * y),
        2.0f * (y * x - w * z),
        1.0f - 2.0f * (z * z + x * x),
        2.0f * (w * x + z * y),
        2.0f * (w * y + z * x),
        2.0f * (z * y - w * x),
        1.0f - 2.0f * (x * x + y * y)
    );
}

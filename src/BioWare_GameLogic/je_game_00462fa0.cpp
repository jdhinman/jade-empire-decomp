// Function: je_game_00462fa0
// Address:  0x00462fa0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:39:02.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00462fa0
/*
 * Notes:
 * BioWare_GameLogic.cpp free __cdecl addition operator (VA 0x00462FA0, 137 bytes, 44 instructions) operating on a 24-byte composite pair of 3D float vectors (`DualVec3`, with `first` Vec3 at offsets +0x00, +0x04, +0x08 and `second` Vec3 at offsets +0x0C, +0x10, +0x14). Because the 24-byte result is returned by value under x86 __cdecl, the caller supplies a hidden return-value buffer pointer (`sret`) at `[esp+0x1C]`, followed by `const DualVec3& a` at `[esp+0x20]` and `const DualVec3& b` at `[esp+0x24]`; the function returns the `sret` pointer in `eax` with caller stack cleanup (`ret`). MSVC .NET 2003 evaluates constructor arguments right-to-left, so `a.second + b.second` is computed first via x87 `fld`/`fadd`/`fstp` into stack temporary `[esp+0x0C..+0x14]`, followed by `a.first + b.first` into `[esp+0x00..+0x08]`. Using a free `operator+(const Vec3&, const Vec3&)` (rather than a member operator) preserves `ecx=[esp+0x20]` before `eax=[esp+0x24]` loading in the prologue. Because `DualVec3(const Vec3&, const Vec3&)` assigns `first` and `second` in its body instead of an initializer list, both `Vec3` members are first zero-initialized in `[eax+0x00..+0x14]` via `Vec3::Vec3()`, then overwritten from the two stack temporaries. Safe for aliased inputs (`&res == &a` or `&res == &b`) because all six x87 additions finish into the 0x18-byte stack frame before the output buffer is touched.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

inline Vec3 operator+(const Vec3& lhs, const Vec3& rhs) {
    return Vec3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

struct DualVec3 {
    Vec3 first;
    Vec3 second;
    DualVec3(const Vec3& a, const Vec3& b) {
        first = a;
        second = b;
    }
};

DualVec3 sub_00462fa0(const DualVec3& a, const DualVec3& b) {
    return DualVec3(a.first + b.first, a.second + b.second);
}

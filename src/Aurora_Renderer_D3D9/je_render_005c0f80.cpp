// Function: je_render_005c0f80
// Address:  0x005c0f80 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:48.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0f80
/*
 * Notes:
 * Function sub_005c0f80 (Aurora_Renderer_D3D9.cpp) computes the transpose of a 3x3 floating-point matrix (36 bytes, three contiguous 12-byte Vec3 rows at offsets +0x00, +0x0C, and +0x18) and returns the transposed 3x3 matrix by value.
 * 
 * ABI and Calling Convention:
 * - Uses __cdecl with MSVC x86 hidden return-value pointer (sret): [esp+0x28] holds the caller-allocated destination Matrix3* buffer and [esp+0x2C] holds the const Matrix3& source reference. The function returns the destination pointer in EAX and uses plain ret (caller cleans both stack arguments).
 * 
 * Struct Layout (Matrix3, 36 bytes / 0x24 bytes):
 * - +0x00..+0x08: row 0 (r0.x, r0.y, r0.z)
 * - +0x0C..+0x14: row 1 (r1.x, r1.y, r1.z)
 * - +0x18..+0x20: row 2 (r2.x, r2.y, r2.z)
 * 
 * Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oy):
 * - Because MSVC evaluates function arguments right-to-left, constructing Matrix3(Vec3(r0.x, r1.x, r2.x), Vec3(r0.y, r1.y, r2.y), Vec3(r0.z, r1.z, r2.z)) materializes column 2 at [esp+0x18..0x20], column 1 at [esp+0x0C..0x14], and column 0 at [esp+0x00..0x08] within the 0x24-byte local frame.
 * - Relying on the compiler-generated trivial copy constructor for Vec3 causes MSVC to emit integer dword moves with lea ecx,[eax+0x0C] and lea ecx,[eax+0x18] into the hidden return object rather than x87 fld/fstp transfers.
 * 
 * Edge Cases and Modding Notes:
 * - Safe when the caller aliases the destination with the source (e.g., m = Transpose(m)) because all nine source floats are staged into the 0x24-byte stack frame before any writes to the destination buffer occur.
 * - Preserves exact IEEE-754 bit patterns including -0.0f and NaN payloads because no x87 floating-point loads or conversions occur; suitable for orthogonal basis inversion and normal-matrix setup in the D3D9 renderer.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Matrix3 {
    Vec3 r0, r1, r2;
    Matrix3(const Vec3& a, const Vec3& b, const Vec3& c) : r0(a), r1(b), r2(c) {}
};

Matrix3 sub_005c0f80(const Matrix3& m) {
    return Matrix3(
        Vec3(m.r0.x, m.r1.x, m.r2.x),
        Vec3(m.r0.y, m.r1.y, m.r2.y),
        Vec3(m.r0.z, m.r1.z, m.r2.z)
    );
}

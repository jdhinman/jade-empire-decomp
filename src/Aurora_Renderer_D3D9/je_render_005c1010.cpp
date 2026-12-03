// Function: je_render_005c1010
// Address:  0x005c1010 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:52:46.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1010
/*
 * Notes:
 * Purpose: Computes the 3D row-vector by 3x3 matrix product (v * m) in Aurora_Renderer_D3D9.cpp, used for rotating or linearly transforming 3D vectors/normals without translation. Struct offsets: arg1 [esp+0x4] is the hidden 12-byte sret Vec3* output (x at +0x0, y at +0x4, z at +0x8); arg2 [esp+0x8] is const Matrix3& (9 floats, 36 bytes: row 0 at +0x00..+0x08, row 1 at +0x0c..+0x14, row 2 at +0x18..+0x20); arg3 [esp+0xc] is const Vec3& (x at +0x0, y at +0x4, z at +0x8). ABI/codegen rationale: Returning a 12-byte struct by value in __cdecl passes the sret buffer at [esp+0x4], returns it in EAX, and cleans up via plain ret. Using return Vec3(...) with a 3-float constructor enables RVO in MSVC 2003 (avoiding sub esp,0xc stack spills) and forces right-to-left evaluation (z, y, x) so all three dot products remain on the x87 stack (ST(2), ST(1), ST(0)) before sequential fstp stores to [eax], [eax+0x4], and [eax+0x8]. Edge cases: Output aliasing with m or v is safe because all source floats are multiplied and accumulated on the x87 FPU stack prior to any fstp write; intermediates use 80-bit x87 precision before 32-bit float rounding on store.
 */

#include "je_common.h"

struct Matrix3 { float m[3][3]; };
struct Vec3 { float x, y, z; Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {} };

Vec3 __cdecl sub_005c1010(const Matrix3& m, const Vec3& v) {
    return Vec3(
        v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
        v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
        v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]
    );
}

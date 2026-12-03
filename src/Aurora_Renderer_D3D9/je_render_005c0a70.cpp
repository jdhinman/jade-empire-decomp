// Function: je_render_005c0a70
// Address:  0x005c0a70 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:51.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0a70
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall in-place 3D vector normalization (89 bytes, 0 stack args, returns void via ret). Struct layout: this (ECX) points to a 12-byte 3D vector with float x at +0x00, float y at +0x04, and float z at +0x08. ABI/codegen rationale: caching x, y, z into local float variables fx, fy, fz before evaluating (float)sqrt(fx * fx + fy * fy + fz * fz) causes MSVC 2003 (/O2 /Oi) to push [ecx], [ecx+0x4], and [ecx+0x8] onto the x87 FPU stack in forward order, compute z*z + y*y + x*x, execute intrinsic fsqrt, and clean the cached stack slots via fstp. The length stays in st(0) for a 64-bit double threshold check (fcom QWORD PTR; fnstsw ax; test ah, 0x5; jp). Edge cases: for degenerate or zero-length vectors where len < epsilon, the x87 stack is cleared and the vector is reset to unit X (x = 0x3f800000 / 1.0f, y = 0.0f, z = 0.0f) to prevent division by zero; otherwise 1.0f / len (fdivr DWORD PTR) scales all three components in place. NaN inputs take the jp branch as unordered comparisons set both C0 and C2.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x;
    float y;
    float z;

    void sub_005c0a70();
};

void Vec3::sub_005c0a70() {
    float fx = x, fy = y, fz = z;
    float len = (float)sqrt(fx * fx + fy * fy + fz * fz);
    if (len < 0.0001) {
        x = 1.0f;
        y = 0.0f;
        z = 0.0f;
    } else {
        float inv = 1.0f / len;
        x *= inv;
        y *= inv;
        z *= inv;
    }
}

// Function: je_render_00614750
// Address:  0x00614750 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:26.574Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614750
/*
 * Notes:
 * Purpose: sub_00614750 (Aurora_Renderer_D3D9.cpp) iterates over a counted array of 16-byte Vector4 elements (such as bounding or frustum planes) and evaluates the __cdecl helper je_render_005c04f0(a, b, &planes->data[i]) for each entry, returning 1 immediately if any call yields a float strictly greater than 0.0f, or 0 otherwise.
 * 
 * Struct offsets: The third parameter points to a list header whose offset +0x0 (data) is a Vector4* array with a 16-byte (0x10) stride and whose offset +0x4 (count) is a signed int32_t element count (evidenced by signed jle/jl comparisons).
 * 
 * ABI and codegen: Uses __cdecl (caller cleans 0xc bytes after pushing three 32-bit arguments) and x87 FPU return/comparison (fcomp against 0.0f, fnstsw ax, test ah, 0x41, je). Returning int generates xor eax, eax and mov eax, 1, while MSVC /O2 with /G7 emits add ebx, 1 and add esi, 0x10 and reloads data and count each iteration due to potential aliasing across the external call.
 * 
 * Edge cases: If count <= 0, the initial jle skips the loop and returns 0 without dereferencing data; a null planes pointer is unchecked. Because test ah, 0x41 checks C0 and C3, values <= 0.0f and NaN comparisons do not branch to return 1 and continue the loop.
 */

#include "je_common.h"

struct PlaneList {
    Vector4* data;
    int32_t count;
};

extern "C" float __cdecl je_render_005c04f0(const Vector3* a, float b, const Vector4* plane);

int __cdecl sub_00614750(const Vector3* a, float b, const PlaneList* planes) {
    for (int32_t i = 0; i < planes->count; ++i) {
        if (je_render_005c04f0(a, b, &planes->data[i]) > 0.0f) {
            return 1;
        }
    }
    return 0;
}

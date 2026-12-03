// Function: je_render_005b7db0
// Address:  0x005b7db0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:43.421Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7db0
/*
 * Notes:
 * Purpose: Performs an inclusive binary search over a sorted global pointer table (g_rendererEntries) in Aurora_Renderer_D3D9.cpp to find the entry whose inline name matches the query string within index bounds [low, high]. Struct offsets: Each RendererEntry object has two 4-byte fields at +0x00 and +0x04 followed by an inline char array at +0x08 (accessed via add ecx, 0x8 rather than dereferencing a pointer). ABI & codegen rationale: Uses __cdecl with three 32-bit parameters (name at +0x4, low at +0x8, high at +0xC). Writing the loop condition as high >= low yields the exact cmp ebx, edi; jl entry check and cmp ebx, edi; jge bottom test. Signed division (low + high) / 2 emits cdq; sub eax, edx; sar esi, 1, and external linkage on g_rendererEntries forces the reload after je_crt_006b56cc returns 0. Edge cases: Returns NULL (0) when high < low on entry or when no element yields cmp == 0; assumes entries are sorted according to je_crt_006b56cc and low + high does not overflow int32.
 */

#include "je_common.h"

extern "C" int __cdecl je_crt_006b56cc(const char* a, const char* b);

struct RendererEntry {
    int field_0;
    int field_4;
    char name[1];
};

extern RendererEntry** g_rendererEntries;

RendererEntry* __cdecl sub_005b7db0(const char* name, int low, int high) {
    while (high >= low) {
        int mid = (low + high) / 2;
        int cmp = je_crt_006b56cc(name, g_rendererEntries[mid]->name);
        if (cmp == 0) {
            return g_rendererEntries[mid];
        }
        if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return 0;
}

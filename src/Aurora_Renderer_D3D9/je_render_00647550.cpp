// Function: je_render_00647550
// Address:  0x00647550 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:28.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647550
/*
 * Notes:
 * Purpose: sub_00647550 in Aurora_Renderer_D3D9.cpp tears down global D3D9 renderer state by iterating i from 0 to g_nCount - 1 and calling je_render_00646b40(i) for each entry, resetting g_nCount to 0, and deleting the global CD3D9Resource pointer g_pResource (invoking its non-virtual destructor je_render_00646240 followed by CRT operator delete je_crt_006b450d) before nulling g_pResource and returning 0. Struct & Global Layout: sub_00647550 does not dereference any fields on a passed this pointer; instead it accesses two global 4-byte slots (int g_nCount and CD3D9Resource* g_pResource) and passes g_pResource in ECX as this to ~CD3D9Resource(). ABI & Codegen Rationale: Declared as __cdecl int sub_00647550() matching plain ret, xor eax, eax return, and caller-cleanup add esp, 4 after both je_render_00646b40(int) and operator delete(void*). MSVC's /O2 /G7 pass emits 16-byte loop alignment padding (lea ecx, [ecx+0]), uses add esi, 1 instead of inc esi, and schedules mov g_nCount, 0 between test ecx, ecx and je. Edge Cases: If g_nCount <= 0 (signed jle), the loop is skipped completely while g_nCount is still cleared to 0; if g_pResource is already null, both the destructor and operator delete calls are skipped and the function returns 0.
 */

#include "je_common.h"

extern "C" void __cdecl je_render_00646b40(int index);

struct CD3D9Resource {
    ~CD3D9Resource();
};

int g_nCount = 0;
CD3D9Resource* g_pResource = 0;

int __cdecl sub_00647550()
{
    for (int i = 0; i < g_nCount; ++i) {
        je_render_00646b40(i);
    }
    g_nCount = 0;
    if (g_pResource != 0) {
        delete g_pResource;
        g_pResource = 0;
    }
    return 0;
}

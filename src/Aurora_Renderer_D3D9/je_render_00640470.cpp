// Function: je_render_00640470
// Address:  0x00640470 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:50:43.535Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00640470
/*
 * Notes:
 * Purpose: Releases and zeroes four global Direct3D 9 / COM interface pointers in Aurora_Renderer_D3D9.cpp (typically called during renderer shutdown or device reset cleanup, as referenced by caller je_render_005d27a0). Struct/vtable offsets: Each global pointer references a COM IUnknown-derived object whose vtable slot +0x8 is IUnknown::Release() using __stdcall callee-cleanup (push eax; call DWORD PTR [reg+0x8]). ABI and codegen rationale: Takes zero arguments and returns void (plain ret), matching __cdecl/__thiscall with no stack arguments. Under MSVC /O2, loading the first global into EAX precedes push esi / xor esi, esi, and ESI=0 is reused for all four NULL checks (cmp eax, esi) and NULL stores (mov DWORD PTR ds:<addr>, esi), alternating ECX and EDX for vtable loads. Edge cases: Each pointer is individually guarded against NULL before calling Release() and unconditionally cleared to NULL afterward, preventing double-release.
 */

#include "je_common.h"
#include <windows.h>

IUnknown* g_pD3DRes0 = 0;
IUnknown* g_pD3DRes1 = 0;
IUnknown* g_pD3DRes2 = 0;
IUnknown* g_pD3DRes3 = 0;

void sub_00640470() {
    if (g_pD3DRes0) {
        g_pD3DRes0->Release();
        g_pD3DRes0 = 0;
    }
    if (g_pD3DRes1) {
        g_pD3DRes1->Release();
        g_pD3DRes1 = 0;
    }
    if (g_pD3DRes2) {
        g_pD3DRes2->Release();
        g_pD3DRes2 = 0;
    }
    if (g_pD3DRes3) {
        g_pD3DRes3->Release();
        g_pD3DRes3 = 0;
    }
}

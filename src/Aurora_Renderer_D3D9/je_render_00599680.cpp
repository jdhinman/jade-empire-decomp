// Function: je_render_00599680
// Address:  0x00599680 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:41.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599680
/*
 * Notes:
 * Purpose: Reference-count or usage-counter increment helper in Aurora_Renderer_D3D9.cpp, called from renderer and resource-management routines (je_render_005d50d0, je_render_005f4090, je_render_005f4d30, je_res_005f4ed0, je_res_005f50b0, je_res_005f51c0). Struct layout: D3DResourceRef has a 4-byte header/vtable pointer at offset +0x0 and a 32-bit unsigned reference/usage counter (refCount) at offset +0x4. ABI & codegen: Uses __cdecl (caller-cleaned stack, 0 callee-popped bytes, single pointer parameter at [esp+0x4]). Under MSVC .NET 2003 (/O2 /Oy /G7), loading the pointer into EAX and issuing add DWORD PTR [eax+0x4], 0x1 rather than inc avoids partial-EFLAGS stalls on Pentium 4 pipelines. Edge cases: Assumes non-null res pointer with no null check, no thread-safe atomic lock prefix, and no overflow or wraparound handling on the 32-bit counter.
 */

#include "je_common.h"

struct D3DResourceRef {
    void* vftable;
    uint32_t refCount;
};

void __cdecl sub_00599680(D3DResourceRef* res) {
    ++res->refCount;
}

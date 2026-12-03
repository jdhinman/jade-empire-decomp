// Function: je_render_005b6440
// Address:  0x005b6440 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:03.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6440
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl-to-__thiscall adapter thunk (VA 0x005B6440, 9 bytes). Purpose: adapts a single-argument __cdecl callback or helper entry point into a zero-argument __thiscall member call on a D3D9 renderer resource or subsystem object. Struct offsets and arguments: reads the single 32-bit object pointer parameter at stack offset [esp+0x4] and passes it unchanged in ECX as the implicit `this` pointer; no fields of the target object are read or written inside the thunk itself. ABI and codegen rationale: under MSVC .NET 2003 (/O2 /Ob2 /Oy), tail-call optimization replaces a call+ret sequence with `mov ecx, DWORD PTR [esp+0x4]` (4 bytes) followed by a 5-byte relative `jmp <rel>` because the callee is a zero-stack-argument __thiscall method (`ret 0`) and the wrapper uses __cdecl (caller-cleaned stack), requiring no stack frame or cleanup. Edge cases: no null-pointer guard exists at [esp+0x4] before jumping; passing NULL propagates directly as ECX=0 to the target method, and the return value (if any) in EAX/ST(0) is preserved transparently across the tail jump.
 */

#include "je_common.h"

struct D3D9Resource {
    void Cleanup();
};

void __cdecl sub_005b6440(D3D9Resource *resource) {
    resource->Cleanup();
}

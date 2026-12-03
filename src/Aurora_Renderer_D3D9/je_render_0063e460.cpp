// Function: je_render_0063e460
// Address:  0x0063e460 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:54.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e460
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp zero-argument __cdecl helper/wrapper (VA 0x0063E460, 9 bytes, called from je_render_005ff4f0) that invokes je_render_005cba50(0) to pass a default zero/null mode argument. No object pointer (this) or struct offsets are accessed directly in this function. Under MSVC .NET 2003 /O2 /Oy, a 0-arg __cdecl caller cannot tail-call (jmp) a 1-arg __cdecl callee because it must allocate and clean up the 4-byte stack argument. Returning void allows MSVC to reclaim the 4-byte stack slot using the 1-byte scratch instruction `pop ecx` rather than the 3-byte `add esp, 0x4` (which it emits when forwarding an int32_t return value), matching the exact 4-instruction sequence `push 0x0; call <rel>; pop ecx; ret`. Edge cases: no /GS cookie or /EHsc SEH frame is generated, and ECX is clobbered as a standard __cdecl scratch register.
 */

#include "je_common.h"

extern void __cdecl je_render_005cba50(int32_t mode);

void __cdecl sub_0063e460() {
    je_render_005cba50(0);
}

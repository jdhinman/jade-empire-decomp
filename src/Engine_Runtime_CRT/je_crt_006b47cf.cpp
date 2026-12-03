// Function: je_crt_006b47cf
// Address:  0x006b47cf (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:46.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b47cf
/*
 * Notes:
 * Engine_Runtime_CRT.cpp zero-argument __cdecl CRT wrapper (VA 0x006B47CF, 9 bytes, called by je_crt_006bb56c) that invokes je_crt_006b4762 with the constant argument 1 (likely a CRT lock/state helper taking an integer slot or flag ID). No struct fields, offsets, or object pointers are accessed directly inside this function. Under MSVC .NET 2003 (/O2 /Oy), a 0-arg __cdecl caller cannot tail-call (jmp) a 1-arg __cdecl callee because the caller must allocate and clean up the 4-byte stack argument. Declaring the return type as void rather than int32_t lets MSVC reclaim the 4-byte argument slot using the 1-byte scratch instruction `pop ecx` instead of the 3-byte `add esp, 0x4` emitted when preserving EAX, producing the exact sequence `push 0x1; call <rel>; pop ecx; ret`. Edge cases: no /GS cookie or /EHsc SEH frame is generated, and ECX is clobbered on return per __cdecl.
 */

#include "je_common.h"

extern void __cdecl je_crt_006b4762(int32_t arg);

void __cdecl sub_006b47cf() {
    je_crt_006b4762(1);
}

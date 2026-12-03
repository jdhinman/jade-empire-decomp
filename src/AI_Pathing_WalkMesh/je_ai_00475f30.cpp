// Function: je_ai_00475f30
// Address:  0x00475f30 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:07:54.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475f30
/*
 * Notes:
 * Purpose: dual-buffer release method in the AI TU (00475f30, 26 bytes) — unconditionally hands the two heap pointers stored at +0x14 and +0x18 of the owning object to the CRT deallocator je_crt_006b2306 (the __cdecl free/operator delete thunk shared across dozens of matched destructors), then returns. Pointers are NOT zeroed afterwards, so the object must be destroyed or its slots reinitialized by the caller; calling twice double-frees. ABI: __thiscall, this in ECX, 0 stack args, plain ret. Because the two deallocator calls clobber caller-saved registers, MSVC 2003 spills this into ESI (push esi / mov esi,ecx ... pop esi) and re-reads each field from [esi+off] before each push; the arguments are cleaned in one add esp,0x8 after the second call — the classic two-call __cdecl pair layout. Invariants: both slots must be 0 or valid malloc-block pointers; je_free accepts NULL (checked inside the callee), which is why no inline null-guard appears here. Codegen notes (MSVC .NET 2003 /O2 /Oy): source order bufA-then-bufB maps 1:1 to call order; gold-repo idiom extern void __cdecl je_free(void*) keeps the call target named and avoids new[] cookie noise that plain delete emits.
 */

#include "je_common.h"
extern void __cdecl je_free(void* ptr);
struct TwoBufs {
    uint8_t pad00[0x14];
    void* bufA;   // +0x14
    void* bufB;   // +0x18
    void releaseBufs();
};
void TwoBufs::releaseBufs() {
    je_free(bufA);
    je_free(bufB);
}

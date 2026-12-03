// Function: je_ai_00401110
// Address:  0x00401110 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:14:35.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401110
/*
 * Notes:
 * Purpose: MSVC scalar deleting destructor for the class whose body destructor is je_crt_00505340 (VA 00401110, 30 bytes) — runs the body destructor via thiscall, then consults the 1-byte scalar-delete flag passed by the compiler-generated delete glue: when bit 0 is set the object's raw allocation is released through the CRT deallocator je_crt_006b2306; finally the original this pointer is returned in EAX, per the deleting-destructor ABI used by every delete expression site. ABI: __thiscall (this in ECX) plus one 4-byte flag pushed by the caller (ret 0x4). Inside, this is pinned in ESI; because push esi shifts the frame by 4, the flag is read as test BYTE PTR [esp+0x8],0x1 (entry [esp+4] + 4). The deallocator call passes this via push esi / add esp,0x4 (__cdecl). EAX=this on return lets delete chains reuse the pointer. Invariants: flag bit 0 must reflect whether the delete expression owns the allocation; delete with flag 0 still runs the body dtor without freeing. Codegen notes (MSVC .NET 2003 /O2): spelled as a declared member call for the body destructor (pseudo-destructor syntax raises C2300 with an implicit dtor); the declared-undefined member gives an opaque thiscall without inlining, and 'if (flags and 1) je_free(this); return this;' reproduces the exact je-skip layout.
 */

#include "je_common.h"
extern void __cdecl je_free(void* ptr);
struct Body { void destruct(); };
struct Cls : Body {
    void* deletingDtor(int flags);
};
void* Cls::deletingDtor(int flags) {
    this->destruct();
    if (flags & 1) {
        je_free(this);
    }
    return this;
}

// Function: je_ai_00567f50
// Address:  0x00567f50 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:16:59.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00567f50
/*
 * Notes:
 * Purpose: MSVC scalar deleting destructor for the class whose body destructor is je_ai_00567f70 (VA 00567f50, 30 bytes) — byte-identical to the landed je_ai_00401110 deleting destructor: run the body destructor via thiscall, test the compiler-supplied scalar-delete flag, free the raw allocation through CRT deallocator je_crt_006b2306 when bit 0 is set, and return the original this in EAX. ABI: __thiscall (this in ECX) plus one 4-byte flag pushed by the delete glue (ret 0x4). this pinned in ESI; flag read at test BYTE PTR [esp+0x8],0x1 because push esi shifts the entry frame ([esp+4] -> [esp+8]); deallocator invoked __cdecl with push esi / add esp,0x4. Invariants: flag 0 means run-dtor-without-free (placement-style delete); non-null this assumed; deleting dtor is virtual-dispatch target so every delete of this class funnels here — double delete with flag 1 double-frees. Codegen notes (MSVC .NET 2003 /O2): mined from the landed 00401110 template verbatim — declared member call for the body dtor (pseudo-destructor syntax is C2300-rejected), if (flags & 1) je_free(this), return this; the cold-edge je placement comes out of the if-shape automatically.
 */

#include "je_common.h"
extern void __cdecl je_free(void* ptr);
struct Body2 { void destruct(); };
struct Cls2 : Body2 {
    void* deletingDtor(int flags);
};
void* Cls2::deletingDtor(int flags) {
    this->destruct();
    if (flags & 1) {
        je_free(this);
    }
    return this;
}

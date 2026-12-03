// Function: je_ai_004010b0
// Address:  0x004010b0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:18:08.367Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004010b0
/*
 * Notes:
 * Purpose: MSVC scalar deleting destructor (je_ai_004010b0, 31 bytes) for a class whose virtual destructor body is EMPTY: instead of calling the destructor, cl.exe emits the dtor effect inline — a single vtable-pointer restore mov [esi], OFFSET vtable — then tests the 1-byte scalar-delete flag, frees the raw allocation via CRT deallocator je_crt_006b2306 when bit 0 is set, and returns this in EAX. ABI: __thiscall (this in ECX) plus one 4-byte delete flag (ret 0x4). Note the test BYTE PTR [esp+0x4],0x1 is scheduled BEFORE push esi so the flag is read at its entry-frame slot; after the push this is pinned in esi and the free path passes it as push esi / add esp,0x4 (__cdecl je_free). Invariants: flag 0 = destroy-in-place without freeing; the vptr is restored before any user code can run so a half-destroyed object still dispatches safely until free; delete of this class always funnels through this thunk via the vtable deleting-dtor slot. Codegen notes (MSVC .NET 2003 /O2): the empty-inline-virtual-dtor inlining is only reproducible with the QUALIFIED call form this->Base::~Base() (non-virtual dispatch); an unqualified this->~Cls() on the same class emits the vtable call with push 0 and loses 30%. Structuring as Base{virtual ~Base(){}} + derived holder reproduces the exact deleting-dtor emission.
 */

#include "je_common.h"
extern void __cdecl je_free(void* ptr);
struct Base { virtual ~Base() {} };
struct Cls3 : Base {
    void* deletingDtor(int flags);
};
void* Cls3::deletingDtor(int flags) {
    this->Base::~Base();
    if (flags & 1) {
        je_free(this);
    }
    return this;
}

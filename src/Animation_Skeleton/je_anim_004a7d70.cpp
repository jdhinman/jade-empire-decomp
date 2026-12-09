// Function: je_anim_004a7d70
// Address:  0x004a7d70 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:53:29.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a7d70
/*
 * Notes:
 * Purpose: scalar deleting destructor in the Animation_Skeleton TU — runs the non-virtual destruct() member, frees the object via operator delete (je_crt_006b2306, cdecl) when bit0 of the flags byte is set, returns the object pointer in EAX. Codegen (MSVC .NET 2003 /O2), the verified deleting-dtor doctrine: this pinned in ESI (push esi / mov esi,ecx); destruct() called first with ECX=this, no stack args; flag test `test BYTE PTR [esp+0x8],1` (flags shifted by the saved-esi slot); taken path pushes ESI, calls delete, caller cleanup add esp,4; return-this tail = mov eax,esi after pops. Spelling: destruct() a member of the same class as del; delete extern "C" cdecl. thiscall member, 1 stack arg, ret 0x4. Family: this source is byte-identical across every scalar-deleting-dtor variant in the TU (je_anim_004a68b0/004a6f60/004a7980/004a7d70/004aba30/004fecb0/00537f50/0056d680 ...); callee symbol names are not part of the match, so one source lands the whole family.
 */

#include "je_common.h"
extern "C" {
void __cdecl je_crt_006b2306(void *p);
}
struct T30 {
    void destruct();
    void *del(uint8_t flags);
};
void *T30::del(uint8_t flags) {
    destruct();
    if (flags & 1) je_crt_006b2306(this);
    return this;
}

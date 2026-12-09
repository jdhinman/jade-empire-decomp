// Function: je_anim_004a6f60
// Address:  0x004a6f60 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:49.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a6f60
/*
 * Notes:
 * Purpose: scalar deleting destructor in the Animation_Skeleton TU — runs the non-virtual destruct() member, then frees the object through operator delete (je_crt_006b2306, cdecl) when bit0 of the flags byte is set, and returns the object pointer in EAX. Codegen (MSVC .NET 2003 /O2), the verified deleting-dtor doctrine: this is pinned in ESI (push esi / mov esi,ecx); the destruct call goes FIRST with ECX=this and no stack args; the flag test is `test BYTE PTR [esp+0x8],1` (the flags param shifted by the saved esi slot); the taken path pushes ESI and calls delete with caller cleanup (add esp,4); the return-this tail is `mov eax,esi` after the pops. Spelling: destruct() must be a member of the SAME class as del (unqualified this->destruct), delete declared extern "C" cdecl. thiscall member, 1 stack arg, ret 0x4. Family: je_anim_004a68b0/004a6f60/004a7980 are byte-identical triplets differing only in which destruct symbol they call — one source lands all three (callee names are not part of the match). Landed 100% on attempt 3.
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

// Function: je_anim_00404dd0
// Address:  0x00404dd0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:47:29.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404dd0
/*
 * Notes:
 * Purpose: delete-old-then-store setter in the Animation_Skeleton TU — frees the current pointer member at +0 via operator delete (je_crt_006b2306, cdecl) and stores the new pointer into the same slot. Codegen (MSVC .NET 2003 /O2): this is pinned in ESI (push esi / mov esi,ecx) across the delete call; the argument is read AFTER the call from [esp+0xc] (saved-esislot + deleted-arg cleanup shift it by 8) into ECX, then stored — the reload-after-call is why the pin exists. thiscall member, 1 stack arg, ret 0x4. Edge invariants: self-assign (p == m0) frees the old and stores the same pointer (use-after-free by design, caller's hazard); null m0 is safe (delete of null is a no-op). Landed 100% first attempt.
 */

#include "je_common.h"
extern "C" {
void __cdecl je_crt_006b2306(void *p);
}
struct H24 {
    void *m0;
    void set(void *p);
};
void H24::set(void *p) {
    je_crt_006b2306(m0);
    m0 = p;
}

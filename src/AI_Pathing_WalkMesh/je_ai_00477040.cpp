// Function: je_ai_00477040
// Address:  0x00477040 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-06T13:39:52.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00477040
/*
 * Notes:
 * Purpose: triple-resource release in the AI/WalkMesh TU — a thiscall member (this pinned in ESI via push esi / mov esi,ecx) that null-guards and frees three consecutive pointer members at +0x0, +0x4, +0x8 through the CRT scalar operator delete je_crt_006b2306. Calling convention: member is __thiscall with 0 stack args and plain ret; the delete is __cdecl (push ptr / call / add esp,0x4 per block). Codegen (MSVC .NET 2003 /O2): each guard is test eax,eax + je over the push-call-add-esp trio; the first two frees stage the member in EAX while the ESI this-pin stays live, but the THIRD block reuses ESI itself (mov esi,[esi+8]) because it is this's last use — the epilogue pop esi then restores the saved original, so the clobber is invisible. Edge-case invariants: every pointer may be null independently (each block skips its free); no member is nulled after free (fire-and-forget release, caller owns re-init); free order is strictly +0 then +4 then +8. Spelling lesson: the plain `if (m != 0) je_crt_006b2306(m);` triple lands byte-exact on the first attempt — no guard inversion, no local staging needed; VC7's own register shuffle (eax staging for blocks 1-2, esi reuse for block 3) falls out of the straightforward source.
 */

#include "je_common.h"
extern "C" {
void __cdecl je_crt_006b2306(void *ptr);
}
struct Trip52 {
    void *a;
    void *b;
    void *c;
    void rel();
};
void Trip52::rel() {
    if (a != 0) je_crt_006b2306(a);
    if (b != 0) je_crt_006b2306(b);
    if (c != 0) je_crt_006b2306(c);
}

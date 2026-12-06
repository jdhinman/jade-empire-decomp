// Function: je_ai_004248e0
// Address:  0x004248e0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-06T13:39:07.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004248e0
/*
 * Notes:
 * Purpose: double-dispatch save-object lookup in the AI/WalkMesh TU — calls the thiscall GetSaveObject/FindTarget member (je_game_004601b0) with the constant tuple (0,5,0,1); when the first result is null the function short-circuits to xor eax,eax; otherwise it RE-INVOKES the same member (second call reloads this from the esi pin) and walks the returned object's +0x117c sub-pointer, returning the dword at +0x1c of that sub-object. Calling convention: __thiscall member, 0 stack args, plain ret; the four tuple values are pushed cdecl-style (push 1/0/5/0 right-to-left) with this left in ECX for both calls. Codegen (MSVC .NET 2003 /O2): VC7 keeps `this` in ESI across the gate (push esi / mov esi,ecx) and reloads ECX for the second call — the double-call shape survives because the gate test consumes the first result while the second call's result feeds the chain load. Edge-case invariants: the tuple is a compile-time constant (resource kind 5, flags 0/1); null from either call position yields 0 without touching +0x117c. Spelling lesson: the success-inline guard flip (`if (o != 0) { success; return x; } return 0;`) is REQUIRED — the inverse `if (o == 0) return 0;` inlines the null path with jne and caps at 81.82%, because the target's null edge is a taken jump to a cold xor/pop/ret tail placed after the success return.
 */

#include "je_common.h"
struct Sav48 {
    uint8_t pad00[0x117c];
    void *m_sub;
};
struct H48 {
    uint8_t raw[8];
    Sav48 *FindSave(int32_t a, int32_t b, int32_t c, int32_t d);
    uint32_t go();
};
uint32_t H48::go() {
    Sav48 *o = FindSave(0, 5, 0, 1);
    if (o != 0) {
        o = FindSave(0, 5, 0, 1);
        void *s = o->m_sub;
        return *(uint32_t *)((char *)s + 0x1c);
    }
    return 0;
}

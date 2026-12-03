// Function: je_game_00685d20
// Address:  0x00685d20 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:52.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685d20
/*
 * Notes:
 * BioWare_GameLogic.cpp __cdecl qsort comparator (VA 0x00685d20, 84 bytes, plain ret). Takes two const void* element pointers ([esp+0x4], [esp+0x8]), each pointing to an object pointer (GameNamedObj*). Dereferences both upfront and invokes virtual slot 1 (vtable offset +0x4, __thiscall returning const char*) on each object to retrieve s1 and s2. Computes len = strlen(s1) via the MSVC /Oi intrinsic loop, then parses the trailing two-character numeric suffix of both strings via CRT atoi (je_crt_006b2c72) using the shared offset (len - 2) and returns n1 - n2. Pre-loading o1 and o2 and splitting n1 and n2 into locals matches the original callee-saved register allocation (ebx, ebp, esi, edi), left-to-right atoi call order, and coalesced add esp, 0x8. Edge cases: assumes non-null object/string pointers, strlen(s1) >= 2 to avoid pointer underflow before s1, and s2 having at least strlen(s1) - 2 characters (e.g., fixed-length numbered identifiers).
 */

#include "je_common.h"
#include <string.h>
#include <stdlib.h>

struct GameNamedObj {
    virtual void vfn_00();
    virtual const char* GetName();
};

int __cdecl sub_00685d20(const void* a, const void* b) {
    GameNamedObj* o1 = *(GameNamedObj* const*)a;
    GameNamedObj* o2 = *(GameNamedObj* const*)b;
    const char* s1 = o1->GetName();
    const char* s2 = o2->GetName();
    size_t len = strlen(s1);
    int n1 = atoi(s1 + len - 2);
    int n2 = atoi(s2 + len - 2);
    return n1 - n2;
}

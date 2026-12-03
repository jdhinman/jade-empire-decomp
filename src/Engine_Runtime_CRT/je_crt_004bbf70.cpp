// Function: je_crt_004bbf70
// Address:  0x004bbf70 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:45.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbf70
/*
 * Notes:
 * Purpose: Conditionally dispatches an event/message via je_game_00504c20 for the object passed as the 3rd __cdecl argument ([esp+0xc] at entry). Struct offsets: obj+0x8 holds a 4-byte handle/ID struct (S4) passed by value; obj+0x678 holds a subobject queried via __thiscall je_crt_0058b910(0x59). ABI & codegen rationale: Despite the heuristic ABI hint, entry ECX is overwritten by lea ecx,[esi+0x678] and the function returns via plain ret, establishing a __cdecl function with two unused 4-byte stack arguments before Obj*. Initializing val=0xb6 before obj->check4b74b0() lets MSVC keep 0xb6 in callee-saved EDI across the call and overwrite EDI with 0xbf if non-zero. S4's copy constructor contains a self-check (this != &other), emitting push ecx; lea eax,[esi+0x8]; mov ecx,esp; cmp ecx,eax; je ... before pushing EDI and calling je_game_00504c20 with add esp,0x1c cleanup. Edge cases: No null check is performed on obj; if je_crt_0058b910(0x59) returns non-zero, both subsequent calls are skipped.
 */

#include "je_common.h"

struct S4 {
    uint32_t id;
    S4(const S4& other) {
        if (this != &other) {
            id = other.id;
        }
    }
};

struct Sub678 {
    int check(int a);
};

struct Obj {
    uint8_t pad0[0x8];
    S4 m_id;
    uint8_t padC[0x678 - 0xC];
    Sub678 m_sub;
    int check4b74b0();
};

extern "C" void __cdecl helper504c20(int, S4, int, int, int, int, int);

void __cdecl sub_004bbf70(int, int, Obj* obj) {
    if (obj->m_sub.check(0x59) != 0) {
        return;
    }
    int val = 0xb6;
    if (obj->check4b74b0() != 0) {
        val = 0xbf;
    }
    helper504c20(val, obj->m_id, 1, -2, 1, 0, 1);
}

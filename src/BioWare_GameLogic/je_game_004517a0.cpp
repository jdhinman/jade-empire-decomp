// Function: je_game_004517a0
// Address:  0x004517a0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:02.054Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004517a0
/*
 * Notes:
 * Purpose: sub_004517a0 (BioWare_GameLogic.cpp, 81 bytes) evaluates obj->mid->sub->check(obj) (je_crt_00439110). If non-zero, it sets obj->mid->flag_e8 = 1; otherwise it clears obj->flag_668 = 0 and calls obj->mid->onFail() (je_crt_00437d00). Regardless of branch, it finishes by calling obj->mid->sub->after() (je_crt_00439080). Struct offsets: ArgObj+0x620 is MidObj* mid; ArgObj+0x668 is 32-bit flag_668; MidObj+0x80 is SubObj* sub; MidObj+0xe8 is 32-bit flag_e8. ABI/codegen rationale: sub_004517a0 is a __thiscall method (ret 0x4) whose own this pointer in ECX is unused, taking ArgObj* obj on the stack ([esp+0x8] after push esi). check() is a 1-arg __thiscall returning int (triggering test eax, eax), while onFail() and after() are 0-arg __thiscall methods. Under /O2, MSVC hoists mov ecx, [esi+0x620] above the je so ECX serves both the flag_e8 = 1 store and the onFail() this pointer, then reloads obj->mid->sub into ECX after the branch due to call clobbering/aliasing. Edge cases: no null-pointer checks exist for obj, obj->mid, or obj->mid->sub, so all three must be valid before entry.
 */

#include "je_common.h"

struct ArgObj;

struct SubObj {
    int check(ArgObj* obj);
    void after();
};

struct MidObj {
    uint8_t pad0[0x80];
    SubObj* sub;
    uint8_t pad1[0xe8 - 0x84];
    int32_t flag_e8;
    void onFail();
};

struct ArgObj {
    uint8_t pad0[0x620];
    MidObj* mid;
    uint8_t pad1[0x668 - 0x624];
    int32_t flag_668;
};

struct HostObj {
    void sub_004517a0(ArgObj* obj);
};

void HostObj::sub_004517a0(ArgObj* obj) {
    if (obj->mid->sub->check(obj)) {
        obj->mid->flag_e8 = 1;
    } else {
        obj->flag_668 = 0;
        obj->mid->onFail();
    }
    obj->mid->sub->after();
}

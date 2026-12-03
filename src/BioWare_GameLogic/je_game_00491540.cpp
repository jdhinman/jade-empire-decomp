// Function: je_game_00491540
// Address:  0x00491540 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:22.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491540
/*
 * Notes:
 * Purpose: sub_00491540 (je_game_00491540 in BioWare_GameLogic.cpp, 82 bytes) reads a global manager pointer (g_pMgr), conditionally resolves an integer value from an optional sub-object chain, forwards that value to a target object at offset 0x9c, and returns 0 on nonzero result or -99 on zero.
 * Struct offsets: On the global manager struct Mgr, offset 0x9c holds Obj9C* p9c (with __thiscall method fn_694940(int)), and offset 0xa0 holds ObjA0* pa0 (with __thiscall method fn_4246d0() returning SubObj*, which provides __thiscall method fn_4b4c80()).
 * ABI & codegen rationale: Uses __stdcall with two unused 32-bit stack arguments (ret 0x8). Caching p9c in a local before the conditional and initializing val = 0 prompts MSVC .NET 2003 (/O2) to allocate p9c to edi and val to esi, load both [eax+0xa0] and [eax+0x9c] from a single global read before the branch, reload g_pMgr after fn_4246d0 clobbers volatile eax, and emit branchless (neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d) for res ? 0 : -99.
 * Edge cases: When g_pMgr->pa0 or pa0->fn_4246d0() is null, val defaults to 0 before calling p9c->fn_694940(0); fn_4246d0() is evaluated twice when non-null, and g_pMgr and p9c are assumed non-null.
 */

#include "je_common.h"

struct SubObj {
    int fn_4b4c80();
};

struct ObjA0 {
    SubObj* fn_4246d0();
};

struct Obj9C {
    int fn_694940(int val);
};

struct Mgr {
    uint8_t pad[0x9c];
    Obj9C* p9c;
    ObjA0* pa0;
};

extern Mgr* g_pMgr;

int __stdcall sub_00491540(int arg1, int arg2) {
    Obj9C* p9c = g_pMgr->p9c;
    int val = 0;
    if (g_pMgr->pa0 && g_pMgr->pa0->fn_4246d0()) {
        val = g_pMgr->pa0->fn_4246d0()->fn_4b4c80();
    }
    return p9c->fn_694940(val) ? 0 : -99;
}

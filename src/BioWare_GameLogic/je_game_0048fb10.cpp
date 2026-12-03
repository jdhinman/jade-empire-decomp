// Function: je_game_0048fb10
// Address:  0x0048fb10 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:12.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fb10
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall function sub_0048fb10 (VA 0x0048FB10, 90 bytes, ret 0x8 with two unused 32-bit stack arguments). It reads a manager pointer at offset +0x9C from a global system singleton and invokes __thiscall helper je_crt_006948f0 with the address of a 4-byte stack local (allocated via push ecx under /Oy). If that call returns 0, the function returns -100 (0xFFFFFF9C) immediately without calling the second helper. Otherwise it checks a second global object pointer; when non-null, it writes the retrieved 32-bit value to offset +0xED54 and passes 1 to __thiscall helper je_crt_00694940, or passes 0 when null. Using an explicit if/else for the flag and a ternary return (res ? 0 : -99) reproduces both the eax register allocation and the branchless neg/sbb/and 0x63/add -99 conversion yielding 0 on non-zero or -99 (0xFFFFFF9D) on zero.
 */

#include "je_common.h"

struct TransactionMgr {
    int32_t Begin(uint32_t* outVal);
    int32_t End(int32_t commit);
};

struct GlobalSys {
    uint8_t pad00[0x9c];
    TransactionMgr* m_pMgr;
};

struct TargetObj {
    uint8_t pad00[0xed54];
    uint32_t m_nValue;
};

extern GlobalSys* g_pGlobalSys;
extern TargetObj* g_pTargetObj;

int32_t __stdcall sub_0048fb10(int32_t arg1, int32_t arg2) {
    uint32_t val;
    TransactionMgr* mgr = g_pGlobalSys->m_pMgr;
    if (!mgr->Begin(&val)) {
        return -100;
    }
    int32_t ok;
    if (g_pTargetObj != 0) {
        g_pTargetObj->m_nValue = val;
        ok = 1;
    } else {
        ok = 0;
    }
    return mgr->End(ok) ? 0 : -99;
}

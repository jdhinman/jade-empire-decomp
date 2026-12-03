// Function: je_game_0048e550
// Address:  0x0048e550 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:30.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e550
/*
 * Notes:
 * Purpose: BioWare_GameLogic.cpp script command handler (sub_0048e550, 79 B) that pops an integer argument from the scripting VM stack and, if positive, forwards it with constant flag 0xe (14) to a retrieved subsystem target object. Struct offsets: global engine pointer g_pApp holds m_pVM at +0x9c (callee je_crt_006948f0, __thiscall taking int32_t&/int32_t*) and m_pMgr at +0xa0 (callee je_game_00424700, __thiscall returning CTarget* in eax, whose __thiscall method je_crt_004f0b80 takes (nVal, 0xe)). ABI & codegen rationale: __stdcall with two unused 4-byte stack arguments (ret 0x8). Binding g_pApp->m_pVM and g_pApp->m_pMgr into local pointer variables causes MSVC .NET 2003 (/O2 /Oy) to load g_pApp into eax (mov eax, ds:<addr>) rather than ecx/edx, matching register allocation for lea edx, [esp] and push ecx / pop ecx slot allocation. Edge cases: returns -100 (0xffffff9c) if popping fails; returns 0 without calling Method if nVal <= 0 (signed jle) or GetTarget() returns null.
 */

#include "je_common.h"

struct CVM {
    int32_t StackPopInteger(int32_t& nValue);
};

struct CTarget {
    void Method(int32_t nValue, int32_t nFlag);
};

struct CMgr {
    CTarget* GetTarget();
};

struct CApp {
    uint8_t pad_00[0x9c];
    CVM* m_pVM;
    CMgr* m_pMgr;
};

extern CApp* g_pApp;

int32_t __stdcall sub_0048e550(int32_t a1, int32_t a2) {
    int32_t nVal;
    CVM* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopInteger(nVal)) {
        return -100;
    }
    if (nVal > 0) {
        CMgr* pMgr = g_pApp->m_pMgr;
        CTarget* pTarget = pMgr->GetTarget();
        if (pTarget) {
            pTarget->Method(nVal, 14);
        }
    }
    return 0;
}

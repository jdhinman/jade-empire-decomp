// Function: je_game_004823c0
// Address:  0x004823c0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:18.581Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004823c0
/*
 * Notes:
 * BioWare_GameLogic.cpp __stdcall helper/callback (VA 0x004823C0, 82 bytes, ret 0x8 with two unused 32-bit stack arguments). Purpose: reads two subsystem pointers from the global application root singleton g_pApp at +0x9C (Mgr9C*) and +0xB4 (MgrB4*), queries MgrB4::GetSub(0x27) (je_crt_0055d9f0), extracts int32_t at +0x193C if non-null or falls back to -1, passes that value to Mgr9C::Check(val) (je_crt_00694940), and maps nonzero results to 0 and zero results to -99 (0xFFFFFF9D). ABI & codegen rationale: caching g_pApp->GetMgr9C() in esi before calling GetMgrB4()->GetSub(0x27) reproduces the exact prologue (mov eax, ds:<addr>; push esi; mov esi, [eax+0x9c]) and inline getter GetMgrB4() yields mov eax, [eax+0xb4]; push 0x27; mov ecx, eax, while the ternary ? 0 : -99 compiles to the branchless neg/sbb/and 0x63/add -99 sequence. Edge cases: GetSub(0x27) is invoked twice when non-null (once for the null test and once after reloading g_pApp to read +0x193C), and passes -1 to Check when GetSub(0x27) returns null.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad[0x193c];
    int32_t m_nVal;
};

struct MgrB4 {
    SubObj *GetSub(int32_t idx);
};

struct Mgr9C {
    int32_t Check(int32_t val);
};

struct AppRoot {
    uint8_t pad00[0x9c];
    Mgr9C *m_pMgr9C;
    uint8_t padA0[0x14];
    MgrB4 *m_pMgrB4;
    Mgr9C *GetMgr9C() { return m_pMgr9C; }
    MgrB4 *GetMgrB4() { return m_pMgrB4; }
};

extern AppRoot *g_pApp;

int32_t __stdcall sub_004823c0(int32_t arg0, int32_t arg1) {
    Mgr9C *mgr = g_pApp->GetMgr9C();
    int32_t val = g_pApp->GetMgrB4()->GetSub(0x27) ? g_pApp->GetMgrB4()->GetSub(0x27)->m_nVal : -1;
    return mgr->Check(val) ? 0 : -99;
}

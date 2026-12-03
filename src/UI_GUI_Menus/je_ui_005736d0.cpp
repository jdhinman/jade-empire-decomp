// Function: je_ui_005736d0
// Address:  0x005736d0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:55.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005736d0
/*
 * Notes:
 * UI_GUI_Menus.cpp __thiscall method (VA 0x005736D0, 87 bytes, ret 0x8) on a UIMenu object taking two unused 32-bit stack arguments. It first calls Helper0() (je_ui_00571210) on this (ECX preserved), then dereferences a global manager pointer at +0xb4 to obtain a sub-object pointer (SubObj*) and invokes a single-argument __thiscall method (je_crt_005613a0) twice with arguments 9 and 7. Struct offsets: GlobalMgr +0xb4 holds SubObj* m_pSubObj; SubObj +0x88 holds an int32_t status/flag field m_nField88. ABI and codegen rationale: defined as a C++ non-static member function without explicit __thiscall so MSVC .NET 2003 emits callee-cleanup ret 0x8; across calls the global pointer is reloaded into EAX, ECX, and EDX, and under /O2 /Ob2 /Oy the conditional final call Method2(8, 0) compiles as a sibling tail-call overwriting [esp+0x4] and [esp+0x8] before jmp. Edge cases: g_pGlobalMgr and m_pSubObj are assumed non-null on entry, and when m_nField88 != 0 the tail call is skipped via jne to ret 0x8.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad00[0x88];
    int32_t m_nField88;
    void Method1(int32_t a);
    void Method2(int32_t a, int32_t b);
};

struct GlobalMgr {
    uint8_t pad00[0xb4];
    SubObj *m_pSubObj;
};

extern GlobalMgr *g_pGlobalMgr;

struct UIMenu {
    void Helper0();
    void sub_005736d0(int32_t arg1, int32_t arg2);
};

void UIMenu::sub_005736d0(int32_t arg1, int32_t arg2) {
    Helper0();
    g_pGlobalMgr->m_pSubObj->Method1(9);
    g_pGlobalMgr->m_pSubObj->Method1(7);
    if (g_pGlobalMgr->m_pSubObj->m_nField88 == 0) {
        g_pGlobalMgr->m_pSubObj->Method2(8, 0);
    }
}

// Function: je_crt_0054d510
// Address:  0x0054d510 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:59.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d510
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall helper (VA 0x0054D510, 82 bytes, ret 0x8, called by je_ui_0054e710). The two stack parameters and incoming `this` pointer in ECX are unused directly by this function. It dereferences a global manager pointer `g_pManager` at offset +0xB4 to retrieve a subsystem object pointer (`SubObj*`), and calls `je_crt_005613a0` (`__thiscall`, 1 stack arg) twice with constants `0x69` (105) and `0x7` (7). Because each call may mutate global state, MSVC reloads `g_pManager` after each call using `eax`, `ecx`, and `edx` respectively. It then tests the 32-bit field at `SubObj + 0x88`: if non-zero, it returns cleanly via `ret 0x8`; if zero, MSVC applies tail-call optimization by overwriting `[esp+0x4]` with `0x8` and `[esp+0x8]` with `0x0` in place and jumping directly to the 2-argument `__thiscall` target method on `SubObj`.
 */

#include "je_common.h"

struct SubObj {
    uint8_t pad00[0x88];
    uint32_t m_nField88;
    void Call1(int32_t a);
    void Call2(int32_t a, int32_t b);
};

struct Manager {
    uint8_t pad00[0xb4];
    SubObj *m_pSubObj;
};

extern Manager *g_pManager;

struct TargetClass {
    void sub_0054d510(int32_t a, int32_t b);
};

void TargetClass::sub_0054d510(int32_t a, int32_t b) {
    g_pManager->m_pSubObj->Call1(0x69);
    g_pManager->m_pSubObj->Call1(0x7);
    if (g_pManager->m_pSubObj->m_nField88 == 0) {
        g_pManager->m_pSubObj->Call2(8, 0);
    }
}

// Function: je_crt_00429630
// Address:  0x00429630 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:13.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429630
/*
 * Notes:
 * Purpose: je_crt_00429630 (sub_00429630) validates a packed 32-bit state/handle word on the target object and forwards an extracted unsigned bitfield to je_game_004601b0(val, 7, arg1, 1). Struct offsets: this+0x11c holds uint32_t m_flags (4 bytes). ABI & codegen rationale: __thiscall member function taking one 32-bit stack parameter (arg1 at [esp+0x4], ret 0x4) and saving this in edx before forwarding ecx=edx to je_game_004601b0. Performing the initial sentinel comparison via *(volatile uint32_t*)&m_flags prevents MSVC 2003 (/O2 /Ob2) from CSE-eliminating the second [edx+0x11c] load after jne while preserving eax register allocation across test [g_test], eax, and eax, [g_mask], and shr eax, cl. Edge cases: when m_flags equals the sentinel global g_cmp, the function short-circuits and returns 0 without calling je_game_004601b0; unsigned types ensure logical shr instead of signed sar.
 */

#include "je_common.h"

extern uint32_t g_cmp;
extern uint32_t g_test;
extern uint32_t g_mask1;
extern uint32_t g_shift1;
extern uint32_t g_mask2;
extern uint32_t g_shift2;

class TargetClass {
public:
    uint8_t pad[0x11c];
    uint32_t m_flags;

    int je_game_004601b0(uint32_t a1, int a2, uint32_t a3, int a4);
    int sub_00429630(uint32_t arg1);
};

int TargetClass::sub_00429630(uint32_t arg1) {
    if (*(volatile uint32_t*)&m_flags == g_cmp) {
        return 0;
    }
    uint32_t val;
    if (g_test & m_flags) {
        val = (m_flags & g_mask1) >> g_shift1;
    } else {
        val = (m_flags & g_mask2) >> g_shift2;
    }
    return je_game_004601b0(val, 7, arg1, 1);
}

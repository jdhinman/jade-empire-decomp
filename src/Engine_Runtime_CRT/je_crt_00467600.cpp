// Function: je_crt_00467600
// Address:  0x00467600 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:24.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467600
/*
 * Notes:
 * Purpose: CTarget::sub_00467600 performs a guarded four-step __thiscall update sequence (calling je_crt_00466ae0(a2), je_crt_00466b40(a2), je_crt_00466c40(a2, a1), and je_crt_00466ec0(a1)) and subtracts a2 from CTarget::m_2c. Struct offsets: CTarget has uint32_t m_2c at +0x2c and uint32_t m_40 at +0x40; global pointer g_pState (GlobalState*) holds SubState* m_a0 at +0xa0, and SubState holds uint32_t m_1ec at +0x1ec. ABI and codegen rationale: Defining sub_00467600 as a non-static CTarget member with three uint32_t parameters generates __thiscall (ECX=this, callee stack cleanup ret 0xc). Checking uint32_t m_1ec > 0 emits the unsigned cmp [ecx+0x1ec], 0 followed by ja to the epilogue, while preserving a2 in EDI and a1 in EBX across calls. Edge cases: Returns immediately without side effects when m_40 == 0 or m_1ec > 0; assumes g_pState and m_a0 are valid whenever m_40 is non-zero; third argument a3 is unused; m_2c -= a2 wraps unsigned 32-bit on underflow.
 */

#include "je_common.h"

struct SubState {
    uint8_t pad0[0x1ec];
    uint32_t m_1ec;
};

struct GlobalState {
    uint8_t pad0[0xa0];
    SubState* m_a0;
};

extern GlobalState* g_pState;

class CTarget {
public:
    uint8_t pad0[0x2c];
    uint32_t m_2c;
    uint8_t pad30[0x10];
    uint32_t m_40;

    void fn1(uint32_t a);
    void fn2(uint32_t a);
    void fn3(uint32_t a, uint32_t b);
    void fn4(uint32_t b);
    void sub_00467600(uint32_t a1, uint32_t a2, uint32_t a3);
};

void CTarget::sub_00467600(uint32_t a1, uint32_t a2, uint32_t a3) {
    if (m_40 == 0) {
        return;
    }
    if (g_pState->m_a0->m_1ec > 0) {
        return;
    }
    fn1(a2);
    fn2(a2);
    fn3(a2, a1);
    fn4(a1);
    m_2c -= a2;
}

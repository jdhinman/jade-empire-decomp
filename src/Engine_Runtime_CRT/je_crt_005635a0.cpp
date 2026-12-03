// Function: je_crt_005635a0
// Address:  0x005635a0 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:40:01.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005635a0
/*
 * Notes:
 * Purpose: Member method sub_005635a0 orchestrates a four-step sequence across this instance and a global subsystem singleton: (1) invokes je_crt_005613a0(7) on g_pGlobalSys->m_pB4 (offset +0xb4), (2) calls je_crt_0055d3d0() on this, (3) forwards its two 32-bit arguments to je_crt_00563410(a, b) on this, and (4) reloads g_pGlobalSys->m_pB4->m_p8c (+0x8c)->m_p110 (+0x110) and calls je_crt_0057fb00(6) when non-null. ABI & Codegen: Implemented as a non-static C++ class method for implicit __thiscall (ECX=this, callee cleans 8 bytes via ret 0x8). MSVC 2003 /O2 saves this in ESI across the calls, reloads g_pGlobalSys after the calls since they may alias global state, pops ESI before the null-check branch, and skips a tail-call jmp because je_crt_0057fb00 has 1 stack arg versus 2 in the caller. Edge cases: Only m_p110 (+0x110) is null-checked; g_pGlobalSys, m_pB4, and m_p8c are assumed valid non-null pointers.
 */

#include "je_common.h"

struct Target110 {
    void Method4(int v);
};

struct Sub8C {
    uint8_t pad_00[0x110];
    Target110* m_p110;
};

struct SubB4 {
    uint8_t pad_00[0x8c];
    Sub8C* m_p8c;
    void Method1(int v);
};

struct GlobalSys {
    uint8_t pad_00[0xb4];
    SubB4* m_pB4;
};

extern GlobalSys* g_pGlobalSys;

class MyClass {
public:
    void Method2();
    void Method3(uint32_t a, uint32_t b);
    void sub_005635a0(uint32_t a, uint32_t b);
};

void MyClass::sub_005635a0(uint32_t a, uint32_t b) {
    g_pGlobalSys->m_pB4->Method1(7);
    Method2();
    Method3(a, b);
    Target110* t = g_pGlobalSys->m_pB4->m_p8c->m_p110;
    if (t) {
        t->Method4(6);
    }
}

// Function: je_crt_0043b130
// Address:  0x0043b130 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:59.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b130
/*
 * Notes:
 * Purpose: OuterObj::sub_0043b130 is a __thiscall forwarding wrapper (4 stack arguments, ret 0x10) that packs a 24-byte (0x18) stack-allocated Sub43B130Arg structure and passes its address to the inner subsystem method je_crt_00438490 on the member pointer at OuterObj+0x80. Struct layout: OuterObj+0x80 holds InnerObj* m_pInner. Sub43B130Arg (0x18 bytes) has int32_t f0 at +0x00 (sentinel -1 when a4 == -1, otherwise a4), float f4=0.0f at +0x04, float f8=0.0f at +0x08, float fC=a1 at +0x0C, float f10=a2 at +0x10, and float f14=a3 at +0x14 (representing a 3-float vector or scalar triple). Codegen rationale: Using float 0.0f for f4/f8 inside both branches of if(a4 == -1) prevents MSVC /O2 from emitting an integer xor-zeroing sequence after the branch; instead, MSVC tail-merges the call and fC/f14 stores, hoists m_pInner, f10=a2, push &s, and the immediate 0x0 stores for f8 and f4 into the entry block while eax holds a4, matching all 20 instructions and 85 bytes identically. Edge cases: Sentinel a4 == -1 (0xFFFFFFFF) skips the conditional overwrite at +0x00 and forwards -1 cleanly.
 */

#include "je_common.h"

struct Sub43B130Arg {
    int32_t f0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
};

struct InnerObj {
    void sub_00438490(const Sub43B130Arg* arg);
};

struct OuterObj {
    uint8_t pad[0x80];
    InnerObj* m_pInner;
    void sub_0043b130(float a1, float a2, float a3, int32_t a4);
};

void OuterObj::sub_0043b130(float a1, float a2, float a3, int32_t a4) {
    Sub43B130Arg s;
    if (a4 == -1) {
        s.f0 = -1;
        s.f4 = 0.0f;
        s.f8 = 0.0f;
        s.fC = a1;
        s.f10 = a2;
        s.f14 = a3;
        m_pInner->sub_00438490(&s);
    } else {
        s.f0 = a4;
        s.f4 = 0.0f;
        s.f8 = 0.0f;
        s.fC = a1;
        s.f10 = a2;
        s.f14 = a3;
        m_pInner->sub_00438490(&s);
    }
}

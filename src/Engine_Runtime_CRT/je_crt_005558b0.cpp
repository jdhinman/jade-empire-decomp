// Function: je_crt_005558b0
// Address:  0x005558b0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:26:33.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005558b0
/*
 * Notes:
 * Position/orient setter with partial overrides: negative z/w args mean keep current values (classic -1 sentinel). The gathered vector reaches two consumers: this class virtual apply and the +0xd8 embedded object. Hooking the virtual intercepts all applies; the embedded object receives only the zero-x/y tail form. Documents +0xd8 member for mod-side subclassing.
 */

#include "je_common.h"

struct V4_5558b0 { int32_t x; int32_t y; int32_t z; int32_t w; };

struct Emb_5558b0 {
    virtual void m0();
    virtual void m1(V4_5558b0 *v);
};

struct C_5558b0 {
    virtual void skip0();
    virtual void apply(V4_5558b0 *v);
    V4_5558b0 v;
    uint8_t pad0c[0xc4];
    Emb_5558b0 emb;

    void sub_005558b0(int32_t a1, int32_t a2, int32_t a3, int32_t a4);
};

void C_5558b0::sub_005558b0(int32_t a1, int32_t a2, int32_t a3, int32_t a4)
{
    V4_5558b0 l = v;
    l.x = a1;
    l.y = a2;
    if (a3 >= 0)
        l.z = a3;
    if (a4 >= 0)
        l.w = a4;
    apply(&l);
    l.x = 0;
    l.y = 0;
    emb.m1(&l);
}

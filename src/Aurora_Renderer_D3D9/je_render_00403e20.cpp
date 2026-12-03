// Function: je_render_00403e20
// Address:  0x00403e20 (85 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:29:41.951Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403e20
/*
 * Notes:
 * Looks up a float per-slot value (e.g. opacity/scale/weight) from a per-object array at +0xB8. Returns -1.0f for invalid states: negative index, index >= live slot count (virtual query at vtable slot 0x1C), or when the owner chain object->+0x4C (A) -> +0x48 (B) -> +0x04 (X) resolves to null or X.m_count(+0x140) <= 0. Note the null-chain dereferences X at address 0x140 when any link is null (reads low binary memory, practically <= 0, so falls to the sentinel). The -1.0f constant is pre-stored to a stack slot at function entry and returned via fld on all failure paths. Modders extending the owner chain must keep the +0x140 count gate consistent with the array at +0xB8 or out-of-range reads occur.
 */

#include "je_common.h"

struct X {
    uint8_t raw[0x140];
    int32_t n140;
};

struct B {
    uint8_t raw[4];
    X* f4;
};

struct A {
    uint8_t raw[0x48];
    B* f48;
};

struct R {
    uint8_t raw[0x48];
    A* f4c;
    uint8_t raw2[0xb8 - 0x50];
    float* fB8;

    virtual int d0(); virtual int d1(); virtual int d2(); virtual int d3();
    virtual int d4(); virtual int d5(); virtual int d6();
    virtual int v7();

    float sub_00403e20(int idx);
};

float R::sub_00403e20(int idx)
{
    float r = -1.0f;
    if (idx >= 0)
    {
        if (idx < v7())
        {
            A* a = f4c;
            X* x = (a != 0 && a->f48 != 0) ? a->f48->f4 : 0;
            if (x->n140 > 0)
                r = fB8[idx];
        }
    }
    return r;
}

// Function: je_crt_00440b10
// Address:  0x00440b10 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:25:07.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440b10
/*
 * Notes:
 * Boot path for a gameplay subsystem: creates the contained object with flags (6, 0, -1, 0x40000000), zeroes bookkeeping fields, and if the probe virtual succeeds forces a global config cap to 200 through singleton chain g+0xac -> +0xc -> +8 — a juicy lever for mod tuning. 0x2dc=-1 marks an unset handle; teardown registration runs via tail-call final_ after state is posted.
 */

#include "je_common.h"

struct O_440b10 {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();
    virtual int32_t probe();
    void init(int32_t a, int32_t b, int32_t c, int32_t d);
    void set_zero(int32_t z);
    void final_();
};

struct CfgB { uint32_t p0; uint32_t p4; uint32_t cap; };
struct CfgA { uint32_t p0; uint32_t p4; uint32_t p8; CfgB *b; };
struct Gg { uint8_t pad00[0xac]; CfgA *a; };
extern Gg *g_gg_440b10;

struct C_440b10 {
    O_440b10 *p;
    uint8_t raw[0x340];

    void sub_00440b10();
    void finish_440b10();
};

void C_440b10::sub_00440b10()
{
    *(int32_t *)(raw + 0xc) = 0;
    *(int32_t *)(raw + 0x8) = 0;
    *(int32_t *)(raw + 0x31c) = 0;
    *(int32_t *)(raw + 0x0) = 0;
    *(int32_t *)(raw + 0x4) = 0;
    *(int32_t *)(raw + 0x330) = 0;
    *(int32_t *)(raw + 0x338) = 0;
    p->init(6, 0, -1, 0x40000000);
    if (p->probe())
        g_gg_440b10->a->b->cap = 200;
    p->set_zero(0);
    *(int32_t *)(raw + 0x2d8) = -1;
    *(int32_t *)(raw + 0x2e0) = 0;
    *(int32_t *)(raw + 0x318) = 0;
    finish_440b10();
    p->final_();
}

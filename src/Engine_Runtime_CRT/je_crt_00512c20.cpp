// Function: je_crt_00512c20
// Address:  0x00512c20 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T05:23:29.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512c20
#include "je_common.h"

struct Name16_512c20 {
    uint32_t d0; uint32_t d4; uint32_t d8; uint32_t dc;
    Name16_512c20(const void *src);
    Name16_512c20(const Name16_512c20 &o);
};

struct O2_512c20;

struct O1_512c20 {
    virtual int32_t v0();
    virtual int32_t v1();
    virtual int32_t v2();
    virtual int32_t v3();
    virtual int32_t v4();
    virtual int32_t v5();
    virtual int32_t v6();
    virtual int32_t v7();
    virtual int32_t v8();
    virtual int32_t v9();
    virtual int32_t v10();
    virtual int32_t v11();
    virtual int32_t v12();
    virtual int32_t v13();
    virtual int32_t v14();
    virtual int32_t v15();
    virtual int32_t v16();
    virtual int32_t v17();
    virtual int32_t v18();
    virtual int32_t v19();
    virtual int32_t v20();
    virtual int32_t v21();
    virtual int32_t v22();
    virtual int32_t v23();
    virtual int32_t v24();
    virtual int32_t v25();
    virtual int32_t v26();
    virtual int32_t v27();
    virtual int32_t v28();
    virtual int32_t v29();
    virtual int32_t v30();
    virtual int32_t v31();
    virtual int32_t v32();
    virtual int32_t v33();
    virtual int32_t v34();
    virtual int32_t v35();
    virtual int32_t v36();
    virtual int32_t v37();
    virtual int32_t v38();
    virtual int32_t v39();
    virtual int32_t v40();
    virtual int32_t v41();
    virtual int32_t v42();
    virtual int32_t v43();
    virtual int32_t v44();
    virtual int32_t v45();
    virtual int32_t v46();
    virtual int32_t v47();
    virtual int32_t v48();
    virtual int32_t v49();
    virtual int32_t v50();
    virtual int32_t get_obj_512c20();
};

struct O2_512c20 {
    virtual int32_t v0();
    virtual int32_t v1();
    virtual int32_t v2();
    virtual int32_t v3();
    virtual int32_t v4();
    virtual int32_t v5();
    virtual int32_t v6();
    virtual int32_t act_1c_512c20(Name16_512c20 n1, Name16_512c20 n2, int32_t a, int32_t b);
    virtual int32_t w0();
    virtual int32_t w1();
    virtual int32_t w2();
    virtual int32_t w3();
    virtual int32_t w4();
    virtual int32_t w5();
    virtual int32_t w6();
    virtual int32_t w7();
    virtual int32_t w8();
    virtual int32_t w9();
    virtual int32_t w10();
    virtual int32_t w11();
    virtual int32_t w12();
    virtual int32_t w13();
    virtual int32_t w14();
    virtual int32_t w15();
    virtual int32_t w16();
    virtual int32_t act_64_512c20(int32_t a, int32_t b, Name16_512c20 n3, int32_t c);
};

struct Lk_512c20 { int32_t lookup_512c20(void *p); };
struct Sys_512c20 { uint8_t pad00[0xa0]; Lk_512c20 *lk; };
extern Sys_512c20 *g_sys_512c20;
extern const char g_lit_a_512c20[];
extern const char g_lit_b_512c20[];

struct C_512c20 {
    uint8_t pad00[0x24];
    uint8_t raw24[0x18];
    int32_t v3c;

    void sub_00512c20();
};

void C_512c20::sub_00512c20()
{
    int32_t key = v3c;
    Lk_512c20 *l = g_sys_512c20->lk;
    O1_512c20 *o1 = (O1_512c20 *)l->lookup_512c20(&key);
    if (o1 != 0)
    {
        O2_512c20 *o2 = (O2_512c20 *)o1->get_obj_512c20();
        if (o2 != 0)
        {
            o2->act_1c_512c20(Name16_512c20(g_lit_a_512c20), Name16_512c20(g_lit_b_512c20), 0, 0xff);
            o2->act_64_512c20(1, 0, Name16_512c20(raw24), 0xff);
        }
    }
}

// Function: je_crt_00694c40
// Address:  0x00694c40 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T16:23:00.150Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694c40
/*
 * Notes:
 * Engine handle-forward: looks up the manager at offset 0x3b8 (null = failure, return 0), invokes its vtable slot 8 with (a1, a2) to obtain an opaque value, advances the 0x190 tracker sub-object by a1+0x10 (a1 is a block pointer; 0x10 = header size), then records the value into the indirection table at 0x1a0 under index (count-1). Bumping the tracker count happens inside step(); corrupting it writes the table out of bounds.
 */

#include "je_common.h"

struct Mgr {
    void** vtbl;
    virtual void d0();  virtual void d1();  virtual void d2();  virtual void d3();
    virtual void d4();  virtual void d5();  virtual void d6();  virtual void d7();
    virtual void* slot8(void* a1, int a2);
};

struct Sub190 {
    int32_t count;
    void step(void* p);
};

struct This3b8 {
    uint8_t raw[0x190];
    Sub190 sub190;
    uint32_t pad194[3];
    uint32_t* f1a0;
    uint8_t raw2[0x3b8 - 0x1a4];
    Mgr* f3b8;

    int sub_00694c40(void* a1, int a2);
};

int This3b8::sub_00694c40(void* a1, int a2)
{
    if (f3b8 == 0)
        return 0;
    void* v = f3b8->slot8(a1, a2);
    sub190.step((char*)a1 + 0x10);
    f1a0[sub190.count - 1] = (uint32_t)v;
    return 1;
}

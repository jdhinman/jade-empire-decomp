// Function: je_crt_00435af0
// Address:  0x00435af0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T15:09:24.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435af0
/*
 * Notes:
 * Resets one 64-byte slot of an engine table to its default state: two -1 sentinels at +0x00/+0x04 (unassigned indices, e.g. object/area ids), zeroed pointers/ints, a single byte flag at +0x0c, a default float value of 1.0 at +0x10 (scale/probability), and 1 at +0x1c (enabled/count). The write of +0x3c (a further pointer/counter) is conditional on the sentinel read-back still being different from -1 - with the volatile-qualified element type this is an intentional ordering barrier, likely guarding a slot that a concurrent loader may republish. Modders: stride is fixed at 64 bytes; changing +0x00 sentinel semantics disables the +0x3c clear and leaves the field at its previous value across resets.
 */

#include "je_common.h"

struct Slot64 {
    int32_t f00; int32_t f04; int32_t f08;
    uint8_t f0c; uint8_t pad0d[3];
    uint32_t f10; int32_t f14; int32_t f18; int32_t f1c;
    int32_t f20; int32_t f24; int32_t f28; int32_t f2c; int32_t f30;
    int32_t f34; int32_t f38; int32_t f3c;
};

struct ArrayHolder {
    Slot64 elems[1];
    void sub_00435af0(uint32_t idx);
};

void ArrayHolder::sub_00435af0(uint32_t idx)
{
    volatile Slot64* p = &elems[idx];
    p->f00 = -1;
    p->f04 = -1;
    p->f08 = 0;
    p->f0c = 0;
    p->f10 = 0x3f800000u;
    p->f14 = 0;
    p->f18 = 0;
    p->f1c = 1;
    p->f20 = 0;
    p->f24 = 0;
    p->f28 = 0;
    p->f2c = 0;
    p->f30 = 0;
    p->f38 = 0;
    p->f34 = 0;
    if (p->f00 != -1)
        p->f3c = 0;
}

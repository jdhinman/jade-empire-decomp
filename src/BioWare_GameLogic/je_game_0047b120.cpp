// Function: je_game_0047b120
// Address:  0x0047b120 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:28:45.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b120
/*
 * Notes:
 * This is a __thiscall method of a game object (this in ECX, two unused stack args, ret 8) used as a guarded state/action routine. It first calls a helper referenced by global g1 at offset 0x9c, passing an out pointer; a zero return aborts early with sentinel -100 (0xffffff9c). Otherwise it requires this->field_4 == 1, copies this->field_8 (an id) into a local and resolves an object through global g2 at offset 0xa0, taking the address of that local. It then validates the returned object: non-null, virtual method at vtable slot 0x18 returns non-zero, and two non-virtual predicate methods return non-zero. Finally it invokes a 26-argument method on the object with (0xb, 0xffff, 3, &out, then 22 zero arguments) and returns 0. Naming the intermediate helper pointers in locals is the key idiom: it makes the 2003 compiler hoist the global load before the frame setup and choose EAX/EDX/ECX exactly as the target does.
 */

#include "je_common.h"

struct Obj;

struct HelperA {
    int Method(int* out);
};

struct Global1 {
    char pad[0x9c];
    HelperA* field_9c;
};

struct HelperB {
    Obj* Get(int* value);
};

struct Global2 {
    char pad[0xa0];
    HelperB* field_a0;
};

struct Obj {
    virtual int V0();
    virtual int V1();
    virtual int V2();
    virtual int V3();
    virtual int V4();
    virtual int V5();
    virtual int V6();
    int M1();
    int M2();
    int M3(int a, int b, int c, int* p,
           int z1, int z2, int z3, int z4, int z5, int z6, int z7, int z8,
           int z9, int z10, int z11, int z12, int z13, int z14, int z15, int z16,
           int z17, int z18, int z19, int z20, int z21, int z22);
};

struct This {
    int field_0;
    int field_4;
    int field_8;
    int Func(int a, int b);
};

extern Global1* g1;
extern Global2* g2;

int This::Func(int a, int b) {
    int out;
    int v;
    HelperA* h = g1->field_9c;
    if (h->Method(&out) == 0) {
        return -100;
    }
    if (this->field_4 != 1) {
        return 0;
    }
    v = this->field_8;
    HelperB* hb = g2->field_a0;
    Obj* obj = hb->Get(&v);
    if (obj == 0) {
        return 0;
    }
    if (obj->V6() == 0) {
        return 0;
    }
    if (obj->M1() == 0) {
        return 0;
    }
    if (obj->M2() == 0) {
        return 0;
    }
    obj->M3(0xb, 0xffff, 3, &out,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return 0;
}

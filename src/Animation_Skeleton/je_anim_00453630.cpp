// Function: je_anim_00453630
// Address:  0x00453630 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T01:18:23.959Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00453630
/*
 * Notes:
 * Animation skeleton helper. It first checks the animation subsystem: g_globalOuter->inner->field1EC must be greater than zero (unsigned), otherwise it returns 0 immediately without touching anything else. When enabled it creates a node through a non-virtual factory method on the same object (Make(a), argument a), then bails out with 0 if the node is null or if the node's interface pointer at offset +4 is null. With a valid interface it asks the interface for object 0xff via Get (vtable slot 3) and drives the returned object with M2(0, 0, 0, 3) (vtable slot 36, a four-int mode/config setter), then dispatches the sub-object at node+0x24 with Do(&g_addr), passing the address of a global, and finally reports success by returning 1. Invariants: no side effects when the subsystem flag is off or either null check fails; the return value is a boolean success flag held in a callee-saved register across the calls. Edge cases: null node, null interface, and a disabled subsystem. Compiler quirks: the thiscall factory keeps ECX live from the prologue to the first call, which is what fixes the EDX allocation of the inner pointer; the shared epilogue returns EDI.
 */

struct GlobalInner {
    unsigned char pad[0x1ec];
    unsigned field1EC;
};

struct GlobalOuter {
    unsigned char pad[0xa0];
    GlobalInner* inner;
};

GlobalOuter* g_globalOuter = 0;

struct I1 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* Get(int);
};

struct I2 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void M2(int, int, int, int);
};

struct Sub {
    void Do(void* p);
};

int g_addr = 0;

struct Node {
    int f0;
    I1* iface;
};

struct Host {
    void* Make(int a);
    int Run(int a);
};

int Host::Run(int a) {
    int result = 0;
    if (g_globalOuter->inner->field1EC <= 0)
        return 0;
    Node* n = (Node*)Make(a);
    if (n) {
        if (n->iface) {
            I2* r = (I2*)n->iface->Get(0xff);
            r->M2(0, 0, 0, 3);
            ((Sub*)((char*)n + 0x24))->Do(&g_addr);
            result = 1;
        }
    }
    return result;
}

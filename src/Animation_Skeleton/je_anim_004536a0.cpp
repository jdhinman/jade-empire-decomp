// Function: je_anim_004536a0
// Address:  0x004536a0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T17:59:01.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004536a0
/*
 * Notes:
 * Purpose: animation-skeleton dispatch wrapper. It resolves an animation object by integer id and forwards a 3-component vector (position/orientation payload) into engine code that writes a 12-byte result; the wrapper itself discards the result and only reports success. Inputs: id (int, first stack argument) and a Vector3 passed by value (three dwords, copied bit-exactly into the outgoing argument block). Output: int, 1 when the id resolved and the interface call was made, 0 when the global manager reports no live entries or the id does not resolve. The method does not touch its own this pointer. Invariants and edge cases: the count guard is unsigned (>0), so a negative or zero count takes the early out; a null lookup result merges into the same zero return; the callee cleans 0x10 bytes of arguments; the out buffer is exactly 12 bytes on the stack and is never read after the call. Engine role: the two vtable hops are interface slots of BioWare's Odyssey animation/skeleton system (0xC is an accessor taking a selector, 0xA4 receives the vector pair), which makes this a natural hook point for mods that want to observe or override animation-driven transforms without patching the call sites.
 */

struct Vector3 { float x, y, z; };

struct GlobalInner { unsigned char pad[0x1ec]; unsigned field1EC; };
struct GlobalOuter { unsigned char pad[0xa0]; GlobalInner* inner; };
GlobalOuter* g_globalOuter = 0;

struct I1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void* Get(int); };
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
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void M2(Vector3* out, Vector3 v);
};

struct Node { int f0; I1* iface; };

struct Host {
    Node* Find(int id);
    int Run(int a0, Vector3 v);
};

int Host::Run(int a0, Vector3 v) {
    int result = 0;
    if (g_globalOuter->inner->field1EC <= 0)
        return 0;
    Node* n = Find(a0);
    if (n) {
        I2* r = (I2*)n->iface->Get(0xff);
        Vector3 out;
        r->M2(&out, v);
        result = 1;
    }
    return result;
}

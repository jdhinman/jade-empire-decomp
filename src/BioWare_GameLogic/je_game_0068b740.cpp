// Function: je_game_0068b740
// Address:  0x0068b740 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T01:09:11.610Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068b740
/*
 * Notes:
 * This __thiscall constructor of a class derived from sub_68a1d0 calls the external base constructor with ECX=this, installs the derived vtable pointer (off_71384C), zero-initializes three consecutive 32-bit words at +0x150..+0x158 (a 12-byte inline member), zeroes two more 32-bit fields at +0x15c and +0x160, stores the float constant 1e9f at +0x164, and returns this in EAX. The store ordering reveals the original source shape: the triple at +0x150 is an inline member subobject zeroed by an inlined trivial constructor, then the remaining int fields are assigned in body order +0x160 before +0x15c, followed by the float constant. Modeling offsets 0x150-0x158 as a nested struct V with its own trivial constructor reproduces the exact codegen schedule: xor eax,eax; mov [esi],vftable; zero stores; mov [esi+0x164],0x4e6e6b28. Flattening all fields into plain assignments makes the scheduler sink the vftable store after the zero stores (92.86%), so the nested-member form is the key idiom. The 1e9f default is a typical sentinel/threshold value for this game logic object.
 */

struct B {
    virtual void vb();
    B();
};

struct V {
    int a, b, c;
    V() { a = 0; b = 0; c = 0; }
};

struct D : B {
    char pad[0x14c];
    V v;
    int f15c;
    int f160;
    float f164;
    D();
};

D::D() : B() {
    f160 = 0;
    f15c = 0;
    f164 = 1e9f;
}

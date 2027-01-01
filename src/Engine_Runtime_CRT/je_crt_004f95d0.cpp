// Function: je_crt_004f95d0
// Address:  0x004f95d0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:04.178Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f95d0
/*
 * Notes:
 * This constructor builds a polymorphic game object derived from the 0x40-byte base constructed at 0x004d8030. After the base constructor it writes the derived vtable and constructs four members in order: a 0x28-byte object at +0x40 whose destructor is trivial, a large audio member at +0x68, a 12-byte string at +0x1d0, and a Vorbis-style subobject at +0x1dc. Only the last three advance the EH state, which is why the listing writes state 0 after the base, then 1, 2 and 3 as those members complete. The constructor body then calls the base post-init helper and returns this in EAX. The function is thiscall with no stack arguments and a plain ret. Mods that insert members must preserve the +0x68, +0x1d0 and +0x1dc offsets, because both this constructor and the matching destructor encode them. If any member constructor throws, SEH destroys the already-built members and the base.
 */

struct Base4d8030 {
    virtual ~Base4d8030();
    char pad[0x3c];
    Base4d8030();
    void AfterInit();
};
struct Mem4e26c0 {
    char data[0x28];
    Mem4e26c0();
};
struct Mem4e3500 {
    char data[0x1d0 - 0x68];
    Mem4e3500();
    ~Mem4e3500();
};
struct BioString {
    char* a; unsigned b; unsigned c;
    BioString();
    ~BioString();
};
struct Mem6763c0 {
    char data[4];
    Mem6763c0();
    ~Mem6763c0();
};
struct Obj4f95d0 : Base4d8030 {
    Mem4e26c0 m_a;
    Mem4e3500 m_b;
    BioString m_s;
    Mem6763c0 m_c;
    Obj4f95d0();
};
Obj4f95d0::Obj4f95d0() {
    AfterInit();
}

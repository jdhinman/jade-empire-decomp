// Function: je_anim_004fe8d0
// Address:  0x004fe8d0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:59.510Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe8d0
/*
 * Notes:
 * Constructor of the animation skeleton object created by 0x0045ec30. The class derives from a 0x40-byte polymorphic base, then holds a 0x20-byte slot at +0x40 and a tail member at +0x60. After the base constructor and derived vtable store, the slot constructor is inlined: it constructs the 12-byte inner object, then writes 0xffffffff at slot+0x0c and 1 at slot+0x10. The tail member is constructed next, and the body finally calls Init on this. Only the base and the slot have destructors, so EH states are 0 during slot construction and 1 during tail construction and Init. The function is __thiscall, returns this, and uses a plain ret. Mods that change the slot sentinel values will affect later animation lookup code that treats -1 as empty. The 0x20-byte slot size is required so the tail lands at +0x60.
 */

class Base_004fe8d0 {
public:
    Base_004fe8d0();
    virtual ~Base_004fe8d0();
    unsigned char pad[0x40 - 4];
};
class Inner_004fe8d0 {
public:
    Inner_004fe8d0();
    ~Inner_004fe8d0();
    unsigned char pad[12];
};
class Slot_004fe8d0 {
public:
    Inner_004fe8d0 m_inner;
    unsigned int m_n0c;
    unsigned int m_n10;
    unsigned char pad14[0x20 - 0x14];
    Slot_004fe8d0();
    ~Slot_004fe8d0();
};
Slot_004fe8d0::Slot_004fe8d0() {
    m_n0c = 0xffffffff;
    m_n10 = 1;
}
class Tail_004fe8d0 {
public:
    Tail_004fe8d0();
};
class Cls_004fe8d0 : public Base_004fe8d0 {
public:
    Slot_004fe8d0 m_slot;
    Tail_004fe8d0 m_tail;
    Cls_004fe8d0();
    void Init();
};
Cls_004fe8d0::Cls_004fe8d0() {
    Init();
}

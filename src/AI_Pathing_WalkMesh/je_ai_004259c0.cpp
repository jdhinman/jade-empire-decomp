// Function: je_ai_004259c0
// Address:  0x004259c0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:24.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004259c0
/*
 * Notes:
 * Constructor for an AI/walkmesh helper object allocated by 0x0042d2e0. The class contains two identical 0x14-byte slots at +0x00 and +0x14, followed by a small tail member at +0x28. Each slot begins with a 12-byte inner object constructed by 0x00653480, then stores 0xffffffff at +0x0c and 1 at +0x10. Because the slot constructor is defined in the same translation unit, MSVC inlines those two stores immediately after each inner construction, which is why the stores appear between the calls rather than in a single constructor body at the end. The tail constructor runs last under EH state 1. The function is __thiscall, returns this in EAX, and uses a plain ret. Mods that change the slot size must keep the +0x0c/+0x10 fields at those offsets; other walkmesh code treats 0xffffffff as the empty sentinel and 1 as the initial generation or refcount.
 */

class Inner_004259c0 {
public:
    Inner_004259c0();
    ~Inner_004259c0();
    unsigned char pad[12];
};
class Slot_004259c0 {
public:
    Inner_004259c0 m_inner;
    unsigned int m_n0c;
    unsigned int m_n10;
    Slot_004259c0();
    ~Slot_004259c0();
};
Slot_004259c0::Slot_004259c0() {
    m_n0c = 0xffffffff;
    m_n10 = 1;
}
class Tail_004259c0 {
public:
    Tail_004259c0();
    ~Tail_004259c0();
    unsigned char pad[4];
};
class Cls_004259c0 {
public:
    Slot_004259c0 m_a;
    Slot_004259c0 m_b;
    Tail_004259c0 m_c;
    Cls_004259c0();
};
Cls_004259c0::Cls_004259c0() {}

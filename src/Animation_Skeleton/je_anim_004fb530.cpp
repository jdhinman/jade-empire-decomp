// Function: je_anim_004fb530
// Address:  0x004fb530 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:42:21.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb530
/*
 * Notes:
 * Destructor of a non-polymorphic animation subobject that parent routines at 0x004fc9c0 and 0x004fcd10 destroy and then free. The destructor body is empty. MSVC therefore emits only member teardown: first the composite member at +0x58, whose own empty destructor destroys the string-like field at +0x1c and then the field at +0x00, and afterwards the pointer-owner at +0x30. The owner destructor is inlined to a null check and operator delete of the buffer. Layout-wise, +0x30 sits in a 0x28-byte gap before the composite member, so the free uses [esi+0x30] after esi has already been reused as the loaded pointer. Mods that replace the animation payload must keep the two nested string fields and the +0x30 buffer consistent; leaking either one will survive this destructor. The extra 8-byte local frame is the compiler spilling this and the +0x58 member address for the EH funclet.
 */

class Str_004fb530 {
public:
    ~Str_004fb530();
    unsigned char pad[0x1c];
};
class Inner_004fb530 {
public:
    Str_004fb530 m_a;
    Str_004fb530 m_b;
    ~Inner_004fb530();
};
Inner_004fb530::~Inner_004fb530() {}
class Ptr_004fb530 {
public:
    void* m_p;
    ~Ptr_004fb530();
};
Ptr_004fb530::~Ptr_004fb530() {
    if (m_p != 0) {
        delete m_p;
    }
}
class Cls_004fb530 {
public:
    unsigned char pad00[0x30];
    Ptr_004fb530 m30;
    unsigned char pad34[0x58 - 0x34];
    Inner_004fb530 m58;
    ~Cls_004fb530();
};
Cls_004fb530::~Cls_004fb530() {}

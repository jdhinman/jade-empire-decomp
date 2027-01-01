// Function: je_crt_004018d0
// Address:  0x004018d0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:38:56.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004018d0
/*
 * Notes:
 * Obj4018d0 owns a heap child at +0x5c, a 12-byte subobject at +0x50, and an array of five 16-byte records at the start of the object. Destruction first scalar-deletes the child if present and nulls the slot, then destroys the +0x50 member, then runs the five element destructors from last to first. Modders extending this object must keep the 5x16 array, the +0x50 member, and the +0x5c ownership; leaking the child or changing the array count will break the unwind path. The child is destroyed with flag 1, so it is a virtual deleting destructor and the heap block is freed by that callee. Callers should not delete the child themselves before this destructor runs.
 */

class Elem4018 {
public:
    char data[0x10];
    ~Elem4018();
};
class Mid4018 {
public:
    char data[0xc];
    ~Mid4018();
};
class Child4018 {
public:
    virtual ~Child4018();
};
class Obj4018d0 {
public:
    Elem4018 m_items[5];
    Mid4018 m_mid;
    Child4018* m_pChild;
    ~Obj4018d0();
};
Obj4018d0::~Obj4018d0() {
    if (m_pChild != 0) {
        delete m_pChild;
        m_pChild = 0;
    }
}
